#include "folder_transfer.h"
#include "shell.h"
#include <windows.h>
#include <string>

std::string zip_folder(const std::string& folder_path) {
    char tmp[MAX_PATH]{};
    GetTempPathA(MAX_PATH, tmp);
    std::string zip = std::string(tmp) + "folder_" + std::to_string(GetTickCount()) + ".zip";
    std::string ps = "Compress-Archive -Path '" + folder_path + "\\*' -DestinationPath '" + zip + "' -Force";
    std::string out = run_ps(ps, 300000);
    if (GetFileAttributesA(zip.c_str()) == INVALID_FILE_ATTRIBUTES) return {};
    return zip;
}

bool unzip_to(const std::string& zip_path, const std::string& dest_folder) {
    CreateDirectoryA(dest_folder.c_str(), nullptr);
    std::string ps = "Expand-Archive -Path '" + zip_path + "' -DestinationPath '" + dest_folder + "' -Force";
    run_ps(ps, 300000);
    return GetFileAttributesA(dest_folder.c_str()) != INVALID_FILE_ATTRIBUTES;
}
