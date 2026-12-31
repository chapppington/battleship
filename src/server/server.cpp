#include "server.hpp"

#include <asio/co_spawn.hpp>
#include <asio/detached.hpp>

#include <iostream>
#include <utility>

Server::Server(int port)
    : m_acceptor(m_io),
      m_port(port) {
    asio::ip::tcp::endpoint endpoint(asio::ip::make_address("127.0.0.1"), static_cast<unsigned short>(m_port));

    m_acceptor.open(endpoint.protocol());
    m_acceptor.set_option(asio::ip::tcp::acceptor::reuse_address(true));
    m_acceptor.bind(endpoint);
    m_acceptor.listen();
}

Server::~Server() {
    stop();
}

void Server::run() {
    asio::co_spawn(m_io, accept_clients(), asio::detached);
    m_io.run();
}

void Server::stop() {
    asio::error_code error;
    m_acceptor.close(error);
    m_io.stop();
}

asio::awaitable<void> Server::accept_clients() {
    for (;;) {
        asio::ip::tcp::socket socket = co_await m_acceptor.async_accept(asio::use_awaitable);
        asio::co_spawn(m_io, handle_client(std::move(socket)), asio::detached);
    }
}

asio::awaitable<void> Server::handle_client(asio::ip::tcp::socket socket) {
    char buffer[1024];

    try {
        for (;;) {
            std::size_t bytes_read = co_await socket.async_read_some(asio::buffer(buffer), asio::use_awaitable);
            co_await asio::async_write(socket, asio::buffer(buffer, bytes_read), asio::use_awaitable);
        }
    } catch (const std::exception&) {
        // client disconnected or the server is stopping
    }
}
