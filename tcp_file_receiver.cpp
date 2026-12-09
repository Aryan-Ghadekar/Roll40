#include<iostream>
#include<cstdio>
#include<fstream>
#include<winsock2.h>
using namespace std;

int main(int argc, char* argv[])
{
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
    {
        cout<<"Winsock Connection Failed!"<<WSAGetLastError()<<endl;
        return 1;
    }

    SOCKET server = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(5000);
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    listen(server,1);

    cout<<"Waiting for sender...."<<endl;

    SOCKET client=accept(server,NULL,NULL);

    ofstream file(argc>1 ? argv[1] : "received_file", ios::binary);

    char buffer[1024];
    int bytes;

    while((bytes=recv(client,buffer,sizeof(buffer),0))>0)
    {
        file.write(buffer,bytes);
    }

    cout<<"File received successfully!"<<endl;

    file.close();
    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;


}