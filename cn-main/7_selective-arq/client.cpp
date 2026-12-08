#include <cstdint>
#include <iostream>
#include <vector>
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
    int n, window, base=0, next=0;
    cout << "Enter total frames and window size: ";
    if (!(cin >> n >> window) || n<1 || window<1) return 1;
    Sock s=socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in addr{};
    addr.sin_family=AF_INET; addr.sin_port=htons(8080);
    addr.sin_addr.s_addr=inet_addr("127.0.0.1");
    if (connect(s,(sockaddr*)&addr,sizeof(addr))!=0) return 1;
    vector<bool> acked(n,false);
    vector<steady_clock::time_point> sent(n);
    auto transmit = [&](int i, bool retry) {
        uint32_t frame=htonl(i);
        send(s,(char*)&frame,4,0);
        sent[i]=steady_clock::now();
        cout << (retry ? "  RESEND frame " : "  SEND frame ") << i << endl;
    };
    cout << "\n=== SELECTIVE REPEAT SENDER ===\n";
    while (base<n) {
        if (next<min(n,base+window)) {
            cout << "\nWINDOW: [" << base << " .. " << min(n,base+window)-1 << "]\n";
            while (next<min(n,base+window)) transmit(next++,false);
        }
        fd_set f; FD_ZERO(&f); FD_SET(s,&f);
        timeval tv{0,100000};
        int ready=select(int(s+1),&f,nullptr,nullptr,&tv);
        if (ready<0) return 1;
        uint32_t ack;
        if (ready>0 && recv(s,(char*)&ack,4,0)==4) {
            unsigned i=ntohl(ack);
            if (i<unsigned(next) && !acked[i]) {
                acked[i]=true;
                cout << "  ACK " << i << " received (individual)\n";
                int old=base;
                while (base<n && acked[base]) base++;
                if (base!=old) cout << "  Window base -> " << base << endl;
            }
        }
        for (int i=base;i<next;i++) {
            if (!acked[i] && steady_clock::now()-sent[i]>=seconds(2)) {
                cout << "\nTIMEOUT: frame " << i << " -- retransmit only this frame\n";
                transmit(i,true);
            }
        }
    }
    cout << "\nSUCCESS: all " << n << " frames acknowledged.\n";
#ifdef _WIN32
    closesocket(s); WSACleanup();
#else
    close(s);
#endif
}
