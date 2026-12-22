#pragma once

#include "notification.h"

class DeadlineReminderNotification final : public Notification
{
protected:
    [[nodiscard]] std::string GetTitle() const override;
    [[nodiscard]] std::string FormatBody() const override;
};
