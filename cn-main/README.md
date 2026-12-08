# Computer Networks Lab – Master Guide & Viva

All 19 experiments | Easy language | C++ / Cisco Packet Tracer / Wireshark

This guide follows the numbered experiment list in your uploaded screenshot. Q3 uses Hamming (the list permits Hamming or CRC); Q4 covers CRC separately. This is a revision guide for the practicals we discussed. It explains concepts and representative setups; actual filenames, prompts and port assignments may differ in your local programs. It is not a replacement for the source code.

## General lab setup

For Windows Winsock C++ programs, open two terminals in the correct directory. Compile with `g++ server.cpp -o server.exe -lws2_32` and `g++ client.cpp -o client.exe -lws2_32`. Run `./server.exe` first and then `./client.exe`. For Linux/WSL use `g++ server.cpp -o server` and `g++ client.cpp -o client`, then `./server` and `./client`. Add `-pthread` for threaded programs. Use the actual filenames in your folder. These commands assume platform-compatible code. Windows security policies may block executables; use an approved execution environment rather than bypassing institutional policy.

For local Windows socket tests, capture on Wireshark's loopback adapter. For different machines capture on the active Ethernet/Wi-Fi adapter; use the server's LAN IP instead of 127.0.0.1 and allow the required traffic. WSL loopback traffic may need capture inside WSL (`sudo tcpdump -i lo -w capture.pcap`). Start capturing before running the test. Port 8080 is the common example in our programs; change filters if your program uses a different port. TCP is a byte stream, not a message protocol; one send need not equal one receive.

## Q1 – Line encoding

**Aim:** Implement Unipolar NRZ, Polar NRZ, NRZ Inverted, Bipolar, Manchester and Differential Manchester.

Line encoding converts digital bits into electrical signal levels or transitions. NRZ means the signal does not return to zero in the middle of every bit. It is not encryption or compression.

| Encoding | Rule used in our examples |
|---|---|
| Unipolar NRZ | 1 = +V, 0 = zero |
| Polar NRZ-L | 1 = +V, 0 = -V (convention may be reversed) |
| NRZ-I | 1 = transition at bit start, 0 = no transition |
| Bipolar AMI | 0 = zero; successive 1s alternate +V and -V |
| Manchester | IEEE convention: 1 = low to high, 0 = high to low at mid-bit |
| Differential Manchester | Always mid-bit transition; 0 = transition at start, 1 = no start transition |

**Working:** Read binary string; reject non-binary characters; keep previous signal level for NRZ-I and Differential Manchester and previous nonzero polarity for AMI; output signal for each bit. Example `1011`: AMI = +V, 0, -V, +V. Draw terminal waveforms with bit boundaries. Initial polarity matters for differential encodings; state the convention.

**Viva:**
- What is synchronization? Receiver identifying bit boundaries using timing information.
- Why Manchester? Every bit has a middle transition, making clock recovery easier.
- Disadvantage of Manchester? More transitions and bandwidth than basic NRZ.
- NRZ-L vs NRZ-I? Level encodes bit in NRZ-L; transition encodes bit in NRZ-I.
- Why AMI? Alternating marks reduce DC component; long zeros still cause synchronization difficulty.
- Is encoding encryption? No; encoding represents information, encryption protects confidentiality.

## Q2 – Small networks, networking commands, router and switch configuration

**Aim:** Build wired/wireless small networks and demonstrate networking commands, router configuration and switch port assignment.

### Method A: Five separate Packet Tracer projects

1. Hub-PT + four PCs: connect using straight-through cable. Example addresses 192.168.10.2–5, mask 255.255.255.0, no gateway required. Hub repeats incoming signals to other ports; all attached devices share a collision domain.
2. 2960 switch + four PCs: example 192.168.20.2–5 /24. Switch learns source MAC addresses and forwards known unicast frames to the correct port; unknown unicast/broadcast is flooded within VLAN.
3. AccessPoint-PT + four Laptop-PT: install wireless adapter if necessary (Physical tab, power off, replace module with compatible wireless adapter, power on). Set AP SSID `CN_LAB`, configure matching security on laptops, connect using Desktop > PC Wireless. Example static IPs 192.168.30.2–5 /24. No gateway needed for local-only communication.
4. Router 1941/2911 + two switches + four PCs: Router G0/0 = 192.168.1.1 /24, G0/1 = 192.168.2.1 /24. Config tab > interface > enter IP/mask > Port Status On. PC0/1 = 192.168.1.2/.3 with gateway .1; PC2/3 = 192.168.2.2/.3 with gateway 192.168.2.1. No routing protocol required because both networks are directly connected.
5. VLAN: one 2960 with PC0–3 on Fa0/1–4. Create VLAN 10 and 20 in Config > VLAN Database. Assign Fa0/1–2 as access VLAN 10 and Fa0/3–4 as access VLAN 20 in interface configuration. Use 192.168.10.2/.3 and 192.168.20.2/.3 respectively, /24. Same VLAN ping succeeds; cross VLAN fails without inter-VLAN routing. To prove Layer 2 isolation specifically, temporarily put all PCs in same IP subnet while retaining VLAN assignments; cross-VLAN ARP/ping still fails.

For every PC: Desktop > IP Configuration > Static. Test with Desktop > Command Prompt > `ping destination-IP` or Add Simple PDU. Simulation Mode with ARP/ICMP filters shows path. Switch ports may initially be amber due to initialization.

### Method B: One combined network

PC0 and PC1 connect to Hub0; Hub0 connects to Switch0 Fa0/1; AccessPoint0 connects to Fa0/2; Router0 G0/0 connects to Fa0/3; Router G0/1 connects to PC2. Laptop0 joins AP wirelessly. Use automatic cable selection or appropriate straight-through/crossover (hub-switch and router-PC traditionally crossover). PC0/1/Laptop0 = 192.168.1.2/.3/.4, gateway 192.168.1.1. PC2 = 192.168.2.2 gateway 192.168.2.1. Router interfaces = respective gateways; all /24. Put three used switch ports in VLAN 10 initially. Move AP port temporarily to VLAN 20, test Laptop0 cannot reach PC0, then restore VLAN 10. No Internet or DHCP is required. Port numbers are proposed, so verify cable endpoints.

### Required networking commands (Windows)

| Command | Purpose / sample |
|---|---|
| ping | `ping 127.0.0.1` or lab peer IP; tests ICMP reachability |
| pathping | `pathping 192.168.1.1`; route and loss statistics |
| ipconfig | `ipconfig /all`; adapter addresses, DNS, gateway |
| arp | `arp -a`; IPv4-to-MAC cache |
| netstat | `netstat -ano`; connections/listening ports and PID |
| nbtstat | `nbtstat -n`; local NetBIOS names (if enabled) |
| nslookup | `nslookup example.com`; DNS lookup |
| route | `route print`; routing table |
| tracert | `tracert 192.168.1.1`; path via routers |
| nmap | `nmap -sn 192.168.1.0/24`; host discovery on authorized lab network only; requires installation |

