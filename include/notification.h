#pragma once

#include <string>

class Notification
{
public:
    virtual ~Notification() = default;

    [[nodiscard]] std::string Format() const;
protected:
    [[nodiscard]] virtual std::string GetTitle() const = 0;
    [[nodiscard]] virtual std::string FormatBody() const = 0;
};
