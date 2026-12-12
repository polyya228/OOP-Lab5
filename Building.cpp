#include "Building.h"

using namespace std;

Building::Building(int id, BuildingType type, const string& name, int x, int y, int hp, int cost)
    : id(id), type(type), typeName(name), x(x), y(y),
    health(hp), maxHealth(hp), buildCost(cost), storedResources(0) {
}

int Building::getId() const { return id; }
BuildingType Building::getType() const { return type; }
const string& Building::getTypeName() const { return typeName; }
int Building::getX() const { return x; }
int Building::getY() const { return y; }
int Building::getHealth() const { return health; }
int Building::getMaxHealth() const { return maxHealth; }
int Building::getBuildCost() const { return buildCost; }
int Building::getStoredResources() const { return storedResources; }

void Building::addResources(int amount) {
    storedResources += amount;
}

bool Building::canProduce(UnitType unitType) const {
    switch (type) {
    case BuildingType::Barracks:
        return unitType == UnitType::Infantry || unitType == UnitType::Archer;
    case BuildingType::MageTower:
        return unitType == UnitType::Mage;
    case BuildingType::Aviary:
        return unitType == UnitType::Flying;
    }
    return false;
}