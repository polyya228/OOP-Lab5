#pragma once
#include <memory>
#include <string>
#include "Base.h"
#include "TerrainMap.h"
#include "Building.h"
#include "ILogger.h"

class GameMediator {
private:
    std::shared_ptr<Base> base_;
    std::shared_ptr<TerrainMap> map_;
    std::shared_ptr<ILogger> logger_;
    int nextBuildingId_ = 1;
    int turnNumber_ = 1;

    std::shared_ptr<Unit> findUnitById(int id) const;
    bool parseUnitType(const std::string& str, UnitType& outType) const;
    bool parseBuildingType(const std::string& str, BuildingType& outType, int& outCost, int& outHp) const;
public:
    GameMediator(std::shared_ptr<Base> base, std::shared_ptr<TerrainMap> map);

    void setLogger(std::shared_ptr<ILogger> logger);

    std::string createUnit(const std::string& typeStr, int x, int y);
    std::string moveUnit(int unitId, int x, int y);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int resourceId);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingTypeStr, int x, int y);
    std::string research(const std::string& techId);
    std::string distributeResources(const std::string& resourceName, const std::string& buildingTarget, int amount);
    std::string produceUnit(const std::string& unitTypeStr, int buildingId);
    std::string getStats(const std::string& filter = "") const;
    int getNextBuildingId() const { return nextBuildingId_; }
    int getTurnNumber() const { return turnNumber_; }
    void replaceState(std::shared_ptr<Base> newBase, std::shared_ptr<TerrainMap> newMap, int nextBuildingId, int turnNumber);

    std::shared_ptr<Base> getBase() const { return base_; }
    std::shared_ptr<TerrainMap> getMap() const { return map_; }
};