#include "Units.h"
#include "LogEvent.h"

static void dealDamage(Unit& attacker, Unit& target) {
    int damage = attacker.getAttackValue();
    if (attacker.getLogger()) {
        attacker.getLogger()->log(LogEvent(LogLevel::INFO, "UNIT:" + attacker.getTypeName(),
            "Юнит ID=" + std::to_string(attacker.getId()) + " атакует цель ID=" +
            std::to_string(target.getId()) + " с базовой атакой " + std::to_string(damage)));
    }
    target.takeDamage(damage);
}

void DwarfGuard::attack(Unit& target) { dealDamage(*this, target); }

void ElfRanger::attack(Unit& target) { dealDamage(*this, target); }

void ElfHealer::attack(Unit& target) { dealDamage(*this, target); }

void OrcBerserker::attack(Unit& target) { dealDamage(*this, target); }

void GoblinGunner::attack(Unit& target) { dealDamage(*this, target); }

void DarkWarlock::attack(Unit& target) { dealDamage(*this, target); }

void Griffin::attack(Unit& target) { dealDamage(*this, target); }

void Gargoyle::attack(Unit& target) { dealDamage(*this, target); }