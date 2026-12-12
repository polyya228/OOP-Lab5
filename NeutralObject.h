#pragma once
#include "Unit.h"
#include "ILogger.h"
#include "LogEvent.h"
#include <memory>
#include <iostream>
#include <unordered_map>
#include <ostream> 
#include <string>

using namespace std;

class Base;

//методы принимают Unit& (не const), потому что
//стратегии меняют юнита (лечат, наносят урон, увеличивают атаку).
class InteractionStrategy {
public:
    virtual void apply(Unit& unit) = 0;
    virtual ~InteractionStrategy() = default;
};

class AttackBoostStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "(Strategy) Увеличение атаки для юнита " << unit.getId() << endl;
        unit.boostAttack(10);
    }
};

class HealthRestoreStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "(Strategy) Восстановление здоровья для юнита " << unit.getId() << endl;
        unit.heal(50);
    }
};

class ManaBoostStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "(Strategy) Увеличение маны для юнита " << unit.getId() << endl;
        unit.boostMana(20);
    }
};

class DamageStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "(Strategy) Получение урона юнитом " << unit.getId() << endl;
        unit.takeDamage(20);
    }
};

class ResourceStrategy : public InteractionStrategy {
private:
    Base* base;
public:
    ResourceStrategy(Base* b) : base(b) {}
    void apply(Unit& unit) override;
};

class FullHealStrategy : public InteractionStrategy {
public:
    void apply(Unit& unit) override {
        cout << "(Strategy) Полное восстановление здоровья для юнита " << unit.getId() << endl;
        unit.heal(unit.getMaxHealth());  
    }
};


class NeutralObject {
protected:
    std::shared_ptr<InteractionStrategy> strategy;
    std::shared_ptr<ILogger> logger_;
    void logInteraction(const Unit& unit, const std::string& details) const {
        if (logger_) {
            std::ostringstream oss;
            oss << *this << " взаимодействует с " << unit << ": " << details;
            logger_->log(LogEvent(LogLevel::INFO, "ENV", oss.str()));
        }
    }
public:
    NeutralObject(std::shared_ptr<InteractionStrategy> s) : strategy(std::move(s)) {}
    virtual void interact(Unit& unit) = 0;
    virtual ~NeutralObject() = default;

    void setLogger(std::shared_ptr<ILogger> logger) { logger_ = std::move(logger); }

    virtual std::string getName() const = 0;
    static bool parseType(const std::string& input, std::string& outName);
    friend std::ostream& operator<<(std::ostream& os, const NeutralObject& obj);
};

class TreasureChest : public NeutralObject {
public:
    TreasureChest(Base* base) : NeutralObject(std::make_shared<ResourceStrategy>(base)) {}
    void interact(Unit& unit) override {
        logInteraction(unit, "начисление ресурсов базе");
        strategy->apply(unit);
    }
    std::string getName() const override { return "TreasureChest"; }
};

class Trap : public NeutralObject {
public:
    Trap() : NeutralObject(std::make_shared<DamageStrategy>()) {}
    void interact(Unit& unit) override {
        logInteraction(unit, "срабатывание ловушки (урон по юниту)");
        strategy->apply(unit);
    }
    std::string getName() const override { return "Trap"; }
};

class Altar : public NeutralObject {
private:
    std::unordered_map<UnitType, std::shared_ptr<InteractionStrategy>> strategyMap;
public:
    Altar() : NeutralObject(nullptr) {
        strategyMap[UnitType::Infantry] = std::make_shared<AttackBoostStrategy>();
        strategyMap[UnitType::Archer] = std::make_shared<ManaBoostStrategy>();
        strategyMap[UnitType::Mage] = std::make_shared<ManaBoostStrategy>();
        strategyMap[UnitType::Flying] = std::make_shared<HealthRestoreStrategy>();
    }

    void registerStrategy(UnitType type, std::shared_ptr<InteractionStrategy> s) {
        strategyMap[type] = std::move(s);
    }

    void interact(Unit& unit) override {
        auto it = strategyMap.find(unit.getType());
        if (it != strategyMap.end() && it->second) {
            logInteraction(unit, "применение усиления алтаря");
            strategy = it->second;
            strategy->apply(unit);
        }
        else {
            cout << "(Altar) Стратегия для данного типа юнита не зарегистрирована." << endl;
        }
    }

    std::string getName() const override { return "Altar"; }
};

class EnergySource : public NeutralObject {
public:
    EnergySource() : NeutralObject(std::make_shared<FullHealStrategy>()) {}
    void interact(Unit& unit) override {
        logInteraction(unit, "полное восстановление здоровья");
        strategy->apply(unit);
    }
    std::string getName() const override { return "EnergySource"; }
};

inline Unit& operator+(Unit& unit, TreasureChest& chest) {
    chest.interact(unit);
    return unit;
}

inline Unit& operator-(Unit& unit, Trap& trap) {
    trap.interact(unit);
    return unit;
}

inline Unit& operator*(Unit& unit, Altar& altar) {
    altar.interact(unit);
    return unit;
}

inline Unit& operator/(Unit& unit, EnergySource& source) {
    source.interact(unit);
    return unit;
}