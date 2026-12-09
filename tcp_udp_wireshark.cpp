
// 1. Open Wireshark and select the required network interface.
// 2. IP/ICMP Analysis: Run ping 8.8.8.8 and apply the filter `icmp`. Observe source IP, destination IP, TTL and protocol.
// 3. TCP Analysis: Start a server using python -m http.server 8000. Run `curl http://127.0.0.1:8000` in another terminal. Capture using the Npcap Loopback Adapter and filter `tcp.port == 8000`.
// 4. UDP Analysis: Run a UDP receiver on port `5005` and send it a message using Python sockets. Apply the filter `udp.port == 5005`.
// python -c "import socket; s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM); s.bind(('127.0.0.1',5005)); print('Waiting...'); print(s.recvfrom(1024))"
// python -c "import socket; s=socket.socket(socket.AF_INET,socket.SOCK_DGRAM); s.sendto(b'Hello UDP',('127.0.0.1',5005))"
// udp.port == 5005

// 5. Ethernet Analysis: Capture traffic on the active Wi-Fi/Ethernet interface. Apply the filter `eth` and observe source MAC, destination MAC and frame type.
// 6. Expand the respective protocol headers in Wireshark and record their fields.
// 7. Save the packet captures as `.pcapng` files and take screenshots for the practical journal.

// ## Important Wireshark Filters

//  Protocol       Filter 

//  Ethernet       `eth` 
//  IP             `ip` 
//  TCP            `tcp` 
//  UDP            `udp` 
//  ICMP           `icmp` 
//  TCP port 8000  `tcp.port == 8000` 
//  UDP port 5005  `udp.port == 5005` 


// TCP and UDP examples use localhost client-server communication on a single computer. Physical network traffic is used for Ethernet analysis. 