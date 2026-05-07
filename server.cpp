#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main() {
    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2,2), &wsa);

    // Create Socket
    SOCKET s = socket(AF_INET, SOCK_STREAM, 0);
    
    sockaddr_in server;
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(12345);

    // Bind and Listen
    bind(s, (struct sockaddr*)&server, sizeof(server));
    listen(s, 3);

    cout << "--- Chat Server Started ---" << endl;
    cout << "Waiting for a new client to connect..." << endl;

    // Accept Client
    SOCKET clientSocket = accept(s, NULL, NULL);

    char fName[100] = {0};
    char nName[100] = {0};
    char buffer[1024] = {0};

    // Receive Registration Data
    recv(clientSocket, fName, 100, 0);
    recv(clientSocket, nName, 100, 0);

    cout << "Client Registered: " << fName << " as '" << nName << "'" << endl;
    cout << "--- Starting Chat Workflow ---" << endl;

    // Receive Messages Loop
    while (true) {
        memset(buffer, 0, 1024);
        int bytesReceived = recv(clientSocket, buffer, 1024, 0);
        
        if (bytesReceived <= 0) {
            cout << "Client disconnected." << endl;
            break;
        }
        
        cout << "[" << nName << "]: " << buffer << endl;
    }

    // Cleanup
    closesocket(clientSocket);
    closesocket(s);
    WSACleanup();

    return 0;
}