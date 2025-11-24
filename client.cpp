// chat_client.cpp
#include<bits/stdc++.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>

using namespace std;

#define PORT 12345
#define BUFFER_SIZE 1024

int main() {
    int sockfd;
    struct sockaddr_in server_addr;
    fd_set read_fds;
    char buffer[BUFFER_SIZE];

    // 1. Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("Socket creation failed");
        return EXIT_FAILURE;
    }

    // 2. Set server address
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    if (inet_pton(AF_INET, "127.0.0.1", &server_addr.sin_addr) <= 0) {
        perror("Invalid address");
        return EXIT_FAILURE;
    }

    // 3. Connect to the server
    if (connect(sockfd, (struct sockaddr*)&server_addr, sizeof(server_addr)) < 0) {
        //SYN --- SYN_ACK --- ACK
        perror("Connection failed");
        return EXIT_FAILURE;
    }

    std::cout << "Connected to chat server.\n";

    // 4. Communication loop
    while (true) {
        FD_ZERO(&read_fds);
        FD_SET(sockfd, &read_fds);
        FD_SET(STDIN_FILENO, &read_fds); //keyboard input

        int max_fd = max(sockfd, STDIN_FILENO);
        int activity = select(max_fd + 1, &read_fds, nullptr, nullptr, nullptr); //pause

        if (activity < 0) {
            perror("Select error");
            break;
        }

        // 5. Incoming message from server
        if (FD_ISSET(sockfd, &read_fds)) {
            int bytes = read(sockfd, buffer, BUFFER_SIZE - 1); //count of characters 
            if (bytes == 0) {
                std::cout << "Server disconnected.\n";
                break;
            }
            assert(bytes > 0);
            buffer[bytes] = '\0';
            std::cout << ">> " << buffer;
        }

        // 6. User input
        if (FD_ISSET(STDIN_FILENO, &read_fds)) {
            if (!fgets(buffer, BUFFER_SIZE, stdin)) break;  // Handle EOF
            send(sockfd, buffer, strlen(buffer), 0);
        }
    }

    close(sockfd);
    return 0;
}
