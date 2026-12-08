#include <iostream>
#include <string>
#ifdef _WIN32
#include <winsock2.h>
#else
#include <arpa/inet.h>
#include <unistd.h>
using SOCKET = int;
#define closesocket close
#endif
using namespace std;

int main() {
#ifdef _WIN32
    WSADATA w; WSAStartup(MAKEWORD(2,2), &w);
#endif
    string d; int e;
    cout << "Enter 7/8 binary bits: "; cin >> d;
    if ((d.size()!=7 && d.size()!=8) || d.find_first_not_of("01")!=string::npos) return 1;
    int n = d.size()+4;
    string h(n+1,'0');
    for(int i=1,j=0;i<=n;i++)
        if(i & (i-1)) h[i]=d[j++];
    for(int p=1;p<=n;p*=2)
        for(int i=1;i<=n;i++)
            if(i!=p && (i&p)) h[p]='0'+((h[p]-'0')^(h[i]-'0'));
    cout << "Encoded: " << h.substr(1) << '\n';
    cout << "Error position (0 for none): "; cin >> e;
    if(e<0 || e>n) return 1;
    if(e) h[e]=(h[e]=='0'?'1':'0');
    cout << "Sending: " << h.substr(1) << '\n';

    SOCKET s=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in a{};
    a.sin_family=AF_INET; a.sin_port=htons(8080);
    a.sin_addr.s_addr=inet_addr("127.0.0.1");
    if(connect(s,(sockaddr*)&a,sizeof(a))<0) { cout<<"Connect failed\n"; return 1; }
    for(int i=1;i<=n;) {
        int k=send(s,h.data()+i,n-i+1,0);
        if(k<=0) return 1;
        i+=k;
    }
    closesocket(s);
#ifdef _WIN32
    WSACleanup();
#endif
}
