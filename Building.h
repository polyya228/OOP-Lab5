#pragma once
#include <string>
#include "UnitTypeInfo.h"

enum class BuildingType {
    Barracks,
    MageTower,
    Aviary
};

class Building {
private:
    int id;
    BuildingType type;
    std::string typeName;
    int x;
    int y;
    int health;
    int maxHealth;
    int buildCost;
    int storedResources;

public:
    Building(int id, BuildingType type, const std::string& name, int x, int y, int hp, int cost);

    int getId() const;
    BuildingType getType() const;
    const std::string& getTypeName() const;
    int getX() const;
    int getY() const;
    int getHealth() const;
    int getMaxHealth() const;
    int getBuildCost() const;
    int getStoredResources() const;

    void setHealth(int hp) { health = hp; }
    void addResources(int amount);
    bool canProduce(UnitType unitType) const;
};