#include "Base.h"
#include "LogEvent.h"
#include <iostream>
#include <algorithm>
#include <sstream>

using namespace std;

Base::Base(int hp, int maxU, int def, int res, UnitFactory* f, int startX, int startY)
    : health(hp), maxUnits(maxU), defenseLevel(def), resources(res),
    x(startX), y(startY), factory(f) {}

void Base::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
    for (const auto& u : units) {
        if (u) u->setLogger(logger_);
    }
}

std::shared_ptr<Unit> Base::createUnit(UnitType type, int x, int y) {
    if ((int)units.size() >= maxUnits) {
        cout << "(Base) Невозможно создать юнита: достигнут максимальный лимит." << endl;
        if (logger_) {
            logger_->log(LogEvent(LogLevel::ERROR, "BASE", "Невозможно создать юнита: достигнут лимит (" + std::to_string(maxUnits) + ")"));
        }
        return nullptr;
    }
    if (factory == nullptr) {
        cout << "(Base) Не удаётся создать юнита: не назначена фабрика." << endl;
        if (logger_) {
            logger_->log(LogEvent(LogLevel::ERROR, "BASE", "Не удаётся создать юнита: не назначена фабрика"));
        }
        return nullptr;
    }

    std::unique_ptr<Unit> newUnit = nullptr;
    switch (type) {
    case UnitType::Infantry:
        newUnit = factory->createInfantry(x, y);
        break;
    case UnitType::Archer:
        newUnit = factory->createArcher(x, y);
        break;
    case UnitType::Mage:
        newUnit = factory->createMage(x, y);
        break;
    case UnitType::Flying:
        newUnit = factory->createFlying(x, y);
        break;
    default:
        cout << "(Base) Неизвестный тип юнита." << endl;
        break;
    }

    if (newUnit != nullptr) {
        std::shared_ptr<Unit> unitPtr = std::move(newUnit);
        units.push_back(unitPtr);
        if (logger_) {
            unitPtr->setLogger(logger_);
            std::ostringstream oss;
            oss << *unitPtr << " создан базой " << *this;
            logger_->log(LogEvent(LogLevel::INFO, "BASE", oss.str()));
        }
        unitPtr->subscribe(shared_from_this());
        unitPtr->notify({ UnitEventType::Created, unitPtr->getId(), 0, std::chrono::system_clock::now() });
        return unitPtr;
    }
    return nullptr;
}

void Base::removeUnit(int unitId) {
    units.erase(std::remove_if(units.begin(), units.end(),
        [unitId](const std::shared_ptr<Unit>& u) { return u->getId() == unitId; }), units.end()); 
}

void Base::onUnitEvent(const UnitEvent& event) {
    if (event.type == UnitEventType::Destroyed) {
        removeUnit(event.unitId);
        destroyedUnits.push_back(event.unitId);
        cout << "(Base) Юнит " << event.unitId << " уничтожен. Удаление с базы." << endl;
    }
    else if (event.type == UnitEventType::Damaged) {
        cout << "(Base) Юнит " << event.unitId << " получил " << event.value << " урона." << endl;
    }
    else if (event.type == UnitEventType::Created) {
        cout << "(Base) Юнит " << event.unitId << " создан." << endl;
    }
}

int Base::getHealth() const { return health; }
int Base::getMaxUnits() const { return maxUnits; }
int Base::getDefenseLevel() const { return defenseLevel; }
int Base::getResources() const { return resources; }
int Base::getUnitCount() const { return (int)units.size(); }
int Base::getX() const { return x; }
int Base::getY() const { return y; }
const std::vector<int>& Base::getDestroyedUnits() const { return destroyedUnits; }

bool Base::spendResources(int amount) {
    if (amount < 0 || resources < amount) return false;
    resources -= amount;
    return true;
}

bool Base::hasResearch(const std::string& tech) const {
    return std::find(researchedTechs.begin(), researchedTechs.end(), tech) != researchedTechs.end();
}

void Base::addResearch(const std::string& tech) {
    if (!hasResearch(tech)) {
        researchedTechs.push_back(tech);
    }
}

const std::vector<std::string>& Base::getResearchedTechs() const {
    return researchedTechs;
}

bool Base::parseConfig(const std::string& input, int& outHp, int& outMaxUnits, int& outDef, int& outRes) {
    std::istringstream iss(input);
    char extra = 0;
    if (!(iss >> outHp >> outMaxUnits >> outDef >> outRes) || (iss >> extra)) {
        return false;
    }
    return outHp > 0 && outMaxUnits > 0 && outDef >= 0 && outRes >= 0;
}

std::ostream& operator<<(std::ostream& os, const Base& base) {
    os << "Base[Pos=(" << base.x << "," << base.y << ")"
        << ", HP=" << base.health
        << ", Res=" << base.resources
        << ", Units=" << base.units.size() << "/" << base.maxUnits
        << ", Def=" << base.defenseLevel << "]";
    return os;
}

void Base::restoreUnit(const std::shared_ptr<Unit>& unit) {
    if (!unit) return;
    units.push_back(unit);
    if (logger_) {
        unit->setLogger(logger_);
    }
    unit->subscribe(shared_from_this());
}

void Base::restoreHistory(const std::vector<int>& destroyed, const std::vector<std::string>& techs) {
    destroyedUnits = destroyed;
    researchedTechs = techs;
}