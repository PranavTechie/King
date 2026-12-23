#include "config.h"
#include <fstream>
#include <sstream>
#include <windows.h>
#include <shlobj.h>

std::string resolve_config_path() {
    char exe[MAX_PATH]{};
    GetModuleFileNameA(nullptr, exe, MAX_PATH);
    std::string dir = exe;
    auto pos = dir.find_last_of("\\/");
    if (pos != std::string::npos) dir = dir.substr(0, pos + 1);
    std::string p1 = dir + "config.json";
    std::string p2 = dir + "agent.json";
    if (GetFileAttributesA(p1.c_str()) != INVALID_FILE_ATTRIBUTES) return p1;
    if (GetFileAttributesA(p2.c_str()) != INVALID_FILE_ATTRIBUTES) return p2;
    return p1;
}

static std::string extract_json_string(const std::string& src, const std::string& key) {
    auto k = src.find("\"" + key + "\"");
    if (k == std::string::npos) return {};
    auto c = src.find(':', k);
    if (c == std::string::npos) return {};
    auto q1 = src.find('"', c);
    if (q1 == std::string::npos) return {};
    auto q2 = src.find('"', q1 + 1);
    if (q2 == std::string::npos) return {};
    return src.substr(q1 + 1, q2 - q1 - 1);
}

bool load_config(const std::string& path, AgentConfig& cfg) {
    std::ifstream f(path);
    if (!f) return false;
    std::stringstream ss; ss << f.rdbuf();
    std::string s = ss.str();
    auto h = extract_json_string(s, "host");
    if (!h.empty()) cfg.host = h;
    auto sec = extract_json_string(s, "secret");
    if (!sec.empty()) cfg.secret = sec;
    auto p = s.find("\"port\"");
    if (p != std::string::npos) {
        auto c = s.find(':', p);
        if (c != std::string::npos) cfg.port = std::atoi(s.c_str() + c + 1);
    }
    if (s.find("\"persist\": true") != std::string::npos || s.find("\"persist\":true") != std::string::npos)
        cfg.persist = true;
    if (s.find("\"lab_test_mode\": false") != std::string::npos || s.find("\"lab_test_mode\":false") != std::string::npos)
        cfg.lab_test_mode = false;
    if (s.find("\"persistence_enabled\": true") != std::string::npos || s.find("\"persistence_enabled\":true") != std::string::npos)
        cfg.persistence_enabled = true;
    if (s.find("\"watchdog_enabled\": true") != std::string::npos || s.find("\"watchdog_enabled\":true") != std::string::npos)
        cfg.watchdog_enabled = true;
    return true;
}
