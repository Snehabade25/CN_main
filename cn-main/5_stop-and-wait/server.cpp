#include <iostream>
#ifdef _WIN32
#include <winsock2.h>
using Sock = SOCKET;
using AddrLen = int;
#define CLOSE closesocket
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
using Sock = int;
using AddrLen = socklen_t;
#define CLOSE close
#endif
using namespace std;

int main() {
#ifdef _WIN32
    WSADATA w;
    if (WSAStartup(MAKEWORD(2,2), &w)) return 1;
#endif
    Sock s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s == Sock(-1)) return 1;
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;
    if (bind(s, (sockaddr*)&a, sizeof(a)) != 0) {
        cout << "Bind failed\n"; return 1;
    }
    char frame, expected = '0';
    bool drop = true;
    int count = 0;
    sockaddr_in peer{};
    AddrLen len = sizeof(peer);
    cout << "Waiting for frames..." << endl;
    while (true) {
        if (recvfrom(s, &frame, 1, 0, (sockaddr*)&peer, &len) != 1) continue;
        if (frame != '0' && frame != '1') continue;
        if (frame == expected) {
            cout << "Accepted frame " << ++count << " (bit " << frame << ")" << endl;
            expected = (expected == '0' ? '1' : '0');
        } else cout << "Duplicate discarded" << endl;
        if (drop && frame == '1') {
            cout << "Simulating lost ACK " << frame << endl;
            drop = false;
            continue;
        }
        sendto(s, &frame, 1, 0, (sockaddr*)&peer, len);
        cout << "ACK " << frame << " sent" << endl;
    }
    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
}
