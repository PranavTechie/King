#include "logger.h"
#include <fstream>
#include <ctime>

void log_line(const std::string& msg) {
    std::ofstream f("agent.log", std::ios::app);
    if (!f) return;
    auto t = std::time(nullptr);
    f << std::ctime(&t) << " " << msg << "\n";
}
