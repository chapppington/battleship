#include "server.hpp"

#include <iostream>

void Server::send_message_to_socket(int socket_fd, const std::string& message) {
    send(socket_fd, message.c_str(), message.size(), 0);
}

std::string Server::receive_message_from_socket(int socket_fd) {
    char buffer[1024] = {};
    recv(socket_fd, buffer, sizeof(buffer) - 1, 0);
    return buffer;
}

void Server::setup_server() {

    // create socket 
    m_server_fd = socket(AF_INET, SOCK_STREAM, 0);

    if (m_server_fd < 0) {
        std::cerr << "Failed to create server socket\n";
        return;
    }

    // make socket reusable
    int reuse = 1;
    if (setsockopt(m_server_fd, SOL_SOCKET, SO_REUSEADDR, &reuse, sizeof(reuse)) < 0) {
        std::cerr << "setsockopt failed\n";
        return;
    }

    // create server address struct
    struct sockaddr_in server_addr;

    server_addr.sin_family = AF_INET; // ipv4
    server_addr.sin_addr.s_addr = htonl(INADDR_LOOPBACK); // 127.0.0.1
    server_addr.sin_port = htons(m_port); // set up port number


    // bind socket to server address
    if (bind(m_server_fd, (struct sockaddr *) &server_addr, sizeof(server_addr)) != 0) {
        std::cerr << "Failed to bind to port " << m_port << "\n";
        return;
    }

    // start listening for client connections
    if (listen(m_server_fd, 10) != 0) {
        std::cerr << "Failed to listen for client connections\n";
        return;
    }
}

bool Server::accept_client_connections(int server_fd) {

    // create client address struct
    struct sockaddr_in client_addr;

    // calculate client address length
    int client_addr_len = sizeof(client_addr);

    // create client socket
    int client_fd = accept(m_server_fd, (struct sockaddr *) &client_addr, (socklen_t *) &client_addr_len);

    if (client_fd < 0) {
        std::cerr << "Failed to accept client connection\n";
        return false;
    }

    // add client socket to our vector of client sockets
    m_client_fds.push_back(client_fd);

    // watch for client messages
    m_event_loop.create_task(client_fd, [this, client_fd](int fd) {
        return handle_client_message(client_fd);
    });

    return true;
}

bool Server::handle_client_message(int client_fd) {
    std::string message = receive_message_from_socket(client_fd);
    
    if (message.empty()) {
        return false;
    }

    send_message_to_socket(client_fd, message);

    return true;
}