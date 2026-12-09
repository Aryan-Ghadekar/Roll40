// TCP Calculator - Client
// Type:  10 + 5   or   sin 30   ('exit' to quit)
#include <iostream>
#include <string>
#include <winsock2.h>

using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client_socket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9900);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(client_socket, (sockaddr *)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Connection failed" << endl;
        return 1;
    }

    string line;
    char buffer[1024];

    while (true)
    {
        cout << "> ";
        getline(cin, line);
        if (line == "exit")
            break;

        send(client_socket, line.c_str(), (int)line.size(), 0);

        int n = recv(client_socket, buffer, sizeof(buffer) - 1, 0);
        if (n <= 0)
            break;
        buffer[n] = '\0';
        cout << "Result: " << buffer << endl;
    }

    closesocket(client_socket);
    WSACleanup();
    return 0;
}
