#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <string>

using namespace std;

SOCKET clientSocket;

void receiveMessages()
{
    char buffer[1024];

    while (true)
    {
        int bytes = recv(clientSocket, buffer,
                         sizeof(buffer), 0);

        if (bytes <= 0)
        {
            cout << "\nDisconnected from server.\n";
            break;
        }

        cout << "\nFriend: "
             << string(buffer, bytes) << "\nYou: ";
        cout.flush();
    }
}

int main()
{
    WSADATA wsa;

    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(5000);

    inet_pton(AF_INET, "127.0.0.1",
              &serverAddress.sin_addr);

    if (connect(clientSocket, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    cout << "Connected to chat server!" << endl;

    thread receiver(receiveMessages);

    string message;

    cout << "Type messages (type exit to quit)." << endl;

    while (true)
    {
        cout << "You: ";
        getline(cin, message);

        if (message == "exit")
            break;

        if (send(clientSocket, message.c_str(),
                 (int)message.size(), 0) == SOCKET_ERROR)
            break;
    }

    shutdown(clientSocket, SD_BOTH);
    closesocket(clientSocket);

    receiver.join();

    WSACleanup();
    return 0;
}
