#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <thread>
using namespace std;

using Socket = SOCKET;
const Socket BAD = INVALID_SOCKET;

void receiveMsg(Socket sock) {
    char buffer[1024];
    string pending;
    int n;
    while ((n = recv(sock, buffer, sizeof(buffer), 0)) > 0) {
        pending.append(buffer, n);
        size_t pos;
        while ((pos = pending.find('\n')) != string::npos) {
            cout << "Received: " << pending.substr(0, pos) << endl;
            pending.erase(0, pos + 1);
        }
    }
    cout << "Peer disconnected. Type /quit to exit." << endl;
}

int main() {
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0) return 1;
    int role;
    cout << "1. Server  2. Client: ";
    cin >> role;
    cin.ignore();
    if (role != 1 && role != 2) return 1;

    Socket sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock == BAD) return 1;
    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (role == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;
        if (bind(sock, (sockaddr*)&addr, sizeof(addr)) < 0 ||
            listen(sock, 1) < 0) {
            cout << "Bind/listen failed" << endl;
            closesocket(sock);
            return 1;
        }
        cout << "Waiting for client..." << endl;
        Socket client = accept(sock, nullptr, nullptr);
        closesocket(sock);
        if (client == BAD) return 1;
        sock = client;
    } else {
        if (connect(sock, (sockaddr*)&addr, sizeof(addr)) < 0) {
            cout << "Connection failed" << endl;
            closesocket(sock);
            return 1;
        }
    }

    cout << "Chat started! Type /quit to stop." << endl;
    thread receiver(receiveMsg, sock);
    string msg;
    while (getline(cin, msg) && msg != "/quit") {
        msg += '\n';
        size_t sent = 0;
        while (sent < msg.size()) {
            int n = send(sock, msg.c_str() + sent, msg.size() - sent, 0);
            if (n <= 0) break;
            sent += n;
        }
        if (sent != msg.size()) break;
    }
    shutdown(sock, SD_SEND);
    // Stop receiving as well so the receiver thread can finish.
    shutdown(sock, SD_RECEIVE);
    receiver.join();
    closesocket(sock);
    WSACleanup();
    return 0;
}
