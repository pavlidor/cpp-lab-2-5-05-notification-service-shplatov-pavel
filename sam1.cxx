#include <iostream>
#include <string>
#include <vector>

using namespace std;

enum class ChannelId
{
    Email,
    Sms,
    Push
};

struct User
{
    int id;
    string name;
    string email;
    string phone;
    vector<ChannelId> allowedChannels;
};

class Notification
{
public:
    virtual ~Notification() {}

    string Format() const
    {
        return FormatBody();
    }

protected:
    virtual string FormatBody() const = 0;
};

class LessonRelocationNotification : public Notification
{
protected:
    string FormatBody() const override
    {
        return "Перенос пары в аудиторию 304";
    }
};

class NotificationChannel
{
public:
    virtual ~NotificationChannel() {}

    virtual ChannelId Id() const = 0;
    virtual bool Send(const User& user, const string& msg) const = 0;
};

class EmailChannel : public NotificationChannel
{
public:
    ChannelId Id() const override
    {
        return ChannelId::Email;
    }

    bool Send(const User& user, const string& msg) const override
    {
        if (user.email == "")
        {
            return false;
        }
        cout << "Email " << user.name << " доставлен: " << msg << "\n";
        return true;
    }
};

class SmsChannel : public NotificationChannel
{
public:
    ChannelId Id() const override
    {
        return ChannelId::Sms;
    }

    bool Send(const User& user, const string& msg) const override
    {
        if (user.phone == "")
        {
            return false;
        }
        cout << "SMS " << user.name << " доставлен: " << msg << "\n";
        return true;
    }
};

class NotificationService
{
private:
    vector<NotificationChannel*> m_channels;

public:
    ~NotificationService()
    {
        for (size_t i = 0; i < m_channels.size(); ++i)
        {
            delete m_channels[i];
        }
    }

    void RegisterChannel(NotificationChannel* channel)
    {
        m_channels.push_back(channel);
    }

    void Broadcast(const vector<User>& users, const Notification& notification) const
    {
        const string message = notification.Format();

        for (size_t i = 0; i < users.size(); ++i)
        {
            const User& user = users[i];

            for (size_t j = 0; j < m_channels.size(); ++j)
            {
                NotificationChannel* channel = m_channels[j];

                bool isAllowed = false;
                for (size_t k = 0; k < user.allowedChannels.size(); ++k)
                {
                    if (user.allowedChannels[k] == channel->Id())
                    {
                        isAllowed = true;
                        break;
                    }
                }

                if (!isAllowed)
                {
                    string chName = (channel->Id() == ChannelId::Email) ? "Email" : "SMS";
                    cout << chName << " " << user.name << " пропущен\n";
                    continue;
                }

                bool success = channel->Send(user, message);

                if (!success)
                {
                    string chName = (channel->Id() == ChannelId::Email) ? "Email" : "SMS";
                    cout << chName << " " << user.name << " завершился ошибкой\n";
                }
            }
        }
    }
};

int main()
{
    NotificationService service;

    service.RegisterChannel(new EmailChannel());
    service.RegisterChannel(new SmsChannel());

    vector<User> users;

    User anna;
    anna.id = 1;
    anna.name = "Анне";
    anna.email = "anna@example.com";
    anna.phone = "";
    anna.allowedChannels.push_back(ChannelId::Email);
    anna.allowedChannels.push_back(ChannelId::Sms);

    User boris;
    boris.id = 2;
    boris.name = "Борису";
    boris.email = "boris@example.com";
    boris.phone = "+79991234567";
    boris.allowedChannels.push_back(ChannelId::Sms);
    boris.allowedChannels.push_back(ChannelId::Push);

    users.push_back(anna);
    users.push_back(boris);

    LessonRelocationNotification notification;

    service.Broadcast(users, notification);

    return 0;
}

