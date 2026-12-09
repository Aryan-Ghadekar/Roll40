// Assignment 5: One-Bit ARQ (Stop-and-Wait) - Receiver
// To demonstrate retransmission it simulates two failures (once each):
//   - the 3rd arriving frame is lost (no ACK is sent)
//   - the ACK for the 5th arriving frame is lost (sender resends, receiver must discard the duplicate)
#include <iostream>
#include <winsock2.h>
#include <cstring>
#include <cstdlib>
#include <cstdio>

using namespace std;

int main()
{
    const int TOTAL = 5;

    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed";
        return 1;
    }

    // 1. Create UDP socket
    SOCKET receiver = socket(AF_INET, SOCK_DGRAM, 0);

    // 2. Bind receiver to port
    sockaddr_in server_addr{};
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(9800);
    server_addr.sin_addr.s_addr = INADDR_ANY;

    bind(receiver, (sockaddr *)&server_addr, sizeof(server_addr));

    // Exit after all frames are delivered and the line goes quiet
    DWORD idle = 6000;
    setsockopt(receiver, SOL_SOCKET, SO_RCVTIMEO, (char *)&idle, sizeof(idle));

    cout << "ARQ Receiver waiting...\n";

    int expected_seq = 0;
    int delivered = 0;
    int arrivals = 0;

    while (true)
    {
        char frame[100] = {};
        sockaddr_in client_addr{};
        int client_len = sizeof(client_addr);

        int n = recvfrom(receiver, frame, sizeof(frame) - 1, 0, (sockaddr *)&client_addr, &client_len);

        if (n <= 0)
        {
            if (delivered >= TOTAL)
                break;
            continue;
        }

        frame[n] = '\0';
        arrivals++;

        if (arrivals == 3)
        {
            cout << "[Simulated loss] Frame lost: " << frame << endl;
            continue;
        }

        int seq = atoi(frame);

        if (seq == expected_seq)
        {
            cout << "Frame received: " << frame << endl;
            expected_seq = 1 - expected_seq;
            delivered++;
        }
        else
        {
            cout << "Duplicate frame discarded: " << frame << endl;
        }

        if (arrivals == 5)
        {
            cout << "[Simulated loss] ACK " << seq << " lost" << endl;
            continue;
        }

        // 6. Send ACK (always, even for duplicates)
        char ack[10];
        sprintf(ack, "%d", seq);
        sendto(receiver, ack, (int)strlen(ack), 0, (sockaddr *)&client_addr, client_len);
        cout << "Sent ACK: " << ack << endl;
    }

    cout << "All frames received!\n";

    closesocket(receiver);
    WSACleanup();
    return 0;
}