Linux equivalents include `ip addr` (or legacy `ifconfig`), `ip route`, `ip neigh`, `ss`, `traceroute`. Some commands require installation. Use actual lab subnet, not blindly the example.

**Viva:** Hub works at Layer 1, switch at Layer 2, router at Layer 3. An AP bridges wireless clients to a LAN. MAC identifies a link-layer interface; IP identifies a network-layer endpoint. VLAN is a logical broadcast domain. Default gateway forwards traffic to other networks. ARP resolves local IPv4 next-hop address to MAC. Ping uses ICMP, not TCP/UDP. A switch does not require an IP for basic forwarding; management may require one. Broadcast is flooded only within its VLAN. Router separates broadcast domains. SSID is wireless network name; WPA2 protects wireless communication.

## Q3 – Hamming code

**Aim:** Detect and correct a single-bit error in 7/8-bit ASCII data, peer-to-peer demonstration.

Hamming code adds parity bits at positions 1, 2, 4, 8 (one-based). For m data bits choose r such that 2^r >= m+r+1. For 7 bits r=4 gives 11 bits; for 8 bits r=4 gives 12 bits. Fill other positions with data. Each parity bit covers positions whose binary index has its corresponding bit set. Use even parity. Receiver recomputes parity; failed parity positions sum to syndrome. Syndrome zero means no detected error; a valid nonzero syndrome identifies the bit to flip under single-error assumption. Extract data from non-parity positions.

**Test:** Run server then client; enter ASCII character or data bits according to program; introduce one deliberate error; receiver displays syndrome, corrected word and original character. Repeat without error. Wireshark `tcp.port == 8080` or `tcp.port == 8080 and tcp.len > 0` for application data if using our TCP implementation. Follow TCP Stream to see messages. The simulated error is in the application codeword, not physical Ethernet corruption.

**Viva:** Hamming distance is number of differing bits. Ordinary Hamming minimum distance 3 corrects one bit; double errors cannot reliably be corrected/detected while correcting single errors. Extended Hamming adds overall parity for SECDED. Parity bit is redundant information. Syndrome indicates error location under single-error assumption. Hamming can correct without retransmitting; CRC generally detects and asks for retransmission. ASCII standard is 7 bits; an 8-bit byte can hold ASCII.

## Q4 – CRC

**Aim:** Detect errors using Cyclic Redundancy Check and demonstrate recovery by retransmission.

CRC treats bits as polynomial coefficients over GF(2). Choose generator, e.g. `1011` (degree 3). Append three zeros to data, divide using XOR (no carries/borrows), append resulting three-bit remainder to original data. Receiver divides received codeword by same generator. Zero remainder means no error detected; nonzero means error detected. CRC alone does not identify/correct an arbitrary corrupted bit.

Example data `1101`, generator `1011`: remainder `001`, codeword `1101001`. Flip a bit and receiver normally sees nonzero remainder. In our client/server demo receiver sends NACK and sender retransmits the original valid codeword, then receiver sends ACK. Test error-free and corrupted input. Wireshark filter `tcp.port == 8080` for our TCP transport.

**Viva:** XOR replaces subtraction in modulo-2 division. Generator degree is CRC bit count. CRC detects many burst errors; detection strength depends on generator. Zero remainder is not absolute proof of no errors. CRC is not cryptographic authentication. Ethernet uses a frame check sequence (CRC). TCP checksum differs from CRC. Retransmission is recovery mechanism, not CRC correction itself.

## Q5 – One Bit ARQ (Stop-and-Wait)

**Aim:** Demonstrate reliable frame delivery with one-bit sequence number using UDP application simulation.

Sender sends one frame then waits for ACK. Sequence numbers alternate 0 and 1. If ACK does not arrive before timeout, resend same frame. Receiver delivers expected sequence once; duplicate frames are discarded but acknowledged again. Sender advances only on correct ACK. Window size = 1.

**Test:** Start server then client. Send several frames; simulate dropping a data frame once and optionally dropping an ACK once. Observe timeout and retransmission. If ACK is lost, receiver must not deliver duplicate. Wireshark `udp.port == 8080`. Receiver-side simulated drops are still visible in capture because datagrams reached receiver.

**Viva:** ARQ = Automatic Repeat reQuest. ACK confirms receipt; NACK indicates error where used. Timeout triggers retransmission. Sequence bit prevents duplicate delivery. Stop-and-wait wastes time on high delay links because only one frame can be outstanding. UDP is used so our code implements reliability instead of TCP doing it. Real ARQ may operate at data link layer; this is an application-layer simulation.

## Q6 – Go-Back-N ARQ

**Aim:** Demonstrate sliding sender window, cumulative ACKs and retransmission.

Sender can send up to N outstanding frames. Receiver accepts only next expected frame (receiver window 1); out-of-order frames discarded. Cumulative ACK confirms all frames up to indicated sequence (or next expected, depending on convention). Timer tracks oldest outstanding frame; timeout resends all outstanding frames from base. Window slides when cumulative ACK advances base.

**Example:** Total 6, window 3, drop frame 1 once. Send 0,1,2. ACK0 allows frame3. Receiver discards 2 and 3 because 1 missing. On timeout sender resends 1,2,3. Then remaining frames complete. Duplicate ACK should not restart oldest timer. Example assumes zero-based frame numbering.

**Test:** Server first, choose frame to lose; client enters total frames and window. Observe SEND, LOSS, DISCARD, TIMEOUT, RESEND and ACK. Filter `udp.port == 8080`.

**Viva:** Sender window N, receiver window 1. Cumulative ACK reduces ACK overhead. Retransmission of correctly received/out-of-order frames wastes bandwidth. With m sequence bits, conventional GBN sender window <= 2^m-1. Why sliding window? Multiple outstanding frames improve utilization. Why not TCP? We want to demonstrate our own reliability mechanism. GBN does not buffer out-of-order frames.

## Q7 – Selective Repeat ARQ

**Aim:** Implement individual ACKs, buffering and selective retransmission.

Sender maintains individual frame ACK status and timers. Receiver accepts frames inside receive window, buffers out-of-order frames, sends individual ACKs and delivers only contiguous frames in order. Sender slides base over consecutive acknowledged frames; timeout retransmits only unacknowledged timed-out frames.

**Example:** 6 frames, window 3, lose frame 1. Send 0,1,2; ACK0 allows frame3; receiver buffers 2 and 3 and ACKs them. Timeout for 1 causes resend of only 1. Receiver delivers 1,2,3; sender advances window and completes. Duplicate frames already received should be re-ACKed without redelivery.

**Test:** Server input window size 3 and loss frame 1; client input total 6 and window 3 (adjust to actual prompts). Wireshark `udp.port == 8080`.

**Viva:** SR is more bandwidth efficient under isolated loss but needs receiver buffer and per-frame state/timers. ACKs are individual. For m-bit cyclic sequence numbers, conventional equal sender/receiver windows <= 2^(m-1). This avoids ambiguity between old and new frames. GBN resends outstanding window; SR resends only missing frames. UDP is underlying transport in our demo, not inherently reliable.

