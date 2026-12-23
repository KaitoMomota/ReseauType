#ifndef MESSAGEPACKET_HPP_
    #define MESSAGEPACKET_HPP_

    #include <network/packets/Packet.hpp>

enum ExamplePacketId {
    MESSAGE_PACKET = PacketId::USER_PACKET,
};

class MessagePacket : public Packet {
    public:
        MessagePacket(std::string message="") :
            Packet(ExamplePacketId::MESSAGE_PACKET), message(message) {}

        enum PacketMode getMode() const {
            return PacketMode::TCP;
        }

        void serialize() {
            this->write(message);
        }

        void unserialize() {
            this->read(message);
        }

        const std::string getName() {
            return "MessagePacket";
        }

        PacketDisplay display() const {
            return {"Message", this->message};
        }

        std::shared_ptr<Packet> clone() const {
            return make_copy(MessagePacket);
        }

        const std::string &getMessage() const {
            return message;
        }

    private:
        std::string message;
};

#endif /* !MESSAGEPACKET_HPP_ */
