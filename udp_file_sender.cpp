#include<iostream>
#include<cstring>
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
    addr.sin_addr.s_addr=inet_addr("127.0.0.1");

    DWORD timeout = 2000;
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));

    ifstream file(argc>1 ? argv[1] : "input.txt",ios::binary);

    char buffer[1024];
    int seq=0, ack, len=sizeof(addr), n;

    while(file.read(buffer, sizeof(buffer)) || file.gcount()>0)
    {
        n=file.gcount();

        while(true)
        {
            sendto(s,(char*)&seq, sizeof(seq),0, (sockaddr*)&addr, len);

            sendto(s,buffer,n,0,(sockaddr*)&addr, len);

            if(recvfrom(s,(char*)&ack, sizeof(ack),0,(sockaddr*)&addr, &len)!=SOCKET_ERROR && ack==seq)
            {
                break;
            }
            cout<<"Timeout! Resending...."<<endl;
        }
        seq=1-seq;
    }

    seq=-1;

    sendto(s, (char*)&seq, sizeof(seq), 0, (sockaddr*)&addr, len);

    cout<<"File sent!"<<endl;

    file.close();
    closesocket(s);
    WSACleanup();
    return 0;
}