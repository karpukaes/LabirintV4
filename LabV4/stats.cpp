#include "stats.h"
#include "console_ui.h"

#include <fstream>
#include <iomanip>
#include <iostream>

static void printOne(const SearchStats& s) {
    std::cout << "Алгоритм: " << s.algorithmName;
    if (!s.heuristicUsed.empty()) std::cout << " (" << s.heuristicUsed << ")";
    std::cout << "\n";
    std::cout << "Путь найден: " << (s.found ? "да" : "нет") << "\n";
    if (s.found) {
        std::cout << "Выбранный выход: #" << (s.reachedExitIndex + 1)
            << " (" << s.reachedExit.x << ", " << s.reachedExit.y << ")\n";
        std::cout << "Длина пути: " << s.pathLength << "\n";
        std::cout << "Стоимость пути: " << s.pathCost << "\n";
    }
    std::cout << "Посещено клеток: " << s.visitedCount << "\n";
    std::cout << "Время: " << std::fixed << std::setprecision(3) << s.elapsedMs << " мс\n";
}

void showStatsScreen(const SearchStats& stats) {
    clearScreen();
    printHeader("СТАТИСТИКА АЛГОРИТМА");
    printOne(stats);
}

void showCompareScreen(const std::vector<SearchStats>& statsList) {
    clearScreen();
    printHeader("СРАВНЕНИЕ АЛГОРИТМОВ");
    std::cout << std::left
        << std::setw(18) << "Алгоритм"
        << std::setw(10) << "Найден"
        << std::setw(10) << "Шаги"
        << std::setw(12) << "Стоимость"
        << std::setw(12) << "Посещено"
        << std::setw(12) << "Время, мс"
        << "\n";
    std::cout << std::string(74, '-') << "\n";
    for (const auto& s : statsList) {
        std::string name = s.algorithmName;
        if (!s.heuristicUsed.empty()) name += "-" + s.heuristicUsed;
        std::cout << std::setw(18) << name
            << std::setw(10) << (s.found ? "да" : "нет")
            << std::setw(10) << s.pathLength
            << std::setw(12) << s.pathCost
            << std::setw(12) << s.visitedCount
            << std::setw(12) << std::fixed << std::setprecision(3) << s.elapsedMs
            << "\n";
    }
}

bool saveCompareReportTxt(const char* filename, int N, int M, const std::vector<SearchStats>& statsList) {
    std::ofstream fout(filename);
    if (!fout) return false;
    fout << "СРАВНЕНИЕ АЛГОРИТМОВ\n";
    fout << "Размер поля: " << N << " x " << M << "\n\n";
    for (const auto& s : statsList) {
        fout << "Алгоритм: " << s.algorithmName;
        if (!s.heuristicUsed.empty()) fout << " (" << s.heuristicUsed << ")";
        fout << "\n";
        fout << "Путь найден: " << (s.found ? "да" : "нет") << "\n";
        fout << "Длина пути: " << s.pathLength << "\n";
        fout << "Стоимость пути: " << s.pathCost << "\n";
        fout << "Посещено клеток: " << s.visitedCount << "\n";
        fout << "Время: " << s.elapsedMs << " мс\n\n";
    }
    return true;
}

bool saveCompareReportCsv(const char* filename, const std::vector<SearchStats>& statsList) {
    std::ofstream fout(filename);
    if (!fout) return false;
    fout << "algorithm,heuristic,found,path_length,path_cost,visited_count,elapsed_ms,exit_x,exit_y\n";
    for (const auto& s : statsList) {
        fout << s.algorithmName << ','
            << s.heuristicUsed << ','
            << (s.found ? 1 : 0) << ','
            << s.pathLength << ','
            << s.pathCost << ','
            << s.visitedCount << ','
            << s.elapsedMs << ','
            << s.reachedExit.x << ','
            << s.reachedExit.y << '\n';
    }
    return true;
}
