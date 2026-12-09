// Assignment 7: Selective Repeat - Receiver
// Buffers out-of-order frames inside its window and ACKs every frame individually.
// Simulated failures (once each): frame 2 is lost, and the ACK for frame 5 is lost.
#include <iostream>
#include <winsock2.h>

using namespace std;

int main()
{
    const int TOTAL = 8, WINDOW = 4;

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

    // Exit after all frames are delivered and the line goes quiet
    DWORD idle = 5000;
    setsockopt(receiver, SOL_SOCKET, SO_RCVTIMEO, (char *)&idle, sizeof(idle));

    cout << "SR Receiver waiting...\n";

    int expected = 0; // receive window base
    bool received[8] = {false};
    bool frameDropped = false, ackDropped = false;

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

        if (frame < 0 || frame >= TOTAL)
            continue;

        if (frame == 2 && !frameDropped)
        {
            frameDropped = true;
            cout << "[Simulated loss] Frame 2 lost" << endl;
            continue;
        }

        if (frame < expected + WINDOW)
        {
            if (frame >= expected && !received[frame])
            {
                received[frame] = true;
                cout << "Received Frame: " << frame << endl;
            }
            else
            {
                cout << "Duplicate Frame: " << frame << " (re-ACKed)" << endl;
            }

            // Move the window forward over consecutively received frames
            while (expected < TOTAL && received[expected])
            {
                cout << "Delivered Frame: " << expected << endl;
                expected++;
            }

            if (frame == 5 && !ackDropped)
            {
                ackDropped = true;
                cout << "[Simulated loss] ACK 5 lost" << endl;
                continue;
            }

            // Send individual ACK (also for duplicates, since the earlier ACK may have been lost)
            int ack = htonl(frame);

            sendto(receiver, (char *)&ack, sizeof(ack), 0, (sockaddr *)&client, len);

            cout << "Sent ACK: " << frame << endl;
        }
    }

    cout << "All frames received!\n";

    closesocket(receiver);
    WSACleanup();
    return 0;
}
