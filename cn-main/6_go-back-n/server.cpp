#include <iostream>
#ifdef _WIN32
#include <winsock2.h>
using Sock = SOCKET;
#else
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
using Sock = int;
#endif
using namespace std;
int main() {
#ifdef _WIN32
    WSADATA w; WSAStartup(MAKEWORD(2,2), &w);
#endif
    Sock s=socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{}, peer{};
    addr.sin_family=AF_INET; addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=INADDR_ANY;
    if (bind(s,(sockaddr*)&addr,sizeof(addr))!=0) {
        cout << "Bind failed\n"; return 1;
    }
    int lostFrame, expected=0, frame;
    bool dropped=false;
    cout << "Frame to lose once (-1 for none): "; cin >> lostFrame;
    cout << "\n=== GO-BACK-N RECEIVER ===\nWaiting on UDP port 8080..." << endl;
    while (true) {
#ifdef _WIN32
        int len=sizeof(peer);
#else
        socklen_t len=sizeof(peer);
#endif
        if (recvfrom(s,(char*)&frame,4,0,(sockaddr*)&peer,&len)!=4) continue;
        frame=int(ntohl(frame));
        if (frame==lostFrame && !dropped) {
            dropped=true;
            cout << "\nLOSS: frame " << frame << " dropped (simulation)\n  No ACK sent" << endl;
            continue;
        }
        if (frame==expected) {
            cout << "\nACCEPT frame " << frame << endl; expected++;
        } else {
            cout << "\nDISCARD frame " << frame << " (expected " << expected << ")" << endl;
        }
        int ack=htonl(expected-1);
        sendto(s,(char*)&ack,4,0,(sockaddr*)&peer,len);
        cout << "  SEND cumulative ACK " << expected-1 << endl;
    }
}
