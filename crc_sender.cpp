#include <iostream>
#include <cstring>
#include <winsock2.h>

using namespace std;

string divideCRC(string data, string key)
{
    string temp = data;

    for (int i = 0; i <= (int)data.size() - (int)key.size(); i++)
    {
        if (temp[i] == '1')
        {
            for (int j = 0; j < key.size(); j++)
            {
                temp[i + j] = (temp[i + j] == key[j]) ? '0' : '1';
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
    addr.sin_addr.s_addr=inet_addr("127.0.0.1"); // receiver IP

    string data, key="1101";

    cout<<"Enter the data: "<<endl;
    cin>>data;

    string temp=data+"000";
    string crc=divideCRC(temp,key);

    string message=data+crc;

    sendto(s,message.c_str(), message.size(),0,(sockaddr*)&addr,sizeof(addr));

    cout<<"CRC: "<<crc<<endl;
    cout<<"Transmitted Data: "<<message<<endl;

    closesocket(s);
    WSACleanup();
    return 0;
    
}