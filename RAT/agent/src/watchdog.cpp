#include "watchdog.h"
#include "persist.h"
#include <windows.h>
#include <string>
#include <tlhelp32.h>

static bool process_running(const char* name) {
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return false;
    PROCESSENTRY32 pe{};
    pe.dwSize = sizeof(pe);
    bool found = false;
    if (Process32First(snap, &pe)) {
        do {
            if (_stricmp(pe.szExeFile, name) == 0) { found = true; break; }
        } while (Process32Next(snap, &pe));
    }
    CloseHandle(snap);
    return found;
}

void watchdog_loop(const std::string& exe_path) {
    HANDLE mtx = CreateMutexA(nullptr, TRUE, "Global\\KingLabWatchdog");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        if (mtx) CloseHandle(mtx);
        return;
    }
    while (true) {
        if (is_disarmed()) break;
        if (!process_running("NetworkDiagnosticTool.exe")) {
            STARTUPINFOA si{};
            PROCESS_INFORMATION pi{};
            si.cb = sizeof(si);
            si.dwFlags = STARTF_USESHOWWINDOW;
            si.wShowWindow = SW_HIDE;
            CreateProcessA(nullptr, const_cast<char*>(exe_path.c_str()), nullptr, nullptr, FALSE, CREATE_NO_WINDOW, nullptr, nullptr, &si, &pi);
            if (pi.hProcess) CloseHandle(pi.hProcess);
            if (pi.hThread) CloseHandle(pi.hThread);
        }
        Sleep(20000);
    }
    if (mtx) CloseHandle(mtx);
}
