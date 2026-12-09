
#include <iostream>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>

using namespace std;

int main()
{
    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create UDP socket
    SOCKET udp_socket = socket(AF_INET, SOCK_DGRAM, 0);

    if (udp_socket == INVALID_SOCKET)
    {
        cout << "Socket Creation failed: " << WSAGetLastError();
        WSACleanup();
        return 1;
    }

    // Server address
    sockaddr_in server_addr{};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    char message[] = "Hello Server";

    // Send message
    int bytes_sent = sendto(udp_socket,message,(int)strlen(message), 0,(sockaddr*)&server_addr,       sizeof(server_addr)
    );

    if (bytes_sent == SOCKET_ERROR)
    {
        cout << "Send failed: " << WSAGetLastError();
        closesocket(udp_socket);
        WSACleanup();
        return 1;
    }

    cout << "Message sent successfully!" << endl;

    // Close socket
    closesocket(udp_socket);

    // Cleanup Winsock
    WSACleanup();

    return 0;
}
