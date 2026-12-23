#pragma once
#include <string>

struct AgentConfig {
    std::string host = "127.0.0.1";
    int port = 4443;
    std::string secret = "lab-secret-change-me-immediately";
    bool file_transfer = true;
    bool screenshot = true;
    bool persist = false;
    int reconnect_initial = 5;
    int reconnect_max = 60;
    double reconnect_mult = 1.8;
};

std::string resolve_config_path();
bool load_config(const std::string& path, AgentConfig& cfg);
