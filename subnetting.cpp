// Implement Subnetting and Test IP Addressing Schemes using Packet Tracer


// Step 1: Create the topology

// Connection             Interfaces
// PC0 – Switch0          Fa0 – Fa0/1
// Switch0 – Router0      Fa0/2 – G0/0
// PC1 – Switch1          Fa0 – Fa0/1
// Switch1 – Router1      Fa0/2 – G0/0
// PC2 – Switch2          Fa0 – Fa0/1
// Switch2 – Router2      Fa0/2 – G0/0
// Router0 – Router1      G0/2 – G0/1
// Router1 – Router2      G0/2 – G0/2
// Router2 – Router0      G0/1 – G0/1

// Use straight-through cables for PC-switch and switch-router
// connections, and crossover cables for router-router connections.


// Step 2: Perform subnetting

// Given Network: 192.168.1.0/24

// Subnet Allocation:

// Network              Network Address       Subnet Mask
// LAN 1                 192.168.1.0/26        255.255.255.192
// LAN 2                 192.168.1.64/26       255.255.255.192
// LAN 3                 192.168.1.128/26      255.255.255.192
// Router0 – Router1     192.168.1.192/30      255.255.255.252
// Router1 – Router2     192.168.1.196/30      255.255.255.252
// Router2 – Router0     192.168.1.200/30      255.255.255.252

// Step 3: Configure PC IP addresses

// Go to each PC → Desktop → IP Configuration → Static.

// PC     IP Address          Subnet Mask          Gateway
// PC0    192.168.1.10        255.255.255.192      192.168.1.1
// PC1    192.168.1.70        255.255.255.192      192.168.1.65
// PC2    192.168.1.130       255.255.255.192      192.168.1.129


// Step 4: Configure Router0

// Open Router0 → CLI.

// enable
// configure terminal

// interface g0/0
// ip address 192.168.1.1 255.255.255.192
// no shutdown
// exit

// interface g0/2
// ip address 192.168.1.193 255.255.255.252
// no shutdown
// exit

// interface g0/1
// ip address 192.168.1.202 255.255.255.252
// no shutdown
// exit

// end


// Step 5: Configure Router1

// Open Router1 → CLI.

// enable
// configure terminal

// interface g0/0
// ip address 192.168.1.65 255.255.255.192
// no shutdown
// exit

// interface g0/1
// ip address 192.168.1.194 255.255.255.252
// no shutdown
// exit

// interface g0/2
// ip address 192.168.1.197 255.255.255.252
// no shutdown
// exit

// end


// Step 6: Configure Router2

// Open Router2 → CLI.

// enable
// configure terminal

// interface g0/0
// ip address 192.168.1.129 255.255.255.192
// no shutdown
// exit

// interface g0/1
// ip address 192.168.1.201 255.255.255.252
// no shutdown
// exit

// interface g0/2
// ip address 192.168.1.198 255.255.255.252
// no shutdown
// exit

// end


// Step 7: Configure static routing

// Router0

// enable
// configure terminal

// ip route 192.168.1.64 255.255.255.192 192.168.1.194
// ip route 192.168.1.128 255.255.255.192 192.168.1.201

// end


// Router1

// enable
// configure terminal

// ip route 192.168.1.0 255.255.255.192 192.168.1.193
// ip route 192.168.1.128 255.255.255.192 192.168.1.198

// end


// Router2

// enable
// configure terminal

// ip route 192.168.1.0 255.255.255.192 192.168.1.202
// ip route 192.168.1.64 255.255.255.192 192.168.1.197

// end


// Step 8: Test connectivity

// Open PC0 → Desktop → Command Prompt.

// ping 192.168.1.1
// ping 192.168.1.70
// ping 192.168.1.130

// Open PC1 → Desktop → Command Prompt.

// ping 192.168.1.10
// ping 192.168.1.130

// Open PC2 → Desktop → Command Prompt.

// ping 192.168.1.10
// ping 192.168.1.70


// Step 9: Verify router configuration

// On each router, execute:

// show ip interface brief
// show ip route


// Step 10: Devices Required

// Device       Quantity       Model
// Routers      3              Cisco 2911
// Switches     3              Cisco 2960
// PCs          3              PC-PT

