// Assignment 16: DNS lookup
// Enter a hostname/URL -> prints its IP address(es)
// Enter an IP address  -> prints its hostname
#define _WIN32_WINNT 0x0601
#include <iostream>
#include <string>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    string input;
    cout << "Enter URL or IP address: ";
    cin >> input;

    unsigned long ip = inet_addr(input.c_str());

    if (ip != INADDR_NONE)
    {
        // IP -> URL (reverse lookup)
        sockaddr_in sa{};
        sa.sin_family = AF_INET;
        sa.sin_addr.s_addr = ip;

        char host[1025];

        if (getnameinfo((sockaddr *)&sa, sizeof(sa), host, sizeof(host), NULL, 0, NI_NAMEREQD) == 0)
            cout << "Hostname: " << host << endl;
        else
            cout << "No hostname found for " << input << " (error " << WSAGetLastError() << ")" << endl;
    }
    else
    {
        // URL -> IP (forward lookup)
        addrinfo hints{}, *res = NULL;
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        if (getaddrinfo(input.c_str(), NULL, &hints, &res) != 0)
        {
            cout << "Lookup failed for " << input << " (error " << WSAGetLastError() << ")" << endl;
        }
        else
        {
            for (addrinfo *p = res; p != NULL; p = p->ai_next)
            {
                sockaddr_in *addr = (sockaddr_in *)p->ai_addr;
                cout << "IP Address: " << inet_ntoa(addr->sin_addr) << endl;
            }
            freeaddrinfo(res);
        }
    }

    WSACleanup();
    return 0;
}
