#pragma once

#include "notification.h"

class LessonRelocationNotification final : public Notification
{
protected:
    [[nodiscard]] std::string GetTitle() const override;
    [[nodiscard]] std::string FormatBody() const override;
};
