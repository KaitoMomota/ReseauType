#include "PacketManager.hpp"
#include "impl/SAuthentificationPacket.hpp"
#include "impl/CAuthentificationPacket.hpp"
#include "impl/AuthentifiedPacket.hpp"
#include "impl/RCONRequest.hpp"
#include "impl/RCONResponse.hpp"

void PacketManager::registerPackets()
{
    this->packets.push_back(std::make_shared<SAuthentificationPacket>());
    this->packets.push_back(std::make_shared<CAuthentificationPacket>());
    this->packets.push_back(std::make_shared<AuthentifiedPacket>());
    this->packets.push_back(std::make_shared<RCONRequest>());
    this->packets.push_back(std::make_shared<RCONResponse>());
}

void PacketManager::registerPacket(std::shared_ptr<Packet> packet)
{
    this->packets.push_back(packet);
}

std::shared_ptr<Packet> PacketManager::createPacketById(uint8_t id, Packet::PacketMode mode) const
{
    for (const std::shared_ptr<Packet> &packet : this->packets) {
        if (packet->getId() == id && packet->getMode() == mode)
            return packet->clone();
    }
    return nullptr;
}

bool PacketManager::hasPacketById(uint8_t id) const
{
    for (const std::shared_ptr<Packet> &packet : this->packets) {
        if (packet->getId() == id)
            return true;
    }
    return false;
}
