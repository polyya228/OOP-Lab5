#include "GameMediator.h"
#include "LogEvent.h"
#include <sstream>
#include <algorithm>
#include <cmath>

using namespace std;

GameMediator::GameMediator(shared_ptr<Base> base, shared_ptr<TerrainMap> map)
    : base_(move(base)), map_(move(map)) {
}

void GameMediator::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
    if (base_) base_->setLogger(logger_);
    if (map_) map_->setLogger(logger_);
}

std::shared_ptr<Unit> GameMediator::findUnitById(int id) const {
    for (const auto& u : *map_) {
        if (u && u->getId() == id && u->getHealthValue() > 0) {
            return u;
        }
    }
    return nullptr;
}

bool GameMediator::parseUnitType(const string& str, UnitType& outType) const {
    if (str == "infantry") { outType = UnitType::Infantry; return true; }
    if (str == "archer") { outType = UnitType::Archer;   return true; }
    if (str == "mage") { outType = UnitType::Mage;     return true; }
    if (str == "flying") { outType = UnitType::Flying;   return true; }
    return false;
}

bool GameMediator::parseBuildingType(const string& str, BuildingType& outType, int& outCost, int& outHp) const {
    if (str == "barracks") { outType = BuildingType::Barracks;  outCost = 100; outHp = 300; return true; }
    if (str == "magetower") { outType = BuildingType::MageTower; outCost = 120; outHp = 250; return true; }
    if (str == "aviary") { outType = BuildingType::Aviary;    outCost = 140; outHp = 280; return true; }
    return false;
}

string GameMediator::collectResource(int unitId, int resourceId) {
    auto unit = findUnitById(unitId);
    if (!unit) {
        return "Ошибка. Юнит с ID=" + to_string(unitId) + " не найден.";
    }
    NeutralObject* resourceObj = map_->getNeutralObjectById(resourceId);
    if (!resourceObj) {
        return "Ошибка. Источник ресурсов с ID=" + to_string(resourceId) + " не найден.";
    }

    int before = base_->getResources();
    resourceObj->interact(*unit);
    int gained = base_->getResources() - before;

    return "Юнит ID=" + to_string(unitId) + " собрал ресурсы из источника ID=" + to_string(resourceId) +
        " (+" + to_string(gained) + ", всего в базе: " + to_string(base_->getResources()) + ").";
}

string GameMediator::distributeResources(const string& resourceName, const string& buildingTarget, int amount) {
    if (amount <= 0) {
        return "Ошибка. Количество ресурсов должно быть положительным.";
    }
    Building* building = map_->getBuildingByType(buildingTarget);
    if (!building) {
        try {
            int bId = stoi(buildingTarget);
            building = map_->getBuildingById(bId);
        }
        catch (...) {}
    }
    if (!building) {
        return "Ошибка. Здание '" + buildingTarget + "' не найдено.";
    }
    if (!base_->spendResources(amount)) {
        return "Ошибка. Недостаточно ресурсов на базе (доступно: " + to_string(base_->getResources()) + ").";
    }

    building->addResources(amount);
    return "Распределено " + to_string(amount) + " ед. ресурса '" + resourceName +
        "' в здание '" + building->getTypeName() + "' (ID=" + to_string(building->getId()) +
        ", запас здания: " + to_string(building->getStoredResources()) + ").";
}

