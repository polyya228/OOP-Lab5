#include "GameSaver.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

void GameSaver::save(const GameEngine& engine, const std::string& filename) {
    if (filename.empty()) throw std::invalid_argument("Пустое имя файла сохранения.");

    GameMemento m = engine.createMemento();
    std::ostringstream p;

    const auto& b = m.getBaseData();
    p << "  \"base\": { \"health\": " << b.health << ", \"defense\": " << b.defenseLevel
        << ", \"maxUnits\": " << b.maxUnits << ", \"curUnits\": " << b.currentUnits
        << ", \"wood\": " << b.wood << ", \"metal\": " << b.metal
        << ", \"gold\": " << b.gold << ", \"energy\": " << b.energy
        << ", \"x\": " << b.x << ", \"y\": " << b.y << " },\n";

    p << "  \"destroyed\": [ ";
    for (int id : b.destroyedUnits) p << id << " ";
    p << "],\n";

    p << "  \"techs\": [ ";
    for (const auto& t : b.researchedTechs) p << "\"" << t << "\" ";
    p << "],\n";

    p << "  \"buildings\": [\n";
    for (const auto& bd : b.buildings) {
        p << "    { \"id\": " << bd.id << ", \"type\": \"" << bd.type << "\", \"hp\": " << bd.health
            << ", \"maxHp\": " << bd.maxHealth << ", \"x\": " << bd.x << ", \"y\": " << bd.y
            << ", \"lvl\": " << bd.level << ", \"prog\": " << bd.buildProgress
            << ", \"cost\": " << bd.buildCost << ", \"res\": " << bd.storedResources << " }\n";
    }
    p << "  ],\n";

    const auto& map = m.getMapData();
    p << "  \"map\": { \"w\": " << map.width << ", \"h\": " << map.height << ", \"cells\": [ ";
    for (int y = 0; y < map.height; ++y)
        for (int x = 0; x < map.width; ++x)
            p << map.terrainTypes[y][x] << " ";
    p << "] },\n";

    p << "  \"units\": [\n";
    for (const auto& u : m.getUnitsData()) {
        p << "    { \"id\": " << u.id << ", \"type\": \"" << u.type << "\", \"hp\": " << u.health
            << ", \"atk\": " << u.attack << ", \"arm\": " << u.armor << ", \"x\": " << u.x << ", \"y\": " << u.y
            << ", \"ord\": \"" << u.currentOrder << "\", \"ap\": " << u.actionPoints
            << ", \"st\": \"" << u.state << "\" }\n";
    }
    p << "  ],\n";

    p << "  \"neutrals\": [\n";
    for (const auto& n : m.getNeutralObjectsData()) {
        p << "    { \"type\": \"" << n.type << "\", \"x\": " << n.x << ", \"y\": " << n.y
            << ", \"used\": " << (n.isUsed ? 1 : 0) << ", \"charges\": " << n.charges << " }\n";
    }
    p << "  ],\n";

    const auto& pr = m.getGameProgressData();
    p << "  \"progress\": { \"res\": \"" << pr.currentResearch << "\", \"prog\": " << pr.researchProgress
        << ", \"turn\": " << pr.turnNumber << ", \"nextU\": " << pr.nextUnitId
        << ", \"nextB\": " << pr.nextBuildingId << " },\n";

    p << "  \"queue\": [ ";
    for (const auto& q : pr.productionQueue) p << "\"" << q << "\" ";
    p << "],\n";

    p << "  \"missions\": [ ";
    for (const auto& ms : pr.activeMissions) p << "\"" << ms << "\" ";
    p << "]\n";

    std::string payload = p.str();
    uint32_t checksum = FileValidator::computeCRC32(payload);

    // RAII: std::ofstream гарантированно закроет файл при выходе из области видимости или исключении
    std::ofstream out(filename, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!out.is_open()) throw std::runtime_error("Не удалось открыть файл для записи: " + filename);

    out << "{\n"
        << "  \"signature\": \"" << FileValidator::EXPECTED_SIGNATURE << "\",\n"
        << "  \"version\": " << m.getVersion() << ",\n"
        << "  \"checksum\": " << checksum << ",\n"
        << payload
        << "}\n";

    out.flush();
    if (!out.good()) throw std::runtime_error("Ошибка записи в файл: " + filename);
}