## Q8 – Single-area OSPFv2

**Aim:** Dynamic routing with OSPF area 0 in a triangular topology.

OSPF = Open Shortest Path First. Link-state protocol; routers discover neighbors, exchange link-state information, build a topology database, and run Dijkstra SPF to find lowest-cost routes. OSPF cost is normally based on reference bandwidth/interface bandwidth, minimum 1. It does not select routes purely by hop count. Area 0 is backbone. OSPFv2 is for IPv4; IP protocol 89, neither TCP nor UDP. Administrative distance on Cisco = 110.

Devices: 3 x 2911 routers, 2 x 2960 switches, 2 PCs. R0 G0/1 to R1 G0/0; R1 G0/1 to R2 G0/0; R0 G0/2 to R2 G0/2. R0 G0/0 to Switch0; R2 G0/1 to Switch1. Router-router crossover, router-switch and switch-PC straight-through. All masks /24.

PC0 = 192.168.1.2 gateway 192.168.1.1; PC1 = 192.168.2.2 gateway 192.168.2.1. Enter via Desktop > IP Configuration.

### Router0 CLI
```
enable
configure terminal
interface g0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface g0/1
ip address 10.0.0.1 255.255.255.0
no shutdown
exit
interface g0/2
ip address 30.0.0.1 255.255.255.0
no shutdown
exit
router ospf 1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.0.0 0.0.0.255 area 0
network 30.0.0.0 0.0.0.255 area 0
end
```
### Router1 CLI
```
enable
configure terminal
interface g0/0
ip address 10.0.0.2 255.255.255.0
no shutdown
exit
interface g0/1
ip address 20.0.0.1 255.255.255.0
no shutdown
exit
router ospf 1
network 10.0.0.0 0.0.0.255 area 0
network 20.0.0.0 0.0.0.255 area 0
end
```
### Router2 CLI
```
enable
configure terminal
interface g0/0
ip address 20.0.0.2 255.255.255.0
no shutdown
exit
interface g0/1
ip address 192.168.2.1 255.255.255.0
no shutdown
exit
interface g0/2
ip address 30.0.0.2 255.255.255.0
no shutdown
exit
router ospf 1
network 20.0.0.0 0.0.0.255 area 0
network 192.168.2.0 0.0.0.255 area 0
network 30.0.0.0 0.0.0.255 area 0
end
```
**Test:** PC0 `ping 192.168.2.2` and `tracert 192.168.2.2`. Router0 `show ip interface brief`, `show ip route`, `show ip ospf neighbor`. Expected O route to 192.168.2.0/24 via 30.0.0.2, assuming normal equal link costs. Two FULL neighbors. Optional demonstration: shut R0 G0/2, verify route via 10.0.0.2 after convergence, restore with `no shutdown`. Save `write memory` on all routers and save .pkt.

**Viva:** Link-state = information about links and costs. Hello packets discover/maintain neighbors. LSA describes link-state information; LSDB stores it. SPF chooses lowest total cost. O means OSPF-learned route. Wildcard mask is inverse of subnet mask. Process ID 1 is locally significant. Area IDs must agree on adjacency. OSPF is dynamic because routes update automatically. Convergence means routers reach consistent routing information after changes. OSPF uses multicast 224.0.0.5 and 224.0.0.6 on appropriate networks.

## Q9 – RIPv2

**Aim:** Dynamic routing using distance-vector protocol and hop-count metric.

RIP = Routing Information Protocol. Routers share route information with neighbors periodically (default 30 seconds). Bellman-Ford based; chooses minimum hop count. Maximum usable metric 15, 16 unreachable. Cisco administrative distance 120. RIPv2 uses UDP 520 and multicast 224.0.0.9, supports subnet masks and classless routing.

Topology: R0–R1–R2 linear, each connected to own switch and PC. R0 G0/1 to R1 G0/0; R1 G0/2 to R2 G0/0 (verify this link); R0 G0/0, R1 G0/1, R2 G0/1 to their switches. PCs 192.168.1.2, 192.168.2.2, 192.168.3.2, respective .1 gateway, all /24. Router links 10.0.0.1/.2 and 20.0.0.1/.2. Use `enable`, `configure terminal`, `interface g0/x`, `ip address ADDRESS 255.255.255.0`, `no shutdown`, `exit` for each interface.

| Router | Interface addresses | RIP network commands |
|---|---|---|
| R0 | G0/0 192.168.1.1; G0/1 10.0.0.1 | 192.168.1.0, 10.0.0.0 |
| R1 | G0/0 10.0.0.2; G0/1 192.168.2.1; G0/2 20.0.0.1 | 10.0.0.0, 20.0.0.0, 192.168.2.0 |
| R2 | G0/0 20.0.0.2; G0/1 192.168.3.1 | 20.0.0.0, 192.168.3.0 |

On each router enter `router rip`, `version 2`, `no auto-summary`, then `network` followed by each listed network on its own line; `end`. Example R0:
```
router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
end
```
### Full RIP CLI commands

```text
Open CLI on each router. If initial configuration dialog appears, enter no.

Router0:
enable
configure terminal
interface g0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit
interface g0/1
ip address 10.0.0.1 255.255.255.0
no shutdown
exit
router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
end

Router1:
enable
configure terminal
interface g0/0
ip address 10.0.0.2 255.255.255.0
no shutdown
exit
interface g0/1
ip address 192.168.2.1 255.255.255.0
no shutdown
exit
interface g0/2
ip address 20.0.0.1 255.255.255.0
no shutdown
exit
router rip
version 2
no auto-summary
network 10.0.0.0
network 20.0.0.0
network 192.168.2.0
end

Router2:
enable
configure terminal
interface g0/0
ip address 20.0.0.2 255.255.255.0
no shutdown
exit
interface g0/1
ip address 192.168.3.1 255.255.255.0
no shutdown
exit
router rip
version 2
no auto-summary
network 20.0.0.0
network 192.168.3.0
end
```

**Test:** PC0 ping 192.168.2.2 and 192.168.3.2; tracert 192.168.3.2. R0 `show ip route` should show R 192.168.2.0/24 [120/1] and R 192.168.3.0/24 [120/2], both via 10.0.0.2. `show ip protocols` verifies RIP version. Simulation > Edit Filters > RIP only > Auto Capture/Play; inspect update PDU, UDP 520, route metrics. Save routers and .pkt.

**Viva:** Distance vector means distance (metric) and direction (next hop). RIP chooses fewer routers, not fastest bandwidth. Split horizon avoids advertising route back through learned interface; poison reverse advertises unreachable metric back. Count-to-infinity is gradual increase of invalid route metric. RIPv1 is classful; RIPv2 includes masks. No auto-summary disables classful automatic summarization. RIP metric from R0 is not the same as total traceroute lines from PC0.

## Q10 – TCP Berkeley sockets: hello and file transfer

