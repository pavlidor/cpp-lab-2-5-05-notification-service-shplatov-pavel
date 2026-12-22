#include "email_channel.h"
#include "lesson_relocation_notification.h"
#include "notification_service.h"
#include "sms_channel.h"

#include <cassert>
#include <stdexcept>
#include <string>

void TestFormat()
{
    LessonRelocationNotification notification;
    const std::string text = notification.Format();
    assert(text.find("Перенос пары") != std::string::npos);
    assert(text.find("аудиторию 304") != std::string::npos);
}

void TestDeliveryErrors()
{
    User user;
    user.name = "Test";
    user.email = std::nullopt;
    user.phone = std::nullopt;

    EmailChannel email;
    bool thrown = false;
    try
    {
        email.Send(user, "msg");
    }
    catch (const NotificationDeliveryError&)
    {
        thrown = true;
    }
    assert(thrown);

    SmsChannel sms;
    thrown = false;
    try
    {
        sms.Send(user, "msg");
    }
    catch (const NotificationDeliveryError&)
    {
        thrown = true;
    }
    assert(thrown);
}

void TestServiceBroadcast()
{
    NotificationService service;
    service.RegisterChannel(std::make_unique<EmailChannel>());
    service.RegisterChannel(std::make_unique<SmsChannel>());

    User user;
    user.name = "Test";
    user.email = "test@example.com";
    user.phone = std::nullopt;
    user.allowedChannels = {ChannelId::Email, ChannelId::Sms};

    std::vector<User> users = {user};
    LessonRelocationNotification notification;
    service.Broadcast(users, notification);
}

int main()
{
    TestFormat();
    TestDeliveryErrors();
    TestServiceBroadcast();
    return 0;
}
