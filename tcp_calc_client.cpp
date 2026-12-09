// Assignment 11: TCP Calculator - Client
// Examples:  10 + 5      (arithmetic)
//            sin 30      (trigonometry, degrees)
//            exit        (quit)
#include <iostream>
#include <string>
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

    SOCKET client_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9900);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1"); // server IP

    if (connect(client_socket, (sockaddr *)&server_addr, sizeof(server_addr)) == SOCKET_ERROR)
    {
        cout << "Connection Failed: " << WSAGetLastError();
        closesocket(client_socket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to Calculator Server!" << endl;
    cout << "Arithmetic  : 10 + 5   (+ - * / % ^)" << endl;
    cout << "Trigonometry: sin 30   (sin cos tan asin acos atan, degrees)" << endl;
    cout << "Type 'exit' to quit." << endl;

    string line;
    char buffer[1024];

    while (true)
    {
        cout << "> ";
        if (!getline(cin, line) || line == "exit")
            break;

        if (line.empty())
            continue;

        send(client_socket, line.c_str(), (int)line.size(), 0);

        int n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

        if (n <= 0)
        {
            cout << "Server closed the connection" << endl;
            break;
        }

        buffer[n] = '\0';
        cout << "Result: " << buffer << endl;
    }

    closesocket(client_socket);
    WSACleanup();
    return 0;
}
