#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <cstdint>
#include <cstring>
#include <chrono>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;
using Socket = SOCKET;
const int PORT = 8080, CHUNK = 1024;
struct Packet { uint32_t seq, type, size; char data[CHUNK]; };
int main() {
    WSADATA w; if (WSAStartup(MAKEWORD(2,2), &w)) return 1;
    Socket s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == INVALID_SOCKET) { cerr << "Socket failed\n"; return 1; }
    sockaddr_in addr{}; addr.sin_family = AF_INET; addr.sin_port = htons(PORT);
    int mode; cout << "1. Receiver  2. Sender: "; cin >> mode;
    cin.ignore();
    int result = 0;
    if (mode == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;
        if (bind(s, (sockaddr*)&addr, sizeof(addr)) < 0) { cerr << "Bind failed\n"; return 1; }
        cout << "Waiting for file...\n";
        uint32_t expected = 0; ofstream out; bool finished = false;
        sockaddr_in peer{}; int len = sizeof(peer);
        for (;;) {
            Packet p{}; len = sizeof(peer);
            int n = recvfrom(s, (char*)&p, sizeof(p), 0, (sockaddr*)&peer, &len);
            if (n < 0) { if (finished) break; continue; }
            if (n < 12) continue;
            uint32_t seq = ntohl(p.seq), type = ntohl(p.type), size = ntohl(p.size);
            if (size > CHUNK || n != int(12 + size)) continue;
            if (seq == expected && !finished) {
                if (type == 0 && expected == 0) {
                    string name(p.data, size);
                    auto pos = name.find_last_of("/\\");
                    if (pos != string::npos) name = name.substr(pos + 1);
                    if (name.empty() || name == "." || name == "..") return 1;
                    out.open("received_" + name, ios::binary);
                    if (!out) { cerr << "Cannot create file\n"; return 1; }
                } else if (type == 1 && out.is_open()) {
                    out.write(p.data, size);
                    if (!out) { cerr << "Write failed\n"; return 1; }
                } else if (type == 2 && out.is_open() && size == 0) {
                    out.close(); finished = true;
                    cout << "File received successfully\n";
                    DWORD linger = 6000; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&linger, sizeof(linger));
                } else continue;
                ++expected;
            }
            if (expected > 0 && seq == expected - 1) {
                uint32_t ack = htonl(seq);
                sendto(s, (char*)&ack, sizeof(ack), 0, (sockaddr*)&peer, len);
            }
        }
    } else if (mode == 2) {
        string ip, name; cout << "Receiver IP (127.0.0.1 for same PC): "; getline(cin, ip);
        cout << "File name: "; getline(cin, name);
        if (inet_pton(AF_INET, ip.c_str(), &addr.sin_addr) != 1) { cerr << "Invalid IP\n"; return 1; }
        ifstream in(name, ios::binary);
        if (!in || name.size() > CHUNK) { cerr << "Cannot open file or name too long\n"; return 1; }
        DWORD timeout = 1000; setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
        uint32_t seq = 0;
        auto transmit = [&](uint32_t type, const char* data, uint32_t size) {
            Packet p{}; p.seq = htonl(seq); p.type = htonl(type); p.size = htonl(size);
            if (size) memcpy(p.data, data, size);
            for (int attempt = 0; attempt < 5; ++attempt) {
                sendto(s, (char*)&p, 12 + size, 0, (sockaddr*)&addr, sizeof(addr));
                uint32_t ack; sockaddr_in from{}; int len = sizeof(from);
                int n = recvfrom(s, (char*)&ack, sizeof(ack), 0, (sockaddr*)&from, &len);
                if (n == 4 && from.sin_addr.s_addr == addr.sin_addr.s_addr && from.sin_port == addr.sin_port && ntohl(ack) == seq) { ++seq; return true; }
            }
            return false;
        };
        bool ok = transmit(0, name.data(), name.size());
        char buffer[CHUNK];
        while (ok && in) {
            in.read(buffer, CHUNK);
            if (in.gcount()) ok = transmit(1, buffer, in.gcount());
        }
        if (in.bad()) ok = false;
        if (ok) ok = transmit(2, nullptr, 0);
        cout << (ok ? "File sent successfully\n" : "Transfer failed\n");
        result = ok ? 0 : 1;
    } else { cerr << "Invalid mode\n"; result = 1; }
    closesocket(s); WSACleanup();
    return result;
}
