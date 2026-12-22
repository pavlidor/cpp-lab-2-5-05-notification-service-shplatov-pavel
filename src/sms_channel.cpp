#include "sms_channel.h"

#include <iostream>

ChannelId SmsChannel::Id() const
{
    return ChannelId::Sms;
}

bool SmsChannel::Send(const User& user, const std::string& msg) const
{
    if (!user.phone.has_value() || user.phone->empty())
    {
        throw NotificationDeliveryError("Телефон отсутствует");
    }

    std::cout << "SMS " << user.name << " доставлен: " << msg << "\n";
    return true;
}
