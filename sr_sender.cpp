// Assignment 7: Selective Repeat - Sender (window = 4, 8 frames, individual ACKs)
#include <iostream>
#include <winsock2.h>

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

    bool acked[8] = {false};

    DWORD timeout = 2000;
    setsockopt(sender, SOL_SOCKET, SO_RCVTIMEO, (char *)&timeout, sizeof(timeout));

    while (base < total)
    {
        // Send frames within window
        while (nextSeq < base + window && nextSeq < total)
        {
            int frame = htonl(nextSeq);

            sendto(sender, (char *)&frame, sizeof(frame), 0, (sockaddr *)&server, sizeof(server));

            cout << "Sent Frame: " << nextSeq << endl;
            nextSeq++;
        }

        // Receive individual ACK
        int ack;
        sockaddr_in from{};
        int len = sizeof(from);

        int n = recvfrom(sender, (char *)&ack, sizeof(ack), 0, (sockaddr *)&from, &len);

        if (n == sizeof(ack))
        {
            ack = ntohl(ack);

            if (ack >= base && ack < nextSeq)
            {
                acked[ack] = true;
                cout << "Received ACK: " << ack << endl;
            }

            // Slide the window past all consecutively acknowledged frames
            while (base < total && acked[base])
                base++;
        }
        else
        {
            // Timeout: resend only the unacknowledged frames
            cout << "Timeout! Retransmitting...\n";

            for (int i = base; i < nextSeq; i++)
            {
                if (!acked[i])
                {
                    int frame = htonl(i);

                    sendto(sender, (char *)&frame, sizeof(frame), 0, (sockaddr *)&server, sizeof(server));

                    cout << "Resent Frame: " << i << endl;
                }
            }
        }
    }

    cout << "All frames sent successfully!\n";

    closesocket(sender);
    WSACleanup();
    return 0;
}
