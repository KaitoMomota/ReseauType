#include "PacketManager.hpp"

void PacketManager::registerPackets()
{
}

std::optional<std::unique_ptr<Packet>> PacketManager::getPacketById(uint8_t id) const
{
    for (const std::unique_ptr<Packet> &packet : this->packets) {
        if (packet->getId() == id)
            return packet->clone();
    }
    return std::nullopt;
}

bool PacketManager::hasPacketById(uint8_t id) const
{
    for (const std::unique_ptr<Packet> &packet : this->packets) {
        if (packet->getId() == id)
            return true;
    }
    return false;
}
