#pragma once
#include <vector>
#include <cstdint>
#include "SaveData.h"

class GameMediator;
class GameEngine;
class GameSaver;
class GameLoader;

class GameMemento {
private:
    std::vector<UnitData> unitsData;
    BaseData baseData;
    MapData mapData;
    std::vector<NeutralObjectData> neutralObjectsData;
    GameProgressData gameProgressData;

    int version = 1;
    uint32_t checksum = 0;

    friend class GameMediator;
    friend class GameEngine;
    friend class GameSaver;
    friend class GameLoader;

public:
    GameMemento() = default;
    GameMemento(
        std::vector<UnitData> units,
        BaseData base,
        MapData map,
        std::vector<NeutralObjectData> neutralObjects,
        GameProgressData progress,
        int ver = 1,
        uint32_t sum = 0
    );

    const std::vector<UnitData>& getUnitsData() const { return unitsData; }
    const BaseData& getBaseData() const { return baseData; }
    const MapData& getMapData() const { return mapData; }
    const std::vector<NeutralObjectData>& getNeutralObjectsData() const { return neutralObjectsData; }
    const GameProgressData& getGameProgressData() const { return gameProgressData; }

    int getVersion() const { return version; }
    uint32_t getChecksum() const { return checksum; }
};