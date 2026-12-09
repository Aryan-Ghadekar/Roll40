#include <iostream>
#include <cstring>
#include <winsock2.h>
#include <thread>

using namespace std;

SOCKET client;
sockaddr_in server_addr{};

void receiveMsg()
{
    char msg[1024];

    while (true)
    {
        int n = recvfrom(client, msg, 1023, 0, NULL, NULL);

        if (n == SOCKET_ERROR)
        {
            break;
        }

        msg[n] = '\0';
        cout << "Server: " << msg << endl;
    }
}

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock Connection failed" << WSAGetLastError() << endl;
        return 1;
    }

    client = socket(AF_INET, SOCK_DGRAM, 0);

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(8081);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    sockaddr_in local_addr{};
    local_addr.sin_family = AF_INET;
    local_addr.sin_port = 0;
    local_addr.sin_addr.s_addr = INADDR_ANY;
    bind(client, (sockaddr *)&local_addr, sizeof(local_addr)); // recvfrom needs a bound socket

    cout << "UDP Client started!" << endl;

    thread t(receiveMsg);
    t.detach();

    string msg;

    while (true)
    {
        getline(cin, msg);
        if (msg == "exit")
        {
            break;
        }

        sendto(client, msg.c_str(), msg.size(), 0, (sockaddr *)&server_addr, sizeof(server_addr));
    }

    closesocket(client);
    WSACleanup();

    return 0;
}