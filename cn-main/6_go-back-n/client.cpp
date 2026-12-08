#include <iostream>
#include <chrono>
#include <algorithm>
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
using namespace chrono;
int main() {
#ifdef _WIN32
    WSADATA w; WSAStartup(MAKEWORD(2,2), &w);
#endif
    int n, window, base=0, next=0, ack;
    cout << "Enter total frames and window size: ";
    if (!(cin >> n >> window) || n<1 || window<1) return 1;
    Sock s=socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};
    addr.sin_family=AF_INET; addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=inet_addr("127.0.0.1");
    if (connect(s,(sockaddr*)&addr,sizeof(addr))!=0) return 1;
    auto deadline=steady_clock::now();
    cout << "\n=== GO-BACK-N SENDER ===\n";
    while (base<n) {
        if (next<min(n,base+window)) {
            cout << "\nWINDOW: [" << base << " .. " << min(n,base+window)-1 << "]\n";
            if (base==next) deadline=steady_clock::now()+seconds(2);
            while (next<min(n,base+window)) {
                int frame=htonl(next);
                send(s,(char*)&frame,4,0);
                cout << "  SEND frame " << next++ << endl;
            }
        }
        auto ms=duration_cast<milliseconds>(deadline-steady_clock::now()).count();
        fd_set readset; FD_ZERO(&readset); FD_SET(s,&readset);
        timeval tv{long(max(0LL,(long long)ms)/1000),long(max(0LL,(long long)ms)%1000*1000)};
        int ready=ms>0 ? select(int(s+1),&readset,nullptr,nullptr,&tv):0;
        if (ready<0) return 1;
        if (ready==0) {
            cout << "\nTIMEOUT: frame " << base << " not acknowledged\n";
            cout << "GO BACK: retransmit frames " << base << " to " << next-1 << endl;
            for (int i=base;i<next;i++) {
                int frame=htonl(i); send(s,(char*)&frame,4,0);
                cout << "  RESEND frame " << i << endl;
            }
            deadline=steady_clock::now()+seconds(2);
        } else if (recv(s,(char*)&ack,4,0)==4) {
            ack=int(ntohl(ack));
            if (ack>=base && ack<next) {
                cout << "  ACK " << ack << " (all through " << ack << ")\n";
                base=ack+1; deadline=steady_clock::now()+seconds(2);
                cout << "  Window base -> " << base << endl;
            } else cout << "  Duplicate ACK " << ack << " ignored\n";
        }
    }
    cout << "\nSUCCESS: all " << n << " frames acknowledged.\n";
#ifdef _WIN32
    closesocket(s); WSACleanup();
#else
    close(s);
#endif
}
