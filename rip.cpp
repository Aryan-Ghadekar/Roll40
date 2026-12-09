
// Connection	         Interfaces
// PC0 – Switch0	     Fa0 – Fa0/1
// Switch0 – Router0	 Fa0/2 – G0/0
// PC2 – Switch1	     Fa0 – Fa0/1
// Switch1 – Router1	 Fa0/2 – G0/0
// PC1 – Switch2	     Fa0 – Fa0/1
// Switch2 – Router2	 Fa0/2 – G0/0
// Router0 – Router1	 G0/2 – G0/1
// Router1 – Router2	 G0/2 – G0/2
// Router2 – Router0	 G0/1 – G0/1

// Use straight-through cables for PC-switch and switch-router connections, and crossover cables for router-router connections.
// Step 2: Configure PC IP addresses
// Go to each PC → Desktop → IP Configuration → Static.
// PC	IP address	Subnet mask	Gateway
// PC0	192.168.1.10	255.255.255.0	192.168.1.1
// PC2	192.168.2.10	255.255.255.0	192.168.2.1
// PC1	192.168.3.10	255.255.255.0	192.168.3.1

// Step 3: Configure Router0
// Open Router0 → CLI.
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


// Now configure RIP:
// router rip
// version 2
// no auto-summary

// network 192.168.1.0
// network 10.0.0.0

// end


// Step 4: Configure Router1
// Open Router1 → CLI.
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


// Configure RIP:
// router rip
// version 2
// no auto-summary

// network 192.168.2.0
// network 10.0.0.0

// end


// Step 5: Configure Router2
// Open Router2 → CLI.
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


// Configure RIP:
// router rip
// version 2
// no auto-summary

// network 192.168.3.0
// network 10.0.0.0

// end


// Device	Quantity	Model
// Routers	  3	        Cisco 2911
// Switches	  3	        Cisco 2960
// PCs	      3	        PC-PT
