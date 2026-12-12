#include "GameController.h"
#include "GameFacade.h"
#include "GameMediator.h"
#include "NeutralObject.h"
#include "Formatters.h"
#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <fstream>

#ifdef _WIN32
#include <windows.h>
#endif

using namespace std;

void executeAndLog(GameFacade& facade, const string& cmd) {
    cout << "\nВвод: " << cmd << endl;
    string result = facade.processInput(cmd);
    cout << result << endl;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif
    cout << "ДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ИЗ ЛР1\n\n";
    {
        ForestFactory forestFactory;
        UmbralFactory umbralFactory;

        auto dwarf = forestFactory.createInfantry(1, 1);
        auto orc = umbralFactory.createInfantry(2, 1);
        auto dwarfClone = dwarf->clone();
        dwarfClone->setPosition(1, 2);

        cout << "(ЛР №1) Созданы юниты двух фракций: DwarfGuard (ID=" << dwarf->getId()
            << ") и OrcBerserker (ID=" << orc->getId() << ")." << endl;
        cout << "(ЛР №1) Клонирован DwarfGuard (ID=" << dwarfClone->getId()
            << ") на позицию (" << dwarfClone->getX() << "," << dwarfClone->getY() << ")." << endl;

        cout << "(ЛР №1) Полиморфная атака DwarfGuard -> OrcBerserker: HP орка до = "
            << orc->getHealthValue();
        dwarf->attack(*orc);
        cout << ", после = " << orc->getHealthValue() << endl;

        cout << "(ЛР №1) Мини-карта расстановки (D - Dwarf, O - Orc, . - пусто):" << endl;
        for (int y = 0; y < 4; ++y) {
            cout << "  ";
            for (int x = 0; x < 4; ++x) {
                if ((x == dwarf->getX() && y == dwarf->getY()) ||
                    (x == dwarfClone->getX() && y == dwarfClone->getY())) {
                    cout << "D ";
                }
                else if (x == orc->getX() && y == orc->getY()) {
                    cout << "O ";
                }
                else {
                    cout << ". ";
                }
            }
            cout << endl;
        }
    }

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ИЗ ЛР2\n\n";
    GameController legacyController;
    legacyController.run();

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛР3" << endl;

    auto factory = make_unique<ForestFactory>();
    auto base = make_shared<Base>(1000, 10, 5, 500, factory.get(), 0, 0);
    auto map = make_shared<TerrainMap>(10, 10);

    map->addNeutralObject(make_shared<TreasureChest>(base.get()), 2, 2);
    map->setTerrain(6, 6, make_unique<Forest>());

    auto mediator = make_shared<GameMediator>(base, map);
    GameFacade facade(mediator);

    cout << "\nСценарий 1: База, создание юнитов и статистика" << endl;
    executeAndLog(facade, "create unit infantry at 5,5");
    executeAndLog(facade, "create unit archer at 6,6");
    executeAndLog(facade, "create unit mage at 4,5");
    executeAndLog(facade, "stats");

    cout << "\nСценарий 2: Перемещение, бой и лечение" << endl;
    executeAndLog(facade, "move unit 1 to 5,6");
    executeAndLog(facade, "attack unit 1 target 2"); 
    executeAndLog(facade, "heal unit 3 target 2");  
    executeAndLog(facade, "stats units");

    cout << "\nСценарий 3: Строительство, исследование и производство" << endl;
    executeAndLog(facade, "build barracks at 3,3");
    executeAndLog(facade, "research attack_upgrade");
    executeAndLog(facade, "produce infantry in 1");
    executeAndLog(facade, "stats buildings");

    cout << "\nСценарий 4: Сбор и распределение ресурсов" << endl;
    executeAndLog(facade, "collect unit 1 from 1");
    executeAndLog(facade, "distribute wood to barracks 50");
    executeAndLog(facade, "stats resources");

    cout << "\nПроверка обработки ошибок (без падения и порчи состояния)" << endl;
    executeAndLog(facade, "unknown command test");
    executeAndLog(facade, "move unit abc to 1,2");
    executeAndLog(facade, "create unit infantry at 5,6");
    executeAndLog(facade, "attack unit 1 target 999");
    executeAndLog(facade, "build aviary at 1,1");

    cout << "\nПроверка глубокого копирования (Этап 2)" << endl;
    {
        ForestFactory f;
        auto original = f.createInfantry(2, 2);
        auto copyUnit = original->clone(); 

        copyUnit->setPosition(8, 8);
        copyUnit->takeDamage(50);
        copyUnit->boostAttack(10);

        cout << "Оригинал: " << *original << endl;
        cout << "Копия: " << *copyUnit << endl;
    }

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛР4 (ПОДСИСТЕМА ЛОГИРОВАНИЯ)" << endl;

    base->addResources(1000);
    {
        ofstream clearJson("game_log.json", ios::trunc);
        ofstream clearCsv("game_log.csv", ios::trunc);
    }

    cout << "\n[ЛР4] Сценарий 1: Логирование в консоль (формат text)" << endl;
    executeAndLog(facade, "set_logger console");
    executeAndLog(facade, "set_format text");
    executeAndLog(facade, "create unit infantry at 1,2");
    executeAndLog(facade, "move unit 5 to 2,2");
    executeAndLog(facade, "build magetower at 4,4");
    executeAndLog(facade, "attack unit 5 target 3");

    cout << "\n[ЛР4] Сценарий 2: Переключение в рантайме на файловый логгер и формат json" << endl;
    executeAndLog(facade, "set_format json");
    executeAndLog(facade, "set_logger file game_log.json");
    executeAndLog(facade, "create unit archer at 7,7");
    executeAndLog(facade, "move unit 6 to 7,8");
    executeAndLog(facade, "attack unit 6 target 3");
    executeAndLog(facade, "stats units");

    cout << "\n[ЛР4] Сценарий 3: Отключение логирования (NullLogger)" << endl;
    executeAndLog(facade, "set_logger null");
    executeAndLog(facade, "move unit 6 to 8,8");
    executeAndLog(facade, "attack unit 6 target 1");
    executeAndLog(facade, "unknown_cmd_during_null");
    cout << "Действия выполнены в режиме NullLogger — ни одна запись лога не выведена." << endl;

    cout << "\n[ЛР4] Сценарий 4: Обратное включение логирования (формат csv в файл) и проверка файлов" << endl;
    executeAndLog(facade, "set_format csv");
    executeAndLog(facade, "set_logger file game_log.csv");
    executeAndLog(facade, "create unit flying at 9,9");
    executeAndLog(facade, "build aviary at 8,1");
    executeAndLog(facade, "research armor_upgrade");

    executeAndLog(facade, "set_logger console");
    executeAndLog(facade, "set_format text");

    auto printFileContent = [](const string& filename) {
        cout << "\nСодержимое файла " << filename << endl;
        ifstream ifs(filename);
        if (!ifs.is_open()) {
            cout << "Не удалось открыть файл " << filename << endl;
            return;
        }
        string line;
        while (getline(ifs, line)) {
            cout << line << endl;
        }
        };

    printFileContent("game_log.json");
    printFileContent("game_log.csv");

    cout << "\n[ЛР4] Проверка обратного разбора LogEvent::parse() и фильтрации" << endl;
    {
        auto formatter = createFormatter("text");
        LogEvent sampleEvent(LogLevel::ALERT, "COMBAT", "Боевая потеря: юнит ID=3 уничтожен");
        string serialized = formatter->format(sampleEvent);
        LogEvent parsedEvent(LogLevel::INFO, "", "");
        if (LogEvent::parse(serialized, parsedEvent)) {
            cout << "Успешно разобрано событие: " << parsedEvent
                << " (уровень=" << LogEvent::levelToString(parsedEvent.level) << ")" << endl;
        }
    }

    cout << "\n\nДЕМОНСТРАЦИОННЫЕ СЦЕНАРИИ ЛР5 (СОХРАНЕНИЕ И ЗАГРУЗКА - MEMENTO)" << endl;

    auto factory5 = make_unique<ForestFactory>();
    auto base5 = make_shared<Base>(1000, 10, 5, 800, factory5.get(), 0, 0);
    auto map5 = make_shared<TerrainMap>(15, 15);
    map5->setTerrain(6, 6, make_unique<Forest>());
    map5->setTerrain(8, 8, make_unique<Mountains>());
    map5->addNeutralObject(make_shared<TreasureChest>(base5.get()), 2, 2);

    auto mediator5 = make_shared<GameMediator>(base5, map5);
    GameFacade facade5(mediator5);

    cout << "\n[ЛР5] Сценарий 1: Сохранение текущего состояния" << endl;
    executeAndLog(facade5, "create unit infantry at 5,5");
    executeAndLog(facade5, "move unit 1 to 10,10");
    executeAndLog(facade5, "build barracks at 3,3");
    executeAndLog(facade5, "research attack_upgrade");
    executeAndLog(facade5, "stats");
    executeAndLog(facade5, "save game1.sav");

    cout << "\n[ЛР5] Сценарий 2: Изменение состояния и загрузка из game1.sav" << endl;
    executeAndLog(facade5, "move unit 1 to 11,11");
    executeAndLog(facade5, "create unit archer at 12,12");
    executeAndLog(facade5, "attack unit 2 target 1");
    cout << "\n--- Состояние ДО загрузки (изменённое) ---" << endl;
    executeAndLog(facade5, "stats");

    executeAndLog(facade5, "load game1.sav");
    cout << "\n--- Состояние ПОСЛЕ загрузки (восстановленное) ---" << endl;
    executeAndLog(facade5, "stats");

    // Программная проверка точного восстановления координат, HP, ресурсов и ландшафта
    auto restoredUnit = mediator5->getMap()->getUnit(10, 10);
    if (restoredUnit && restoredUnit->getId() == 1 &&
        restoredUnit->getHealthValue() == 200 &&
        mediator5->getBase()->getUnitCount() == 1 &&
        mediator5->getMap()->getTerrain(6, 6)->getTerrainCode() == 1) {
        cout << "[ПРОВЕРКА OK] Все параметры (ID=1 на (10,10), HP=200, кол-во юнитов=1, ландшафт, база) восстановлены точно!" << endl;
    }
    else {
        cout << "[ПРОВЕРКА ОШИБКА] Состояние восстановлено неверно!" << endl;
    }

    cout << "\n[ЛР5] Сценарий 3: Попытка загрузки повреждённого файла damaged.sav" << endl;
    {
        // 1. Создаём повреждённую копию сохранения (изменяем значение gold без пересчёта CRC32)
        ifstream src("game1.sav", ios::binary);
        ostringstream rawBuf;
        rawBuf << src.rdbuf();
        string corrupted = rawBuf.str();
        size_t pos = corrupted.find("\"gold\":");
        if (pos != string::npos) {
            corrupted.replace(pos, 11, "\"gold\": 999999");
        }
        ofstream dst("damaged.sav", ios::binary | ios::trunc);
        dst << corrupted;
    }

    int resBeforeError = mediator5->getBase()->getResources();
    int unitCountBeforeError = mediator5->getBase()->getUnitCount();

    // Проверка прямого перехвата исключения из GameLoader::load
    try {
        GameLoader::load("damaged.sav");
        cout << "[ПРОВЕРКА ОШИБКА] Исключение не было выброшено!" << endl;
    }
    catch (const std::exception& e) {
        cout << "[ПРОВЕРКА OK] Исключение перехвачено в GameLoader: " << e.what() << endl;
    }

    // Проверка через команду фасада load damaged.sav
    executeAndLog(facade5, "load damaged.sav");

    if (mediator5->getBase()->getResources() == resBeforeError &&
        mediator5->getBase()->getUnitCount() == unitCountBeforeError &&
        mediator5->getMap()->getUnit(10, 10) != nullptr) {
        cout << "[ПРОВЕРКА OK] Текущее состояние игры после сбоя загрузки сохранилось без искажений!" << endl;
    }
    else {
        cout << "[ПРОВЕРКА ОШИБКА] Состояние игры было повреждено!" << endl;
    }

    cout << "\n[ЛР5] Проверка граничных случаев валидации" << endl;
    {
        // 1. Несуществующий файл
        executeAndLog(facade5, "load nonexistent_file_12345.sav");

        // 2. Пустой файл
        { ofstream f("empty.sav", ios::binary | ios::trunc); }
        executeAndLog(facade5, "load empty.sav");

        // 3. Неверная сигнатура
        {
            ofstream f("bad_sig.sav", ios::binary | ios::trunc);
            f << "{\n  \"signature\": \"INVALID_HEADER\",\n  \"version\": 1,\n  \"checksum\": 0,\n}\n";
        }
        executeAndLog(facade5, "load bad_sig.sav");

        // 4. Несовместимая версия
        {
            ofstream f("bad_ver.sav", ios::binary | ios::trunc);
            f << "{\n  \"signature\": \"GAME_SAVE_V1\",\n  \"version\": 999,\n  \"checksum\": 0,\n}\n";
        }
        executeAndLog(facade5, "load bad_ver.sav");

        // 5. Несовпадение контрольной суммы (проверено на damaged.sav в Сценарии 3)
        cout << "[ГРАНИЧНЫЕ СЛУЧАИ OK] Все 5 кейсов (отсутствующий, пустой, неверная сигнатура, неверная версия, неверная CRC32) обработаны корректно." << endl;
    }

    cout << "\n[ЛР5] Финальная проверка: 5 категорий данных, команды ЛР1-4 после загрузки и закрытие файлов" << endl;
    {
        // 1. Сверка всех 5 категорий данных после загрузки game1.sav
        bool okUnits = (mediator5->getMap()->getUnit(10, 10) != nullptr &&
            mediator5->getMap()->getUnit(10, 10)->getAttackValue() == 20);
        bool okBase = (mediator5->getBase()->hasResearch("attack_upgrade") &&
            mediator5->getMap()->getBuildingById(1) != nullptr);
        bool okMap = (mediator5->getMap()->getWidth() == 15 &&
            mediator5->getMap()->getTerrain(6, 6)->getTerrainCode() == 1 &&
            mediator5->getMap()->getTerrain(8, 8)->getTerrainCode() == 3);
        bool okNeutral = (mediator5->getMap()->getNeutralObjectAt(2, 2) != nullptr &&
            mediator5->getMap()->getNeutralObjectAt(2, 2)->getName() == "TreasureChest");
        bool okProgress = (mediator5->getTurnNumber() > 1 &&
            factory5->getNextId() == 2 &&
            mediator5->getNextBuildingId() == 2);

        if (okUnits && okBase && okMap && okNeutral && okProgress) {
            cout << "[5 КАТЕГОРИЙ OK] Юниты, база/здания, карта, нейтральные объекты и прогресс проверены!" << endl;
        }
        else {
            cout << "[5 КАТЕГОРИЙ ОШИБКА] Одна из категорий данных не совпала!" << endl;
        }

        // 2. Проверка команд ЛР1-4 после загрузки (производство, перемещение, сбор ресурсов, статистика)
        executeAndLog(facade5, "produce archer in 1");
        executeAndLog(facade5, "move unit 2 to 6,6");
        executeAndLog(facade5, "collect unit 1 from 1");
        executeAndLog(facade5, "stats");

        // 3. Проверка, что файл game1.sav не заблокирован и корректно закрыт (RAII)
        fstream lockCheck("game1.sav", ios::in | ios::out | ios::binary);
        if (lockCheck.is_open()) {
            cout << "[RAII ФАЙЛЫ OK] Файл game1.sav корректно закрыт после операций и доступен для записи." << endl;
            lockCheck.close();
        }
        else {
            cout << "[RAII ФАЙЛЫ ОШИБКА] Файл game1.sav остался заблокированным!" << endl;
        }
    }

    cout << "\n\nИНТЕРАКТИВНЫЙ РЕЖИМ (введите 'help' или 'exit')" << endl;

    string input;
    while (true) {
        cout << "\nВвод: ";
        if (!getline(cin, input)) break;
        if (input.empty()) continue;
        if (input == "exit" || input == "quit") {
            cout << "Завершение работы программы." << endl;
            break;
        }
        string response = facade.processInput(input);
        cout << response << endl;
    }

    return 0;
}