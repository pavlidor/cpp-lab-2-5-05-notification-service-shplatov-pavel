#pragma once

#include "channel_id.h"
#include "user.h"

#include <stdexcept>
#include <string>

class NotificationDeliveryError : public std::runtime_error
{
public:
    explicit NotificationDeliveryError(const std::string& message);
};

class NotificationChannel
{
public:
    virtual ~NotificationChannel() = default;
    [[nodiscard]] virtual ChannelId Id() const = 0;
    virtual bool Send(const User& user, const std::string& msg) const = 0;
};