TCP provides reliable ordered byte stream, connection establishment, retransmission and flow control. Berkeley socket API is programming interface for network communication. Server: socket -> bind -> listen -> accept -> recv/send -> close. Client: socket -> connect -> send/recv -> close. Windows uses Winsock initialization and closesocket; Linux uses POSIX socket headers and close.

**Working:** Hello example sends greeting and receives reply. File transfer reads binary bytes in chunks and sends filename/length or agreed framing; receiver reads exact expected bytes and writes binary file. Handle partial send and recv. Test hello and small file, compare contents. Wireshark `tcp.port == 8080`, inspect SYN, SYN-ACK, ACK, payload, FIN. Follow TCP Stream.

**Viva:** Socket is communication endpoint. Bind associates local IP/port. Listen creates passive TCP socket. Accept returns a new connected socket; listening socket remains available. Connect initiates connection. `SOCK_STREAM` TCP, `SOCK_DGRAM` UDP. `AF_INET` IPv4. `htons` converts host to network byte order for port. 127.0.0.1 is loopback. TCP handshake synchronizes sequence numbers. `recv` returns 0 on orderly TCP peer closure.

## Q11 – TCP calculator

Client sends operation and operands, server parses, calculates, sends result. Example requests `+ 10 5`, `/ 10 2`, `sin 30` (degrees if program specifies). Convert degrees to radians via degrees*pi/180 before C++ trig functions. Handle division by zero, unknown operation and invalid input; tangent at odd multiples of 90 degrees is undefined. TCP reliable transport preserves byte order but requests need framing (newline or fixed protocol).

**Test:** Run server then client. Try addition, subtraction, multiplication, division, sine, cosine, tangent. Expected + 10 5 = 15, sin 30 = 0.5, cos 60 = 0.5. Filter `tcp.port == 8080`; Follow TCP Stream shows request/reply.

**Viva:** Client requests service, server performs computation. Why TCP? Reliable ordered request/response. Port distinguishes service endpoint. Network byte order matters for binary integers; text protocol avoids endian conversion of textual values. Division by zero should return error, not crash. C++ trig functions use radians. TCP connection can handle multiple requests if protocol and server support it.

## Q12 – TCP audio/video transfer

Media files are binary sequences; TCP does not need to understand codecs to transfer them. Open `ifstream`/`ofstream` with `ios::binary`. Sender transmits metadata and file chunks; receiver saves exact bytes. Handle partial writes/reads, lengths and connection errors. Receiver may prepend `received_` to filename.

**Test:** Start receiver, then sender; choose a small audio file and video file separately. Compare original and received size and SHA-256 (`Get-FileHash` on PowerShell or `sha256sum` on Linux). Play received files. Wireshark `tcp.port == 8080`; TCP segments can split or combine application writes. File transfer is not necessarily live streaming.

**Viva:** Binary mode preserves bytes on Windows. File size metadata identifies end of transfer. TCP sequence number counts bytes, ACK indicates next expected byte. MTU limits packet size. TCP retransmits lost data automatically. Streaming may prioritize latency but a file copy prioritizes integrity. Codec encodes media, transport carries bytes. EOF from local file differs from socket closure.

## Q13 – UDP script/text/audio/video file transfer

UDP sends independent datagrams, with no built-in connection, ordering or retransmission. Our reliable file-transfer demo adds metadata, sequence numbers, ACKs, timeouts and retransmission. Sender splits binary file into chunks, sends chunk, waits for matching ACK; on timeout resends. Receiver writes expected sequence once, ACKs duplicates again. File length or explicit reliable completion message determines finish. Keep datagrams modest (e.g. ~1000 bytes payload) to avoid typical IP fragmentation.

**Test:** Transfer script.py, text.txt, an audio file, a video file in separate runs. Receiver first, sender second. Compare hashes. Wireshark `udp.port == 8080`; Follow UDP Stream or inspect payload and sequence/ACK fields. UDP header cannot tell whether data is audio or text. If metadata/data/ACK loss is simulated, note where it occurs.

**Viva:** UDP header 8 bytes (source/destination port, length, checksum). Datagram boundary preserved by socket API; receiving buffer too small can truncate/discard rest. UDP checksum protects against some corruption, not loss. TCP preferred for general reliable file transfer; UDP useful for applications needing custom reliability/latency. Why sequence numbers? Detect duplicates/missing chunks. Why ACK? Confirm receipt. Why timeout? Recover lost data/ACK. `sendto`/`recvfrom` specify peer address without TCP connection.

## Q14 – Analyze Ethernet, IP, TCP and UDP using Wireshark/Fiddler

**Aim:** Capture and analyze all four packet formats on wired and wireless networks in peer-to-peer mode. Wireshark is the suitable tool for all four layers; Fiddler mainly inspects HTTP(S) application traffic, not arbitrary Ethernet frames.

### Steps
1. Connect two authorized lab machines via Ethernet (wired test), then repeat using Wi-Fi (wireless test). Select the actual Ethernet or Wi-Fi interface in Wireshark and start capture. For local practice only, use the loopback adapter; this is not a substitute for wired/wireless evidence.
2. Generate UDP traffic using Q13/Q19 or `nslookup example.com` (ordinary DNS commonly uses UDP 53; it may use TCP). Generate TCP traffic using Q10/Q18 or `curl.exe -4 --http1.1 https://example.com` if Internet is available.
3. Apply `eth and ip and (tcp or udp)` for Ethernet-encapsulated IPv4 traffic. For wireless captures that expose native 802.11 headers use `wlan and ip and (tcp or udp)` instead. Many Wi-Fi drivers expose Ethernet-style frames rather than raw 802.11.
4. Click a TCP packet; expand Ethernet II, Internet Protocol Version 4 and Transmission Control Protocol. Click a UDP packet and expand User Datagram Protocol. Record the following fields. Save the capture and repeat on the other interface.

| Header | Fields to show | Meaning |
|---|---|---|
| Ethernet II | Source MAC, destination MAC, EtherType | Local link addresses, next protocol (0x0800 IPv4) |
| IPv4 | Source/destination IP, IHL, total length, TTL, protocol | Endpoints, header size, packet size, lifetime, next protocol |
| TCP | Source/destination port, sequence, ACK, flags, window, checksum | Application endpoints, byte order, reliability and flow control |
| UDP | Source/destination port, length, checksum | Application endpoints, datagram length, error check |

Ethernet II header is normally 14 bytes without VLAN tags; IPv4 minimum 20 bytes; TCP minimum 20 bytes; UDP always 8 bytes. Ethernet FCS may not be captured. IPv4 protocol 6 = TCP; 17 = UDP; 1 = ICMP. TCP flags: SYN starts connection, ACK acknowledges, FIN orderly close, RST resets, PSH requests prompt delivery. Wireshark relative sequence numbers are normally enabled.

**Viva:**
- Frame vs packet vs segment? Ethernet frame encloses an IP packet, which encloses a TCP segment or UDP datagram.
- What is TTL? Decremented by routers, prevents packets circulating forever.
- What is EtherType? Identifies encapsulated protocol.
- What is TCP window? Receiver-advertised capacity for flow control; congestion window is separate.
- Why does UDP have no SYN? It does not establish a transport connection.
- Why might checksum appear invalid? NIC checksum offloading can cause outgoing captures before hardware fills checksum.
- Is HTTPS readable in Follow TCP Stream? Usually encrypted application content; headers remain observable.
- What is a display filter? It hides packets from view, unlike a capture filter which limits collected packets.

