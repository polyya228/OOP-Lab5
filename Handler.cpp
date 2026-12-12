#include "Handler.h"
#include "Command.h"
#include "GameFacade.h"
#include <sstream>
#include <vector>

using namespace std;

namespace {
    vector<string> tokenize(const string& str) {
        istringstream iss(str);
        vector<string> tokens;
        string word;
        while (iss >> word) {
            tokens.push_back(word);
        }
        return tokens;
    }

    bool parseInt(const string& str, int& outVal) {
        if (str.empty()) return false;
        size_t pos = 0;
        try {
            outVal = stoi(str, &pos);
            return pos == str.size();
        }
        catch (...) {
            return false;
        }
    }

    bool parseCoords(const string& str, int& outX, int& outY) {
        size_t comma = str.find(',');
        if (comma == string::npos || str.find(',', comma + 1) != string::npos) {
            return false;
        }
        string xStr = str.substr(0, comma);
        string yStr = str.substr(comma + 1);
        return parseInt(xStr, outX) && parseInt(yStr, outY);
    }
}

string HelpHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "help") {
        if (tokens.size() != 1) {
            return "Ошибка. Неверный формат команды. Ожидается: help";
        }
        HelpCommand command(facade_);
        return command.execute();
    }
    return passToNext(cmd);
}

string CreateHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "create") {
        int x = 0, y = 0;
        if (tokens.size() != 5 || tokens.at(1) != "unit" || tokens.at(3) != "at" || !parseCoords(tokens.at(4), x, y)) {
            return "Ошибка. Неверный синтаксис. Ожидается: create unit <type> at <x>,<y>";
        }
        CreateUnitCommand command(facade_, tokens.at(2), x, y);
        return command.execute();
    }
    return passToNext(cmd);
}

string MoveHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "move") {
        int id = 0, x = 0, y = 0;
        if (tokens.size() != 5 || tokens.at(1) != "unit" || !parseInt(tokens.at(2), id) ||
            tokens.at(3) != "to" || !parseCoords(tokens.at(4), x, y)) {
            return "Ошибка. Неверный синтаксис. Ожидается: move unit <id> to <x>,<y>";
        }
        MoveUnitCommand command(facade_, id, x, y);
        return command.execute();
    }
    return passToNext(cmd);
}

string AttackHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "attack") {
        int attackerId = 0, targetId = 0;
        if (tokens.size() != 5 || tokens.at(1) != "unit" || !parseInt(tokens.at(2), attackerId) ||
            tokens.at(3) != "target" || !parseInt(tokens.at(4), targetId)) {
            return "Ошибка. Неверный синтаксис. Ожидается: attack unit <id> target <id>";
        }
        AttackCommand command(facade_, attackerId, targetId);
        return command.execute();
    }
    return passToNext(cmd);
}

string CollectHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "collect") {
        int unitId = 0, resourceId = 0;
        if (tokens.size() != 5 || tokens.at(1) != "unit" || !parseInt(tokens.at(2), unitId) ||
            tokens.at(3) != "from" || !parseInt(tokens.at(4), resourceId)) {
            return "Ошибка. Неверный синтаксис. Ожидается: collect unit <id> from <resourceId>";
        }
        CollectResourceCommand command(facade_, unitId, resourceId);
        return command.execute();
    }
    return passToNext(cmd);
}

string HealHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "heal") {
        int healerId = 0, targetId = 0;
        if (tokens.size() != 5 || tokens.at(1) != "unit" || !parseInt(tokens.at(2), healerId) ||
            tokens.at(3) != "target" || !parseInt(tokens.at(4), targetId)) {
            return "Ошибка. Неверный синтаксис. Ожидается: heal unit <id> target <id>";
        }
        HealCommand command(facade_, healerId, targetId);
        return command.execute();
    }
    return passToNext(cmd);
}

string BuildHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "build") {
        int x = 0, y = 0;
        if (tokens.size() != 4 || tokens.at(2) != "at" || !parseCoords(tokens.at(3), x, y)) {
            return "Ошибка. Неверный синтаксис. Ожидается: build <buildingType> at <x>,<y>";
        }
        BuildBuildingCommand command(facade_, tokens.at(1), x, y);
        return command.execute();
    }
    return passToNext(cmd);
}

string ResearchHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "research") {
        if (tokens.size() != 2) {
            return "Ошибка. Неверный синтаксис. Ожидается: research <technologyId>";
        }
        ResearchCommand command(facade_, tokens.at(1));
        return command.execute();
    }
    return passToNext(cmd);
}

string DistributeHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "distribute") {
        int amount = 0;
        if (tokens.size() != 5 || tokens.at(2) != "to" || !parseInt(tokens.at(4), amount)) {
            return "Ошибка. Неверный синтаксис. Ожидается: distribute <resource> to <building> <amount>";
        }
        DistributeResourcesCommand command(facade_, tokens.at(1), tokens.at(3), amount);
        return command.execute();
    }
    return passToNext(cmd);
}

string ProduceHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "produce") {
        int buildingId = 0;
        if (tokens.size() != 4 || tokens.at(2) != "in" || !parseInt(tokens.at(3), buildingId)) {
            return "Ошибка. Неверный синтаксис. Ожидается: produce <unitType> in <buildingId>";
        }
        ProduceUnitCommand command(facade_, tokens.at(1), buildingId);
        return command.execute();
    }
    return passToNext(cmd);
}

string StatsHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "stats") {
        if (tokens.size() == 1) {
            StatsCommand command(facade_);
            return command.execute();
        }
        if (tokens.size() == 2) {
            StatsCommand command(facade_, tokens.at(1));
            return command.execute();
        }
        return "Ошибка. Неверный синтаксис. Ожидается: stats [units|buildings|resources]";
    }
    return passToNext(cmd);
}

string SetLoggerHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "set_logger") {
        if (tokens.size() == 2 && (tokens.at(1) == "console" || tokens.at(1) == "null")) {
            SetLoggerCommand command(facade_, tokens.at(1));
            return command.execute();
        }
        if (tokens.size() == 3 && tokens.at(1) == "file") {
            SetLoggerCommand command(facade_, tokens.at(1), tokens.at(2));
            return command.execute();
        }
        return "Ошибка. Неверный синтаксис. Ожидается: set_logger <console|file <path>|null>";
    }
    return passToNext(cmd);
}

string SetFormatHandler::handle(const string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "set_format") {
        if (tokens.size() != 2) {
            return "Ошибка. Неверный синтаксис. Ожидается: set_format <text|json|csv>";
        }
        SetFormatCommand command(facade_, tokens.at(1));
        return command.execute();
    }
    return passToNext(cmd);
}

string SaveHandler::handle(const std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "save") {
        if (tokens.size() != 2) {
            return "Ошибка. Неверный синтаксис. Ожидается: save <filename>";
        }
        SaveCommand command(facade_, tokens.at(1));
        return command.execute();
    }
    return passToNext(cmd);
}

string LoadHandler::handle(const std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens.at(0) == "load") {
        if (tokens.size() != 2) {
            return "Ошибка. Неверный синтаксис. Ожидается: load <filename>";
        }
        LoadCommand command(facade_, tokens.at(1));
        return command.execute();
    }
    return passToNext(cmd);
}