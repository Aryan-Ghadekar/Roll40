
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
        cout << "Socket creation failed: " << WSAGetLastError();
        WSACleanup();
        return 1;
    }

    // Server address
    sockaddr_in server_addr{};

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (bind(udp_socket, (sockaddr*)&server_addr,
             sizeof(server_addr)) == SOCKET_ERROR)
    {
        cout << "Bind failed: " << WSAGetLastError();
        closesocket(udp_socket);
        WSACleanup();
        return 1;
    }

    cout << "UDP Receiver waiting for messages..." << endl;

    char buffer[1024];

    sockaddr_in client_addr{};
    int client_len = sizeof(client_addr);

    // Receive message
    int bytes_received = recvfrom(
        udp_socket,
        buffer,
        sizeof(buffer) - 1,
        0,
        (sockaddr*)&client_addr,
        &client_len
    );

    if (bytes_received == SOCKET_ERROR)
    {
        cout << "recvfrom failed: " << WSAGetLastError();
        closesocket(udp_socket);
        WSACleanup();
        return 1;
    }

    buffer[bytes_received] = '\0';

    // Get sender IP
    char* sender_ip = inet_ntoa(client_addr.sin_addr);

    int sender_port = ntohs(client_addr.sin_port);

    cout << "Sender IP   : " << sender_ip << endl;
    cout << "Sender Port : " << sender_port << endl;
    cout << "Message     : " << buffer << endl;

    // Close socket
    closesocket(udp_socket);

    // Cleanup Winsock
    WSACleanup();

    return 0;
}
