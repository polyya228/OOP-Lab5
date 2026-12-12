#pragma once
#include <memory>
#include <vector>
#include <algorithm>
#include <iostream>
#include <chrono>
#include <string>

enum class UnitEventType {
    Created,
    Damaged,
    Destroyed,
    Healed,
    Moved
};

struct UnitEvent {
    UnitEventType type;
    int unitId;
    int value = 0;
    std::chrono::system_clock::time_point timestamp = std::chrono::system_clock::now();
    std::string details = "";
};

class IObserver {
public:
    virtual void onUnitEvent(const UnitEvent& event) = 0;
    virtual ~IObserver() = default;
};

class ObserverAdapter : public IObserver {
public:
    void onUnitEvent(const UnitEvent&) override {}
};

class IObservable {
public:
    virtual void subscribe(const std::shared_ptr<IObserver>& observer) = 0;
    virtual void unsubscribe(const std::shared_ptr<IObserver>& observer) = 0;
    virtual void notify(const UnitEvent& event) = 0;
    virtual ~IObservable() = default;
};