string GameMediator::attack(int attackerId, int targetId) {
    if (attackerId == targetId) {
        return "Ошибка. Юнит не может атаковать сам себя.";
    }
    std::shared_ptr<Unit> attacker = findUnitById(attackerId);
    std::shared_ptr<Unit> target = findUnitById(targetId);
    if (!attacker || !target) {
        return "Ошибка. Атакующий или цель не найдены.";
    }

    int baseAttack = attacker->getAttackValue();
    Terrain* targetTerrain = map_->getTerrain(target->getX(), target->getY());
    double defBonus = targetTerrain ? targetTerrain->getDefenseBonus(*target) : 0.0;
    int effectiveArmor = static_cast<int>(round(baseAttack * defBonus));
    int finalDamage = max(0, baseAttack - effectiveArmor);

    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "COMBAT",
            "Расчёт боя: атакующий ID=" + to_string(attackerId) + " -> цель ID=" + to_string(targetId) +
            ", базовая атака=" + to_string(baseAttack) + ", броня ландшафта=" + to_string(effectiveArmor) +
            ", итоговый урон=" + to_string(finalDamage)));
    }

    target->takeDamage(finalDamage);

    if (target->getHealthValue() <= 0 && logger_) {
        logger_->log(LogEvent(LogLevel::ALERT, "COMBAT",
            "Боевая потеря: юнит ID=" + to_string(targetId) + " уничтожен в бою юнитом ID=" + to_string(attackerId)));
    }

    string status = (target->getHealthValue() <= 0)
        ? " Цель уничтожена (лимит базы освобождён)."
        : " Осталось HP цели: " + to_string(target->getHealthValue()) + ".";

    return "Юнит ID=" + to_string(attackerId) + " атаковал ID=" + to_string(targetId) +
        " (урон=" + to_string(finalDamage) + ", броня ландшафта=" + to_string(effectiveArmor) + ")." + status;
}

string GameMediator::heal(int healerId, int targetId) {
    auto healer = findUnitById(healerId);
    auto target = findUnitById(targetId);
    if (!healer || !target) {
        return "Ошибка. Лекарь или цель не найдены.";
    }
    if (healer->getType() != UnitType::Mage) {
        return "Ошибка. Лечить может только юнит класса Mage (ID=" + to_string(healerId) + " не маг).";
    }
    if (target->getHealthValue() >= target->getMaxHealth()) {
        return "Ошибка. У цели ID=" + to_string(targetId) + " уже максимальное здоровье.";
    }

    int healAmount = 30;
    target->heal(healAmount);
    return "Маг ID=" + to_string(healerId) + " вылечил юнита ID=" + to_string(targetId) +
        ". Текущее HP: " + to_string(target->getHealthValue()) + "/" + to_string(target->getMaxHealth()) + ".";
}

string GameMediator::createUnit(const string& typeStr, int x, int y) {
    UnitType type;
    if (!parseUnitType(typeStr, type)) {
        return "Ошибка. Неизвестный тип юнита: " + typeStr;
    }
    if (!map_->isWithinBounds(x, y)) {
        return "Ошибка. Координаты (" + to_string(x) + "," + to_string(y) + ") вне поля.";
    }
    if (map_->isCellOccupied(x, y) || (x == base_->getX() && y == base_->getY())) {
        return "Ошибка. Клетка(" + to_string(x) + ", " + to_string(y) + ") уже занята.";
    }
    if (base_->getUnitCount() >= base_->getMaxUnits()) {
        return "Ошибка. Достигнут лимит юнитов базы (" + to_string(base_->getMaxUnits()) + ").";
    }

    auto info = UnitTypeInfo::getInfo(type);
    if (base_->getResources() < info->cost) {
        return "Ошибка. Недостаточно ресурсов для создания юнита (нужно " + to_string(info->cost) + ").";
    }

    Terrain* terrain = map_->getTerrain(x, y);
    if (terrain) {
        unique_ptr<Unit> probe;
        switch (type) {
        case UnitType::Infantry: probe = make_unique<DwarfGuard>(0, x, y); break;
        case UnitType::Archer: probe = make_unique<ElfRanger>(0, x, y);  break;
        case UnitType::Mage: probe = make_unique<ElfHealer>(0, x, y);  break;
        case UnitType::Flying: probe = make_unique<Griffin>(0, x, y);    break;
        }
        if (probe && !terrain->isPassable(*probe)) {
            return "Ошибка. Выбранный ландшафт непроходим для данного типа юнита.";
        }
    }

    base_->spendResources(info->cost);
    auto unit = base_->createUnit(type, x, y);
    if (!unit) {
        base_->addResources(info->cost);
        return "Ошибка. Фабрика не смогла создать юнита.";
    }

    if (base_->hasResearch("attack_upgrade")) {
        unit->boostAttack(5);
    }
    map_->addUnit(unit, x, y);

    return "Создан юнит '" + typeStr + "' (ID=" + to_string(unit->getId()) +
        ") на (" + to_string(x) + "," + to_string(y) + ").";
}

