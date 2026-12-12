#pragma once
#include "Unit.h"
#include "Observer.h"
#include "UnitFactory.h"
#include "ILogger.h"
#include <vector>
#include <memory>
#include <string>
#include <ostream> 

class Base : public IObserver, public std::enable_shared_from_this<Base> {
private:
    int health;
    int maxUnits;
    int defenseLevel;
    int resources;
    int x;
    int y;
    std::vector<std::shared_ptr<Unit>> units;
    std::vector<int> destroyedUnits;
    UnitFactory* factory;
    std::vector<std::string> researchedTechs;
    std::shared_ptr<ILogger> logger_;

public:
    Base(int hp, int maxU, int def, int res, UnitFactory* f, int startX = 0, int startY = 0);
    std::shared_ptr<Unit> createUnit(UnitType type, int x, int y);
    void removeUnit(int unitId);
    void onUnitEvent(const UnitEvent& event) override;
    void addResources(int amount) { resources += amount; }

    void setLogger(std::shared_ptr<ILogger> logger);

    bool spendResources(int amount);
    bool hasResearch(const std::string& tech) const;
    void addResearch(const std::string& tech);
    const std::vector<std::string>& getResearchedTechs() const;

    int getHealth() const;
    int getMaxUnits() const;
    int getDefenseLevel() const;
    int getResources() const;
    int getUnitCount() const;
    int getX() const; 
    int getY() const;
    const std::vector<int>& getDestroyedUnits() const;

    UnitFactory* getFactory() const { return factory; }
    void restoreUnit(const std::shared_ptr<Unit>& unit);
    void restoreHistory(const std::vector<int>& destroyed, const std::vector<std::string>& techs);

    auto begin() { return units.begin(); }
    auto end() { return units.end(); }
    auto begin() const { return units.begin(); }
    auto end() const { return units.end(); }

    static bool parseConfig(const std::string& input, int& outHp, int& outMaxUnits, int& outDef, int& outRes);
    friend std::ostream& operator<<(std::ostream& os, const Base& base);
};