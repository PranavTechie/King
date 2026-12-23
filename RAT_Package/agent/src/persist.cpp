#include "persist.h"
#include <windows.h>
#include <shlobj.h>
#include <fstream>

bool install_startup_bat(const std::string& bat_content) {
    char path[MAX_PATH]{};
    if (SHGetFolderPathA(nullptr, CSIDL_STARTUP, nullptr, 0, path) != S_OK) return false;
    std::string full = std::string(path) + "\\lab_agent.bat";
    std::ofstream f(full);
    if (!f) return false;
    f << bat_content;
    return true;
}
