#pragma once
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

class Network {
public:
    bool connect(const std::string& host, int port);
    void disconnect();
    bool send_frame(const std::string& payload);
    bool recv_frame(std::string& out);
    bool connected() const { return sock != INVALID_SOCKET; }
private:
    SOCKET sock = INVALID_SOCKET;
    bool send_all(const char* data, int len);
    bool recv_exact(char* buf, int len);
};