## Q15 – Implement subnetting and test IP addressing using Packet Tracer

Subnetting divides one IP network into smaller networks. A subnet mask tells which bits identify network and which bits identify hosts. Borrow 2 bits from 192.168.1.0/24 to create 4 /26 subnets. Mask = 255.255.255.192; block size = 256 − 192 = 64; usable hosts = 2^6 − 2 = 62.

| Network | Usable host range | Broadcast |
|---|---|---|
| 192.168.1.0/26 | 192.168.1.1–62 | 192.168.1.63 |
| 192.168.1.64/26 | 192.168.1.65–126 | 192.168.1.127 |
| 192.168.1.128/26 | 192.168.1.129–190 | 192.168.1.191 |
| 192.168.1.192/26 | 192.168.1.193–254 | 192.168.1.255 |

GUI setup: 1 x 2911, 2 x 2960, 4 PCs. Straight-through cables. Router G0/0 to Switch0; G0/1 to Switch1. PC0/1 to Switch0, PC2/3 to Switch1. Router Config > interface > Port Status On; G0/0 = 192.168.1.1, G0/1 = 192.168.1.65. All masks 255.255.255.192. PC Desktop > IP Configuration > Static:

| PC | IP | Gateway |
|---|---|---|
| PC0 | 192.168.1.2 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 192.168.1.1 |
| PC2 | 192.168.1.66 | 192.168.1.65 |
| PC3 | 192.168.1.67 | 192.168.1.65 |

Test with Add Simple PDU or ping. PC0 to PC1 succeeds directly through switch; PC0 to PC2 succeeds through router. Simulation Mode > ARP/ICMP > Capture/Forward shows difference. No RIP/OSPF/static routes needed for directly connected networks. Save project.

**Viva:**
- What is CIDR? Prefix notation such as /26 indicates 26 network bits.
- How to calculate network address? Bitwise AND of IP and mask.
- Broadcast? All host bits set to 1; network address all host bits 0.
- Why subtract two hosts? Conventional IPv4 LAN reserves network and broadcast addresses (special /31 and /32 cases differ).
- Why subnet? Smaller broadcast domains, organized addressing, efficient allocation.
- Same subnet needs gateway? No, the sender resolves destination MAC directly; different subnet uses gateway MAC.
- Subnet vs VLAN? Subnet is Layer 3 address grouping; VLAN is Layer 2 broadcast domain.
- Can two different subnets communicate? Yes, with correct routes and gateways.

## Q16 – DNS lookup: hostname to IP and IP to hostname

DNS is a distributed naming system. The assignment says URL, but DNS resolves the hostname portion, not a full URL path, query or scheme. Forward lookup returns address records; reverse lookup uses PTR records and may fail even if forward lookup works.

**Program approach (C++):** Windows: include winsock2.h and ws2tcpip.h, call WSAStartup; Linux: include netdb.h, sys/socket.h, arpa/inet.h. Read hostname or IP. For hostname use `getaddrinfo()` and `inet_ntop()` or `getnameinfo()` with NI_NUMERICHOST to print addresses. For IPv4 reverse lookup build sockaddr_in using `inet_pton()` and call `getnameinfo()` with NI_NAMEREQD. Free addrinfo, check return codes, clean up Winsock. IPv6 can be supported with sockaddr_in6. Compile Windows `g++ dns.cpp -o dns.exe -lws2_32`; Linux `g++ dns.cpp -o dns` (adjust filename). Test with hostname `example.com`, and reverse lookup on an IP returned by DNS or a known PTR-enabled address; no fixed response is guaranteed. Compare `nslookup example.com` and `nslookup 8.8.8.8`. Wireshark `dns` if ordinary DNS packets are visible; caching/encrypted DNS may hide queries.

**Viva:** A = IPv4 address; AAAA = IPv6; PTR = reverse name; CNAME = alias; MX = mail exchange; NS = name server. DNS commonly uses UDP 53 and also TCP 53. Recursive resolver finds answer on client's behalf; authoritative server serves zone records. Cache TTL is lifetime of a DNS record, not IP packet TTL. One hostname can have multiple IPs; many hostnames can share an IP. Reverse DNS is not guaranteed to return the original hostname or full URL. DNS is application layer.

## Q17 – Programmatic packet analysis of captured wired-network traffic

Unlike Q14 (manual Wireshark inspection), Q17 requires a program that reads captured traffic and extracts fields. Our C++ approach parses an offline classic pcap file, without requiring libpcap at runtime.

**Capture:** Connect authorized wired Ethernet network; select Ethernet in Wireshark; generate TCP and UDP traffic. Apply `eth and ip and (tcp or udp)`. File > Export Specified Packets > Displayed > choose classic pcap (not pcapng), save as `capture.pcap` in program directory. Check file is nonempty and contains expected packets. Do not simply rename pcapng to pcap.

**Algorithm:** Read 24-byte pcap global header, determine endianness and link type. For each 16-byte record header read captured length and packet bytes. For Ethernet link type, read 6-byte destination and source MAC plus EtherType; account for VLAN tags if supported. For IPv4, IHL = low nibble of first byte × 4. Read source/destination IP, protocol, TTL. TCP/UDP starts after IP header; read ports in network byte order. For TCP parse sequence, ACK, data offset, flags, window; for UDP parse length and checksum. Check all offsets against captured length, IPv4 total length and fragmentation status. Skip unsupported/truncated packets safely. A simple classroom parser may only support Ethernet IPv4 without VLAN tags or reassembly; clearly state limitation. Noninitial fragments do not contain transport header.

**Run:** `g++ packet_analysis.cpp -o packet_analysis.exe` (Windows) or `g++ packet_analysis.cpp -o packet_analysis` (Linux); use actual filename. Run in folder containing capture.pcap. Compare output MAC, IP, ports and protocol against same packets in Wireshark.

**Viva:** pcap stores global header and per-packet records; pcapng is a different block-based format. Big endian is network byte order. Captured length may be smaller than original length due to snaplen. Why IHL? IPv4 options change header size. TCP data offset similarly handles options. EtherType 0x86dd is IPv6, 0x0800 IPv4. Q14 examines visually; Q17 parses programmatically. A packet parser does not need to transmit traffic.

## Q18 – Multithreaded TCP chat

TCP chat allows two peers to exchange messages while both can type and receive at the same time. One thread receives continuously using recv; main thread reads input and sends. Without threading (or asynchronous I/O), blocking recv could prevent typing while waiting. TCP delivers ordered bytes, so use newline or length framing for messages.

