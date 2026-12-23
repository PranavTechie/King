#include "shell.h"
#include <windows.h>
#include <string>

static std::string exec_pipe(const std::wstring& cmdline, int timeout_ms) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, TRUE};
    HANDLE rd = nullptr, wr = nullptr;
    if (!CreatePipe(&rd, &wr, &sa, 0)) return "pipe failed";
    SetHandleInformation(rd, HANDLE_FLAG_INHERIT, 0);
    STARTUPINFOW si{}; si.cb = sizeof(si);
    si.dwFlags = STARTF_USESTDHANDLES | STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    si.hStdOutput = wr; si.hStdError = wr;
    PROCESS_INFORMATION pi{};
    std::wstring cmd = cmdline;
    if (!CreateProcessW(nullptr, &cmd[0], nullptr, nullptr, TRUE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi)) {
        CloseHandle(rd); CloseHandle(wr); return "CreateProcess failed";
    }
    CloseHandle(wr);
    std::string out;
    char buf[4096];
    DWORD n = 0;
    while (ReadFile(rd, buf, sizeof(buf), &n, nullptr) && n) out.append(buf, n);
    WaitForSingleObject(pi.hProcess, timeout_ms);
    CloseHandle(pi.hProcess); CloseHandle(pi.hThread); CloseHandle(rd);
    return out;
}

std::string run_cmd(const std::string& command, int timeout_ms) {
    std::wstring w = L"cmd.exe /c " + std::wstring(command.begin(), command.end());
    return exec_pipe(w, timeout_ms);
}

std::string run_ps(const std::string& command, int timeout_ms) {
    std::wstring w = L"powershell.exe -NoProfile -NonInteractive -Command " + std::wstring(command.begin(), command.end());
    return exec_pipe(w, timeout_ms);
}
