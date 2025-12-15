#include <network/poll/PollManager.hpp>
#include <network/server/Server.hpp>
#include <network/poll/IPollable.hpp>
#include <network/logger/Logger.hpp>
#include <iostream>
#include "PollManager.hpp"

void PollManager::addPollable(std::shared_ptr<IPollable> pollable)
{
    struct pollfd pollDescriptor = {
        .fd = pollable->getFileDescriptor(),
        .events = pollable->getFlags(),
        .revents = 0
    };

    pollables.push_back(std::move(pollable));
    pollFds.push_back(pollDescriptor);
}

std::shared_ptr<IPollable> PollManager::removePollable(int fileDescriptor)
{
    int pollableIndex = 0;
    int fdIndex = 0;
    std::shared_ptr<IPollable> toReturn = nullptr;

    for (std::shared_ptr<IPollable> &pollable : this->pollables) {
        if (pollable->getFileDescriptor() == fileDescriptor)
            break;
        pollableIndex++;
    }
    for (struct pollfd m : this->pollFds) {
        if (m.fd == fileDescriptor)
            break;
        fdIndex++;
    }
    toReturn = this->pollables[(std::size_t) pollableIndex];
    this->pollFds.erase(this->pollFds.begin() + fdIndex);
    this->pollables.erase(this->pollables.begin() + pollableIndex);
    close(fileDescriptor);
    return toReturn;
}

std::vector<std::shared_ptr<IPollable>> PollManager::removePollables(std::vector<int> fileDescriptors)
{
    std::vector<std::shared_ptr<IPollable>> pollables;

    for (int fileDescriptor : fileDescriptors)
        pollables.push_back(this->removePollable(fileDescriptor));
    return pollables;
}

void PollManager::updateFlags(int fileDescriptor, short newFlags)
{
    struct pollfd pollDescriptor = {
        .fd = fileDescriptor,
        .events = newFlags,
        .revents = 0
    };

    for (std::size_t i = 0; i < this->pollFds.size(); i++) {
        if (this->pollFds[i].fd == fileDescriptor)
            this->pollFds[i] = pollDescriptor;
    }
}

std::size_t PollManager::getConnectionCount() const
{
    return this->pollables.size();
}

std::vector<std::shared_ptr<IPollable>> &PollManager::getPool()
{
    return this->pollables;
}

std::shared_ptr<IPollable> PollManager::getPollableByAddress(sockaddr_in s)
{
    for (std::shared_ptr<IPollable> &p : this->getPool()) {
        std::optional<sockaddr_in> addr = p->getClientAddress();
        if (addr.has_value()) {
            if (addr.value().sin_addr.s_addr == s.sin_addr.s_addr &&
                addr.value().sin_port == s.sin_port) {
                return p;
            }
        }
    }
    return nullptr;
}

std::vector<std::shared_ptr<IPollable>> PollManager::pollSockets(int timeout)
{
    std::size_t socketSize = this->pollFds.size();
    LOG("Connected client size: " << this->pollFds.size());
    int rc = poll(this->pollFds.data(), socketSize, timeout);
    std::vector<int> toDelete;

    if (rc < 0)
        return {};
    for (std::size_t i = 0; i < socketSize; i++) {
        if (this->pollFds[i].revents == 0)
            continue;
        if ((this->pollFds[i].revents & POLLHUP) != 0) {
            toDelete.push_back(this->pollFds[i].fd);
            continue;
        }
        if(!this->pollables[i]->receiveEvent(this->pollFds[i].revents))
            toDelete.push_back(this->pollFds[i].fd);
        this->pollFds[i].events = this->pollables[i]->getFlags();
        this->pollFds[i].revents = 0;
    }
    return this->removePollables(toDelete);
}

void PollManager::clear()
{
    for (struct pollfd &fd : this->pollFds)
        close(fd.fd);
    this->pollFds.clear();
    this->pollables.clear();
}
