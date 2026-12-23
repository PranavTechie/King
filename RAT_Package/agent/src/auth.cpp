#include "auth.h"
#include <windows.h>
#include <sstream>

bool do_auth(Network& net, const std::string& secret, std::string& agent_id, const std::string& hostname) {
    char host[256]{}; DWORD hl = sizeof(host); GetComputerNameA(host, &hl);
    std::ostringstream js;
    js << "{\"type\":\"auth\",\"token\":\"" << secret << "\",\"agent_id\":\"" << agent_id
       << "\",\"hostname\":\"" << host << "\"}";
    if (!net.send_frame(js.str())) return false;
    std::string resp;
    if (!net.recv_frame(resp)) return false;
    return resp.find("\"auth_ok\"") != std::string::npos || resp.find("auth_ok") != std::string::npos;
}
