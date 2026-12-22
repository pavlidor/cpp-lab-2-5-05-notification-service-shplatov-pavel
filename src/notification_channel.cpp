#include "notification_channel.h"

NotificationDeliveryError::NotificationDeliveryError(const std::string& message)
    : std::runtime_error(message)
{
}
