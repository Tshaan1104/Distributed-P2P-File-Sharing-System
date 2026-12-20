#include <iostream>
#include <string>
#include <cstdio>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#include "../common/network.h"

int main() {

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1) {
        perror("Socket creation failed");
        return 1;
    }
    sockaddr_in trackerAddress{};

    trackerAddress.sin_family = AF_INET;
    trackerAddress.sin_port = htons(TRACKER_PORT);

    if (inet_pton(AF_INET, TRACKER_IP,
                  &trackerAddress.sin_addr) != 1) {

        std::cerr << "Invalid tracker IP\n";
        close(clientSocket);
        return 1;
    }
//============
    if (connect(
            clientSocket,
            reinterpret_cast<sockaddr*>(&trackerAddress),
            sizeof(trackerAddress)
        ) == -1) {

        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    std::cout << "Connected to tracker\n";
//==============
//Why doesn't the client call bind()?
//For this outgoing connection, the operating system automatically selects an available local port.
//The client's automatically selected port is called an ephemeral port.

    std::string message;

    std::cout << "Enter message: ";
    std::getline(std::cin, message);

    if (message.empty() || message.size() > BUFFER_SIZE) {
        std::cerr << "Enter 1 to 1024 bytes\n";
        close(clientSocket);
        return 1;
    }
//============
    ssize_t bytesSent = send(
        clientSocket,
        message.data(),
        message.size(),
        MSG_NOSIGNAL
    );

    if (bytesSent == -1) {
        perror("Send failed");
        close(clientSocket);
        return 1;
    }

    if (static_cast<size_t>(bytesSent) != message.size()) {
        std::cerr << "Incomplete message sent\n";
        close(clientSocket);
        return 1;
    }

    std::cout << "Message sent successfully\n";
//==============

    char buffer[BUFFER_SIZE]{};

    ssize_t bytesReceived = recv(
        clientSocket,
        buffer,
        sizeof(buffer),
        0
    );

    if (bytesReceived == -1) {
        perror("Receive failed");
        close(clientSocket);
        return 1;
    }

    if (bytesReceived == 0) {
        std::cerr << "Tracker closed the connection\n";
        close(clientSocket);
        return 1;
    }

    std::string response(buffer, bytesReceived);

    std::cout << "Tracker response: "
              << response << std::endl;

    close(clientSocket);

    return 0;
}