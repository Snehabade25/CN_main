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
    SOCKET s=socket(AF_INET,SOCK_STREAM,0);
    sockaddr_in a{};
    a.sin_family=AF_INET; a.sin_port=htons(8080);
    a.sin_addr.s_addr=INADDR_ANY;
    if(bind(s,(sockaddr*)&a,sizeof(a))<0 || listen(s,1)<0) {
        cout<<"Bind/listen failed\n"; return 1;
    }
    cout << "Waiting for client..." << endl;
    SOCKET c=accept(s,nullptr,nullptr);
    string h="0"; char b[32]; int k;
    while((k=recv(c,b,sizeof(b),0))>0) h.append(b,k);
    closesocket(c); closesocket(s);
#ifdef _WIN32
    WSACleanup();
#endif
    int n=h.size()-1, error=0;
    if(k<0 || (n!=11 && n!=12) || h.find_first_not_of("01")!=string::npos) return 1;
    cout << "Received: " << h.substr(1) << '\n';
    for(int p=1;p<=n;p*=2) {
        int parity=0;
        for(int i=1;i<=n;i++) if(i&p) parity^=h[i]-'0';
        if(parity) error+=p;
    }
    if(error>n) { cout<<"Invalid syndrome\n"; return 1; }
    if(error) {
        cout << "Error at position: " << error << '\n';
        h[error]=(h[error]=='0'?'1':'0');
    } else cout << "No error\n";
    cout << "Corrected: " << h.substr(1) << "\nOriginal data: ";
    for(int i=1;i<=n;i++) if(i & (i-1)) cout<<h[i];
    cout << '\n';
}
