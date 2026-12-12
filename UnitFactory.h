#pragma once
#include "Units.h"
#include <memory>

class UnitFactory {
protected: 
    mutable int nextId = 1;
public:
    virtual std::unique_ptr<Unit> createInfantry(int x, int y) const = 0;
    virtual std::unique_ptr<Unit> createArcher(int x, int y) const = 0;
    virtual std::unique_ptr<Unit> createMage(int x, int y) const = 0;
    virtual std::unique_ptr<Unit> createFlying(int x, int y) const = 0;
    virtual ~UnitFactory() = default;
    int getNextId() const { return nextId; }
    void setNextId(int id) const { nextId = id; }
};

class ForestFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createInfantry(int x, int y) const override {
        return std::make_unique<DwarfGuard>(nextId++, x, y);
    }
    std::unique_ptr<Unit> createArcher(int x, int y) const override {
        return std::make_unique<ElfRanger>(nextId++, x, y);
    }
    std::unique_ptr<Unit> createMage(int x, int y) const override {
        return std::make_unique<ElfHealer>(nextId++, x, y);
    }
    std::unique_ptr<Unit> createFlying(int x, int y) const override {
        return std::make_unique<Griffin>(nextId++, x, y);
    }
};

class UmbralFactory : public UnitFactory {
public:
    std::unique_ptr<Unit> createInfantry(int x, int y) const override {
        return std::make_unique<OrcBerserker>(nextId++, x, y);
    }
    std::unique_ptr<Unit> createArcher(int x, int y) const override {
        return std::make_unique<GoblinGunner>(nextId++, x, y);
    }
    std::unique_ptr<Unit> createMage(int x, int y) const override {
        return std::make_unique<DarkWarlock>(nextId++, x, y);
    }
    std::unique_ptr<Unit> createFlying(int x, int y) const override {
        return std::make_unique<Gargoyle>(nextId++, x, y);
    }
};