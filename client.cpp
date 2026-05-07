#include <iostream>
#include <string>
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
    server.sin_addr.s_addr = inet_addr("127.0.0.1");
    server.sin_port = htons(12345);

    // Connect to Server
    if (connect(s, (struct sockaddr*)&server, sizeof(server)) < 0) {
        cout << "Connection failed!" << endl;
        return 1;
    }

    // Phase 1: Registration (First Name)
    string firstName;
    cout << "Enter your First Name: ";
    getline(cin, firstName);
    send(s, firstName.c_str(), firstName.size(), 0);
    
    // Small delay to ensure data is sent separately
    Sleep(200);

    // Phase 2: Registration (Nickname)
    string nickname;
    cout << "Enter your Nickname: ";
    getline(cin, nickname);
    send(s, nickname.c_str(), nickname.size(), 0);

    cout << "--- Registration Successful ---" << endl;
    cout << "Welcome " << firstName << " (" << nickname << ")!" << endl;
    cout << "You can now send messages (type 'quit' to exit)." << endl;

    // Phase 3: Message Workflow
    string message;
    while (true) {
        cout << "Message: ";
        getline(cin, message);
        
        if (message == "quit") break;
        
        send(s, message.c_str(), message.size(), 0);
    }

    // Cleanup
    closesocket(s);
    WSACleanup();

    return 0;
}