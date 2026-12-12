#pragma once
#include <string>
#include "GameFacade.h"

class ICommand {
protected:
	GameFacade& facade_;
public:
	explicit ICommand(GameFacade& facade) : facade_(facade) {}
	virtual ~ICommand() = default;

	virtual std::string execute() = 0;
};

class SaveCommand : public ICommand {
private:
    std::string filename_;

public:
    SaveCommand(GameFacade& facade, const std::string& filename)
        : ICommand(facade), filename_(filename) {
    }

    std::string execute() override {
        return facade_.saveGame(filename_);
    }
};

class LoadCommand : public ICommand {
private:
    std::string filename_;

public:
    LoadCommand(GameFacade& facade, const std::string& filename)
        : ICommand(facade), filename_(filename) {
    }

    std::string execute() override {
        return facade_.loadGame(filename_);
    }
};

class CreateUnitCommand : public ICommand {
private:
    std::string type_;
    int x_;
    int y_;

public:
    CreateUnitCommand(GameFacade& facade, const std::string& type, int x, int y)
        : ICommand(facade), type_(type), x_(x), y_(y) {}

    std::string execute() override {
        return facade_.createUnit(type_, x_, y_);
    }
};

class MoveUnitCommand : public ICommand {
private:
    int unitId_;
    int x_;
    int y_;

public:
    MoveUnitCommand(GameFacade& facade, int unitId, int x, int y)
        : ICommand(facade), unitId_(unitId), x_(x), y_(y) {}

    std::string execute() override {
        return facade_.moveUnit(unitId_, x_, y_);
    }
};

class AttackCommand : public ICommand {
private:
    int attackerId_;
    int targetId_;

public:
    AttackCommand(GameFacade& facade, int attackerId, int targetId)
        : ICommand(facade), attackerId_(attackerId), targetId_(targetId) {}

    std::string execute() override {
        return facade_.attack(attackerId_, targetId_);
    }
};

class CollectResourceCommand : public ICommand {
private:
    int unitId_;
    int resourceId_;

public:
    CollectResourceCommand(GameFacade& facade, int unitId, int resourceId)
        : ICommand(facade), unitId_(unitId), resourceId_(resourceId) {}

    std::string execute() override {
        return facade_.collectResource(unitId_, resourceId_);
    }
};

class HealCommand : public ICommand {
private:
    int healerId_;
    int targetId_;

public:
    HealCommand(GameFacade& facade, int healerId, int targetId)
        : ICommand(facade), healerId_(healerId), targetId_(targetId) {}

    std::string execute() override {
        return facade_.heal(healerId_, targetId_);
    }
};

class BuildBuildingCommand : public ICommand {
private:
    std::string buildingType_;
    int x_;
    int y_;

public:
    BuildBuildingCommand(GameFacade& facade, const std::string& buildingType, int x, int y)
        : ICommand(facade), buildingType_(buildingType), x_(x), y_(y) {}

    std::string execute() override {
        return facade_.buildBuilding(buildingType_, x_, y_);
    }
};

class ResearchCommand : public ICommand {
private:
    std::string techId_;

public:
    ResearchCommand(GameFacade& facade, const std::string& techId)
        : ICommand(facade), techId_(techId) {}

    std::string execute() override {
        return facade_.research(techId_);
    }
};

class DistributeResourcesCommand : public ICommand {
private:
    std::string resourceName_;
    std::string buildingTarget_;
    int amount_;

public:
    DistributeResourcesCommand(GameFacade& facade, const std::string& resourceName,
        const std::string& buildingTarget, int amount)
        : ICommand(facade), resourceName_(resourceName),
        buildingTarget_(buildingTarget), amount_(amount) {}

    std::string execute() override {
        return facade_.distributeResources(resourceName_, buildingTarget_, amount_);
    }
};

class ProduceUnitCommand : public ICommand {
private:
    std::string unitType_;
    int buildingId_;

public:
    ProduceUnitCommand(GameFacade& facade, const std::string& unitType, int buildingId)
        : ICommand(facade), unitType_(unitType), buildingId_(buildingId) {}

    std::string execute() override {
        return facade_.produceUnit(unitType_, buildingId_);
    }
};

class StatsCommand : public ICommand {
private:
    std::string filter_;

public:
    StatsCommand(GameFacade& facade, const std::string& filter = "")
        : ICommand(facade), filter_(filter) {}

    std::string execute() override {
        return facade_.getStats(filter_);
    }
};

class HelpCommand : public ICommand {
public:
    explicit HelpCommand(GameFacade& facade) : ICommand(facade) {}

    std::string execute() override {
        return facade_.getHelp();
    }
};

class SetLoggerCommand : public ICommand {
private:
    std::string type_;
    std::string filePath_;
public:
    SetLoggerCommand(GameFacade& facade, const std::string& type, const std::string& filePath = "")
        : ICommand(facade), type_(type), filePath_(filePath) {}

    std::string execute() override {
        return facade_.setLogger(type_, filePath_);
    }
};

class SetFormatCommand : public ICommand {
private:
    std::string formatName_;
public:
    SetFormatCommand(GameFacade& facade, const std::string& formatName)
        : ICommand(facade), formatName_(formatName) {}

    std::string execute() override {
        return facade_.setLogFormat(formatName_);
    }
};