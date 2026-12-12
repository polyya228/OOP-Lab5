#pragma once
#include "ILogFormatter.h"
#include "LogEvent.h"
#include <string>
#include <memory>

class TextFormatter final : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter final : public ILogFormatter {
private:
    static std::string escapeJson(const std::string& str);
public:
    std::string format(const LogEvent& event) const override;
};

class CsvFormatter final : public ILogFormatter {
private:
    static std::string sanitizeCsv(const std::string& str);
public:
    std::string format(const LogEvent& event) const override;
};

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);