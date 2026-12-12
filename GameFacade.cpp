#include "GameFacade.h"
#include "GameMediator.h"
#include "Handler.h"
#include "Loggers.h" 
#include "Formatters.h"
#include "LogEvent.h"
#include "GameEngine.h"
#include "GameSaver.h"
#include "GameLoader.h"
#include <sstream>

using namespace std;

GameFacade::GameFacade(shared_ptr<GameMediator> mediator, shared_ptr<LoggingProxy> logger)
    : mediator_(move(mediator)), logger_(move(logger)) {
    if (!logger_) {
        logger_ = make_shared<LoggingProxy>(
            make_unique<ConsoleLogger>(),
            make_shared<TextFormatter>()
        );
    }
    if (mediator_) {
        mediator_->setLogger(logger_);
        engine_ = make_shared<GameEngine>(mediator_);
    }
    auto helpH = make_shared<HelpHandler>(*this);
    auto createH = make_shared<CreateHandler>(*this);
    auto moveH = make_shared<MoveHandler>(*this);
    auto attackH = make_shared<AttackHandler>(*this);
    auto collectH = make_shared<CollectHandler>(*this);
    auto healH = make_shared<HealHandler>(*this);
    auto buildH = make_shared<BuildHandler>(*this);
    auto researchH = make_shared<ResearchHandler>(*this);
    auto distributeH = make_shared<DistributeHandler>(*this);
    auto produceH = make_shared<ProduceHandler>(*this);
    auto statsH = make_shared<StatsHandler>(*this);
    auto setLoggerH = make_shared<SetLoggerHandler>(*this);
    auto setFormatH = make_shared<SetFormatHandler>(*this);
    auto saveH = make_shared<SaveHandler>(*this);
    auto loadH = make_shared<LoadHandler>(*this);

    helpH->setNext(createH)
        ->setNext(moveH)
        ->setNext(attackH)
        ->setNext(collectH)
        ->setNext(healH)
        ->setNext(buildH)
        ->setNext(researchH)
        ->setNext(distributeH)
        ->setNext(produceH)
        ->setNext(statsH)
        ->setNext(setLoggerH)
        ->setNext(setFormatH)
        ->setNext(saveH)
        ->setNext(loadH);

    chainHead_ = helpH;
}

string GameFacade::setLogger(const string& type, const string& filePath) {
    try {
        logger_->setLoggerFromString(type, filePath);
        return "Логгер переключён на: " + type + (filePath.empty() ? "" : " (" + filePath + ")");
    }
    catch (const std::exception& e) {
        return string("Ошибка. ") + e.what();
    }
}

string GameFacade::setLogFormat(const string& formatName) {
    try {
        logger_->setFormatterFromString(formatName);
        return "Формат логирования переключён на: " + formatName;
    }
    catch (const std::exception& e) {
        return string("Ошибка. ") + e.what();
    }
}

string GameFacade::processInput(const string& cmd) {
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "USER", "Команда пользователя: " + cmd));
    }
    if (!chainHead_) {
        if (logger_) {
            logger_->log(LogEvent(LogLevel::ERROR, "USER", "Цепочка обработчиков не инициализирована"));
        }
        return "Ошибка. Цепочка обработчиков не инициализирована.";
    }
    string result = chainHead_->handle(cmd);
    if (logger_ && result.rfind("Ошибка", 0) == 0) {
        logger_->log(LogEvent(LogLevel::WARNING, "USER", "Команда отклонена: " + result));
    }
    return result;
}

string GameFacade::createUnit(const string& type, int x, int y) {
    return mediator_->createUnit(type, x, y);
}

string GameFacade::moveUnit(int unitId, int x, int y) {
    return mediator_->moveUnit(unitId, x, y);
}

string GameFacade::attack(int attackerId, int targetId) {
    return mediator_->attack(attackerId, targetId);
}

string GameFacade::collectResource(int unitId, int resourceId) {
    return mediator_->collectResource(unitId, resourceId);
}

string GameFacade::heal(int healerId, int targetId) {
    return mediator_->heal(healerId, targetId);
}

string GameFacade::buildBuilding(const string& buildingType, int x, int y) {
    return mediator_->buildBuilding(buildingType, x, y);
}

string GameFacade::research(const string& techId) {
    return mediator_->research(techId);
}

string GameFacade::distributeResources(const string& resourceName, const string& buildingTarget, int amount) {
    return mediator_->distributeResources(resourceName, buildingTarget, amount);
}

string GameFacade::produceUnit(const string& unitType, int buildingId) {
    return mediator_->produceUnit(unitType, buildingId);
}

string GameFacade::getStats(const string& filter) const {
    return mediator_->getStats(filter);
}

string GameFacade::saveGame(const string& filename) {
    if (!engine_) {
        return "Ошибка. Игровой движок не инициализирован.";
    }
    try {
        GameSaver::save(*engine_, filename);
        if (logger_) {
            logger_->log(LogEvent(LogLevel::INFO, "SAVE", "Игра успешно сохранена в файл: " + filename));
        }
        return "Игра сохранена в файл '" + filename + "'.";
    }
    catch (const std::exception& e) {
        if (logger_) {
            logger_->log(LogEvent(LogLevel::ERROR, "SAVE", string("Ошибка сохранения: ") + e.what()));
        }
        return string("Ошибка. ") + e.what();
    }
}

string GameFacade::loadGame(const string& filename) {
    if (!engine_) {
        return "Ошибка. Игровой движок не инициализирован.";
    }
    try {
        GameMemento memento = GameLoader::load(filename);
        engine_->restore(memento);
        if (logger_) {
            mediator_->setLogger(logger_);
            logger_->log(LogEvent(LogLevel::INFO, "LOAD", "Игра успешно загружена из файла: " + filename));
        }
        return "Игра загружена из файла '" + filename + "'.";
    }
    catch (const std::exception& e) {
        if (logger_) {
            logger_->log(LogEvent(LogLevel::ERROR, "LOAD", string("Ошибка загрузки: ") + e.what()));
        }
        return string("Ошибка. ") + e.what();
    }
}

string GameFacade::getHelp() const {
    ostringstream out;
    out << "ДОСТУПНЫЕ КОМАНДЫ\n"
        << "  create unit <type> at <x>,<y> (типы: infantry, archer, mage, flying)\n"
        << "  move unit <id> to <x>,<y>\n"
        << "  attack unit <id> target <id>\n"
        << "  collect unit <id> from <resourceId>\n"
        << "  heal unit <id> target <id>\n"
        << "  build <buildingType> at <x>,<y> (типы: barracks, magetower, aviary)\n"
        << "  research <technologyId> (например: attack_upgrade)\n"
        << "  distribute <resource> to <building> <amount>\n"
        << "  produce <unitType> in <buildingId>\n"
        << "  stats [units|buildings|resources]\n"
        << "  set_logger <console|file <path>|null>\n"
        << "  set_format <text|json|csv>\n"
        << "  save <filename>\n"
        << "  load <filename>\n"
        << "  help\n"
        << "  exit\n";
    return out.str();
}