#include "notification.h"

std::string Notification::Format() const
{
    return "=== " + GetTitle() + " ===\n" + FormatBody();
}
