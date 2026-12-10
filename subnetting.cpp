// // Implement Subnetting and Test IP Addressing Schemes using Packet Tracer


// ## Step 1: Create the topology

// **Devices Required:**


// **Connections:**

// | Connection        | Interfaces |
// |---|---|
// | Router0 – Switch0 | G0/0 – Fa0/1 |
// | Router0 – Switch1 | G0/1 – Fa0/1 |
// | PC0 – Switch0     | Fa0 – Fa0/2 |
// | PC1 – Switch0     | Fa0 – Fa0/3 |
// | PC2 – Switch1     | Fa0 – Fa0/2 |
// | PC3 – Switch1     | Fa0 – Fa0/3 |

// Use Copper Straight-Through cables for all connections.

// ## Step 2: Perform subnetting

// **Given Network:** 192.168.1.0/24

// We need to divide the network into two subnets.

// Borrow 1 bit from the host portion:

// 2^1 = 2 subnets

// New prefix = /25

// New subnet mask = 255.255.255.128

// **Subnet Allocation:**

// | Network | Network Address | Subnet Mask |
// 
// | LAN 1 | 192.168.1.0/25 | 255.255.255.128 |
// | LAN 2 | 192.168.1.128/25 | 255.255.255.128 |

// **Subnet Details:**

// | Details         | LAN 1           | LAN 2         |
// 
// | Network Address | 192.168.1.0     | 192.168.1.128 |
// | First Usable IP | 192.168.1.1     | 192.168.1.129 |
// | Last Usable IP  | 192.168.1.126   | 192.168.1.254 |
// | Broadcast Address | 192.168.1.127 | 192.168.1.255 |
// | Usable Hosts    | 126             | 126 |

// ## Step 3: Configure PC IP addresses

// Go to each PC → Desktop → IP Configuration → Static.

// LAN 1 – Switch0

// | PC | IP Address | Subnet Mask | Default Gateway |
// 
// | PC0 | 192.168.1.10 | 255.255.255.128 | 192.168.1.1 |
// | PC1 | 192.168.1.11 | 255.255.255.128 | 192.168.1.1 |

// **LAN 2 – Switch1**

// | PC | IP Address | Subnet Mask | Default Gateway |
// 
// | PC2 | 192.168.1.130 | 255.255.255.128 | 192.168.1.129 |
// | PC3 | 192.168.1.131 | 255.255.255.128 | 192.168.1.129 |

// Step 4: Configure Router0

// Open Router0 → CLI.

// Enter the following commands:

// enable
// configure terminal

// interface gigabitEthernet 0/0
// ip address 192.168.1.1 255.255.255.128
// no shutdown
// exit

// interface gigabitEthernet 0/1
// ip address 192.168.1.129 255.255.255.128
// no shutdown
// exit

// end

// ## Step 5: Verify router configuration

// Execute:

// show ip interface brief

// Expected configuration:

// | Interface | IP Address | Status |
// 
// | G0/0 | 192.168.1.1 | Up/Up |
// | G0/1 | 192.168.1.129 | Up/Up |

// Both router interfaces should be up/up.

// ## Step 6: Test connectivity

// Open PC0 → Desktop → Command Prompt.

// **Test 1: PC0 to Router0**

// ping 192.168.1.1

// **Test 2: PC0 to PC1 (Same Subnet)**

// ping 192.168.1.11

// **Test 3: PC0 to PC2 (Different Subnet)**

// ping 192.168.1.130

// **Test 4: PC0 to PC3 (Different Subnet)**

// ping 192.168.1.131

// Open PC2 → Desktop → Command Prompt.

// **Test 5: PC2 to PC0**

// ping 192.168.1.10

// **Test 6: PC2 to PC1**

// ping 192.168.1.11

// All connectivity tests should succeed.

// ## Step 7: Verify routing table

// Open Router0 → CLI.

// Execute:

// show ip route

// The routing table should contain the following directly connected networks:

// C 192.168.1.0/25
// C 192.168.1.128/25

// Both networks should appear as directly connected routes.

// ## Step 8: Verify packet transmission using Simulation Mode (Optional)

// 1. Switch from Realtime to Simulation mode.
// 2. Select Add Simple PDU.
// 3. Click PC0 as the source.
// 4. Click PC2 as the destination.
// 5. Click Auto Capture/Play.
// 6. Observe the packet travelling through Switch0 → Router0 → Switch1 → PC2.


// | Device | Quantity | Model |
// |---|---:|---|
// | Router | 1 | Cisco 1941 |
// | Switch | 2 | Cisco 2960 |
// | PC | 4 | PC-PT |