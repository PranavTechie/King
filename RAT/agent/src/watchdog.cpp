#include "watchdog.h"
#include "persist.h"
#include <windows.h>
#include <string>
#include <fstream>
#include <ctime>

static void wlog(const std::string& dir, const std::string& msg) {
    std::string path = dir + "\\watchdog.log";
    std::ofstream f(path, std::ios::app);
    if (!f) return;
    time_t t = time(nullptr);
    char ts[32]{};
    strftime(ts, sizeof(ts), "%H:%M:%S", localtime(&t));
    f << "[" << ts << "] " << msg << "\n";
}

static std::string exe_dir(const std::string& exe) {
    auto p = exe.find_last_of("\\/");
    return p == std::string::npos ? "." : exe.substr(0, p);
}

static bool main_agent_running() {
    HANDLE m = OpenMutexA(SYNCHRONIZE, FALSE, "Global\\KingLabMain");
    if (m) { CloseHandle(m); return true; }
    return false;
}

void watchdog_loop(const std::string& exe_path) {
    HANDLE mtx = CreateMutexA(nullptr, TRUE, "Global\\KingLabWatchdog");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (mtx) CloseHandle(mtx);
        return;
    }
    std::string dir = exe_dir(exe_path);
    wlog(dir, "watchdog started");
    while (true) {
        if (is_disarmed()) { wlog(dir, "disarmed, exiting"); break; }
        if (!main_agent_running()) {
            wlog(dir, "main agent not running, launching");
            STARTUPINFOA si{};
            PROCESS_INFORMATION pi{};
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            std::string cmd = "\"" + exe_path + "\"";
            BOOL ok = CreateProcessA(nullptr, cmd.data(), nullptr, nullptr, FALSE,
                CREATE_NO_WINDOW, nullptr, dir.c_str(), &si, &pi);
            if (ok) {
                wlog(dir, "CreateProcess ok pid=" + std::to_string(pi.dwProcessId));
                CloseHandle(pi.hProcess);
                CloseHandle(pi.hThread);
            } else {
                wlog(dir, "CreateProcess failed err=" + std::to_string(GetLastError()));
            }
        }
        Sleep(5000);
    }
    if (mtx) CloseHandle(mtx);
}
