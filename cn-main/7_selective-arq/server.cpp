#include <cstdint>
#include <iostream>
#include <set>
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
    int window, lost, base=0;
    cout << "Enter window size and frame to lose (-1 for none): ";
    if (!(cin >> window >> lost) || window<1) return 1;
    Sock s=socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{}, peer{};
    addr.sin_family=AF_INET; addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=INADDR_ANY;
    if (bind(s,(sockaddr*)&addr,sizeof(addr))!=0) { cout << "Bind failed\n"; return 1; }
    set<int> buffer;
    bool dropped=false;
    cout << "\n=== SELECTIVE REPEAT RECEIVER ===\nWaiting on UDP port 8080..." << endl;
    while (true) {
#ifdef _WIN32
        int len=sizeof(peer);
#else
        socklen_t len=sizeof(peer);
#endif
        uint32_t raw;
        if (recvfrom(s,(char*)&raw,4,0,(sockaddr*)&peer,&len)!=4) continue;
        int frame=int(ntohl(raw));
        if (frame<0 || frame>=base+window) continue;
        if (frame==lost && !dropped) {
            dropped=true;
            cout << "\nLOSS: frame " << frame << " dropped (simulation); no ACK\n" << flush;
            continue;
        }
        if (frame<base || buffer.count(frame)) cout << "DUPLICATE frame " << frame << endl;
        else {
            buffer.insert(frame);
            cout << (frame==base ? "ACCEPT frame " : "BUFFER out-of-order frame ") << frame << endl;
        }
        sendto(s,(char*)&raw,4,0,(sockaddr*)&peer,len);
        cout << "  SEND individual ACK " << frame << endl;
        while (buffer.erase(base)) cout << "  DELIVER frame " << base++ << endl;
    }
}
