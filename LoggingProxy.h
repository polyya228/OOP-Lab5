#pragma once
#include "ILogger.h"
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <memory>
#include <string>

class LoggingProxy final : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    LoggingProxy(std::unique_ptr<ILogger> logger,
        std::shared_ptr<ILogFormatter> formatter);

    void log(const LogEvent& event) override;
    void setLogger(std::unique_ptr<ILogger> logger);
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;

    void setLoggerFromString(const std::string& type, const std::string& filePath = "");
    void setFormatterFromString(const std::string& formatName);
};