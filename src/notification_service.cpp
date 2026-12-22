#include "notification_service.h"

#include <iostream>

void NotificationService::RegisterChannel(std::unique_ptr<NotificationChannel> channel)
{
    m_channels.push_back(std::move(channel));
}

void NotificationService::Broadcast(const std::vector<User>& users, const Notification& notification) const
{
    const std::string msg = notification.Format();

    for (const User& user : users)
    {
        for (const auto& channel : m_channels)
        {
            const ChannelId id = channel->Id();
            bool allowed = false;
            for (ChannelId c : user.allowedChannels)
            {
                if (c == id)
                {
                    allowed = true;
                    break;
                }
            }

            if (!allowed)
            {
                std::cout << ChannelName(id) << " " << user.name << " пропущен\n";
                continue;
            }

            try
            {
                channel->Send(user, msg);
            }
            catch (const NotificationDeliveryError&)
            {
                std::cout << ChannelName(id) << " " << user.name << " завершился ошибкой\n";
            }
        }
    }
}

std::string NotificationService::ChannelName(ChannelId id)
{
    switch (id)
    {
        case ChannelId::Email: return "Email";
        case ChannelId::Sms: return "SMS";
        case ChannelId::Push: return "Push";
    }
    return "";
}
