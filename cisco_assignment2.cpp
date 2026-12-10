// Part A – Wired and Wireless Networks
// 1. Wired network using Switch
// Devices required:
// - 1 Switch (2960)
// - 4 PCs
// - 4 Copper Straight-Through cables
// Step 1: Connect devices
// Connection	Interfaces
// PC0 – Switch0	Fa0 – Fa0/1
// PC1 – Switch0	Fa0 – Fa0/2
// PC2 – Switch0	Fa0 – Fa0/3
// PC3 – Switch0	Fa0 – Fa0/4

// Step 2: Assign IP addresses

// Go to PC → Desktop → IP Configuration → Static.
// PC	IP Address	Subnet Mask
// PC0	192.168.10.1	255.255.255.0
// PC1	192.168.10.2	255.255.255.0
// PC2	192.168.10.3	255.255.255.0
// PC3	192.168.10.4	255.255.255.0

// Leave gateway blank.

// Step 3: Test connectivity

// Open PC0 → Desktop → Command Prompt.
// ping 192.168.10.2
// ping 192.168.10.3
// ping 192.168.10.4


// Expected: All pings successful.
// 2. Wireless network using Access Point
// Devices required:
// - 1 Access Point (AP-PT)
// - 3 Laptops
// Step 1: Create connections
// Laptop0 ~~~ AccessPoint0
// Laptop1 ~~~ AccessPoint0
// Laptop2 ~~~ AccessPoint0


// Step 2: Configure Access Point

// Open Access Point → Config.
// SSID: CN_LAB
// Security: WPA2-PSK (if available)
// Password: CNLab@12345


// Step 3: Connect laptops
// - Open Laptop → Desktop → PC Wireless.
// - Select CN_LAB.
// - Enter password.
// - Connect.
// Step 4: Assign IP addresses
// Laptop	IP Address	Subnet Mask
// Laptop0	192.168.20.1	255.255.255.0
// Laptop1	192.168.20.2	255.255.255.0
// Laptop2	192.168.20.3	255.255.255.0

// Step 5: Test connectivity

// From Laptop0:
// ping 192.168.20.2
// ping 192.168.20.3


// 3. LAN Card and Cable Preparation
// LAN Card Installation:
// 1. Switch off computer.
// 2. Open computer cabinet.
// 3. Insert LAN card into PCIe slot.
// 4. Secure the card.
// 5. Switch on computer.
// 6. Install drivers.
// 7. Verify in Device Manager → Network Adapters.
// Ethernet Cable Preparation:

// Required:
// - UTP cable
// - RJ45 connectors
// - Crimping tool
// - Cable tester
// T568B colour sequence:
// 1. White-Orange
// 2. Orange
// 3. White-Green
// 4. Blue
// 5. White-Blue
// 6. Green
// 7. White-Brown
// 8. Brown


// Steps:
// 1. Cut UTP cable.
// 2. Strip outer insulation.
// 3. Arrange wires in T568B order.
// 4. Insert into RJ45 connector.
// 5. Crimp using crimping tool.
// 6. Repeat at the other end.
// 7. Test using cable tester.

// Part A – Networking Commands
// Open Windows CMD (Win + R → cmd).

// Execute these commands:
// Command	Purpose
// ping google.com	Test connectivity
// pathping google.com	Check packet loss
// ipconfig /all	Display IP configuration
// arp -a	Display IP-to-MAC mapping
// netstat -ano	Display active connections
// nbtstat -n	Display NetBIOS information
// nslookup google.com	DNS lookup
// route print	Display routing table
// tracert google.com	Trace packet route
// nmap -sn 192.168.10.0/24	Discover active hosts

// Additional notes:
// - ifconfig is used in Linux. Windows equivalent: ipconfig.
// - traceroute is used in Linux. Windows equivalent: tracert.
// - Install Nmap separately from nmap.org.
// - Use ipconfig /release and ipconfig /renew for DHCP testing.

// Part B – Switch and Router Configuration using Packet Tracer
// 1. Devices Required
// Device	Quantity	Model
// Router	1	Cisco 1941
// Switch	1	Cisco 2960
// PCs	4	PC-PT


// Connections:
// Connection	Interfaces
// Router0 – Switch0	G0/0 – Fa0/1
// PC0 – Switch0	Fa0 – Fa0/2
// PC1 – Switch0	Fa0 – Fa0/3
// PC2 – Switch0	Fa0 – Fa0/4
// PC3 – Switch0	Fa0 – Fa0/5

// Use Copper Straight-Through cables.
// 3. Configure PC IP addresses
// Go to PC → Desktop → IP Configuration → Static.
// PC	IP Address	Subnet Mask	Gateway
// PC0	192.168.10.2	255.255.255.0	192.168.10.1
// PC1	192.168.10.3	255.255.255.0	192.168.10.1
// PC2	192.168.10.4	255.255.255.0	192.168.10.1
// PC3	192.168.10.5	255.255.255.0	192.168.10.1

// 4. Configure Router0
// Open Router0 → CLI.
// enable
// configure terminal

// interface gigabitEthernet 0/0
// ip address 192.168.10.1 255.255.255.0
// no shutdown
// exit

// end


// 5. Configure Switch0
// Open Switch0 → CLI.
// enable
// configure terminal

// interface range fastEthernet 0/1-5
// switchport mode access
// no shutdown
// exit

// end


// 6. Verify switch port assignment
// show vlan brief
// show interfaces status


// All five ports should be assigned to VLAN 1 and show as connected.
// 7. Verify router
// show ip interface brief


// G0/0 should show:
// 192.168.10.1
// up/up