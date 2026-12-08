#include <iostream>
#include <string>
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

string crc(string s, const string& g) {
    for (size_t i = 0; i + g.size() <= s.size(); i++)
        if (s[i] == '1')
            for (size_t j = 0; j < g.size(); j++)
                s[i+j] = (s[i+j] == g[j]) ? '0' : '1';
    return s.substr(s.size() - g.size() + 1);
}

// TCP is a byte stream: newline marks the end of a message.
string readLine(Sock s) {
    string msg; char c;
    while (recv(s, &c, 1, 0) == 1 && c != '\n') msg += c;
    return msg;
}
bool writeLine(Sock s, string msg) {
    msg += '\n';
    for (size_t i = 0; i < msg.size();) {
        int n = send(s, msg.data()+i, int(msg.size()-i), 0);
        if (n <= 0) return false;
        i += n;
    }
    return true;
}
void closeSock(Sock s) {
#ifdef _WIN32
    closesocket(s);
#else
    close(s);
#endif
}
int main() {
#ifdef _WIN32
    WSADATA w;
    if (WSAStartup(MAKEWORD(2,2), &w)) return 1;
#endif
    Sock s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == Sock(-1)) return 1;
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;
    if (bind(s, (sockaddr*)&a, sizeof(a)) != 0 || listen(s, 1) != 0) {
        cout << "Bind/listen failed\n"; closeSock(s); return 1;
    }
    cout << "Waiting for client...\n";
    Sock c = accept(s, nullptr, nullptr);
    if (c == Sock(-1)) { closeSock(s); return 1; }
    string g = readLine(c);
    while (true) {
        string data = readLine(c);
        if (g.size() < 2 || data.size() < g.size() ||
            g.find_first_not_of("01") != string::npos ||
            data.find_first_not_of("01") != string::npos ||
            g.front() != '1' || g.back() != '1') break;
        string rem = crc(data, g);
        cout << "Received: " << data << "\nRemainder: " << rem << '\n';
        if (rem.find('1') != string::npos) {
            cout << "Error detected. Requesting retransmission.\n";
            if (!writeLine(c, "NACK")) break;
        } else {
            cout << "No error detected. Data: " << data.substr(0, data.size()-g.size()+1) << '\n';
            writeLine(c, "ACK");
            break;
        }
    }
    closeSock(c); closeSock(s);
#ifdef _WIN32
    WSACleanup();
#endif
}