**Setup:** Server creates socket, bind, listen, accept. Client connects to server IP and port 8080. Both start receiving thread and send from main thread. On `/quit` or closure, signal stop, shut down socket to wake blocked receiver, join thread, close socket. Use platform-specific cleanup. For our single-file role-based program compile `g++ chat.cpp -o chat.exe -lws2_32 -pthread` on Windows; `g++ chat.cpp -o chat -pthread` on Linux, adjusting source name. Run twice in separate terminals, choose server then client. On separate machines use server LAN IP.

**Test:** Send hello from server and reply from client. Both can send without waiting for other side to type. Wireshark `tcp.port == 8080`; inspect SYN, SYN-ACK, ACK, PSH/ACK when present, data ACKs, FIN or RST. Follow TCP Stream. Example: 4 payload bytes starting relative seq 1 produce next expected ACK 5 (when acknowledged together).

**Viva:** Thread is independent execution flow within a process; shares memory. Multithreading enables concurrent send/receive. Full duplex means both directions simultaneously. TCP is connection oriented. `listen` and `accept` are server-side TCP operations. `send` may write partially. A TCP ACK confirms transport receipt, not necessarily application processing. Race conditions arise when shared state is modified unsafely; mutex/atomic can protect state. TCP flow control protects receiver; congestion control protects network. A blocking thread is not necessarily consuming CPU continuously.

## Q19 – Multithreaded UDP chat

UDP chat uses datagrams, without TCP handshake or reliable delivery. Both peers bind their own UDP port and send to the other peer IP/port. Receiver thread calls recvfrom continuously; main thread reads and sends using sendto. Each datagram preserves its boundary. UDP can lose, duplicate or reorder messages unless application implements extra logic.

**Setup:** Windows `g++ chat.cpp -o chat.exe -lws2_32 -pthread`; Linux `g++ chat_linux.cpp -o chat_linux -pthread` (actual source name may differ). Run two instances. For localhost, peer A binds 8080 and sends to 127.0.0.1:8081; peer B binds 8081 and sends to 127.0.0.1:8080. For two machines use corresponding LAN IP addresses and allowed ports. No listen or accept. Exit using program's quit command; coordinate receiver shutdown and cleanup.

**Test:** Send messages in both directions. Wireshark `udp.port == 8080 or udp.port == 8081`. Observe source/destination ports reversed in reply, UDP length and payload. No SYN/SYN-ACK/FIN or built-in ACK. Follow UDP Stream where available.

**Viva:** UDP = User Datagram Protocol. Connectionless, 8-byte header, no guaranteed delivery/order. Why multithreading? Simultaneous send and receive. `bind` sets local receive endpoint; `sendto` selects destination; `recvfrom` gives sender address. Two local instances need distinct local ports. UDP may suit latency-sensitive chat/voice but ordinary text chat often prefers reliable delivery. Unlike Q13 our basic UDP chat need not add ACK/retransmission. UDP can use connect API to choose a default peer but this creates no TCP-style handshake.

## Rapid revision – comparisons

| Feature | TCP | UDP |
|---|---|---|
| Connection | Handshake | No handshake |
| Data | Byte stream | Datagram |
| Reliability/order | Built in | Application must add if needed |
| Header minimum | 20 bytes | 8 bytes |
| Common applications | HTTP/1.1, HTTP/2, SSH, file transfer | DNS, voice, QUIC (adds its own reliability) |

| ARQ | Sender window | Receiver window | ACK | Lost frame recovery |
|---|---|---|---|---|
| Stop-and-Wait | 1 | 1 | Individual | Same frame |
| Go-Back-N | N | 1 | Cumulative | All outstanding from base |
| Selective Repeat | N | N | Individual | Only timed-out unacknowledged frames |

| Routing | OSPF | RIP |
|---|---|---|
| Type | Link state | Distance vector |
| Algorithm | Dijkstra | Bellman-Ford based |
| Metric | Cost | Hop count |
| Cisco AD | 110 | 120 |
| Transport | IP protocol 89 | UDP 520 |
| Route code | O | R |

## General CN viva

OSI layers bottom to top: Physical (bits), Data Link (frames/MAC), Network (IP/routing), Transport (TCP/UDP), Session (dialogue), Presentation (representation), Application (services). TCP/IP model commonly uses Link, Internet, Transport and Application. Encapsulation adds headers as data moves down layers; decapsulation removes them on receipt. Bandwidth is capacity; throughput actual delivered rate; latency is delay; jitter variation in delay. MAC is local link addressing; IP supports routing; port identifies transport endpoint. DHCP assigns IP configuration (UDP 67/68); DNS resolves names (53); HTTP 80; HTTPS 443; SSH 22; FTP control 21. ICMP has no TCP/UDP port. NAT translates addresses and often ports. Firewall filters traffic according to policy. Switch learns MAC addresses; router consults routing table and longest prefix match. MTU is maximum network-layer packet size on a link (often 1500 bytes for Ethernet). Full duplex is simultaneous two-way communication. Peer-to-peer lab mode means two machines communicate; one may still act as a socket server.

## Exam checklist (all 19)

- Q1: all six encoding waveforms.
- Q2(a): hub, switch, access point, LAN cards/cables, unique IPs, ping, all ten networking commands. Q2(b): router and switch port assignment.
- Q3: 7/8-bit ASCII Hamming error detection/correction and capture. Q4: CRC error detection and recovery, capture.
- Q5–7: one-bit ARQ, GBN, SR; simulate loss and capture each separately.
- Q8: single-area OSPFv2 and routing table. Q9: RIP routes, metrics and packet exchange.
- Q10: both hello and file transfer. Q11: arithmetic AND trigonometry. Q12: audio AND video. Q13: script, text, audio AND video, one each. Capture each required transport experiment.
- Q14: manual Ethernet/IP/TCP/UDP capture analysis on wired and wireless. Q15: subnet calculation and Packet Tracer tests. Q16: forward and reverse lookup. Q17: program parses Ethernet/IP/TCP/UDP from wired capture. Q18 and Q19: multithreaded TCP and UDP chats with capture.

All sample outputs are expected results, not a claim that your local programs or Packet Tracer files have been tested. Use the actual program filenames, input formats and configured IPs on exam day.

## Appendix – Detailed Q2 setup (both methods)

The following are the earlier proposed setup plans. If IP examples differ from the main Q2 section, follow one complete plan consistently rather than mixing them.

### Five separate projects

