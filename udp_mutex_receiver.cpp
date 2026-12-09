#include<iostream>
#include<winsock2.h>
#include<cstring>
#include<thread>

using namespace std;

SOCKET server;
sockaddr_in client_addr{};
int len=sizeof(client_addr);

void receiveMsg()
{
    char msg[1024];

    while(true)
    {
        int n=recvfrom(server,msg,1023,0,(sockaddr*)&client_addr,&len);

        if(n==SOCKET_ERROR)
        {
            break;
        }
        msg[n]='\0';
        cout<<"Client: "<<msg<<endl;
    }
}

int main()
{
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
    {
        cout<<"Winsock connection failed! "<<WSAGetLastError();
        return 1;
    }

    server=socket(AF_INET, SOCK_DGRAM,0);

    sockaddr_in server_addr{};
    server_addr.sin_family=AF_INET;
    server_addr.sin_port=htons(8081);
    server_addr.sin_addr.s_addr=INADDR_ANY;

    bind(server, (sockaddr*)&server_addr, sizeof(server_addr));
    cout<<"UDP Server Running...."<<endl;

    thread t(receiveMsg);
    string msg;

    while(true)
    {
        getline(cin,msg);

        if(msg=="exit")
        {
            break;
        }
        sendto(server, msg.c_str(), msg.size(), 0, (sockaddr*)&client_addr, sizeof(client_addr));
    }

    closesocket(server); // unblocks recvfrom in receiver thread
    t.join();
    WSACleanup();
    return 0;

}