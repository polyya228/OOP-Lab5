#include "GameLoader.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <stdexcept>

std::string GameLoader::unquote(const std::string& s) {
    if (s.size() < 2 || s.front() != '"' || s.back() != '"')
        throw std::runtime_error("Ошибка валидации: ожидалась строка в кавычках, получено: " + s);
    return s.substr(1, s.size() - 2);
}

GameMemento GameLoader::load(const std::string& filename) {
    if (filename.empty()) {
        throw std::invalid_argument("Ошибка валидации: пустое имя файла.");
    }

    // Шаг 6: обязательная предварительная валидация файла до начала десериализации
    if (!FileValidator::validate(filename)) {
        throw std::runtime_error("Ошибка валидации: файл '" + filename + "' не найден, повреждён или имеет неверный формат.");
    }

    std::ifstream in(filename, std::ios::in | std::ios::binary);
    if (!in.is_open()) {
        throw std::runtime_error("Ошибка валидации: не удалось открыть файл " + filename);
    }

    auto readLine = [&]() -> std::string {
        std::string line;
        if (!std::getline(in, line)) throw std::runtime_error("Ошибка валидации: неожиданный конец файла.");
        if (!line.empty() && line.back() == '\r') line.pop_back();
        return line;
        };

    if (readLine() != "{") throw std::runtime_error("Ошибка валидации: ожидался JSON-объект.");

    // 1. Проверка заголовка (signature, version, checksum)
    std::string k, sigRaw, verRaw, crcRaw;
    {
        std::istringstream iss(readLine());
        iss >> k >> sigRaw;
        if (k != "\"signature\":" || sigRaw.back() != ',') throw std::runtime_error("Ошибка валидации: нет signature.");
        sigRaw.pop_back();
        if (!FileValidator::validateSignature(unquote(sigRaw)))
            throw std::runtime_error("Ошибка валидации: неверная сигнатура файла.");
    }
    int version = 0;
    {
        std::istringstream iss(readLine());
        iss >> k >> verRaw;
        if (k != "\"version\":" || verRaw.back() != ',') throw std::runtime_error("Ошибка валидации: нет version.");
        verRaw.pop_back();
        version = std::stoi(verRaw);
        if (!FileValidator::validateVersion(version))
            throw std::runtime_error("Ошибка валидации: неподдерживаемая версия формата.");
    }
    uint32_t expectedCrc = 0;
    {
        std::istringstream iss(readLine());
        iss >> k >> crcRaw;
        if (k != "\"checksum\":" || crcRaw.back() != ',') throw std::runtime_error("Ошибка валидации: нет checksum.");
        crcRaw.pop_back();
        expectedCrc = static_cast<uint32_t>(std::stoul(crcRaw));
    }

    // 2. Считываем тело до закрывающей '}' и сверяем контрольную сумму CRC32
    std::ostringstream payloadBuf;
    std::vector<std::string> lines;
    while (true) {
        std::string line = readLine();
        if (line == "}") break;
        lines.push_back(line);
        payloadBuf << line << '\n';
    }
    if (!FileValidator::validateChecksum(payloadBuf.str(), expectedCrc))
        throw std::runtime_error("Ошибка валидации: контрольная сумма не совпадает (файл повреждён).");

    // 3. Десериализация 5 категорий данных
    size_t idx = 0;
    BaseData base;
    {
        std::istringstream iss(lines.at(idx++));
        std::string t, comma;
        iss >> k >> t >> k >> base.health >> comma >> k >> base.defenseLevel >> comma
            >> k >> base.maxUnits >> comma >> k >> base.currentUnits >> comma
            >> k >> base.wood >> comma >> k >> base.metal >> comma
            >> k >> base.gold >> comma >> k >> base.energy >> comma
            >> k >> base.x >> comma >> k >> base.y;
        if (!iss || base.health <= 0 || base.maxUnits <= 0)
            throw std::runtime_error("Ошибка валидации: некорректные данные базы.");
    }
    {
        std::istringstream iss(lines.at(idx++));
        std::string tok;
        iss >> k >> tok;
        while (iss >> tok && tok != "],") base.destroyedUnits.push_back(std::stoi(tok));
    }
    {
        std::istringstream iss(lines.at(idx++));
        std::string tok;
        iss >> k >> tok;
        while (iss >> tok && tok != "],") base.researchedTechs.push_back(unquote(tok));
    }

    if (lines.at(idx++) != "  \"buildings\": [") throw std::runtime_error("Ошибка валидации: секция buildings.");
    while (lines.at(idx) != "  ],") {
        std::istringstream iss(lines.at(idx++));
        BuildingData bd;
        std::string t, comma, typeStr;
        iss >> t >> k >> bd.id >> comma >> k >> typeStr >> k >> bd.health >> comma
            >> k >> bd.maxHealth >> comma >> k >> bd.x >> comma >> k >> bd.y >> comma
            >> k >> bd.level >> comma >> k >> bd.buildProgress >> comma
            >> k >> bd.buildCost >> comma >> k >> bd.storedResources;
        if (!iss || bd.id <= 0 || bd.health <= 0) throw std::runtime_error("Ошибка валидации: здание.");
        typeStr.pop_back();
        bd.type = unquote(typeStr);
        base.buildings.push_back(std::move(bd));
    }
    ++idx;

    MapData map;
    {
        std::istringstream iss(lines.at(idx++));
        std::string t, comma;
        iss >> k >> t >> k >> map.width >> comma >> k >> map.height >> comma >> k >> t;
        if (!iss || map.width <= 0 || map.height <= 0) throw std::runtime_error("Ошибка валидации: размеры карты.");
        map.terrainTypes.assign(map.height, std::vector<int>(map.width, 0));
        for (int y = 0; y < map.height; ++y)
            for (int x = 0; x < map.width; ++x) {
                if (!(iss >> map.terrainTypes[y][x]) || map.terrainTypes[y][x] < 0 || map.terrainTypes[y][x] > 3)
                    throw std::runtime_error("Ошибка валидации: код ландшафта.");
            }
    }

    if (lines.at(idx++) != "  \"units\": [") throw std::runtime_error("Ошибка валидации: секция units.");
    std::vector<UnitData> units;
    while (lines.at(idx) != "  ],") {
        std::istringstream iss(lines.at(idx++));
        UnitData u;
        std::string t, comma, typeStr, ordStr, stStr;
        iss >> t >> k >> u.id >> comma >> k >> typeStr >> k >> u.health >> comma
            >> k >> u.attack >> comma >> k >> u.armor >> comma >> k >> u.x >> comma >> k >> u.y >> comma
            >> k >> ordStr >> k >> u.actionPoints >> comma >> k >> stStr;
        if (!iss || u.id <= 0 || u.health <= 0) throw std::runtime_error("Ошибка валидации: юнит.");
        typeStr.pop_back(); ordStr.pop_back();
        u.type = unquote(typeStr);
        u.currentOrder = unquote(ordStr);
        u.state = unquote(stStr);
        units.push_back(std::move(u));
    }
    ++idx;

    if (lines.at(idx++) != "  \"neutrals\": [") throw std::runtime_error("Ошибка валидации: секция neutrals.");
    std::vector<NeutralObjectData> neutrals;
    while (lines.at(idx) != "  ],") {
        std::istringstream iss(lines.at(idx++));
        NeutralObjectData n;
        std::string t, comma, typeStr;
        int usedInt = 0;
        iss >> t >> k >> typeStr >> k >> n.x >> comma >> k >> n.y >> comma
            >> k >> usedInt >> comma >> k >> n.charges;
        if (!iss) throw std::runtime_error("Ошибка валидации: нейтральный объект.");
        typeStr.pop_back();
        n.type = unquote(typeStr);
        n.isUsed = (usedInt != 0);
        neutrals.push_back(std::move(n));
    }
    ++idx;

    GameProgressData prog;
    {
        std::istringstream iss(lines.at(idx++));
        std::string t, comma, resStr;
        iss >> k >> t >> k >> resStr >> k >> prog.researchProgress >> comma
            >> k >> prog.turnNumber >> comma >> k >> prog.nextUnitId >> comma >> k >> prog.nextBuildingId;
        if (!iss || prog.turnNumber < 1) throw std::runtime_error("Ошибка валидации: прогресс.");
        resStr.pop_back();
        prog.currentResearch = unquote(resStr);
    }
    {
        std::istringstream iss(lines.at(idx++));
        std::string tok;
        iss >> k >> tok;
        while (iss >> tok && tok != "],") prog.productionQueue.push_back(unquote(tok));
    }
    {
        std::istringstream iss(lines.at(idx++));
        std::string tok;
        iss >> k >> tok;
        while (iss >> tok && tok != "]") prog.activeMissions.push_back(unquote(tok));
    }

    return GameMemento(std::move(units), std::move(base), std::move(map),
        std::move(neutrals), std::move(prog), version, expectedCrc);
}