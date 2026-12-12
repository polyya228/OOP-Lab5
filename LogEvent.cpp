#include "LogEvent.h"
#include <chrono>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <stdexcept>

LogEvent::LogEvent(LogLevel lvl, const std::string& src, const std::string& msg, const std::string& ts)
    : timestamp(ts), level(lvl), source(src), message(msg) {}

std::string LogEvent::getCurrentTimestamp() {
    auto now = std::chrono::system_clock::now();
    std::time_t now_c = std::chrono::system_clock::to_time_t(now);
    std::tm tm_buf{};
#ifdef _WIN32
    localtime_s(&tm_buf, &now_c);
#else
    localtime_r(&now_c, &tm_buf);
#endif
    std::ostringstream oss;
    oss << std::put_time(&tm_buf, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

std::string LogEvent::levelToString(LogLevel lvl) {
    switch (lvl) {
    case LogLevel::INFO: return "INFO";
    case LogLevel::WARNING: return "WARNING";
    case LogLevel::ERROR: return "ERROR";
    case LogLevel::ALERT: return "ALERT";
    }
    return "INFO";
}

LogLevel LogEvent::stringToLevel(const std::string& str) {
    if (str == "INFO") return LogLevel::INFO;
    if (str == "WARNING") return LogLevel::WARNING;
    if (str == "ERROR") return LogLevel::ERROR;
    if (str == "ALERT") return LogLevel::ALERT;
    throw std::invalid_argument("Неизвестный уровень логирования: " + str);
}

bool LogEvent::parse(const std::string& raw, LogEvent& outEvent) {
    if (raw.empty() || raw[0] != '[') return false;

    size_t tsEnd = raw.find(']');
    if (tsEnd == std::string::npos) return false;
    std::string ts = raw.substr(1, tsEnd - 1);

    size_t lvlStart = raw.find('[', tsEnd + 1);
    size_t lvlEnd = raw.find(']', lvlStart + 1);
    if (lvlStart == std::string::npos || lvlEnd == std::string::npos) return false;
    std::string lvlStr = raw.substr(lvlStart + 1, lvlEnd - lvlStart - 1);

    size_t srcStart = raw.find('[', lvlEnd + 1);
    size_t srcEnd = raw.find(']', srcStart + 1);
    if (srcStart == std::string::npos || srcEnd == std::string::npos) return false;
    std::string src = raw.substr(srcStart + 1, srcEnd - srcStart - 1);

    std::string msg = (srcEnd + 2 <= raw.size()) ? raw.substr(srcEnd + 2) : "";

    try {
        LogLevel lvl = stringToLevel(lvlStr);
        outEvent = LogEvent(lvl, src, msg, ts);
        return true;
    }
    catch (...) {
        return false;
    }
}

std::ostream& operator<<(std::ostream& os, const LogEvent& event) {
    os << "[" << event.timestamp << "] [" << LogEvent::levelToString(event.level)
        << "] [" << event.source << "] " << event.message;
    return os;
}