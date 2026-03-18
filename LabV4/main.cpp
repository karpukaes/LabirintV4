#include <iostream>
#include <limits>
#include <string>
#include <vector>

#ifdef _WIN32
#include <windows.h>
#endif

#include "astar.h"
#include "bfs.h"
#include "console_ui.h"
#include "dijkstra.h"
#include "io.h"
#include "manual.h"
#include "stats.h"

static AnimationSettings askAnimationSettings() {
    AnimationSettings s;
    int choice = 2;
    std::cout << "\nВыберите скорость анимации:\n";
    std::cout << "1 - Медленно\n2 - Нормально\n3 - Быстро\n4 - Только итог\n5 - Без анимации\n";
    std::cout << "Ваш выбор: ";
    std::cin >> choice;
    switch (choice) {
    case 1: s = { true, true, 60, 180 }; break;
    case 2: s = { true, true, 20, 100 }; break;
    case 3: s = { true, true, 5, 25 }; break;
    case 4: s = { false, false, 0, 0 }; break;
    case 5: s = { false, false, 0, 0 }; break;
    default: break;
    }
    return s;
}

static HeuristicType askHeuristic() {
    int choice = 1;
    std::cout << "\nВыберите эвристику A*:\n";
    std::cout << "1 - Manhattan\n2 - Euclidean\n3 - Chebyshev\n4 - Zero\n";
    std::cout << "Ваш выбор: ";
    std::cin >> choice;
    switch (choice) {
    case 2: return HeuristicType::Euclidean;
    case 3: return HeuristicType::Chebyshev;
    case 4: return HeuristicType::Zero;
    default: return HeuristicType::Manhattan;
    }
}

static void batchMode() {
    int count = 0;
    std::cout << "Сколько файлов сценариев загрузить? ";
    std::cin >> count;
    if (count <= 0) return;

    std::vector<std::string> files(count);
    for (int i = 0; i < count; ++i) {
        std::cout << "Файл " << (i + 1) << ": ";
        std::cin >> files[i];
    }

    HeuristicType ht = askHeuristic();
    AnimationSettings noAnim{};
    noAnim.visualizeSearch = false;
    noAnim.animateRobot = false;
    noAnim.searchDelayMs = 0;
    noAnim.moveDelayMs = 0;

    struct Agg {
        int runs = 0;
        int found = 0;
        double ms = 0;
        double visited = 0;
        double cost = 0;
        double steps = 0;
    } bfsAgg, dijAgg, astAgg;

    for (const auto& fn : files) {
        int N, M, field[MAX_N][MAX_M]{};
        Pos start;
        Pos exits[MAX_EXITS]{};
        int exitCount = 0;
        if (!loadScenario(fn.c_str(), N, M, field, start, exits, exitCount)) {
            std::cout << "Не удалось загрузить: " << fn << "\n";
            continue;
        }
        SearchStats b = runBFS(N, M, field, start, exits, exitCount, noAnim);
        SearchStats d = runDijkstra(N, M, field, start, exits, exitCount, noAnim);
        SearchStats a = runAStar(N, M, field, start, exits, exitCount, noAnim, ht);

        auto upd = [](Agg& agg, const SearchStats& s) {
            agg.runs++;
            if (s.found) agg.found++;
            agg.ms += s.elapsedMs;
            agg.visited += s.visitedCount;
            agg.cost += s.pathCost;
            agg.steps += s.pathLength;
        };
        upd(bfsAgg, b); upd(dijAgg, d); upd(astAgg, a);
    }

    clearScreen();
    printHeader("ПАКЕТНОЕ ТЕСТИРОВАНИЕ");
    auto printAgg = [](const char* name, const Agg& a) {
        if (a.runs == 0) return;
        std::cout << name << ":\n";
        std::cout << "  Сценариев: " << a.runs << "\n";
        std::cout << "  Успешных запусков: " << a.found << "\n";
        std::cout << "  Среднее время: " << (a.ms / a.runs) << " мс\n";
        std::cout << "  Среднее число посещённых клеток: " << (a.visited / a.runs) << "\n";
        std::cout << "  Средняя длина пути: " << (a.steps / a.runs) << "\n";
        std::cout << "  Средняя стоимость пути: " << (a.cost / a.runs) << "\n\n";
    };

    printAgg("BFS", bfsAgg);
    printAgg("Dijkstra", dijAgg);
    printAgg("A*", astAgg);

    std::cout << "Сохранить сводный CSV? (1/0): ";
    int save = 0; std::cin >> save;
    if (save) {
        // Пересчитываем по отдельным сценарием для таблицы.
        std::vector<SearchStats> allRows;
        for (const auto& fn : files) {
            int N, M, field[MAX_N][MAX_M]{};
            Pos start;
            Pos exits[MAX_EXITS]{};
            int exitCount = 0;
            if (!loadScenario(fn.c_str(), N, M, field, start, exits, exitCount)) continue;
            allRows.push_back(runBFS(N, M, field, start, exits, exitCount, noAnim));
            allRows.push_back(runDijkstra(N, M, field, start, exits, exitCount, noAnim));
            allRows.push_back(runAStar(N, M, field, start, exits, exitCount, noAnim, ht));
        }
        std::string out;
        std::cout << "Имя файла CSV: ";
        std::cin >> out;
        saveCompareReportCsv(out.c_str(), allRows);
    }
}