```text
Q2 - SMALL NETWORKS, NETWORK COMMANDS, ROUTER AND SWITCH CONFIGURATION
Cisco Packet Tracer | GUI-first practical guide

Use five separate Packet Tracer projects. Port numbers and IP addresses below
are a proposed reproducible configuration based on the screenshots, not a
reading of the existing .pkt settings. Save each project outside the ZIP.

2A.1 - HUB NETWORK (hub_network_exp2.pkt)
1. File > New. Add one Hub-PT and four PC-PT devices (PC0 to PC3).
2. Select Connections > Copper Straight-Through. Connect each PC FastEthernet0
   to a different hub Ethernet port (Port 0, 1, 2, 3, or available equivalents).
3. Each PC > Desktop > IP Configuration > Static. Set:
   PC0: 192.168.1.2
   PC1: 192.168.1.3
   PC2: 192.168.1.4
   PC3: 192.168.1.5
   Subnet mask for all: 255.255.255.0. Gateway and DNS: leave blank.
4. Hub needs no IP configuration. Wait until links turn green.
5. PC0 > Desktop > Command Prompt: ping 192.168.1.4
   Expected: replies. Alternatively Add Simple PDU > PC0 > PC2.
6. Simulation > Edit Filters > ARP and ICMP > Capture/Forward.
   Observe that the hub repeats incoming signals to other ports.
7. Return to Realtime and save as hub_network_exp2.pkt.

2A.2 - SWITCH NETWORK (switch_network_exp2.pkt)
1. New project. Add one 2960-24TT switch and four PC-PT devices.
2. Copper Straight-Through connections:
   PC0 Fa0 -> Switch0 Fa0/1; PC1 Fa0 -> Fa0/2;
   PC2 Fa0 -> Fa0/3; PC3 Fa0 -> Fa0/4.
3. PC > Desktop > IP Configuration > Static:
   PC0: 192.168.1.2; PC1: 192.168.1.3;
   PC2: 192.168.1.4; PC3: 192.168.1.5.
   All masks: 255.255.255.0. Gateway and DNS blank.
4. Default switch configuration is sufficient. Allow ports to turn green.
5. PC0 Command Prompt: ping 192.168.1.4
   Expected: successful. Repeat if first attempt times out due to ARP.
6. Simulation: select ARP and ICMP. Send a Simple PDU PC0 -> PC2.
   After MAC learning, known unicast traffic goes to the destination port;
   broadcast and unknown unicast traffic can be flooded.
   Optional switch CLI verification: enable, then show mac address-table.
7. Save as switch_network_exp2.pkt.

2A.3 - WIRELESS ACCESS POINT (access_point_exp2.pkt)
1. New project. Add one AccessPoint-PT (Wireless Devices) and four Laptop-PT.
2. If laptop has no Wireless0 interface: open laptop > Physical, turn power OFF,
   remove wired network module, insert WPC300N wireless module, turn power ON.
   Repeat for each laptop. Module availability may vary by version.
3. Access Point0 > Config > wireless interface (usually Port 1):
   Port Status On; SSID CN_LAB; channel 6; authentication Disabled/Open
   for this isolated lab demo. No physical cables to laptops.
4. Laptop > Desktop > PC Wireless > Connect > Refresh > CN_LAB > Connect.
   Alternatively Config > Wireless0 > enter SSID CN_LAB and matching security.
   Repeat for all four laptops. Wireless association lines should appear.
5. Laptop > Desktop > IP Configuration > Wireless0 (if interface selector
   appears) > Static. Configure:
   Laptop0: 192.168.1.2; Laptop1: 192.168.1.3;
   Laptop2: 192.168.1.4; Laptop3: 192.168.1.5.
   All masks: 255.255.255.0. Gateway and DNS blank.
   AccessPoint-PT bridges wireless traffic; no DHCP server is required.
6. Laptop0 > Desktop > Command Prompt: ping 192.168.1.3
   Expected: successful. Also test ping 192.168.1.5.
   Alternatively Add Simple PDU > Laptop0 > Laptop1.
7. Save as access_point_exp2.pkt.

2B.1 - ROUTER CONFIGURATION (router_config_exp2.pkt)
1. New project. Add Router0 (1941, as in screenshot), two 2960-24TT switches,
   four PC-PT devices. Arrange router above switches, two PCs per switch.
2. Copper Straight-Through connections:
   Router0 G0/0 -> Switch0 Fa0/1; Router0 G0/1 -> Switch1 Fa0/1.
   PC0 Fa0 -> Switch0 Fa0/2; PC1 Fa0 -> Switch0 Fa0/3.
   PC2 Fa0 -> Switch1 Fa0/2; PC3 Fa0 -> Switch1 Fa0/3.
3. Router0 > Config > GigabitEthernet0/0:
   Port Status On, IPv4 192.168.1.1, mask 255.255.255.0.
   Config > GigabitEthernet0/1:
   Port Status On, IPv4 192.168.2.1, mask 255.255.255.0.
4. Each PC > Desktop > IP Configuration > Static:
   PC     IP address       Mask             Gateway
   PC0    192.168.1.2      255.255.255.0     192.168.1.1
   PC1    192.168.1.3      255.255.255.0     192.168.1.1
   PC2    192.168.2.2      255.255.255.0     192.168.2.1
   PC3    192.168.2.3      255.255.255.0     192.168.2.1
5. Wait for green links. No RIP, OSPF or static routes are needed because
   both LANs are directly connected to the router.
6. PC0 Command Prompt:
   ping 192.168.1.3   (same LAN, expected success)
   ping 192.168.2.2   (different LAN, expected success)
   tracert 192.168.2.2 (gateway then destination expected)
7. Simulation > ICMP > Add Simple PDU PC0 -> PC2 > Capture/Forward.
   Observe PC0 -> Switch0 -> Router0 -> Switch1 -> PC2.
8. Save as router_config_exp2.pkt.

2B.2 - VLAN SWITCH PORT ASSIGNMENT (VLAN_exp2.pkt)
1. New project. Add one 2960-24TT switch and four PC-PT devices.
2. Copper Straight-Through: PC0 Fa0 -> switch Fa0/1, PC1 -> Fa0/2,
   PC2 -> Fa0/3, PC3 -> Fa0/4.
3. Switch0 > Config > VLAN Database. Add VLAN 10 named GROUP_A;
   add VLAN 20 named GROUP_B.
4. Switch0 > Config > INTERFACE > FastEthernet0/1:
   Port Status On, mode Access, VLAN 10.
   FastEthernet0/2: Access VLAN 10.
   FastEthernet0/3: Access VLAN 20.
   FastEthernet0/4: Access VLAN 20.
   If GUI controls are unavailable, use the optional CLI below.
5. PC > Desktop > IP Configuration > Static:
   PC0: 192.168.1.2; PC1: 192.168.1.3;
   PC2: 192.168.1.4; PC3: 192.168.1.5.
   All masks 255.255.255.0, gateways blank. Using the same IP subnet here
   deliberately isolates the effect of VLAN membership for the lab test.
   In normal routed deployments, use a different IP subnet per VLAN.
6. Test:
   PC0: ping 192.168.1.3 (same VLAN, success)
   PC2: ping 192.168.1.5 (same VLAN, success)
   PC0: ping 192.168.1.4 (different VLAN, failure expected)
   No router or inter-VLAN routing is configured.
7. Verify via Config interface VLAN settings; optional switch CLI:
   enable
   show vlan brief
   Expected: Fa0/1, Fa0/2 in VLAN 10; Fa0/3, Fa0/4 in VLAN 20.
8. Save as VLAN_exp2.pkt.

Optional CLI fallback for step 3-4 only:
enable
configure terminal
vlan 10
name GROUP_A
exit
vlan 20
name GROUP_B
exit
interface range fa0/1 - 2
switchport mode access
switchport access vlan 10
exit
interface range fa0/3 - 4
switchport mode access
switchport access vlan 20
end
show vlan brief
write memory

Q2A - NETWORK COMMANDS (WINDOWS CMD / POWERSHELL)
Run on your actual Windows computer, not the simulated Packet Tracer PC,
for commands that Packet Tracer does not support. Use an authorized network.
Replace example target IPs with a reachable IP from your own network.

ipconfig /all             - local IP, MAC, gateway and DNS configuration
ping 127.0.0.1            - local TCP/IP stack connectivity
ping google.com           - reachability (ICMP can be blocked)
pathping google.com       - route and packet-loss statistics
arp -a                    - ARP cache (IP to MAC mappings)
netstat -ano              - active connections, listening ports and PIDs
nbtstat -n                - local NetBIOS names (may be empty if disabled)
nslookup google.com       - DNS resolution
route print               - routing table
tracert google.com        - route hops
nmap -sT 127.0.0.1        - TCP port scan of your own PC; install Nmap first

Linux equivalents if asked: ip addr (or ifconfig if installed),
traceroute google.com (if installed), ip route, ip neigh, ss -tuln.
Internet-based commands need connectivity; Nmap and some Linux utilities
require separate installation. Do not scan networks without permission.

FINAL CHECK
Hub, switch and wireless networks: same-LAN ping succeeds.
Router: same-LAN and cross-LAN ping succeeds.
VLAN: same-VLAN ping succeeds, cross-VLAN ping fails as expected.
Save all five .pkt files. These are setup instructions, not tested .pkt files.
```

