#include <network/logger/Logger.hpp>
#include <network/server/Server.hpp>
#include <network/server/ServerClient.hpp>
#include <network/server/Server.hpp>
#include <string>

#include <poll.h>
#include <unistd.h>
#include <poll.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <bits/stdc++.h>
#include "Server.hpp"

Server::Server(int port)
{
    this->port = port;
    this->getPacketListener().addExecutor(std::make_unique<AuthenticationExecutor>());
}

/* TODO: Refactor this method, HOLY TRUMP WALL */
bool Server::up()
{
    LOG("Starting server at " << this->port << "..");

    if (this->upStatus)
        return false;
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    int optVal = 1;
    struct sockaddr_in params;

    memset(&params, 0, sizeof(sockaddr));
    params.sin_family = AF_INET;
    params.sin_addr.s_addr = INADDR_ANY;
    params.sin_port = htons((uint16_t) port);
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &optVal, sizeof(optVal));
    if (bind(serverSocket, (struct sockaddr *) &params, sizeof(struct sockaddr_in)) == -1)
        return this->upStatus;
    if (listen(serverSocket, SOMAXCONN) == -1)
        return this->upStatus;
    int udpSocket = socket(AF_INET, SOCK_DGRAM, 0);
    setsockopt(udpSocket, SOL_SOCKET, SO_REUSEADDR, &optVal, sizeof(optVal));
    if (bind(udpSocket, (struct sockaddr *) &params, sizeof(struct sockaddr_in)) == -1) {
        close(serverSocket);
        return this->upStatus;
    }
    this->upStatus = true;
    this->fd = serverSocket;
    this->udpFd = udpSocket;
    this->getPollManager().addPollable(
        std::make_shared<ServerPollable>(*this, fd));
    this->getPollManager().addPollable(
        std::make_shared<ServerUDPPollable>(*this, udpFd));
    LOG("Could start server at " << this->port << " !");
    return this->upStatus;
}

bool Server::down()
{
    LOG("Stopping server at " << this->port << "..");
    if (this->upStatus) {
        shutdown(this->fd, SHUT_RDWR);
        this->pm.clear();
        this->upStatus = false;
        LOG("Could stop server at " << this->port << " !");
        return !this->upStatus;
    }
    LOG_ERR("Could not stop server: Server was not up.");
    return !this->upStatus;
}

bool Server::isUp() const
{
    return this->upStatus;
}

void Server::loop()
{
    if (!this->upStatus)
        return;
    this->getPollManager().pollSockets();
    this->executePackets();
}

PacketListener<Server> &Server::getPacketListener()
{
    return this->pl;
}

PollManager &Server::getPollManager()
{
    return this->pm;
}

void Server::executePackets()
{
    for (std::shared_ptr<IPollable> &p : this->getPollManager().getPool()) {
        std::queue<std::shared_ptr<Packet>> &q = p->getReceivedPackets();
        while (!q.empty()) {
            std::shared_ptr<Packet> packet = q.front();
            if (!this->getPacketListener().executePacket(*this, p, packet))
                this->getPollManager().removePollable(p->getFileDescriptor());
            q.pop();
        }
    }
}

ServerPollable::ServerPollable(Server &server, int fd)
    : Pollable(fd, server.getPollManager()), server(server)
{
    return;
}

short ServerPollable::getFlags() const
{
    return POLLIN;
}

bool ServerPollable::receiveEvent(short revent)
{
    int other_socket = accept(this->getFileDescriptor(), 0, 0);
    std::shared_ptr<IPollable> createdClient = nullptr;

    (void) revent;
    if (other_socket < 0)
        return true;
    createdClient = server.createClient(other_socket);
    this->server.getPollManager().addPollable(createdClient);
    this->server.onClientConnect(createdClient);
    return true;
}

ServerUDPPollable::ServerUDPPollable(Server &server, int fd) :
    Pollable(fd, server.getPollManager()), server(server)
{
    return;
}

short ServerUDPPollable::getFlags() const
{
    return POLLIN;
}

bool ServerUDPPollable::receiveEvent(short revent)
{
    (void) revent;
    return true;
}
