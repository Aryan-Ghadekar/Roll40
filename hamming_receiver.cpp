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
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&addr, sizeof(addr));

    char buffer[100];

    cout << "Waiting for data...\n";

    int n = recvfrom(s, buffer, 99, 0, NULL, NULL);
    buffer[n] = '\0';

    int b[8] = {};
    for(int i = 1; i <= 7; i++)
        b[i] = buffer[i-1] - '0';

    int p1 = b[1] ^ b[3] ^ b[5] ^ b[7];
    int p2 = b[2] ^ b[3] ^ b[6] ^ b[7];
    int p4 = b[4] ^ b[5] ^ b[6] ^ b[7];

    int error = p1 + 2*p2 + 4*p4;

    cout << "Received: " << buffer << endl;

    if(error != 0)
    {
        cout << "Error at position: " << error << endl;
        b[error] = !b[error];
        cout << "Error Corrected!\n";
    }
    else
        cout << "No Error Detected!\n";

    cout << "Corrected Data: ";
    cout << b[3] << b[5] << b[6] << b[7] << endl;

    closesocket(s);
    WSACleanup();
    return 0;
}
