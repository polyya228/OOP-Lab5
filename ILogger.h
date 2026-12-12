#pragma once
#include <string>
#include <memory>

class LogEvent;
class ILogFormatter;

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void logRaw(const std::string& formattedMessage) { (void)formattedMessage; }
    virtual void setFormatter(std::shared_ptr<ILogFormatter> formatter) = 0;
    virtual bool isNull() const { return false; }
};