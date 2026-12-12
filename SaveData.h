#pragma once
#include <string>
#include <vector>
#include <ostream>
#include <istream>

struct UnitData {
    int id = 0;                     // Уникальный ID юнита из ЛР №1-4
    std::string type;               // Конкретный тип/класс: "DwarfGuard", "ElfRanger", "Griffin" и т.д.
    int health = 0;                 // Текущее здоровье
    int attack = 0;                 // Текущая сила атаки
    int armor = 0;                  // Броня юнита
    int x = 0;                      // Координата X
    int y = 0;                      // Координата Y
    std::string currentOrder = "idle"; // Текущий приказ
    int actionPoints = 0;           // Очки действий / мана (currentMana)
    std::string state = "active";   // Текущее состояние ("active", "defending" и т.д.)
};

struct BuildingData {
    int id = 0;                     // Уникальный ID постройки из ЛР №3-4
    std::string type;               // "barracks", "magetower", "aviary"
    int health = 0;                 // Текущее здоровье
    int maxHealth = 0;              // Максимальное здоровье
    int x = 0;                      // Координата X
    int y = 0;                      // Координата Y
    int level = 1;                  // Уровень постройки
    int buildProgress = 100;        // Прогресс строительства (0..100%)
    int buildCost = 0;              // Стоимость постройки
    int storedResources = 0;        // Накопленные ресурсы в здании
};

struct BaseData {
    int health = 0;                     // Прочность базы
    int defenseLevel = 0;               // Уровень защиты
    int maxUnits = 0;                   // Максимальный лимит юнитов
    int currentUnits = 0;               // Текущее число живых юнитов
    int wood = 0;                       // Ресурс: дерево
    int metal = 0;                      // Ресурс: металл
    int gold = 0;                       // Ресурс: золото (основной пул Base::resources)
    int energy = 0;                     // Ресурс: энергия
    int x = 0;                          // Координата X базы
    int y = 0;                          // Координата Y базы
    std::vector<int> destroyedUnits;    // Список ID уничтоженных юнитов
    std::vector<std::string> researchedTechs; // Изученные технологии
    std::vector<BuildingData> buildings;// Список построек
};

enum class TerrainCode : int {
    Plains = 0,
    Forest = 1,
    Swamp = 2,
    Mountains = 3
};

struct MapData {
    int width = 0;                                   // Ширина карты
    int height = 0;                                  // Высота карты
    std::vector<std::vector<int>> terrainTypes;      // Двумерная сетка кодов ландшафта [y][x]
};

struct NeutralObjectData {
    std::string type;               // "TreasureChest", "Trap", "Altar", "EnergySource"
    int x = 0;                      // Координата X на карте
    int y = 0;                      // Координата Y на карте
    bool isUsed = false;            // Использован ли объект
    int charges = 1;                // Количество оставшихся зарядов
};

struct GameProgressData {
    std::string currentResearch = "none";       // Текущее/последнее исследование
    int researchProgress = 0;                   // Прогресс исследования (0..100%)
    std::vector<std::string> productionQueue;   // Очередь производства
    int turnNumber = 1;                         // Номер текущего хода
    std::vector<std::string> activeMissions;    // Активные игровые цели
    int nextUnitId = 1;                         // Счётчик ID юнитов для UnitFactory
    int nextBuildingId = 1;                     // Счётчик ID зданий для GameMediator
};

void serialize(std::ostream& out, const UnitData& u);
UnitData deserializeUnit(std::istream& in);

void serialize(std::ostream& out, const BaseData& b);
BaseData deserializeBase(std::istream& in);

void serialize(std::ostream& out, const MapData& m);
MapData deserializeMap(std::istream& in);

void serialize(std::ostream& out, const NeutralObjectData& n);
NeutralObjectData deserializeNeutral(std::istream& in);

void serialize(std::ostream& out, const GameProgressData& p);
GameProgressData deserializeProgress(std::istream& in);