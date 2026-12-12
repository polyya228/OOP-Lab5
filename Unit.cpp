#include "Unit.h"
#include "LogEvent.h"
#include <algorithm>
#include <sstream>

using namespace std;

Unit::Unit(int id, std::shared_ptr<UnitTypeInfo> info, int startX, int startY)
    : id(id), info(info), currentHealth(info->maxHealth),
    currentAttack(info->baseAttack), currentMana(0), x(startX), y(startY) {}

void Unit::setPosition(int newX, int newY) { x = newX; y = newY; }
int Unit::getX() const { return x; }
int Unit::getY() const { return y; }
int Unit::getHealthValue() const { return currentHealth; }
int Unit::getId() const { return id; }
int Unit::getAttackValue() const { return currentAttack; }
int Unit::getManaValue() const { return currentMana; }
UnitType Unit::getType() const { return info->type; }
int Unit::getMaxHealth() const { return info->maxHealth; }
void Unit::restoreStats(int hp, int atk, int mana) {
    currentHealth = hp;
    currentAttack = atk;
    currentMana = mana;
}

void Unit::setLogger(std::shared_ptr<ILogger> logger) {
    logger_ = std::move(logger);
}

void Unit::move(int newX, int newY) {
    int oldX = x;
    int oldY = y;
    setPosition(newX, newY);
    if (logger_) {
        std::ostringstream oss;
        oss << *this << " переместился с (" << oldX << "," << oldY << ") на (" << newX << "," << newY << ")";
        logger_->log(LogEvent(LogLevel::INFO, "UNIT:" + getTypeName(), oss.str()));
    }
}

void Unit::subscribe(const std::shared_ptr<IObserver>& observer) {
    if (!observer) return;

    for (const auto& weak : observers_) {
        if (weak.lock() == observer) return;
    }
    observers_.push_back(observer);
}

void Unit::unsubscribe(const std::shared_ptr<IObserver>& observer) {
    observers_.erase(std::remove_if(observers_.begin(), observers_.end(),
        [&](const std::weak_ptr<IObserver>& weak) {
            return weak.expired() || weak.lock() == observer;
        }), observers_.end());
}
void Unit::notify(const UnitEvent& event) {
    const auto snapshot = observers_;
    for (const auto& weak : snapshot) {
        if (auto observer = weak.lock()) {
            observer->onUnitEvent(event);
        }
    }
}

void Unit::heal(int amount) {
    currentHealth += amount;
    if (currentHealth > info->maxHealth) currentHealth = info->maxHealth;
}

void Unit::boostAttack(int amount) {
    currentAttack += amount;
    cout << "(Unit) Атака увеличена на " << amount << ". Новая сила атаки: " << currentAttack << endl;
}

void Unit::boostMana(int amount) {
    currentMana += amount;
    cout << "(Unit) Мана увеличена на " << amount << ". Новое значение маны: " << currentMana << endl;
}

void Unit::takeDamage(int amount) {
    currentHealth -= amount;
    if (logger_) {
        logger_->log(LogEvent(LogLevel::INFO, "UNIT:" + getTypeName(),
            "Юнит ID=" + std::to_string(id) + " получил урон " +
            std::to_string(amount) + " (осталось HP: " + std::to_string(currentHealth) + ")"));
    }
    notify({ UnitEventType::Damaged, id, amount, std::chrono::system_clock::now() });
    if (currentHealth <= 0) {
        if (logger_) {
            logger_->log(LogEvent(LogLevel::ALERT, "UNIT:" + getTypeName(),
                "Юнит ID=" + std::to_string(id) + " уничтожен"));
        }
        notify({ UnitEventType::Destroyed, id, 0, std::chrono::system_clock::now() });
    }
}

std::string Unit::getTypeName() const {
    switch (info->type) {
    case UnitType::Infantry: return "Infantry";
    case UnitType::Archer: return "Archer";
    case UnitType::Mage: return "Mage";
    case UnitType::Flying: return "Flying";
    }
    return "Unknown";
}

bool Unit::parseUnitSpec(const std::string& input, std::string& outType, int& outX, int& outY) {
    std::istringstream iss(input);
    std::string type;
    int x = 0, y = 0;
    char extra = 0;
    if (!(iss >> type >> x >> y) || (iss >> extra)) {
        return false;
    }
    if (type != "infantry" && type != "archer" && type != "mage" && type != "flying") {
        return false;
    }
    outType = type;
    outX = x;
    outY = y;
    return true;
}

std::ostream& operator<<(std::ostream& os, const Unit& unit) {
    os << "Unit[ID=" << unit.id
        << ", Type=" << unit.getTypeName()
        << ", Pos=(" << unit.x << "," << unit.y << ")"
        << ", HP=" << unit.currentHealth << "/" << unit.info->maxHealth
        << ", ATK=" << unit.currentAttack << "]";
    return os;
}