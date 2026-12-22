#include "deadline_reminder_notification.h"

std::string DeadlineReminderNotification::GetTitle() const
{
    return "Напоминание";
}

std::string DeadlineReminderNotification::FormatBody() const
{
    return "Напоминание о сроке сдачи лабораторной №5";
}
