#pragma once
#include "ILogger.h"
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <fstream>
#include <memory>
#include <string>

class ConsoleLogger final : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_;
public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter = nullptr);
    void log(const LogEvent& event) override;
    void logRaw(const std::string& formattedMessage) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};

class FileLogger final : public ILogger {
private:
    std::ofstream file_;
    std::string filePath_;
    std::shared_ptr<ILogFormatter> formatter_;
public:
    explicit FileLogger(const std::string& filePath, std::shared_ptr<ILogFormatter> formatter = nullptr);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;
    FileLogger(FileLogger&&) = delete;
    FileLogger& operator=(FileLogger&&) = delete;

    void log(const LogEvent& event) override;
    void logRaw(const std::string& formattedMessage) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};

class NullLogger final : public ILogger {
public:
    void log(const LogEvent&) override {}
    void logRaw(const std::string&) override {}
    void setFormatter(std::shared_ptr<ILogFormatter>) override {}
    bool isNull() const override { return true; }
};