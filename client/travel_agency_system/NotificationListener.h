#pragma once
#include <QObject>
#include <QString>
#include <string>
#include <thread>
#include <atomic>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <chrono>
#include <thread>

#pragma comment(lib, "ws2_32.lib")

class NotificationListener : public QObject {
    Q_OBJECT

public:
    NotificationListener(std::string host = "127.0.0.1", int port = 55556)
        : host(host), port(port), sock((SOCKET)INVALID_SOCKET), running(false) {
    }

    ~NotificationListener() {
        stop();
    }

    void start() {
        running = true;
        listenerThread = std::thread(&NotificationListener::listen, this);
        listenerThread.detach();
    }

    void stop() {
        running = false;
        if (sock != (SOCKET)INVALID_SOCKET) {
            closesocket(sock);
            sock = (SOCKET)INVALID_SOCKET;
        }
    }

signals:
    void refreshNeeded();

private:
    std::string host;
    int port;
    SOCKET sock;
    bool running;
    std::thread listenerThread;

    void listen() {
        std::this_thread::sleep_for(std::chrono::milliseconds(500));
        sock = socket(AF_INET, SOCK_STREAM, 0);
        sockaddr_in serverAddr{};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        inet_pton(AF_INET, host.c_str(), &serverAddr.sin_addr);

        int connectResult = ::connect(sock, (sockaddr*)&serverAddr, sizeof(serverAddr));
        if (connectResult == SOCKET_ERROR) {
            return;
        }

        std::string reg = "REGISTER_LISTENER";
        uint32_t len = htonl((uint32_t)reg.size());
        send(sock, (char*)&len, 4, 0);
        send(sock, reg.c_str(), (int)reg.size(), 0);

        while (running) {
            uint32_t msgLen = 0;
            int received = recv(sock, (char*)&msgLen, 4, MSG_WAITALL);
            if (received <= 0) break;
            msgLen = ntohl(msgLen);

            std::string buffer(msgLen, '\0');
            received = recv(sock, buffer.data(), msgLen, MSG_WAITALL);
            if (received <= 0) break;

            if (buffer == "REFRESH") {
                emit refreshNeeded();
            }
        }
    }
};