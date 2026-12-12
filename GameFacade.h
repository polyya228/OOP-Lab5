#pragma once
#include <memory>
#include <string>
#include "LoggingProxy.h"
#include "GameEngine.h"
#include "GameMemento.h"
#include "GameSaver.h"
#include "GameLoader.h"

class GameMediator;
class Handler;

class GameFacade {
private:
	std::shared_ptr<GameMediator> mediator_;
	std::shared_ptr<Handler> chainHead_;
    std::shared_ptr<LoggingProxy> logger_;
    std::shared_ptr<GameEngine> engine_;
public:
    explicit GameFacade(std::shared_ptr<GameMediator> mediator, std::shared_ptr<LoggingProxy> logger = nullptr);

    GameFacade(const GameFacade&) = delete;
    GameFacade& operator=(const GameFacade&) = delete;
    GameFacade(GameFacade&&) = delete;
    GameFacade& operator=(GameFacade&&) = delete;

	std::string processInput(const std::string& cmd);

    std::string setLogger(const std::string& type, const std::string& filePath = "");
    std::string setLogFormat(const std::string& formatName);
    std::shared_ptr<ILogger> getLogger() const { return logger_; }

    std::string createUnit(const std::string& type, int x, int y);
    std::string moveUnit(int unitId, int x, int y);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int resourceId);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& techId);
    std::string distributeResources(const std::string& resourceName, const std::string& buildingTarget, int amount);
    std::string produceUnit(const std::string& unitType, int buildingId);
    std::string getStats(const std::string& filter = "") const;
    std::string getHelp() const;
    std::string saveGame(const std::string& filename);
    std::string loadGame(const std::string& filename);
    std::shared_ptr<GameEngine> getEngine() const { return engine_; }
};