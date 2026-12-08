#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <winsock2.h>
using namespace std;

bool sendAll(SOCKET s, const char* data, int n) {
    while (n > 0) {
        int k = send(s, data, n, 0);
        if (k <= 0) return false;
        data += k; n -= k;
    }
    return true;
}

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa)) return 1;
    int mode;
    cout << "1. Receiver  2. Sender: "; cin >> mode;
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    if (s == INVALID_SOCKET) return 1;
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    char buffer[4096], name[256]{};

    if (mode == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;
        if (bind(s, (sockaddr*)&addr, sizeof(addr)) != 0 || listen(s, 1) != 0) {
            cerr << "Bind/listen failed\n"; return 1;
        }
        cout << "Waiting for sender...\n";
        SOCKET c = accept(s, nullptr, nullptr);
        if (c == INVALID_SOCKET) return 1;
        int got = 0, n;
        while (got < 256 && (n = recv(c, name + got, 256 - got, 0)) > 0) got += n;
        if (got != 256) return 1;
        name[255] = 0;
        string file = name;
        file = file.substr(file.find_last_of("/\\") + 1);
        ofstream out("received_" + file, ios::binary);
        if (!out) return 1;
        while ((n = recv(c, buffer, sizeof(buffer), 0)) > 0) out.write(buffer, n);
        out.close();
        cout << (n == 0 && out ? "File received: received_" + file : "Transfer failed") << endl;
        closesocket(c);
    } else if (mode == 2) {
        string ip, file;
        cout << "Receiver IP: "; cin >> ip;
        cout << "Filename: "; getline(cin >> ws, file);
        ifstream in(file, ios::binary);
        if (!in) { cerr << "File not found\n"; return 1; }
        addr.sin_addr.s_addr = inet_addr(ip.c_str());
        if (connect(s, (sockaddr*)&addr, sizeof(addr)) != 0) {
            cerr << "Connection failed\n"; return 1;
        }
        string base = file.substr(file.find_last_of("/\\") + 1);
        strncpy(name, base.c_str(), 255);
        bool ok = sendAll(s, name, sizeof(name));
        while (ok && in) {
            in.read(buffer, sizeof(buffer));
            if (in.gcount()) ok = sendAll(s, buffer, (int)in.gcount());
        }
        ok = ok && !in.bad();
        shutdown(s, SD_SEND);
        cout << (ok ? "File sent!" : "Transfer failed") << endl;
    }
    closesocket(s);
    WSACleanup();
}
