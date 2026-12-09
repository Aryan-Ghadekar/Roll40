// Assignment 6: Go-Back-N - Receiver
// Accepts only the expected frame, discards the rest, and sends a cumulative ACK.
// Frame 2 is dropped once (simulated loss) so the Go-Back-N retransmission is visible.
#include <iostream>
#include <winsock2.h>

using namespace std;

int main()
{
    const int TOTAL = 8;

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    SOCKET receiver = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(9800);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(receiver, (sockaddr *)&server, sizeof(server));

    // Exit after all frames are received and the line goes quiet
    DWORD idle = 5000;
    setsockopt(receiver, SOL_SOCKET, SO_RCVTIMEO, (char *)&idle, sizeof(idle));

    cout << "GBN Receiver waiting...\n";

    int expected = 0;
    bool dropped = false;

    while (true)
    {
        int frame;
        sockaddr_in client{};
        int len = sizeof(client);

        int n = recvfrom(receiver, (char *)&frame, sizeof(frame), 0, (sockaddr *)&client, &len);

        if (n != sizeof(frame))
        {
            if (expected >= TOTAL)
                break;
            continue;
        }

        frame = ntohl(frame);

        if (frame == 2 && !dropped)
        {
            dropped = true;
            cout << "[Simulated loss] Frame 2 lost" << endl;
            continue;
        }

        // Accept only the expected frame
        if (frame == expected)
        {
            cout << "Received Frame: " << frame << endl;
            expected++;
        }
        else
        {
            cout << "Discarded Frame: " << frame << endl;
        }

        // Send cumulative ACK
        int ack = htonl(expected);

        sendto(receiver, (char *)&ack, sizeof(ack), 0, (sockaddr *)&client, len);

        cout << "Sent ACK: " << expected << endl;
    }

    cout << "All frames received!\n";

    closesocket(receiver);
    WSACleanup();
    return 0;
}