int main() {
#ifdef _WIN32
    SetConsoleCP(65001);
    SetConsoleOutputCP(65001);
    setlocale(LC_ALL, "RU");
#endif
    std::setlocale(LC_ALL, ".UTF-8");
    setlocale(LC_ALL, "RU");

    while (true) {
        clearScreen();
        printHeader("Проект: Робот в лабиринте — Stage 5");
        std::cout << "1 - Загрузить сценарий из файла\n";
        std::cout << "2 - Пакетное тестирование\n";
        std::cout << "0 - Выход\n";
        std::cout << "Ваш выбор: ";

        int mainChoice = 0;
        std::cin >> mainChoice;
        if (mainChoice == 0) break;
        if (mainChoice == 2) {
            batchMode();
            waitForEnter();
            continue;
        }
        if (mainChoice != 1) continue;

        std::string filename;
        std::cout << "Введите имя файла сценария: ";
        std::cin >> filename;

        int N = 0, M = 0;
        int field[MAX_N][MAX_M]{};
        Pos start{};
        Pos exits[MAX_EXITS]{};
        int exitCount = 0;

        if (!loadScenario(filename.c_str(), N, M, field, start, exits, exitCount)) {
            std::cout << "Не удалось загрузить файл сценария.\n";
            waitForEnter();
            continue;
        }

        while (true) {
            clearScreen();
            printHeader("Режимы работы");
            std::cout << "1 - Ручной режим\n";
            std::cout << "2 - BFS\n";
            std::cout << "3 - Dijkstra\n";
            std::cout << "4 - A*\n";
            std::cout << "5 - Сравнение BFS / Dijkstra / A*\n";
            std::cout << "0 - Назад\n";
            std::cout << "Ваш выбор: ";
            int mode = 0;
            std::cin >> mode;
            if (mode == 0) break;
            if (mode == 1) {
                runManualMode(N, M, field, start, exits, exitCount);
                waitForEnter();
                continue;
            }

            AnimationSettings anim = askAnimationSettings();
            if (mode == 2) {
                SearchStats s = runBFS(N, M, field, start, exits, exitCount, anim);
                showStatsScreen(s);
                waitForEnter();
            }
            else if (mode == 3) {
                SearchStats s = runDijkstra(N, M, field, start, exits, exitCount, anim);
                showStatsScreen(s);
                waitForEnter();
            }
            else if (mode == 4) {
                HeuristicType ht = askHeuristic();
                SearchStats s = runAStar(N, M, field, start, exits, exitCount, anim, ht);
                showStatsScreen(s);
                waitForEnter();
            }
            else if (mode == 5) {
                HeuristicType ht = askHeuristic();
                std::vector<SearchStats> all;
                all.push_back(runBFS(N, M, field, start, exits, exitCount, anim));
                all.push_back(runDijkstra(N, M, field, start, exits, exitCount, anim));
                all.push_back(runAStar(N, M, field, start, exits, exitCount, anim, ht));
                showCompareScreen(all);
                std::cout << "\nСохранить отчёт? 1 - txt, 2 - csv, 0 - нет: ";
                int saveChoice = 0;
                std::cin >> saveChoice;
                if (saveChoice == 1 || saveChoice == 2) {
                    std::string out;
                    std::cout << "Имя файла: ";
                    std::cin >> out;
                    if (saveChoice == 1) saveCompareReportTxt(out.c_str(), N, M, all);
                    else saveCompareReportCsv(out.c_str(), all);
                }
                waitForEnter();
            }
        }
    }

    return 0;
}
