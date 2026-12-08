
#include <iostream>
#include <fstream>
#include <string>
using namespace std;

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
typedef SOCKET Socket;
#define CLOSE closesocket
#define END_SEND SD_SEND
#else
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int Socket;
#define CLOSE close
#define END_SEND SHUT_WR
#endif

bool sendData(Socket s, const char* data, int n) {
    while (n > 0) {
        int sent = send(s, data, n, 0);
        if (sent <= 0) return false;
        data += sent;
        n -= sent;
    }
    return true;
}

bool receiveData(Socket s, ostream& out) {
    char buffer[4096];
    int n;
    while ((n = recv(s, buffer, sizeof(buffer), 0)) > 0) {
        out.write(buffer, n);
        if (!out) return false;
    }
    return n == 0;
}

int main() {
#ifdef _WIN32
    WSADATA w;
    WSAStartup(MAKEWORD(2, 2), &w);
#endif

    int role, choice;
    string ip, filename;

    cout << "1. Server\n2. Client\nChoice: ";
    cin >> role;

    cout << "1. Hello Exchange\n2. File Transfer\nChoice: ";
    cin >> choice;

    if (role < 1 || role > 2 || choice < 1 || choice > 2)
        return 1;

    Socket s = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in addr{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);

    Socket peer;

    if (role == 1) {
        addr.sin_addr.s_addr = INADDR_ANY;

        if (bind(s, (sockaddr*)&addr, sizeof(addr)) < 0 ||
            listen(s, 1) < 0) {
            cout << "Bind/Listen failed\n";
            return 1;
        }

        cout << "Waiting for client...\n";
        peer = accept(s, NULL, NULL);
        CLOSE(s);
    }
    else {
        cout << "Enter server IP: ";
        cin >> ip;
        addr.sin_addr.s_addr = inet_addr(ip.c_str());

        if (connect(s, (sockaddr*)&addr, sizeof(addr)) < 0) {
            cout << "Connection failed\n";
            return 1;
        }

        peer = s;
    }

    if (peer == (Socket)-1) {
        cout << "Connection failed\n";
        return 1;
    }

    cout << "Connected!\n";

    // A. HELLO EXCHANGE

    if (choice == 1) {
        if (role == 1) {
            cout << "Received: ";
            receiveData(peer, cout);
            cout << endl;

            sendData(peer, "Hello from Server", 17);
        }
        else {
            sendData(peer, "Hello from Client", 17);
            shutdown(peer, END_SEND);

            cout << "Received: ";
            receiveData(peer, cout);
            cout << endl;
        }
    }

    // B. FILE TRANSFER

    else {
        cout << "Enter filename: ";
        cin >> filename;

        if (role == 1) {
            ofstream file(filename, ios::binary);

            bool ok = file && receiveData(peer, file);
            file.close();

            if (ok && file) {
                cout << "File received successfully\n";
                sendData(peer, "File received", 13);
            }
            else {
                sendData(peer, "Transfer failed", 15);
            }
        }
        else {
            ifstream file(filename, ios::binary);

            if (!file) {
                cout << "File not found\n";
                CLOSE(peer);
                return 1;
            }

            char buffer[4096];
            bool ok = true;

            while (file.read(buffer, sizeof(buffer)) ||
                   file.gcount()) {
                if (!sendData(peer, buffer, file.gcount())) {
                    ok = false;
                    break;
                }
            }

            if (ok && file.eof() && !file.bad()) {
                shutdown(peer, END_SEND);
                receiveData(peer, cout);
                cout << endl;
            }
            else {
                cout << "Transfer failed\n";
            }
        }
    }

    CLOSE(peer);

#ifdef _WIN32
    WSACleanup();
#endif

    return 0;
}
