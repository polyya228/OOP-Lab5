#include "GameEngine.h"
#include "FileValidator.h"
#include <stdexcept>

GameEngine::GameEngine(std::shared_ptr<GameMediator> mediator)
    : mediator_(std::move(mediator)) {
    if (!mediator_) {
        throw std::invalid_argument("GameEngine: передан пустой указатель на GameMediator.");
    }
}

std::unique_ptr<Terrain> GameEngine::createTerrainByCode(int code) {
    switch (code) {
    case 0: return std::make_unique<Plains>();
    case 1: return std::make_unique<Forest>();
    case 2: return std::make_unique<Swamp>();
    case 3: return std::make_unique<Mountains>();
    default:
        throw std::runtime_error("Неизвестный код ландшафта при восстановлении: " + std::to_string(code));
    }
}

std::shared_ptr<Unit> GameEngine::createUnitByTypeName(const UnitData& ud) {
    std::shared_ptr<Unit> unit;
    if (ud.type == "DwarfGuard")        unit = std::make_shared<DwarfGuard>(ud.id, ud.x, ud.y);
    else if (ud.type == "ElfRanger")    unit = std::make_shared<ElfRanger>(ud.id, ud.x, ud.y);
    else if (ud.type == "ElfHealer")    unit = std::make_shared<ElfHealer>(ud.id, ud.x, ud.y);
    else if (ud.type == "Griffin")      unit = std::make_shared<Griffin>(ud.id, ud.x, ud.y);
    else if (ud.type == "OrcBerserker") unit = std::make_shared<OrcBerserker>(ud.id, ud.x, ud.y);
    else if (ud.type == "GoblinGunner") unit = std::make_shared<GoblinGunner>(ud.id, ud.x, ud.y);
    else if (ud.type == "DarkWarlock")  unit = std::make_shared<DarkWarlock>(ud.id, ud.x, ud.y);
    else if (ud.type == "Gargoyle")     unit = std::make_shared<Gargoyle>(ud.id, ud.x, ud.y);
    else {
        throw std::runtime_error("Неизвестный класс юнита при восстановлении: " + ud.type);
    }
    unit->restoreStats(ud.health, ud.attack, ud.actionPoints);
    return unit;
}

BuildingType GameEngine::parseBuildingEnum(const std::string& typeName) {
    if (typeName == "barracks")  return BuildingType::Barracks;
    if (typeName == "magetower") return BuildingType::MageTower;
    if (typeName == "aviary")    return BuildingType::Aviary;
    throw std::runtime_error("Неизвестный тип здания при восстановлении: " + typeName);
}

std::shared_ptr<NeutralObject> GameEngine::createNeutralByType(const NeutralObjectData& nd, Base* basePtr) {
    if (nd.type == "TreasureChest") return std::make_shared<TreasureChest>(basePtr);
    if (nd.type == "Trap")          return std::make_shared<Trap>();
    if (nd.type == "Altar")         return std::make_shared<Altar>();
    if (nd.type == "EnergySource")  return std::make_shared<EnergySource>();
    throw std::runtime_error("Неизвестный нейтральный объект при восстановлении: " + nd.type);
}

GameMemento GameEngine::createMemento() const {
    auto base = mediator_->getBase();
    auto map = mediator_->getMap();
    if (!base || !map) {
        throw std::runtime_error("GameEngine: подсистемы Base или TerrainMap не инициализированы.");
    }

    // 1. Сбор UnitData
    std::vector<UnitData> unitsData;
    for (const auto& u : *base) {
        if (!u || u->getHealthValue() <= 0) continue;
        UnitData ud;
        ud.id = u->getId();
        ud.type = u->getClassName();
        ud.health = u->getHealthValue();
        ud.attack = u->getAttackValue();
        ud.armor = base->getDefenseLevel();
        ud.x = u->getX();
        ud.y = u->getY();
        ud.currentOrder = "idle";
        ud.actionPoints = u->getManaValue();
        ud.state = "active";
        unitsData.push_back(std::move(ud));
    }

    // 2. Сбор BaseData (включая BuildingData)
    BaseData baseData;
    baseData.health = base->getHealth();
    baseData.defenseLevel = base->getDefenseLevel();
    baseData.maxUnits = base->getMaxUnits();
    baseData.currentUnits = base->getUnitCount();
    baseData.wood = 0;
    baseData.metal = 0;
    baseData.gold = base->getResources();
    baseData.energy = 0;
    baseData.x = base->getX();
    baseData.y = base->getY();
    baseData.destroyedUnits = base->getDestroyedUnits();
    baseData.researchedTechs = base->getResearchedTechs();

    for (const auto& b : map->getBuildings()) {
        if (!b) continue;
        BuildingData bd;
        bd.id = b->getId();
        bd.type = b->getTypeName();
        bd.health = b->getHealth();
        bd.maxHealth = b->getMaxHealth();
        bd.x = b->getX();
        bd.y = b->getY();
        bd.level = 1;
        bd.buildProgress = 100;
        bd.buildCost = b->getBuildCost();
        bd.storedResources = b->getStoredResources();
        baseData.buildings.push_back(std::move(bd));
    }

    // 3. Сбор MapData
    MapData mapData;
    mapData.width = map->getWidth();
    mapData.height = map->getHeight();
    mapData.terrainTypes.assign(mapData.height, std::vector<int>(mapData.width, 0));
    for (int y = 0; y < mapData.height; ++y) {
        for (int x = 0; x < mapData.width; ++x) {
            Terrain* t = map->getTerrain(x, y);
            mapData.terrainTypes[y][x] = t ? t->getTerrainCode() : 0;
        }
    }

    // 4. Сбор NeutralObjectData
    std::vector<NeutralObjectData> neutralObjectsData;
    for (int y = 0; y < map->getHeight(); ++y) {
        for (int x = 0; x < map->getWidth(); ++x) {
            NeutralObject* obj = map->getNeutralObjectAt(x, y);
            if (obj) {
                NeutralObjectData nd;
                nd.type = obj->getName();
                nd.x = x;
                nd.y = y;
                nd.isUsed = false;
                nd.charges = 1;
                neutralObjectsData.push_back(std::move(nd));
            }
        }
    }

    // 5. Сбор GameProgressData
    GameProgressData progressData;
    const auto& techs = base->getResearchedTechs();
    progressData.currentResearch = techs.empty() ? "none" : techs.back();
    progressData.researchProgress = techs.empty() ? 0 : 100;
    progressData.turnNumber = mediator_->getTurnNumber();
    progressData.activeMissions = { "DefendBase", "ExpandArmy" };
    progressData.nextUnitId = base->getFactory() ? base->getFactory()->getNextId() : 1;
    progressData.nextBuildingId = mediator_->getNextBuildingId();

    return GameMemento(
        std::move(unitsData),
        std::move(baseData),
        std::move(mapData),
        std::move(neutralObjectsData),
        std::move(progressData),
        FileValidator::CURRENT_VERSION,
        0
    );
}

