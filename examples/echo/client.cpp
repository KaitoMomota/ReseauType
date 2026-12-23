#include <network/client/Client.hpp>
#include <network/packets/listener/PacketExecutor.hpp>
#include <network/packets/PacketManager.hpp>
#include "MessagePacket.hpp"
#include <iostream>
#include <cstdlib>

class ReplyExecutor : public PacketExecutorImplClient<MessagePacket, ClientPollable> {
    public:
        ReplyExecutor(bool &replied) : replied(replied) {}

    private:
        bool execute(Client &client, std::shared_ptr<ClientPollable> con,
            std::shared_ptr<MessagePacket> packet) {
            (void) client;
            (void) con;
            std::cout << "Server replied: " << packet->getMessage() << std::endl;
            replied = true;
            return true;
        }

        int getPacketId() const {
            return ExamplePacketId::MESSAGE_PACKET;
        }

        bool &replied;
};

int main(int argc, char **argv)
{
    if (argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <ip> <port> <message>" << std::endl;
        return 1;
    }
    PacketManager::getInstance().registerPacket(std::make_shared<MessagePacket>());
    bool replied = false;
    Client client(argv[1], std::atoi(argv[2]));
    client.getPacketListener().addExecutor(std::make_unique<ReplyExecutor>(replied));
    if (!client.connect()) {
        std::cerr << "Could not connect to " << argv[1] << ":" << argv[2] << std::endl;
        return 1;
    }
    client.sendPacket(create_packet(MessagePacket, argv[3]));
    while (client.isConnected() && !replied) {
        client.loop();
        client.executePackets();
    }
    client.disconnect();
    return replied ? 0 : 1;
}
