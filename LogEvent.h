#pragma once
#include <string>
#include <ostream>

enum class LogLevel {
    INFO,
    WARNING,
    ERROR,
    ALERT
};

class LogEvent {
public:
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel lvl, const std::string& src, const std::string& msg,
        const std::string& ts = getCurrentTimestamp());

    static std::string getCurrentTimestamp();
    static std::string levelToString(LogLevel lvl);
    static LogLevel stringToLevel(const std::string& str);
    static bool parse(const std::string& raw, LogEvent& outEvent);

    friend std::ostream& operator<<(std::ostream& os, const LogEvent& event);
};