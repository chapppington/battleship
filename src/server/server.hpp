#pragma once

#include <asio.hpp>
#include <asio/awaitable.hpp>
#include <asio/use_awaitable.hpp>

class Server {
    asio::io_context m_io;
    asio::ip::tcp::acceptor m_acceptor;
    int m_port{5555};

    asio::awaitable<void> accept_clients();
    asio::awaitable<void> handle_client(asio::ip::tcp::socket socket);

public:
    explicit Server(int port);
    ~Server();

    void run();
    void stop();
};
