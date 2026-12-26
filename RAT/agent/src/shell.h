#pragma once
#include <string>

std::string run_cmd(const std::string& command, int timeout_ms = 120000);
std::string run_ps(const std::string& command, int timeout_ms = 120000);
std::string run_ps_encoded(const std::string& b64, int timeout_ms = 120000);
