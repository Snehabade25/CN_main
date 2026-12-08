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
string calculate(string request) {
    istringstream in(request);
    string op; double x,y,r;
    if(!(in>>op>>x)) return "Invalid input";
    double angle=x*acos(-1)/180;
    if(op=="sin") r=sin(angle);
    else if(op=="cos") r=cos(angle);
    else if(op=="tan") {
        if(abs(cos(angle))<1e-12) return "Undefined";
        r=tan(angle);
    } else {
        if(!(in>>y)) return "Enter two numbers";
        if(op=="+") r=x+y;
        else if(op=="-") r=x-y;
        else if(op=="*") r=x*y;
        else if(op=="/") {
            if(y==0) return "Division by zero";
            r=x/y;
        } else return "Invalid operation";
    }
    ostringstream out; out<<r; return out.str();
}
int main() {
#ifdef _WIN32
    WSADATA w; WSAStartup(MAKEWORD(2,2), &w);
#endif
    Sock s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;
    if(bind(s,(sockaddr*)&a,sizeof(a))<0 || listen(s,5)<0) {
        cerr << "Bind/listen failed\n"; CLOSE(s); return 1;
    }
    cout << "Calculator server ready\n";
    while(true) {
        Sock c=accept(s,nullptr,nullptr);
        if(c==(Sock)-1) break;
        string req=readLine(c), result=calculate(req);
        cout << req << " = " << result << endl;
        sendLine(c,result);
        CLOSE(c);
    }
    CLOSE(s);
#ifdef _WIN32
    WSACleanup();
#endif
}
