#include <network/server/Server.hpp>
#include <network/packets/listener/PacketExecutor.hpp>
#include <network/packets/PacketManager.hpp>
#include "MessagePacket.hpp"
#include "RconExecutor.hpp"
#include <iostream>
#include <cstdlib>

class EchoServer : public Server {
    public:
        EchoServer(int port) : Server(port) {}

        std::shared_ptr<IPollable> createClient(int fd) {
            return std::make_shared<ServerClient>(fd, *this);
        }

        void onClientConnect(std::shared_ptr<IPollable> client) {
            std::cout << "Client " << client->getFileDescriptor() << " connected" << std::endl;
        }

        void onClientDisconnect(std::shared_ptr<IPollable> client) {
            std::cout << "Client " << client->getFileDescriptor() << " disconnected" << std::endl;
        }
};

class EchoExecutor : public PacketExecutorImplServer<MessagePacket, ServerClient> {
    bool execute(Server &server, std::shared_ptr<ServerClient> client,
        std::shared_ptr<MessagePacket> packet) {
        (void) server;
        std::cout << "Client " << client->getFileDescriptor() << " says: "
            << packet->getMessage() << std::endl;
        client->sendPacket(create_packet(MessagePacket, packet->getMessage()));
        return true;
    }

    int getPacketId() const {
        return ExamplePacketId::MESSAGE_PACKET;
    }
};

int main(int argc, char **argv)
{
    if (argc != 2 && argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <port> [rcon key]" << std::endl;
        return 1;
    }
    PacketManager::getInstance().registerPacket(std::make_shared<MessagePacket>());
    EchoServer server(std::atoi(argv[1]));
    server.getPacketListener().addExecutor(std::make_unique<EchoExecutor>());
    server.getPacketListener().addExecutor(std::make_unique<RconExecutor>(argc == 3 ? argv[2] : ""));
    if (!server.up()) {
        std::cerr << "Could not start the server on port " << argv[1] << std::endl;
        return 1;
    }
    std::cout << "Listening on port " << argv[1] << std::endl;
    while (server.isUp())
        server.loop();
    return 0;
}
