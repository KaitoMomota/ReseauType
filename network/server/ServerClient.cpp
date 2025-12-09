#include <network/logger/Logger.hpp>
#include <network/server/ServerClient.hpp>
#include <unistd.h>
#include <poll.h>

ServerClient::ServerClient(int fd, PollManager &pm) : Pollable(fd), pm(pm)
{
    return;
}

short ServerClient::getFlags() const
{
    short flags = POLLIN;

    if (this->shouldWrite())
        flags |= POLLOUT;
    std::cout << "POLLOUT ?! " << (flags & POLLOUT) << " because (" << this->shouldWrite() << ")" << std::endl;
    return flags;
}

bool ServerClient::receiveEvent(short event)
{
    if ((event & POLLIN) != 0) {
        if (!this->getPacketReader().readPacket())
            return false;
        std::queue<std::shared_ptr<Packet>> &upcomingPackets =
            this->getPacketReader().getReceivedPackets();
        while (!upcomingPackets.empty()) {
            toProcess.push(upcomingPackets.front());
            upcomingPackets.pop();
        }
    }
    if (shouldWrite() && (event & POLLOUT) != 0) {
        this->getPacketSender().writePackets();
        return true;
    }
    return true;
}

void ServerClient::sendPacket(std::shared_ptr<Packet> &p)
{
    this->getPacketSender().sendPacket(p);
    this->pm.updateFlags(this->getFileDescriptor(), this->getFlags());
}

std::queue<std::shared_ptr<Packet>> &ServerClient::getReceivedPackets()
{
    return this->toProcess;
}

bool ServerClient::shouldWrite() const
{
    return !this->getPacketSender().getPackets().empty();
}
