#include<iostream>
#include<cstring>
#include<winsock2.h>

using namespace std;

int main()
{
    WSADATA wsa;

    if(WSAStartup(MAKEWORD(2,2), &wsa)!=0)
    {
        cout<<"Winsock Connection Failed";
        return 1;
    }

    SOCKET udp_socket=socket(AF_INET, SOCK_DGRAM, 0);

    if(udp_socket==INVALID_SOCKET)
    {
        cout<<"Socket Creation Failed"<<endl;
        WSACleanup();
        return 1;
    }

    sockaddr_in server_addr{};
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(9800);
    server_addr.sin_addr.s_addr=inet_addr("127.0.0.1");

    char message[]="Hello Server";

    int bytes_sent = sendto(udp_socket, message, (int)strlen(message),0,(sockaddr*)&server_addr,sizeof(server_addr));

    if(bytes_sent==SOCKET_ERROR)
    {
        cout<<"Send Failed: "<<WSAGetLastError();
        return 1;
    }
    else{
        cout<<"Message sent successfully"<<endl;
    }

    closesocket(udp_socket);
    WSACleanup();
    return 0;
}