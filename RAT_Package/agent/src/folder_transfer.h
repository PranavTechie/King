#pragma once
#include <string>

std::string zip_folder(const std::string& folder_path);
bool unzip_to(const std::string& zip_path, const std::string& dest_folder);
