#include <iostream>
#include <cstring>
#include <winsock2.h>

using namespace std;

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    SOCKET udp_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if (udp_socket == INVALID_SOCKET)
    {
        cout << "Socket Creation Failed";
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind Socket
    if (bind(udp_socket, (sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
    {
        cout << "Bind Failed: " << WSAGetLastError();
        closesocket(udp_socket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Receiver waiting for message: " << endl;

    char buffer[1024];
    sockaddr_in client_addr{};
    int client_len = sizeof(client_addr);

    int bytes_received = recvfrom(udp_socket, buffer, sizeof(buffer) - 1, 0, (sockaddr *)&client_addr, &client_len);

    if (bytes_received == SOCKET_ERROR)
    {
        cout << "Receive Failed " << WSAGetLastError();
    }
    else
    {
        buffer[bytes_received] = '\0';

        cout << "Message: " << buffer << endl;
        cout << "Sender IP: " << inet_ntoa(client_addr.sin_addr) << endl;
        cout << "Sender Port: " << ntohs(client_addr.sin_port) << endl;
    }
    closesocket(udp_socket);
    WSACleanup();
    return 0;
}