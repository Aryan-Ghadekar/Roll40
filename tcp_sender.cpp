#include <iostream>
#include <cstring>
#include <winsock2.h>

using namespace std;

int main()
{
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2), &wsa)!=0)
    {
        cout<<"Winsock Initialization failed";
        return 1;
    }

    SOCKET client_socket = socket(AF_INET, SOCK_STREAM, 0);

    if(client_socket==INVALID_SOCKET)
        {
            cout<<"Socket creation failed"<<endl;
            WSACleanup();
            return 1;
        }

        sockaddr_in server_addr{};
        server_addr.sin_family=AF_INET;
        server_addr.sin_port=htons(9800);
        server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");

        if(connect(client_socket, (sockaddr*)&server_addr, sizeof(server_addr))==SOCKET_ERROR)
        {
            cout<<"Connection Failed: "<<WSAGetLastError();
            closesocket(client_socket);
            WSACleanup();
            return 1;
        }

        cout<<"Connected to server!"<<endl;

        char message[]="Hello Server";

        int bytes_sent=send(client_socket, message, (int)strlen(message),0);

        if(bytes_sent==SOCKET_ERROR)
        {
            cout<<"Send failed "<<WSAGetLastError();
        }
        else{
            cout<<"Message Sent successfully"<<endl;
        }

        char buffer[1024] = {};
        int bytes_received = recv(client_socket, buffer, sizeof(buffer) - 1, 0);

        if(bytes_received > 0)
        {
            buffer[bytes_received] = '\0';
            cout<<"Reply: "<<buffer<<endl;
        }

        closesocket(client_socket);
        WSACleanup();
        return 0;
}