// This is the sender side code
#include<iostream>
#include<cstring>
#include<winsock2.h>
#include<fstream>

using namespace std;

int main(int argc, char* argv[])
{
    WSADATA wsa;

    if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
    {
        cout<<"Winsock connection failed! "<<WSAGetLastError()<<endl;
        return 1;
    }

    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(5000);
    addr.sin_addr.s_addr=inet_addr("127.0.0.1");

    connect(s, (sockaddr*)&addr, sizeof(addr));

    ifstream file(argc>1 ? argv[1] : "audio.mp3", ios::binary);

    char buffer[1024];
    int bytes;

    while(file.read(buffer, sizeof(buffer)) || file.gcount()>0)
    {
        int total = 0;
        int n=file.gcount();

        while(total<n)
        {
            int sent=send(s, buffer+total, n-total, 0);

            if(sent==SOCKET_ERROR)
            {
                break;
            }

            total+=sent;
        }
    }

    shutdown(s, SD_SEND);

    cout<<"File sent successfully"<<endl;

    file.close();
    closesocket(s);
    WSACleanup();

    return 0;
}