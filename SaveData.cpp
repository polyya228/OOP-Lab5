#include "SaveData.h"
#include <stdexcept>

static void checkStream(std::istream& in, const char* msg) {
    if (!in) throw std::runtime_error(msg);
}

// 1. UnitData
void serialize(std::ostream& out, const UnitData& u) {
    out << u.id << ' ' << u.type << ' ' << u.health << ' ' << u.attack << ' ' << u.armor << ' '
        << u.x << ' ' << u.y << ' ' << u.currentOrder << ' ' << u.actionPoints << ' ' << u.state << '\n';
}

UnitData deserializeUnit(std::istream& in) {
    UnitData u;
    in >> u.id >> u.type >> u.health >> u.attack >> u.armor
        >> u.x >> u.y >> u.currentOrder >> u.actionPoints >> u.state;
    checkStream(in, "Ошибка чтения UnitData: неверный тип или формат данных.");
    if (u.id <= 0 || u.health <= 0) throw std::runtime_error("Некорректные значения UnitData.");
    return u;
}

// 2. BaseData
void serialize(std::ostream& out, const BaseData& b) {
    out << b.health << ' ' << b.defenseLevel << ' ' << b.maxUnits << ' ' << b.currentUnits << ' '
        << b.wood << ' ' << b.metal << ' ' << b.gold << ' ' << b.energy << ' ' << b.x << ' ' << b.y << '\n';
    out << b.destroyedUnits.size() << '\n';
    for (int id : b.destroyedUnits) out << id << ' ';
    out << '\n' << b.researchedTechs.size() << '\n';
    for (const auto& t : b.researchedTechs) out << t << '\n';
    out << b.buildings.size() << '\n';
    for (const auto& bd : b.buildings) {
        out << bd.id << ' ' << bd.type << ' ' << bd.health << ' ' << bd.maxHealth << ' '
            << bd.x << ' ' << bd.y << ' ' << bd.level << ' ' << bd.buildProgress << ' '
            << bd.buildCost << ' ' << bd.storedResources << '\n';
    }
}

BaseData deserializeBase(std::istream& in) {
    BaseData b;
    size_t count = 0;
    in >> b.health >> b.defenseLevel >> b.maxUnits >> b.currentUnits
        >> b.wood >> b.metal >> b.gold >> b.energy >> b.x >> b.y >> count;
    checkStream(in, "Ошибка чтения BaseData.");
    if (b.health <= 0 || b.maxUnits <= 0 || b.gold < 0 || b.wood < 0 || b.metal < 0 || b.energy < 0)
        throw std::runtime_error("Некорректные параметры базы.");
    if (count > 10000) throw std::runtime_error("Некорректное количество уничтоженных юнитов.");

    b.destroyedUnits.resize(count);
    for (int& id : b.destroyedUnits) in >> id;

    in >> count;
    checkStream(in, "Ошибка чтения количества технологий.");
    if (count > 1000) throw std::runtime_error("Некорректное количество технологий.");
    b.researchedTechs.resize(count);
    for (auto& t : b.researchedTechs) in >> t;

    in >> count;
    checkStream(in, "Ошибка чтения количества зданий.");
    if (count > 1000) throw std::runtime_error("Некорректное количество зданий.");
    b.buildings.resize(count);
    for (auto& bd : b.buildings) {
        in >> bd.id >> bd.type >> bd.health >> bd.maxHealth >> bd.x >> bd.y
            >> bd.level >> bd.buildProgress >> bd.buildCost >> bd.storedResources;
        if (bd.id <= 0 || bd.health <= 0 || bd.maxHealth <= 0)
            throw std::runtime_error("Некорректные данные здания.");
    }
    checkStream(in, "Ошибка чтения списков BaseData.");
    return b;
}

// 3. MapData
void serialize(std::ostream& out, const MapData& m) {
    out << m.width << ' ' << m.height << '\n';
    for (int y = 0; y < m.height; ++y) {
        for (int x = 0; x < m.width; ++x) out << m.terrainTypes[y][x] << ' ';
        out << '\n';
    }
}

MapData deserializeMap(std::istream& in) {
    MapData m;
    in >> m.width >> m.height;
    checkStream(in, "Ошибка чтения размеров MapData.");
    if (m.width <= 0 || m.height <= 0 || m.width > 1000 || m.height > 1000) {
        throw std::runtime_error("Некорректные размеры карты.");
    }

    m.terrainTypes.assign(m.height, std::vector<int>(m.width, 0));
    for (int y = 0; y < m.height; ++y) {
        for (int x = 0; x < m.width; ++x) {
            in >> m.terrainTypes[y][x];
            if (m.terrainTypes[y][x] < 0 || m.terrainTypes[y][x] > 3) {
                throw std::runtime_error("Неизвестный код ландшафта.");
            }
        }
    }
    checkStream(in, "Ошибка чтения клеток MapData.");
    return m;
}

// 4. NeutralObjectData
void serialize(std::ostream& out, const NeutralObjectData& n) {
    out << n.type << ' ' << n.x << ' ' << n.y << ' ' << (n.isUsed ? 1 : 0) << ' ' << n.charges << '\n';
}

NeutralObjectData deserializeNeutral(std::istream& in) {
    NeutralObjectData n;
    int usedFlag = 0;
    in >> n.type >> n.x >> n.y >> usedFlag >> n.charges;
    checkStream(in, "Ошибка чтения NeutralObjectData.");
    if (n.type != "TreasureChest" && n.type != "Trap" &&
        n.type != "Altar" && n.type != "EnergySource") {
        throw std::runtime_error("Неизвестный нейтральный объект: " + n.type);
    }
    n.isUsed = (usedFlag != 0);
    return n;
}

// 5. GameProgressData
void serialize(std::ostream& out, const GameProgressData& p) {
    out << p.currentResearch << ' ' << p.researchProgress << ' ' << p.turnNumber << ' '
        << p.nextUnitId << ' ' << p.nextBuildingId << '\n';
    out << p.productionQueue.size() << '\n';
    for (const auto& q : p.productionQueue) out << q << '\n';
    out << p.activeMissions.size() << '\n';
    for (const auto& ms : p.activeMissions) out << ms << '\n';
}

GameProgressData deserializeProgress(std::istream& in) {
    GameProgressData p;
    size_t count = 0;
    in >> p.currentResearch >> p.researchProgress >> p.turnNumber >> p.nextUnitId >> p.nextBuildingId >> count;
    checkStream(in, "Ошибка чтения GameProgressData.");
    if (p.turnNumber < 1 || p.nextUnitId < 1 || p.nextBuildingId < 1 || count > 1000) {
        throw std::runtime_error("Некорректные данные прогресса.");
    }
    p.productionQueue.resize(count);
    for (auto& q : p.productionQueue) in >> q;

    in >> count;
    checkStream(in, "Ошибка чтения activeMissions.");
    if (count > 1000) throw std::runtime_error("Некорректное количество миссий.");
    p.activeMissions.resize(count);
    for (auto& ms : p.activeMissions) in >> ms;

    checkStream(in, "Ошибка чтения списков GameProgressData.");
    return p;
}