string GameMediator::moveUnit(int unitId, int x, int y) {
    auto unit = findUnitById(unitId);
    if (!unit) {
        return "Ошибка. Юнит с ID=" + to_string(unitId) + " не найден.";
    }
    if (!map_->isWithinBounds(x, y)) {
        return "Ошибка. Координаты (" + to_string(x) + "," + to_string(y) + ") вне поля.";
    }
    if (map_->isCellOccupied(x, y)) {
        return "Ошибка. Целевая клетка (" + to_string(x) + "," + to_string(y) + ") занята.";
    }

    Terrain* terrain = map_->getTerrain(x, y);
    if (!terrain || !terrain->isPassable(*unit)) {
        return "Ошибка. Клетка (" + to_string(x) + "," + to_string(y) + ") непроходима для юнита ID=" + to_string(unitId) + ".";
    }

    double speedMod = terrain->getSpeedModifier(*unit);
    unit->move(x, y);

    NeutralObject* obj = map_->getNeutralObjectAt(x, y);
    string extra = "";
    if (obj) {
        obj->interact(*unit);
        extra = " Сработало взаимодействие с объектом на клетке!";
    }

    return "Юнит ID=" + to_string(unitId) + " перемещён в (" + to_string(x) + "," + to_string(y) +
        "), модификатор скорости: " + to_string(speedMod) + "." + extra;
}

string GameMediator::buildBuilding(const string& buildingTypeStr, int x, int y) {
    BuildingType bType;
    int cost = 0, hp = 0;
    if (!parseBuildingType(buildingTypeStr, bType, cost, hp)) {
        return "Ошибка. Неизвестный тип здания: " + buildingTypeStr;
    }
    if (!map_->isWithinBounds(x, y)) {
        return "Ошибка. Координаты (" + to_string(x) + "," + to_string(y) + ") вне поля.";
    }
    if (map_->isCellOccupied(x, y) || (x == base_->getX() && y == base_->getY())) {
        return "Ошибка. Клетка (" + to_string(x) + "," + to_string(y) + ") уже занята.";
    }
    if (!base_->spendResources(cost)) {
        return "Ошибка. Недостаточно ресурсов для постройки " + buildingTypeStr + " (нужно " + to_string(cost) + ").";
    }

    auto building = make_shared<Building>(nextBuildingId_++, bType, buildingTypeStr, x, y, hp, cost);
    map_->addBuilding(building);
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "BASE",
            "Построено здание '" + buildingTypeStr + "' (ID=" + to_string(building->getId()) +
            ") на (" + to_string(x) + "," + to_string(y) + "), стоимость: " + to_string(cost)));
    }

    return "Построено здание '" + buildingTypeStr + "' (ID=" + to_string(building->getId()) +
        ") на (" + to_string(x) + "," + to_string(y) + ").";
}

string GameMediator::research(const string& techId) {
    if (techId.empty()) {
        return "Ошибка. Не указан идентификатор технологии.";
    }
    if (base_->hasResearch(techId)) {
        return "Ошибка. Технология '" + techId + "' уже изучена.";
    }
    const int researchCost = 80;
    if (!base_->spendResources(researchCost)) {
        return "Ошибка. Недостаточно ресурсов для исследования(нужно " + to_string(researchCost) + ").";
    }

    base_->addResearch(techId);
    if (techId == "attack_upgrade") {
        for (const auto& u : *base_) {
            if (u) u->boostAttack(5);
        }
    }
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "BASE",
            "Изучена технология '" + techId + "' (затрачено ресурсов: " + to_string(researchCost) + ")"));
    }
    return "Технология '" + techId + "' успешно изучена!";
}

