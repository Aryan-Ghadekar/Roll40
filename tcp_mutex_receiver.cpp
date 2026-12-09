#include <iostream>
#include <cstring>
#include <winsock2.h>
#include <thread>

using namespace std;

void receiveMsg(SOCKET client) // We only write the SOCKET client in TCP, in UDP we dont write anthing
{
    char msg[1024];

    while (true)
    {
        int n = recv(client, msg, 1023, 0);
        if (n <= 0)
            break;

        msg[n] = '\0';
        cout << "\nClient: " << msg << endl;
    }
}

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock Connection failed" << WSAGetLastError();
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr *)&server_addr, sizeof(server_addr));
    listen(server, 5);

    cout << "TCP Server waiting...." << endl;

    SOCKET client = accept(server, NULL, NULL);

    cout << "Client Connected!" << endl;
    thread t(receiveMsg, client);
    t.detach();

    string msg;

    while(true)
    {
        getline(cin,msg);

        if(msg=="exit")
        {
            break;
        }

        send(client, msg.c_str(), msg.size(), 0);
    }

    closesocket(client);
    closesocket(server);
    WSACleanup();
    
    return 0;
}