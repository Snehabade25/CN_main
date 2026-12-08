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
    a.sin_addr.s_addr = inet_addr("127.0.0.1");
    if (connect(s, (sockaddr*)&a, sizeof(a)) != 0) return 1;
#ifdef _WIN32
    DWORD timeout = 1000;
#else
    timeval timeout{1, 0};
#endif
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, (char*)&timeout, sizeof(timeout));
    int n;
    cout << "Number of frames: "; cin >> n;
    if (!cin || n < 1) return 1;
    char ack, frame;
    for (int i = 0; i < n; i++) {
        frame = '0' + i % 2;
        while (true) {
            cout << "Sending frame " << i+1 << " (bit " << frame << ")\n";
            if (send(s, &frame, 1, 0) != 1) return 1;
            if (recv(s, &ack, 1, 0) == 1 && ack == frame) {
                cout << "ACK " << ack << " received\n";
                break;
            }
            cout << "Timeout / wrong ACK: retransmitting\n";
        }
    }
    cout << "All frames acknowledged\n";
    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
}
