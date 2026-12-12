#pragma once
#include <memory>
#include <string>
#include "GameMediator.h"
#include "GameMemento.h"

class GameEngine {
private:
    std::shared_ptr<GameMediator> mediator_;

    static std::unique_ptr<Terrain> createTerrainByCode(int code);
    static std::shared_ptr<Unit> createUnitByTypeName(const UnitData& ud);
    static BuildingType parseBuildingEnum(const std::string& typeName);
    static std::shared_ptr<NeutralObject> createNeutralByType(const NeutralObjectData& nd, Base* basePtr);

public:
    explicit GameEngine(std::shared_ptr<GameMediator> mediator);

    GameMemento createMemento() const;
    void restore(const GameMemento& memento);

    std::shared_ptr<GameMediator> getMediator() const { return mediator_; }
};