#include "sysinfo.h"
#include <windows.h>
#include <lmcons.h>
#include <sstream>

std::string get_sysinfo() {
    char host[256]{};
    DWORD hostLen = sizeof(host);
    GetComputerNameA(host, &hostLen);

    char user[UNLEN + 1]{};
    DWORD ul = sizeof(user);
    GetUserNameA(user, &ul);

    OSVERSIONINFOEXA os{};
    os.dwOSVersionInfoSize = sizeof(os);
    GetVersionExA(reinterpret_cast<OSVERSIONINFOA*>(&os));

    SYSTEM_INFO si{};
    GetSystemInfo(&si);

    std::ostringstream o;
    o << "hostname=" << host << "\nuser=" << user
      << "\nos=" << os.dwMajorVersion << "." << os.dwMinorVersion
      << "\narch=" << (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64 ? "x64" : "x86");
    return o.str();
}