### All-in-one project

```text
Q2 - ALL-IN-ONE NETWORK (CISCO PACKET TRACER)
================================================
1. ADD DEVICES
1 Router 2911 (Router0), 1 Switch 2960-24TT (Switch0),
1 Hub-PT (Hub0), 1 AccessPoint-PT (Access Point0),
3 PC-PT (PC0, PC1, PC2), 1 Laptop-PT (Laptop0).

2. CONNECTIONS
PC0 Fa0 -- Hub0 Port0: copper straight-through
PC1 Fa0 -- Hub0 Port1: copper straight-through
Hub0 Port2 -- Switch0 Fa0/1: copper cross-over
Access Point0 Port0 -- Switch0 Fa0/2: copper straight-through
Switch0 Fa0/3 -- Router0 G0/0: copper straight-through
Router0 G0/1 -- PC2 Fa0: copper cross-over
Laptop0 -- Access Point0: wireless (no cable)
Use automatic cable selection if needed. Verify actual port names by hovering over links.

3. ROUTER CONFIGURATION (GUI)
Router0 > Config > GigabitEthernet0/0:
Port Status On; IP 192.168.1.1; Mask 255.255.255.0
GigabitEthernet0/1:
Port Status On; IP 192.168.2.1; Mask 255.255.255.0
No static or dynamic routing needed: both networks are directly connected.

4. PC IP CONFIGURATION
Each PC > Desktop > IP Configuration > Static.
Device    IP address       Subnet mask       Default gateway
PC0       192.168.1.2      255.255.255.0      192.168.1.1
PC1       192.168.1.3      255.255.255.0      192.168.1.1
Laptop0   192.168.1.4      255.255.255.0      192.168.1.1
PC2       192.168.2.2      255.255.255.0      192.168.2.1

5. WIRELESS SETUP
Access Point0 > Config > wireless interface (usually Port 1).
Enable port, set SSID CN_LAB, use open authentication for this isolated lab.
Laptop0 > Physical: if wireless interface is absent, power off, remove Ethernet module,
insert compatible wireless module (e.g. WPC300N), power on.
Laptop0 > Desktop > PC Wireless > Connect > select CN_LAB > Connect.
Alternatively set SSID CN_LAB in Config > Wireless0.
Laptop0 > Desktop > IP Configuration: set static IP, mask and gateway as above.
A dotted wireless link should appear. AP does not need DHCP for static addressing.

6. SWITCH CONFIGURATION AND VLAN PORT ASSIGNMENT
Switch0 > Config > VLAN Database: create VLAN 10 named LAB and VLAN 20 named TEST.
Config > FastEthernet0/1, 0/2, 0/3: set Port Status On, mode Access, VLAN 10.
All three ports must be in VLAN 10 for normal connectivity.
If GUI does not expose VLAN controls, use optional switch CLI:
 enable
 configure terminal
 vlan 10
 name LAB
 exit
 vlan 20
 name TEST
 exit
 interface range fa0/1 - 3
 switchport mode access
 switchport access vlan 10
 end
 show vlan brief

7. NORMAL TESTING
PC0 > Desktop > Command Prompt:
 ping 192.168.1.3
 ping 192.168.1.4
 ping 192.168.2.2
Laptop0 > Command Prompt: ping 192.168.2.2
PC2 > Command Prompt: ping 192.168.1.2
Expected: all successful after initialization; repeat if initial ARP causes timeout.
GUI alternative: Add Simple PDU, click source then destination.

8. VLAN ISOLATION TEST
Switch0 > Config > FastEthernet0/2: change access VLAN from 10 to 20.
PC0 ping 192.168.1.3: success (both on same hub).
PC0 ping 192.168.1.4: failure (AP is now in VLAN 20, separate broadcast domain).
PC0 ping 192.168.2.2: success (router uplink remains in VLAN 10).
Restore Fa0/2 to VLAN 10; ping laptop again: success.
Optional CLI verification: show vlan brief.
The hub's two PCs cannot be assigned separate VLANs individually through their shared uplink.

9. SIMULATION MODE (OPTIONAL VISUAL TEST)
Select Simulation > Edit Filters > ARP and ICMP only.
Add Simple PDU PC0 to PC1: hub repeats frames on other ports.
Add Simple PDU PC0 to Laptop0: traffic passes hub, switch and AP.
Add Simple PDU PC0 to PC2: traffic passes hub, switch and router.
Use Capture/Forward to observe. Switch learns MAC addresses; known unicast goes to destination port.

10. NETWORKING COMMANDS (WINDOWS TERMINAL, SEPARATE FROM PACKET TRACER)
ipconfig /all                  - interface IP and MAC details
ping 127.0.0.1                 - test local TCP/IP
tracert example.com            - trace route
pathping example.com           - route and packet loss statistics
arp -a                         - ARP cache
netstat -ano                   - connections and listening ports
nbtstat -n                     - local NetBIOS names
nslookup example.com           - DNS lookup
route print                    - routing table
nmap -sn 127.0.0.1             - host discovery (install Nmap first)
Linux equivalent for IP info: ip addr or ifconfig (if installed).
External commands require Internet/DNS access; NetBIOS output depends on settings.
Use only authorized hosts for network scanning. Packet Tracer may not support every command.

11. SAVE
Restore all three switch access ports to VLAN 10, verify connectivity, save as 2_All_in_One.pkt.
This combined topology covers hub, switch, wireless, router configuration and VLAN port assignment.
```
