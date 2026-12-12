#include "Loggers.h"
#include <iostream>
#include <stdexcept>

using namespace std;

ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(std::move(formatter)) {}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

void ConsoleLogger::log(const LogEvent& event) {
    if (formatter_) {
        cout << formatter_->format(event) << "\n";
    }
    else {
        cout << event << "\n";
    }
}

FileLogger::FileLogger(const std::string& filePath, std::shared_ptr<ILogFormatter> formatter)
    : filePath_(filePath), formatter_(std::move(formatter)) {
    file_.open(filePath_, std::ios::out | std::ios::app);
    if (!file_.is_open()) {
        throw std::runtime_error("Не удалось открыть файл лога: " + filePath_);
    }
    if (file_.tellp() == 0) {
        file_ << "\xEF\xBB\xBF";
    }
}

FileLogger::~FileLogger() {
    if (file_.is_open()) {
        file_.flush();
        file_.close();
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    formatter_ = std::move(formatter);
}

void FileLogger::log(const LogEvent& event) {
    if (!file_.is_open()) {
        throw std::runtime_error("Файл лога закрыт: " + filePath_);
    }
    if (formatter_) {
        file_ << formatter_->format(event) << "\n";
    }
    else {
        file_ << event << "\n";
    }
    file_.flush();
    if (!file_.good()) {
        throw std::runtime_error("Ошибка записи в файл лога: " + filePath_);
    }
}

void ConsoleLogger::logRaw(const std::string& formattedMessage) {
    std::cout << formattedMessage << "\n";
}

void FileLogger::logRaw(const std::string& formattedMessage) {
    if (!file_.is_open()) {
        throw std::runtime_error("Файл лога закрыт: " + filePath_);
    }
    file_ << formattedMessage << "\n";
    file_.flush();
    if (!file_.good()) {
        throw std::runtime_error("Ошибка записи в файл лога: " + filePath_);
    }
}