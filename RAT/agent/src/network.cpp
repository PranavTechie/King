#include "network.h"
#include <cstring>
#include <cstdint>

bool Network::connect(const std::string& host, int port) {
    WSADATA wsa{};
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return false;
    sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (sock == INVALID_SOCKET) return false;
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(static_cast<u_short>(port));
    if (inet_pton(AF_INET, host.c_str(), &addr.sin_addr) != 1) {
        closesocket(sock); sock = INVALID_SOCKET; return false;
    }
    if (::connect(sock, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == SOCKET_ERROR) {
        closesocket(sock); sock = INVALID_SOCKET; return false;
    }
    return true;
}

void Network::disconnect() {
    if (sock != INVALID_SOCKET) { closesocket(sock); sock = INVALID_SOCKET; }
}

bool Network::send_all(const char* data, int len) {
    int sent = 0;
    while (sent < len) {
        int n = send(sock, data + sent, len - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

bool Network::recv_exact(char* buf, int len) {
    int got = 0;
    while (got < len) {
        int n = recv(sock, buf + got, len - got, 0);
        if (n <= 0) return false;
        got += n;
    }
    return true;
}

bool Network::send_frame(const std::string& payload) {
    uint32_t netlen = htonl(static_cast<uint32_t>(payload.size()));
    if (!send_all(reinterpret_cast<char*>(&netlen), 4)) return false;
    return send_all(payload.data(), static_cast<int>(payload.size()));
}

bool Network::recv_frame(std::string& out) {
    uint32_t netlen = 0;
    if (!recv_exact(reinterpret_cast<char*>(&netlen), 4)) return false;
    uint32_t len = ntohl(netlen);
    if (len > 32 * 1024 * 1024) return false;
    out.resize(len);
    return recv_exact(&out[0], static_cast<int>(len));
}
