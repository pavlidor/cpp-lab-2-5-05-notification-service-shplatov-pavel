#pragma once

#include "notification.h"
#include "notification_channel.h"
#include "user.h"

#include <memory>
#include <string>
#include <vector>

class NotificationService
{
public:
    void RegisterChannel(std::unique_ptr<NotificationChannel> channel);
    void Broadcast(const std::vector<User>& users, const Notification& notification) const;

private:
    static std::string ChannelName(ChannelId id);
    std::vector<std::unique_ptr<NotificationChannel>> m_channels;
};
