#include "recon.h"
#include "sysinfo.h"
#include <windows.h>
#include <shlobj.h>
#include <sstream>

std::string recon() {
    std::ostringstream o;
    o << get_sysinfo() << "\n";
    char startup[MAX_PATH]{};
    if (SHGetFolderPathA(nullptr, CSIDL_STARTUP, nullptr, 0, startup) == S_OK)
        o << "startup=" << startup << "\n";
    BOOL admin = FALSE;
    HANDLE token = nullptr;
    if (OpenProcessToken(GetCurrentProcess(), TOKEN_QUERY, &token)) {
        TOKEN_ELEVATION elev{}; DWORD sz = 0;
        if (GetTokenInformation(token, TokenElevation, &elev, sizeof(elev), &sz))
            admin = elev.TokenIsElevated;
        CloseHandle(token);
    }
    o << "elevated=" << (admin ? "yes" : "no") << "\n";
    return o.str();
}
