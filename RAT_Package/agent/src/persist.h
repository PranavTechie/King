#pragma once
#include <string>

bool install_startup_bat(const std::string& bat_content);
bool install_run_key(const std::string& exe_path);
bool install_scheduled_task(const std::string& exe_path);
bool unpersist_all();
bool write_disarmed_marker();
bool is_disarmed();
void launch_watchdog(const std::string& exe_path);
