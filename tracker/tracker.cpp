#include <iostream>
#include <string>
#include <cstdio>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../common/network.h"

int main() {

    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket == -1) {
        perror("Socket creation failed");
        return 1;
    }

    std::cout << "Tracker socket created successfully\n";
//=============

    int option = 1;

    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR,
                   &option, sizeof(option)) == -1) {
        perror("setsockopt failed");
        close(serverSocket);
        return 1;
    }
//=============
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(TRACKER_PORT);

    if (inet_pton(AF_INET, TRACKER_IP,
                  &serverAddress.sin_addr) != 1) {
        std::cerr << "Invalid tracker IP\n";
        close(serverSocket);
        return 1;
    }
//==============

    if (bind(serverSocket,
             reinterpret_cast<sockaddr*>(&serverAddress),
             sizeof(serverAddress)) == -1) {

        perror("Bind failed");
        close(serverSocket);
        return 1;
    }

    std::cout << "Binding successful\n";
//===============
    if (listen(serverSocket, 5) == -1) {
        perror("Listen failed");
        close(serverSocket);
        return 1;
    }

    std::cout << "Tracker listening on "
              << TRACKER_IP << ":"
              << TRACKER_PORT << std::endl;
//===============
    while (true) {

        sockaddr_in clientAddress{};
        socklen_t clientLength = sizeof(clientAddress);

        int clientSocket = accept(
            serverSocket,
            reinterpret_cast<sockaddr*>(&clientAddress),
            &clientLength
        );

        if (clientSocket == -1) {
            perror("Accept failed");
            continue;
        }

        std::cout << "Client connected\n";
        //accept() creates a new socket for a connected client while the original socket stays ready for new connections, and clients are handled one at a time.
      
        char buffer[BUFFER_SIZE]{};

        ssize_t bytesReceived = recv(
            clientSocket,
            buffer,
            sizeof(buffer),
            0
        );

        if (bytesReceived <= 0) {

            if (bytesReceived == -1) {
                perror("Receive failed");
            }

            close(clientSocket);
            continue;
        }

        std::string message(buffer, bytesReceived);

        std::cout << "Message received: "
                  << message << std::endl;

//=============
        std::string response;

        if (message == "HELLO") {
            response = "WELCOME";
        }
        else if(message=="STATUS")
        response="TRACKER ACTIVE" ;
        else if(message=="PING")
        response="PONG" ;
        else {
            response = "UNKNOWN COMMAND";
        }

        ssize_t bytesSent = send(
            clientSocket,
            response.data(),
            response.size(),
            MSG_NOSIGNAL
        );

        if (bytesSent == -1) {
            perror("Send failed");
        } else if (
            static_cast<size_t>(bytesSent) != response.size()
        ) {
            std::cerr << "Incomplete response sent\n";
        }

        close(clientSocket);

        std::cout << "Client disconnected\n";
    }

    close(serverSocket);
    return 0;
}