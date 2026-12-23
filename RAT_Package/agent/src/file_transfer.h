#pragma once
#include <string>

bool upload_chunk(const std::string& remote, const std::string& b64chunk, bool append);
std::string download_file_b64(const std::string& path);
