#pragma once
#include <memory>
#include <string>

class GameFacade;

class Handler {
protected:
    std::shared_ptr<Handler> next_;
    GameFacade& facade_;

    std::string passToNext(const std::string& cmd) const {
        if (next_) {
            return next_->handle(cmd);
        }
        return "Ошибка. Неизвестная команда. Введите 'help' для списка доступных команд.";
    }

public:
    explicit Handler(GameFacade& facade) : facade_(facade) {}
    virtual ~Handler() = default;

    std::shared_ptr<Handler> setNext(std::shared_ptr<Handler> next) {
        next_ = std::move(next);
        return next_;
    }

    virtual std::string handle(const std::string& cmd) = 0;
};

class SaveHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class LoadHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class HelpHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class CreateHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class MoveHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class AttackHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class CollectHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class HealHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class BuildHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class ResearchHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class DistributeHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class ProduceHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class StatsHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class SetLoggerHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};

class SetFormatHandler : public Handler {
public:
    using Handler::Handler;
    std::string handle(const std::string& cmd) override;
};