// chat_server.cpp
#include<bits/stdc++.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h>
#include <sys/select.h>

using namespace std;

#define PORT 12345
#define BUFFER_SIZE 1024
#define MAX_CLIENTS 10

int main() {
    int server_fd, new_socket, activity, valread;
    int client_socket[MAX_CLIENTS] = {0};
    char buffer[BUFFER_SIZE];
    struct sockaddr_in address;

    //Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0); // entry point 
    if (server_fd == -1) {
        perror("Socket failed");
        exit(EXIT_FAILURE);
    }

    //Bind to address and port
    address.sin_family = AF_INET; //IPV4
    address.sin_addr.s_addr = INADDR_ANY; // all available network interfaces 
    address.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr*)&address, sizeof(address)) < 0) {
        //returns 0 on success, and -1 on failure.
        perror("Bind failed");
        exit(EXIT_FAILURE);
    }

    // Start listening
    if (listen(server_fd, 5) < 0) {
        //(queue)backlog size of 5
        perror("Listen failed");
        exit(EXIT_FAILURE);
    }

    std::cout << "Server listening on port " << PORT << std::endl;

    // Main server loop
    while (true) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(server_fd, &readfds);
        int max_sd = server_fd;

        for (int i = 0; i < MAX_CLIENTS; ++i) {
            int sd = client_socket[i];
            if (sd > 0) FD_SET(sd, &readfds);
            max_sd = max(sd, max_sd);
        }

        activity = select(max_sd + 1, &readfds, nullptr, nullptr, nullptr); // connection attempt waiting
        if (activity < 0) {
            perror("Select error");
            continue;
        }

        // Accept new connection
        if (FD_ISSET(server_fd, &readfds)) {
            socklen_t addrlen = sizeof(address);
            new_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen); // establish connection
            if (new_socket < 0) {
                perror("Accept failed");
            } else {
                 std::cout << "New connection from " << inet_ntoa(address.sin_addr)  << ":" << ntohs(address.sin_port) << ", socket fd " << new_socket << std::endl;
            }
            for (int i = 0; i < MAX_CLIENTS; ++i) {
                if (client_socket[i] == 0) {
                    client_socket[i] = new_socket;
                    break;
                }
            }
        }

        // 6. Handle I/O from existing clients
        for (int i = 0; i < MAX_CLIENTS; ++i) {
            int sd = client_socket[i];
            if (sd > 0 && FD_ISSET(sd, &readfds)) {
                valread = read(sd, buffer, BUFFER_SIZE);
                if (valread == 0) {
                    socklen_t addrlen = sizeof(address);
                    getpeername(sd, (struct sockaddr*)&address, &addrlen);

                    std::cout << "Client disconnected: " << inet_ntoa(address.sin_addr)
                              << ":" << ntohs(address.sin_port) << std::endl;
                    close(sd);
                    client_socket[i] = 0;
                } else if (valread > 0) {
                    buffer[valread] = '\0';

                    cout << "Message from client (" << sd << "): " << buffer << endl;  // <-- ADD THIS

                    string msg = buffer;
                    for (int j = 0; j < MAX_CLIENTS; ++j) {
                        if (client_socket[j] != 0 && client_socket[j] != sd) {
                            send(client_socket[j], msg.c_str(), msg.length(), 0);
                        }
                    }
                } else {
                    perror("Read Error From Client");
                    socklen_t addrlen = sizeof(address);
                    getpeername(sd, (struct sockaddr*)&address, &addrlen);
                    cout << "Closing Connection due to read error for client: " << inet_ntoa(address.sin_addr) << ":" << ntohs(address.sin_port) << ", socket fd " << sd << endl;
                    close(sd);
                    client_socket[i] = 0;
                }
            }
        }
    }

    return 0;
}

