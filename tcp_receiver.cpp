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

    SOCKET server_socket = socket(AF_INET, SOCK_STREAM, 0);

    if (server_socket == INVALID_SOCKET)
    {
        cout << "Socket creation failed";
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr{};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    if (bind(server_socket, (sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed: " << WSAGetLastError();
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    if (listen(server_socket, 5) == SOCKET_ERROR)
    {
        cout << "Listen Failed";
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    cout << "TCP Server is waiting for client...." << endl;

    SOCKET client_socket = accept(server_socket, NULL, NULL);

    if (client_socket == INVALID_SOCKET)
    {
        cout << "Accept Failed";
        closesocket(server_socket);
        WSACleanup();
        return 1;
    }

    cout << "Client Connected" << endl;

    char buffer[1024] = {};

    int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

    if (bytes_received > 0)
    {
        buffer[bytes_received] = '\0';
        cout << "Message: " << buffer << endl;

        char reply[] = "Hello Client";
        send(client_socket, reply, (int)strlen(reply), 0);
    }
    else if (bytes_received == 0)
    {
        cout << "Client disconnected" << endl;
    }
    else
    {
        cout << "Receive Failed: " << WSAGetLastError();
    }

    closesocket(client_socket);
    closesocket(server_socket);

    WSACleanup();

    return 0;
}