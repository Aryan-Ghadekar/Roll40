// Assignment 6: Go-Back-N - Sender (window = 4, 8 frames, cumulative ACKs)
#include <iostream>
#include <winsock2.h>
#include <cstring>

using namespace std;

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    SOCKET sender = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(9800);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    int total = 8, window = 4;
    int base = 0, nextSeq = 0;

    DWORD timeout = 2000;
    setsockopt(sender, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

    while (base < total)
    {
        // Send frames within the window
        while (nextSeq < base + window && nextSeq < total)
        {
            int frame = htonl(nextSeq);

            sendto(sender, (char *)&frame, sizeof(frame), 0, (sockaddr *)&server, sizeof(server));

            cout << "Sent Frame: " << nextSeq << endl;
            nextSeq++;
        }

        // Receive cumulative ACK (ACK n = all frames below n received)
        int ack;
        sockaddr_in from{};
        int len = sizeof(from);

        int n = recvfrom(sender, (char *)&ack, sizeof(ack), 0, (sockaddr *)&from, &len);

        if (n == sizeof(ack))
        {
            ack = ntohl(ack);

            if (ack > base && ack <= nextSeq)
            {
                cout << "Received ACK: " << ack << endl;
                base = ack;
            }
        }
        else
        {
            // Timeout: resend ALL unacknowledged frames
            cout << "Timeout! Go Back N...\n";

            for (int i = base; i < nextSeq; i++)
            {
                int frame = htonl(i);

                sendto(sender, (char *)&frame, sizeof(frame), 0, (sockaddr *)&server, sizeof(server));

                cout << "Resent Frame: " << i << endl;
            }
        }
    }

    cout << "All frames sent successfully!\n";

    closesocket(sender);
    WSACleanup();
    return 0;
}
