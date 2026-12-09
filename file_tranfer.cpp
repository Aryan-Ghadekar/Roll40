
#include <iostream>
#include <iomanip>
#include <cstring>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <pcap.h>

using namespace std;

unsigned short read16(const u_char* p) {
    return (p[0] << 8) | p[1];
}

unsigned int read32(const u_char* p) {
    return ((unsigned int)p[0] << 24) |
           ((unsigned int)p[1] << 16) |
           ((unsigned int)p[2] << 8) |
           p[3];
}

void printMAC(const u_char* p) {
    for (int i = 0; i < 6; i++) {
        if (i) cout << ":";
        cout << hex << setw(2) << setfill('0')
             << (int)p[i];
    }
    cout << dec << setfill(' ');
}

void printIP(const u_char* p) {
    cout << (int)p[0] << "."
         << (int)p[1] << "."
         << (int)p[2] << "."
         << (int)p[3];
}

int main() {
    char error[PCAP_ERRBUF_SIZE];

    pcap_t* handle = pcap_open_offline(
        "capture.pcap", error
    );

    if (handle == NULL) {
        cout << "Error opening file: " << error;
        return 1;
    }

    struct pcap_pkthdr* header;
    const u_char* packet;

    int result;

    while ((result = pcap_next_ex(
        handle, &header, &packet)) == 1) {

        int len = header->caplen;

        // ETHERNET HEADER
        if (len < 14) continue;

        cout << "\n========== ETHERNET ==========\n";

        cout << "Destination MAC: ";
        printMAC(packet);
        
        cout << "\nSource MAC: ";
        printMAC(packet + 6);

        unsigned short type = read16(packet + 12);

        cout << "\nEtherType: 0x"
             << hex << type << dec << "\n";

        // Check IPv4
        if (type != 0x0800 || len < 34)
            continue;

        // IP HEADER
        const u_char* ip = packet + 14;

        int version = ip[0] >> 4;
        int ipHeaderLen = (ip[0] & 0x0F) * 4;

        if (version != 4 || ipHeaderLen < 20 ||
            len < 14 + ipHeaderLen)
            continue;

        cout << "\n========== IP HEADER ==========\n";

        cout << "Version: " << version << "\n";
        cout << "Header Length: " << ipHeaderLen << "\n";
        cout << "Total Length: " << read16(ip + 2) << "\n";
        cout << "TTL: " << (int)ip[8] << "\n";

        cout << "Source IP: ";
        printIP(ip + 12);

        cout << "\nDestination IP: ";
        printIP(ip + 16);

        int protocol = ip[9];

        cout << "\nProtocol: " << protocol << "\n";

        // Check fragmentation
        unsigned short fragment = read16(ip + 6);

        if ((fragment & 0x1FFF) != 0)
            continue;

        const u_char* transport = ip + ipHeaderLen;
        int remaining = len - 14 - ipHeaderLen;

        // TCP HEADER
        if (protocol == 6 && remaining >= 20) {

            int tcpHeaderLen =
                (transport[12] >> 4) * 4;

            if (tcpHeaderLen < 20 ||
                remaining < tcpHeaderLen)
                continue;

            cout << "\n========== TCP HEADER ==========\n";

            cout << "Source Port: "
                 << read16(transport) << "\n";

            cout << "Destination Port: "
                 << read16(transport + 2) << "\n";

            cout << "Sequence Number: "
                 << read32(transport + 4) << "\n";

            cout << "Acknowledgment Number: "
                 << read32(transport + 8) << "\n";

            cout << "Header Length: "
                 << tcpHeaderLen << "\n";

            cout << "Flags: ";

            unsigned char flags = transport[13];

            if (flags & 0x02) cout << "SYN ";
            if (flags & 0x10) cout << "ACK ";
            if (flags & 0x01) cout << "FIN ";
            if (flags & 0x04) cout << "RST ";
            if (flags & 0x08) cout << "PSH ";
            if (flags & 0x20) cout << "URG ";

            cout << "\nWindow Size: "
                 << read16(transport + 14) << "\n";
        }

        // UDP HEADER
        else if (protocol == 17 && remaining >= 8) {

            cout << "\n========== UDP HEADER ==========\n";

            cout << "Source Port: "
                 << read16(transport) << "\n";

            cout << "Destination Port: "
                 << read16(transport + 2) << "\n";

            cout << "Length: "
                 << read16(transport + 4) << "\n";

            cout << "Checksum: 0x"
                 << hex << read16(transport + 6)
                 << dec << "\n";
        }
    }

    pcap_close(handle);

    cout << "\nAnalysis completed.\n";

    return 0;
}
