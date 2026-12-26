#include "shell.h"
#include <windows.h>
#include <string>
#include <sstream>
#include <algorithm>

struct ExecResult {
    std::string out;
    DWORD exit_code = 1;
};

static ExecResult exec_pipe(const std::wstring& cmdline, int timeout_ms) {
    ExecResult r;
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) { r.out = "pipe failed"; return r; }
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{}; si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdOutput = wr; si.hStdError = wr;
    PROCESS_INFORMATION pi{};
    std::wstring cmd = cmdline;
    if (!CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        CloseHandle(rd); CloseHandle(wr); r.out = "CreateProcess failed"; return r;
    }
    CloseHandle(wr);
    char buf[4096];
    DWORD n = 0;
    while (ReadFile(rd, buf, sizeof(buf), &n, nullptr) && n) r.out.append(buf, n);
    WaitForSingleObject(pi.hProcess, timeout_ms);
    GetExitCodeProcess(pi.hProcess, &r.exit_code);
    CloseHandle(pi.hProcess); CloseHandle(pi.hThread); CloseHandle(rd);
    return r;
}

static std::string strip_clixml(const std::string& raw) {
    std::istringstream iss(raw);
    std::string line, cleaned;
    bool skip_clixml = false;
    while (std::getline(iss, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (line.find("#< CLIXML") != std::string::npos || line.find("<Objs") != std::string::npos) {
            skip_clixml = true;
            continue;
        }
        if (skip_clixml) {
            if (line.find("</Objs>") != std::string::npos || line.empty()) skip_clixml = false;
            continue;
        }
        if (line.find("Preparing modules for first use") != std::string::npos) continue;
        if (line.find("System.Management.Automation.PSCustomObject") != std::string::npos) continue;
        cleaned += line + "\n";
    }
    while (!cleaned.empty() && (cleaned.back() == '\n' || cleaned.back() == '\r')) cleaned.pop_back();
    return cleaned;
}

std::string run_cmd(const std::string& command, int timeout_ms) {
    std::wstring wcmd(command.begin(), command.end());
    std::wstring full = L"cmd.exe /c \"" + wcmd + L"\"";
    return exec_pipe(full, timeout_ms).out;
}

std::string run_ps(const std::string& command, int timeout_ms) {
    std::wstring wcmd(command.begin(), command.end());
    std::wstring full = L"powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -Command \"$ProgressPreference='SilentlyContinue'; " + wcmd + L"\"";
    auto r = exec_pipe(full, timeout_ms);
    std::string cleaned = strip_clixml(r.out);
    if (cleaned.empty()) {
        return r.exit_code == 0
            ? "(command completed with no output, exit code 0)"
            : "(no output, exit code " + std::to_string(r.exit_code) + ")";
    }
    return cleaned;
}

std::string run_ps_encoded(const std::string& b64, int timeout_ms) {
    // Decode, prepend ProgressPreference, re-encode
    // For simplicity, wrap by running a short preamble via -Command that sets preference then invokes the encoded payload.
    // Easier: just run the encoded blob as-is and strip CLIXML after.
    std::wstring wb64(b64.begin(), b64.end());
    std::wstring full = L"powershell.exe -NoProfile -NonInteractive -ExecutionPolicy Bypass -EncodedCommand " + wb64;
    auto r = exec_pipe(full, timeout_ms);
    std::string cleaned = strip_clixml(r.out);
    if (cleaned.empty()) {
        return r.exit_code == 0
            ? "(command completed with no output, exit code 0)"
            : "(no output, exit code " + std::to_string(r.exit_code) + ")";
    }
    if (r.exit_code != 0) cleaned += "\n(exit code " + std::to_string(r.exit_code) + ")";
    return cleaned;
}
