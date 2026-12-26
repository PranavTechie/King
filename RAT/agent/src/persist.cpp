#include "persist.h"
#include "shell.h"
#include <windows.h>
#include <shlobj.h>
#include <fstream>
#include <string>

static std::string marker_path() {
    char pd[MAX_PATH]{};
    SHGetFolderPathA(nullptr, CSIDL_COMMON_APPDATA, nullptr, 0, pd);
    std::string dir = std::string(pd) + "\\King";
    CreateDirectoryA(dir.c_str(), nullptr);
    return dir + "\\DISARMED";
}

bool is_disarmed() {
    return GetFileAttributesA(marker_path().c_str()) != INVALID_FILE_ATTRIBUTES;
}

bool write_disarmed_marker() {
    std::ofstream f(marker_path());
    if (!f) return false;
    f << "disarmed\n";
    return true;
}

bool install_startup_bat(const std::string& bat_content) {
    if (is_disarmed()) return false;
    char path[MAX_PATH]{};
    if (SHGetFolderPathA(nullptr, CSIDL_STARTUP, nullptr, 0, path) != S_OK) return false;
    std::string full = std::string(path) + "\\lab_agent.bat";
    std::ofstream f(full);
    if (!f) return false;
    f << bat_content;
    return true;
}

bool install_run_key(const std::string& exe_path) {
    if (is_disarmed()) return false;
    HKEY h;
    if (RegCreateKeyExA(HKEY_CURRENT_USER,
        "Software\\Microsoft\\Windows\\CurrentVersion\\Run",
        0, nullptr, 0, KEY_SET_VALUE, nullptr, &h, nullptr) != ERROR_SUCCESS) return false;
    LONG r = RegSetValueExA(h, "KingLabAgent", 0, REG_SZ,
        (const BYTE*)exe_path.c_str(), (DWORD)exe_path.size() + 1);
    RegCloseKey(h);
    return r == ERROR_SUCCESS;
}

bool install_scheduled_task(const std::string& exe_path) {
    if (is_disarmed()) return false;
    std::string logon = "schtasks /Create /TN \"KingLabAgent\" /TR \"\\\"" + exe_path + "\\\"\" /SC ONLOGON /RL LIMITED /F";
    run_cmd(logon);
    std::string watch = "schtasks /Create /TN \"KingLabAgentWatch\" /TR \"\\\"" + exe_path + "\\\" --watchdog\" /SC MINUTE /MO 1 /F";
    run_cmd(watch);
    return true;
}

bool unpersist_all() {
    char path[MAX_PATH]{};
    if (SHGetFolderPathA(nullptr, CSIDL_STARTUP, nullptr, 0, path) == S_OK) {
        std::string full = std::string(path) + "\\lab_agent.bat";
        DeleteFileA(full.c_str());
    }
    HKEY h;
    if (RegOpenKeyExA(HKEY_CURRENT_USER,
        "Software\\Microsoft\\Windows\\CurrentVersion\\Run",
        0, KEY_SET_VALUE, &h) == ERROR_SUCCESS) {
        RegDeleteValueA(h, "KingLabAgent");
        RegCloseKey(h);
    }
    run_cmd("schtasks /Delete /TN \"KingLabAgent\" /F");
    run_cmd("schtasks /Delete /TN \"KingLabAgentWatch\" /F");
    return true;
}

void launch_watchdog(const std::string& exe_path) {
    if (is_disarmed()) return;
    STARTUPINFOA si{};
    PROCESS_INFORMATION pi{};
    si.cb = sizeof(si);
    si.dwFlags = STARTF_USESHOWWINDOW;
    si.wShowWindow = SW_HIDE;
    std::string cmd = "\"" + exe_path + "\" --watchdog";
    auto slash = exe_path.find_last_of("\\/");
    std::string dir = slash == std::string::npos ? "." : exe_path.substr(0, slash);
    CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, dir.c_str(), &si, &pi);
    if (pi.hProcess) CloseHandle(pi.hProcess);
    if (pi.hThread) CloseHandle(pi.hThread);
}