string GameMediator::produceUnit(const string& unitTypeStr, int buildingId) {
    Building* building = map_->getBuildingById(buildingId);
    if (!building) {
        return "Ошибка. Здание с ID=" + to_string(buildingId) + " не найдено.";
    }
    UnitType uType;
    if (!parseUnitType(unitTypeStr, uType)) {
        return "Ошибка. Неизвестный тип юнита: " + unitTypeStr;
    }
    if (!building->canProduce(uType)) {
        return "Ошибка. Здание '" + building->getTypeName() + "' не может производить '" + unitTypeStr + "'.";
    }
    const int dx[] = { 1, -1, 0, 0 };
    const int dy[] = { 0, 0, 1, -1 };
    for (int i = 0; i < 4; ++i) {
        int nx = building->getX() + dx[i];
        int ny = building->getY() + dy[i];
        if (map_->isWithinBounds(nx, ny) && !map_->isCellOccupied(nx, ny) &&
            !(nx == base_->getX() && ny == base_->getY())) {
            return createUnit(unitTypeStr, nx, ny);
        }
    }
    return "Ошибка. Рядом со зданием ID=" + to_string(buildingId) + " нет свободной клетки для выпуска юнита.";
}

string GameMediator::getStats(const string& filter) const {
    ostringstream out;
    bool all = filter.empty();

    if (all || filter == "resources") {
        out << "БАЗА И РЕСУРСЫ\n"
            << "HP базы: " << base_->getHealth() << " Ресурсы: " << base_->getResources()
            << " Юнитов: " << base_->getUnitCount() << "/" << base_->getMaxUnits()
            << " Уничтожено: " << base_->getDestroyedUnits().size() << "\n"
            << "Изученные технологии: ";
        if (base_->getResearchedTechs().empty()) out << "нет";
        else {
            for (const auto& t : base_->getResearchedTechs()) out << t << " ";
        }
        out << "\n";
    }

    if (all || filter == "units") {
        out << "ЮНИТЫ НА КАРТЕ\n";
        if (base_->getUnitCount() == 0) out << "Нет живых юнитов.\n";
        for (const auto& u : *base_) {
            out << "ID=" << u->getId()
                << " Тип=" << static_cast<int>(u->getType())
                << " Поз=(" << u->getX() << "," << u->getY() << ")"
                << " HP=" << u->getHealthValue() << "/" << u->getMaxHealth()
                << " ATK=" << u->getAttackValue() << "\n";
        }
    }

    if (all || filter == "buildings") {
        out << "ЗДАНИЯ\n";
        if (map_->getBuildings().empty()) out << "Нет построек.\n";
        for (const auto& b : map_->getBuildings()) {
            out << "ID=" << b->getId()
                << " Тип=" << b->getTypeName()
                << " Поз=(" << b->getX() << "," << b->getY() << ")"
                << " HP=" << b->getHealth() << "/" << b->getMaxHealth()
                << " Ресурсы=" << b->getStoredResources() << "\n";
        }
    }

    if (!all && filter != "resources" && filter != "units" && filter != "buildings") {
        return "Ошибка. Неизвестный параметр статистики: " + filter;
    }

    return out.str();
}

void GameMediator::replaceState(std::shared_ptr<Base> newBase, std::shared_ptr<TerrainMap> newMap,
    int nextBuildingId, int turnNumber) {
    base_ = std::move(newBase);
    map_ = std::move(newMap);
    nextBuildingId_ = nextBuildingId;
    turnNumber_ = turnNumber;
    if (logger_) {
        if (base_) base_->setLogger(logger_);
        if (map_) map_->setLogger(logger_);
    }
}