void GameEngine::restore(const GameMemento& memento) {
    if (!FileValidator::validateVersion(memento.getVersion())) {
        throw std::runtime_error("Несовместимая версия снимка: " + std::to_string(memento.getVersion()));
    }

    const auto& bd = memento.getBaseData();
    const auto& md = memento.getMapData();
    const auto& units = memento.getUnitsData();
    const auto& neutrals = memento.getNeutralObjectsData();
    const auto& prog = memento.getGameProgressData();

    if (md.width <= 0 || md.height <= 0 ||
        static_cast<int>(md.terrainTypes.size()) != md.height) {
        throw std::runtime_error("Повреждённые размеры карты в снимке.");
    }

    auto currentBase = mediator_->getBase();
    UnitFactory* factory = currentBase ? currentBase->getFactory() : nullptr;

    // 1. Создаём новую карту и восстанавливаем ландшафт
    auto newMap = std::make_shared<TerrainMap>(md.width, md.height);
    for (int y = 0; y < md.height; ++y) {
        if (static_cast<int>(md.terrainTypes[y].size()) != md.width) {
            throw std::runtime_error("Несоответствие ширины строки карты в снимке.");
        }
        for (int x = 0; x < md.width; ++x) {
            newMap->setTerrain(x, y, createTerrainByCode(md.terrainTypes[y][x]));
        }
    }

    // 2. Создаём новую базу и восстанавливаем ресурсы, технологии и историю потерь
    int totalRes = bd.wood + bd.metal + bd.gold + bd.energy;
    auto newBase = std::make_shared<Base>(bd.health, bd.maxUnits, bd.defenseLevel, totalRes, factory, bd.x, bd.y);
    newBase->restoreHistory(bd.destroyedUnits, bd.researchedTechs);

    // 3. Восстанавливаем здания на карте
    for (const auto& bItem : bd.buildings) {
        if (!newMap->isWithinBounds(bItem.x, bItem.y)) {
            throw std::runtime_error("Координаты здания вне границ карты.");
        }
        BuildingType bType = parseBuildingEnum(bItem.type);
        auto building = std::make_shared<Building>(
            bItem.id, bType, bItem.type, bItem.x, bItem.y, bItem.maxHealth, bItem.buildCost
        );
        if (bItem.health < bItem.maxHealth) {
            building->setHealth(bItem.health);
        }
        if (bItem.storedResources > 0) {
            building->addResources(bItem.storedResources);
        }
        newMap->addBuilding(building);
    }

    // 4. Восстанавливаем нейтральные объекты (если не использованы)
    for (const auto& nItem : neutrals) {
        if (!newMap->isWithinBounds(nItem.x, nItem.y)) {
            throw std::runtime_error("Координаты нейтрального объекта вне границ карты.");
        }
        if (!nItem.isUsed && nItem.charges > 0) {
            newMap->addNeutralObject(createNeutralByType(nItem, newBase.get()), nItem.x, nItem.y);
        }
    }

    // 5. Восстанавливаем юнитов и их подписки Observer
    for (const auto& uItem : units) {
        if (!newMap->isWithinBounds(uItem.x, uItem.y)) {
            throw std::runtime_error("Координаты юнита вне границ карты.");
        }
        auto unit = createUnitByTypeName(uItem);
        newBase->restoreUnit(unit);
        newMap->addUnit(unit, uItem.x, uItem.y);
    }

    // 6. Восстанавливаем счётчики ID и атомарно заменяем состояние в медиаторе
    if (factory) {
        factory->setNextId(prog.nextUnitId);
    }
    mediator_->replaceState(newBase, newMap, prog.nextBuildingId, prog.turnNumber);
}