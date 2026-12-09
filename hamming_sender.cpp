#include <iostream>
#include <cstring>
#include <winsock2.h>
using namespace std;

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    SOCKET s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9000);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    string data;
    cout << "Enter 4-bit data: ";
    cin >> data;

    int b[8] = {};

    b[3] = data[0] - '0';
    b[5] = data[1] - '0';
    b[6] = data[2] - '0';
    b[7] = data[3] - '0';

    b[1] = b[3] ^ b[5] ^ b[7];
    b[2] = b[3] ^ b[6] ^ b[7];
    b[4] = b[5] ^ b[6] ^ b[7];

    string code = "";
    for(int i = 1; i <= 7; i++)
        code += char(b[i] + '0');

    sendto(s, code.c_str(), code.size(), 0,
           (sockaddr*)&addr, sizeof(addr));

    cout << "Hamming Code Sent: " << code << endl;

    closesocket(s);
    WSACleanup();
    return 0;
}
