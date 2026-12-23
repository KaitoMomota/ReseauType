#ifndef RCONEXECUTOR_HPP_
    #define RCONEXECUTOR_HPP_

    #include <network/server/Server.hpp>
    #include <network/packets/listener/PacketExecutor.hpp>
    #include <network/packets/impl/RCONRequest.hpp>
    #include <network/packets/impl/RCONResponse.hpp>
    #include <string>

class RconExecutor : public PacketExecutorImplServer<RCONRequest, ServerClient> {
    public:
        RconExecutor(const std::string &key) : key(key) {}

    private:
        bool execute(Server &server, std::shared_ptr<ServerClient> client,
            std::shared_ptr<RCONRequest> packet) {
            std::shared_ptr<RCONResponse> rsp = std::make_shared<RCONResponse>();

            if (key.empty() || packet->getSpecifiedKey() != key) {
                client->sendPacket(rsp);
                return true;
            }
            rsp->clearResponses();
            switch (packet->getRequestType()) {
                case RCONRequest::LIST:
                    list(server, client, rsp);
                    break;
                case RCONRequest::KICK:
                    kick(server, packet->getTarget(), rsp);
                    break;
                default:
                    rsp->addResponse("This command is not available on the echo server.");
                    break;
            }
            client->sendPacket(rsp);
            return true;
        }

        void list(Server &server, std::shared_ptr<ServerClient> self,
            std::shared_ptr<RCONResponse> rsp) {
            rsp->addResponse("Connected clients:");
            for (std::shared_ptr<IPollable> &p : server.getPollManager().getPool()) {
                std::shared_ptr<ServerClient> c = std::dynamic_pointer_cast<ServerClient>(p);
                if (!c)
                    continue;
                rsp->addResponse("- " + std::to_string(c->getFileDescriptor())
                    + (c == self ? " (you)" : ""));
            }
        }

        void kick(Server &server, const std::string &target,
            std::shared_ptr<RCONResponse> rsp) {
            for (std::shared_ptr<IPollable> &p : server.getPollManager().getPool()) {
                std::shared_ptr<ServerClient> c = std::dynamic_pointer_cast<ServerClient>(p);
                if (c && std::to_string(c->getFileDescriptor()) == target) {
                    server.disconnectClient(c);
                    rsp->addResponse("Kicked client " + target + ".");
                    return;
                }
            }
            rsp->addResponse("No such client: " + target + ".");
        }

        int getPacketId() const {
            return PacketId::RCON_REQUEST;
        }

        std::string key;
};

#endif /* !RCONEXECUTOR_HPP_ */
