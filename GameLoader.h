#pragma once
#include <string>
#include "GameMemento.h"

class GameLoader {
private:
    static std::string unquote(const std::string& s);

public:
    static GameMemento load(const std::string& filename);
};