// Assignment 5: One-Bit ARQ (Stop-and-Wait) - Sender
#include <iostream>
#include <winsock2.h>
#include <cstring>
#include <cstdlib>
#include <cstdio>

using namespace std;

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    // 1. Create UDP socket
    SOCKET sender = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Receiver address
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    // 3. Timeout for ACK
    DWORD timeout = 2000;
    setsockopt(sender, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

    int seq = 0;

    // 4. Send 5 frames, one at a time
    for (int i = 0; i < 5; i++)
    {
        char frame[100];
        sprintf(frame, "%d:Hello %d", seq, i);

        sendto(sender, frame, (int)strlen(frame), 0, (sockaddr *)&server_addr, sizeof(server_addr));
        cout << "Sent: " << frame << endl;

        // 5. Wait for ACK
        char ack[100] = {};
        sockaddr_in from{};
        int len = sizeof(from);

        int n = recvfrom(sender, ack, sizeof(ack) - 1, 0, (sockaddr *)&from, &len);

        if (n > 0)
        {
            ack[n] = '\0';

            if (atoi(ack) == seq)
            {
                cout << "ACK received: " << ack << endl;
                seq = 1 - seq; // toggle sequence bit
            }
            else
            {
                cout << "Wrong ACK. Retransmit frame.\n";
                i--;
            }
        }
        else
        {
            cout << "Timeout! Retransmitting frame...\n";
            i--;
        }
    }

    cout << "All frames sent successfully!\n";

    closesocket(sender);
    WSACleanup();
    return 0;
}
