#include<iostream>
#include<cstring>
#include<winsock2.h>

using namespace std;

string divideCRC(string data, string key)
{
    string temp=data;

    for(int i=0;i<=(int)data.size()-(int)key.size();i++)
    {
        if(temp[i]=='1')
        {
            for(int j=0;j<key.size();j++)
            {
                temp[i+j]=(temp[i+j]==key[j])?'0':'1';
            }
        }
    }

    return temp.substr(temp.size()-key.size()+1);
}

int main()
{
    WSADATA wsa;
    if(WSAStartup(MAKEWORD(2,2),&wsa)!=0)
    {
        cout<<"Winsock connection failed!"<<WSAGetLastError();
        return 1;
    }

    SOCKET s=socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{};
    addr.sin_family=AF_INET;
    addr.sin_port=htons(9001);
    addr.sin_addr.s_addr=INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));

    char buffer[1024];

    cout<<"Waiting for data...."<<endl;

    int n=recvfrom(s,buffer,1023,0,NULL,NULL);

    buffer[n]='\0';

    string received=buffer;
    string key="1101";

    cout<<"Received Data: "<<received<<endl;

    string remainder = divideCRC(received, key);

    cout<<"CRC Remainder: "<<remainder<<endl;

    if(remainder.find('1')==string::npos)
    {
        cout<<"No error detected!"<<endl;
    }
    else{
        cout<<"Error detected"<<endl;
    }

    closesocket(s);
    WSACleanup();
    return 0;
}