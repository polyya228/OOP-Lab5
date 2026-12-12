#pragma once
#include <string>
#include "GameEngine.h"

class GameSaver {
public:
    static void save(const GameEngine& engine, const std::string& filename);
};