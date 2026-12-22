#include "email_channel.h"

#include <iostream>

ChannelId EmailChannel::Id() const
{
    return ChannelId::Email;
}

bool EmailChannel::Send(const User& user, const std::string& msg) const
{
    if (!user.email.has_value() || user.email->empty())
    {
        throw NotificationDeliveryError("Email отсутствует");
    }

    std::cout << "Email " << user.name << " доставлен: " << msg << "\n";
    return true;
}
