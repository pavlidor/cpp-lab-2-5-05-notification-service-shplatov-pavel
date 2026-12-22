#pragma once

#include "notification_channel.h"

class PushChannel final : public NotificationChannel
{
public:
    [[nodiscard]] ChannelId Id() const override;
    bool Send(const User& user, const std::string& msg) const override;
};
