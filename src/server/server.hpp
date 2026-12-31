#pragma once

#include <cstring>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <vector>
#include <string>

#include "../event_loop/event_loop.hpp"

class Server {
    int m_server_fd{-1};
    int m_port{5555};

    std::vector<int> m_client_fds;

    EventLoop m_event_loop;

    void setup_server();
    bool accept_client_connections(int server_fd);
    bool handle_client_message(int client_fd);

    void send_message_to_socket(int socket_fd, const std::string& message); 
    std::string receive_message_from_socket(int socket_fd);

public:
    Server(int port): m_port(port) {
        setup_server();
    };
    ~Server(){
        stop();
    };
    void run(){
        m_event_loop.create_task(m_server_fd, [this](int fd) {
            return accept_client_connections(fd);
        });

        m_event_loop.run_forever();
    };

    void stop(){
        m_event_loop.stop();
        for (int client_fd : m_client_fds) close(client_fd);
        close(m_server_fd);
    };
};