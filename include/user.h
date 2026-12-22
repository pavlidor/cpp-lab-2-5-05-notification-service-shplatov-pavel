#pragma once

#include "channel_id.h"

#include <optional>
#include <string>
#include <vector>

struct User
{
    int id = 0;
    std::string name;
    std::optional<std::string> email;
    std::optional<std::string> phone;
    std::vector<ChannelId> allowedChannels;
};
