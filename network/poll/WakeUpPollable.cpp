#include "WakeUpPollable.hpp"
#include <network/logger/Logger.hpp>

WakeUpPollable::WakeUpPollable(PollManager &pm, int fd) : Pollable(fd, pm)
{
    return;
}

short WakeUpPollable::getFlags() const
{
    return POLLIN;
}

bool WakeUpPollable::receiveEvent(short revent)
{
    uint64_t value;

    if (read(this->getFileDescriptor(), &value, sizeof(value)) == -1)
        LOG_ERR("Could not read the wake up event");
    (void) revent;
    return true;
}
