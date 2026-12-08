#include <iostream>
#include <winsock2.h>
#include <thread>
#include <string>
using namespace std;

SOCKET sock;
sockaddr_in peer;

void receiveMsg() {
    char buffer[1024];

    while (true) {
        int n = recvfrom(sock, buffer, 1023, 0, NULL, NULL);

        if (n > 0) {
            buffer[n] = '\0';
            cout << "\nReceived: " << buffer << endl;
        }
    }
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int myPort, peerPort;

    cout << "Enter your port: ";
    cin >> myPort;

    cout << "Enter receiver port: ";
    cin >> peerPort;
    cin.ignore();

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in local{};
    local.sin_family = AF_INET;
    local.sin_port = htons(myPort);
    local.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&local, sizeof(local)) == SOCKET_ERROR) {
        cout << "Bind failed";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    peer.sin_family = AF_INET;
    peer.sin_port = htons(peerPort);
    peer.sin_addr.s_addr = inet_addr("127.0.0.1");

    thread receiver(receiveMsg);
    receiver.detach();

    string msg;

    while (true) {
        getline(cin, msg);

        sendto(sock, msg.c_str(), msg.size(), 0,
               (sockaddr*)&peer, sizeof(peer));
    }
}