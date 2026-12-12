#pragma once
#include <string>

class LogEvent;

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
};