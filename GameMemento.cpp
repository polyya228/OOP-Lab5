#include "GameMemento.h"
#include <utility>

GameMemento::GameMemento(
    std::vector<UnitData> units,
    BaseData base,
    MapData map,
    std::vector<NeutralObjectData> neutralObjects,
    GameProgressData progress,
    int ver,
    uint32_t sum
)
    : unitsData(std::move(units)),
    baseData(std::move(base)),
    mapData(std::move(map)),
    neutralObjectsData(std::move(neutralObjects)),
    gameProgressData(std::move(progress)),
    version(ver),
    checksum(sum) {}