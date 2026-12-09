
// PC	IP	Mask	Gateway
// PC0	192.168.1.10	255.255.255.0	192.168.1.1
// PC2	192.168.2.10	255.255.255.0	192.168.2.1
// PC1	192.168.3.10	255.255.255.0	192.168.3.1

// 3. Configure Router0
// enable
// configure terminal

// interface g0/0
// ip address 192.168.1.1 255.255.255.0
// no shutdown
// exit

// interface g0/1
// ip address 10.0.13.1 255.255.255.252
// no shutdown
// exit

// interface g0/2
// ip address 10.0.12.1 255.255.255.252
// no shutdown
// exit

// router ospf 1
// network 192.168.1.0 0.0.0.255 area 0
// network 10.0.12.0 0.0.0.3 area 0
// network 10.0.13.0 0.0.0.3 area 0

// end


// 4. Configure Router1
// enable
// configure terminal

// interface g0/0
// ip address 192.168.2.1 255.255.255.0
// no shutdown
// exit

// interface g0/1
// ip address 10.0.12.2 255.255.255.252
// no shutdown
// exit

// interface g0/2
// ip address 10.0.23.1 255.255.255.252
// no shutdown
// exit

// router ospf 1
// network 192.168.2.0 0.0.0.255 area 0
// network 10.0.12.0 0.0.0.3 area 0
// network 10.0.23.0 0.0.0.3 area 0

// end


// 5. Configure Router2
// enable
// configure terminal

// interface g0/0
// ip address 192.168.3.1 255.255.255.0
// no shutdown
// exit

// interface g0/1
// ip address 10.0.13.2 255.255.255.252
// no shutdown
// exit

// interface g0/2
// ip address 10.0.23.2 255.255.255.252
// no shutdown
// exit

// router ospf 1
// network 192.168.3.0 0.0.0.255 area 0
// network 10.0.13.0 0.0.0.3 area 0
// network 10.0.23.0 0.0.0.3 area 0

// end


// 6. Verify OSPF
// On all routers:
// show ip interface brief
// show ip ospf neighbor
// show ip route


// Check:
// - Interfaces: up/up
// - OSPF neighbors: FULL
// - Routing table: remote networks marked O
// 7. Test connectivity
// From PC0:
// ping 192.168.2.10
// ping 192.168.3.10


// From PC1:
// ping 192.168.2.10


// All should succeed.
// 8. Demonstrate dynamic failover (optional)
// On Router0:
// configure terminal
// interface g0/2
// shutdown
// end


// Wait for OSPF convergence.

// Check:
// show ip ospf neighbor
// show ip route


// The route to 192.168.2.0/24 should now use Router2 (10.0.13.2).

// Test again from PC0:
// ping 192.168.2.10


// Restore the connection:
// configure terminal
// interface g0/2
// no shutdown
// end


// Add:
// - 3 × Cisco 2911 Routers
// - 3 × Cisco 2960 Switches
// - 3 × PCs
// Connect:
// Connection	          Interfaces
// PC0 – Switch0	      Fa0 – Fa0/1
// Switch0 – Router0	  Fa0/2 – G0/0
// PC2 – Switch1	      Fa0 – Fa0/1
// Switch1 – Router1	  Fa0/2 – G0/0
// PC1 – Switch2	      Fa0 – Fa0/1
// Switch2 – Router2	  Fa0/2 – G0/0
// Router0 – Router1	  G0/2 – G0/1
// Router1 – Router2	  G0/2 – G0/2
// Router2 – Router0	  G0/1 – G0/1