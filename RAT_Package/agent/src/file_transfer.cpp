#include "file_transfer.h"
#include "base64.h"
#include <fstream>
#include <vector>

bool upload_chunk(const std::string& remote, const std::string& b64chunk, bool append) {
    auto data = base64_decode(b64chunk);
    std::ofstream f(remote, append ? std::ios::app | std::ios::binary : std::ios::binary);
    if (!f) return false;
    f.write(data.data(), data.size());
    return true;
}

std::string download_file_b64(const std::string& path) {
    std::ifstream f(path, std::ios::binary);
    if (!f) return {};
    std::vector<unsigned char> buf((std::istreambuf_iterator<char>(f)), {});
    if (buf.size() > 8 * 1024 * 1024) return {};
    return base64_encode(buf.data(), buf.size());
}
