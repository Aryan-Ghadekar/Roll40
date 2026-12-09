// This is the UDP File receiver code

#include<iostream>
#include<fstream>
#include<winsock2.h>

using namespace std;

int main(int argc, char* argv[])
{
    WSADATA wsa;

    if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
    {
        cout<<"Winsock Connection failed!"<<WSAGetLastError()<<endl;
        return 1;
    }

    SOCKET s = socket(AF_INET, SOCK_DGRAM,0);

    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));

    ofstream file(argc>1 ? argv[1] : "received",ios::binary);

    char buffer[1024];
    sockaddr_in sender{};
    int seq, expected=0,len=sizeof(sender);

    while(true)
    {
        recvfrom(s, (char*)&seq, sizeof(seq), 0, (sockaddr*)&sender, &len);

        if(seq==-1)
        {
            break;
        }

        int n=recvfrom(s,buffer,sizeof(buffer),0,(sockaddr*)&sender, &len);

        if(seq==expected)
        {
            file.write(buffer,n);
            expected=1-expected;
        }

        sendto(s, (char*)&seq, sizeof(seq), 0, (sockaddr*)&sender, len);
    }

    cout<<"File received successfully"<<endl;

    file.close();
    closesocket(s);
    WSACleanup();
    return 0;
}