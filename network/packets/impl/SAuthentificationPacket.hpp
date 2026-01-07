#ifndef SAUTHENTIFICATIONPACKET_HPP_
    #define SAUTHENTIFICATIONPACKET_HPP_

    #include <network/packets/Packet.hpp>
    #include <atomic>

class SAuthentificationPacket : public Packet {
public:

    SAuthentificationPacket(uint32_t uuid=0) : Packet(PacketId::S_AUTHENTICATION_PACKET) {
        this->uuid = uuid;
    }

    void serialize() {
        this->write(uuid);
    }

    void unserialize() {
        this->uuid = this->read(this->uuid);
    }

    enum PacketMode getMode() const {
        return PacketMode::TCP;
    }

    std::shared_ptr<Packet> clone() const {
        return make_copy(SAuthentificationPacket);
    }

    const std::string getName() {
        return "SAuthentificationPacket";
    }

    void setUUID(uint32_t uuid) {
        this->uuid = uuid;
    }

    uint32_t getUUID() const {
        return this->uuid;
    }

    PacketDisplay display() const {
        return {"UUID", this->uuid};
    }

private:
    uint32_t uuid;
};

#endif /* !SAUTHENTIFICATIONPACKET_HPP_ */
