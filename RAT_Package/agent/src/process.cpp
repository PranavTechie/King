#include "process.h"
#include <windows.h>
#include <tlhelp32.h>
#include <sstream>

std::string list_processes() {
    std::ostringstream o;
    HANDLE snap = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);
    if (snap == INVALID_HANDLE_VALUE) return "snapshot failed";
    PROCESSENTRY32W pe{}; pe.dwSize = sizeof(pe);
    if (Process32FirstW(snap, &pe)) {
        do {
            char name[260]{};
            WideCharToMultiByte(CP_UTF8, 0, pe.szExeFile, -1, name, sizeof(name), nullptr, nullptr);
            o << pe.th32ProcessID << " " << name << "\n";
        } while (Process32NextW(snap, &pe));
    }
    CloseHandle(snap);
    return o.str();
}

bool kill_pid(unsigned long pid) {
    HANDLE h = OpenProcess(PROCESS_TERMINATE, FALSE, pid);
    if (!h) return false;
    BOOL ok = TerminateProcess(h, 1);
    CloseHandle(h);
    return ok == TRUE;
}
