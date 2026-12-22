#include "deadline_reminder_notification.h"
#include "email_channel.h"
#include "lesson_relocation_notification.h"
#include "notification_service.h"
#include "push_channel.h"
#include "sms_channel.h"

#include <iostream>

int main()
{
    NotificationService service;
    service.RegisterChannel(std::make_unique<EmailChannel>());
    service.RegisterChannel(std::make_unique<SmsChannel>());

    User anna;
    anna.id = 1;
    anna.name = "Анне";
    anna.email = "anna@example.com";
    anna.phone = std::nullopt;
    anna.allowedChannels = {ChannelId::Email, ChannelId::Sms};

    User boris;
    boris.id = 2;
    boris.name = "Борису";
    boris.email = "boris@example.com";
    boris.phone = "+79991234567";
    boris.allowedChannels = {ChannelId::Sms, ChannelId::Push};

    std::vector<User> users = {anna, boris};

    LessonRelocationNotification lesson;
    service.Broadcast(users, lesson);

    return 0;
}
