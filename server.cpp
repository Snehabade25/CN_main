#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <vector>
#include <mutex>
#include <string>
#include <algorithm>

using namespace std;

vector<SOCKET> clients;
mutex clientsMutex;

void handleClient(SOCKET client)
{
    char buffer[1024];

    while (true)
    {
        int bytes = recv(client, buffer, sizeof(buffer), 0);

        if (bytes <= 0)
            break;

        string message(buffer, bytes);

        cout << "Received: " << message << endl;

        // Forward the message to all other clients
        lock_guard<mutex> lock(clientsMutex);

        for (SOCKET other : clients)
        {
            if (other != client)
            {
                send(other, message.c_str(),
                     (int)message.size(), 0);
            }
        }
    }

    {
        lock_guard<mutex> lock(clientsMutex);
        clients.erase(
            remove(clients.begin(), clients.end(), client),
            clients.end()
        );
    }

    closesocket(client);
    cout << "A client disconnected." << endl;
}

int main()
{
    WSADATA wsa;
    if (WSAStartup(MAKEWORD(2, 2), &wsa) != 0)
    {
        cout << "Winsock initialization failed!" << endl;
        return 1;
    }

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(5000);
    serverAddress.sin_addr.s_addr = INADDR_ANY;

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR)
    {
        cout << "Bind failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    listen(serverSocket, 5);

    cout << "Chat server running on port 5000..." << endl;

    while (true)
    {
        SOCKET client = accept(serverSocket, nullptr, nullptr);

        if (client == INVALID_SOCKET)
            continue;

        {
            lock_guard<mutex> lock(clientsMutex);
            clients.push_back(client);
        }

        cout << "A client connected!" << endl;

        thread(handleClient, client).detach();
    }

    closesocket(serverSocket);
    WSACleanup();
    return 0;
}
