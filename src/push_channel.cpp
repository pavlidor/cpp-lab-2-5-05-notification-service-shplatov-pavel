
#include "push_channel.h"

#include <iostream>

ChannelId PushChannel::Id() const
{
    return ChannelId::Push;
}

bool PushChannel::Send(const User& user, const std::string& msg) const
{
    std::cout << "Push " << user.name << " доставлен: " << msg << "\n";
    return true;
}
