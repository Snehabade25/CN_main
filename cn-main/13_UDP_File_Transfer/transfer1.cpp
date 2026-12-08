#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
using namespace std;
const int PORT = 8080, CHUNK = 1024;
struct Packet { uint32_t seq, size; char data[CHUNK]; };

int main() {
    WSADATA wsa; WSAStartup(MAKEWORD(2,2), &wsa);
    auto s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) return 1;
    sockaddr_in addr{}; addr.sin_family = AF_INET; addr.sin_port = htons(PORT);
    int mode; cout << "1. Receiver  2. Sender: "; cin >> mode; cin.ignore();
    Packet p{}; uint32_t seq = 0;
    if (mode == 1) {
        if (bind(s, (sockaddr*)&addr, sizeof(addr)) < 0) { cerr << "Bind failed\n"; return 1; }
        cout << "Waiting for file...\n";
        ofstream out; bool done = false;
        sockaddr_in peer{}; int len = sizeof(peer);
        while (true) {
            int n = recvfrom(s, (char*)&p, sizeof(p), 0, (sockaddr*)&peer, &len);
            if (n < 0) { if (done) break; continue; }
            uint32_t id = ntohl(p.seq), size = ntohl(p.size);
            if (n < 8 || size > CHUNK || n != int(8 + size)) continue;
            if (id == seq && !done) {
                if (seq == 0) {
                    string name(p.data, size); name = name.substr(name.find_last_of("/\\") + 1);
                    if (name.empty() || name == "." || name == "..") return 1;
                    out.open("received_" + name, ios::binary);
                } else if (size) out.write(p.data, size);
                else { out.close(); done = true; DWORD t = 6000; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&t, sizeof(t)); cout << "File received\n"; }
                if (!out) return 1;
                ++seq;
            }
            if (seq && id == seq - 1) sendto(s, (char*)&p.seq, 4, 0, (sockaddr*)&peer, len);
        }
    } else if (mode == 2) {
        string ip, name; cout << "Receiver IP: "; getline(cin, ip);
        cout << "File name: "; getline(cin, name);
        ifstream in(name, ios::binary);
        if (!in || name.size() > CHUNK || inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) != 1) return 1;
        if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0) return 1;
        DWORD t = 1000; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&t, sizeof(t));
        // Send one packet and retry until its ACK arrives.
        auto transmit = [&](int size) {
            p.seq = htonl(seq); p.size = htonl(size);
            for (int i = 0; i < 5; i++) {
                send(s, (char*)&p, 8 + size, 0);
                uint32_t ack;
                if (recv(s, (char*)&ack, 4, 0) == 4 && ntohl(ack) == seq) { ++seq; return true; }
            }
            return false;
        };
        name.copy(p.data, name.size());
        bool ok = transmit(name.size()); // filename first
        while (ok && in.read(p.data, CHUNK).gcount()) ok = transmit(in.gcount());
        ok = ok && !in.bad() && transmit(0); // empty packet marks end
        cout << (ok ? "File sent successfully\n" : "Transfer failed\n");
        if (!ok) return 1;
    } else return 1;
    closesocket(s); WSACleanup();
}