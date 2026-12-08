#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#ifdef _WIN32
#include <winsock2.h>
using Sock = SOCKET;
#define CLOSE closesocket
#else
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
using Sock = int;
#define CLOSE close
#endif
using namespace std;

bool sendLine(Sock s, string x) {
    x += '\n';
    for (size_t i=0; i<x.size();) {
        int n=send(s,x.c_str()+i,(int)(x.size()-i),0);
        if(n<=0) return false;
        i+=n;
    }
    return true;
}
string readLine(Sock s) {
    string x; char c;
    while(recv(s,&c,1,0)==1 && c!='\n') x+=c;
    return x;
}
int main() {
#ifdef _WIN32
    WSADATA w; WSAStartup(MAKEWORD(2,2), &w);
#endif
    Sock s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");
    if(connect(s,(sockaddr*)&a,sizeof(a))<0) {
        cerr << "Connection failed\n"; CLOSE(s); return 1;
    }
    string request;
    cout << "Enter operation (e.g. + 10 5 or sin 30): ";
    getline(cin,request);
    if(sendLine(s,request)) cout << "Result: " << readLine(s) << endl;
    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
}
