#include <QtWidgets/QApplication>
#include "travel_agency_system.h"
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

int main(int argc, char* argv[])
{
    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    QApplication a(argc, argv);
    travel_agency_system w;
    w.show();

    int result = a.exec();

    WSACleanup();
    return result;
}