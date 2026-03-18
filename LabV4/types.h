#pragma once

#include "config.h"
#include <string>

// Координаты клетки. Весь проект использует 0-based индексацию внутри кода.
struct Pos {
    int x = 0;
    int y = 0;
};

inline bool operator==(const Pos& a, const Pos& b) { return a.x == b.x && a.y == b.y; }
inline bool operator!=(const Pos& a, const Pos& b) { return !(a == b); }

// Направление нужно для ручного режима и для отрисовки робота.
enum class Direction {
    Up,
    Right,
    Down,
    Left
};

// Тип эвристики для A*.
enum class HeuristicType {
    Manhattan = 1,
    Euclidean = 2,
    Chebyshev = 3,
    Zero = 4
};

inline const char* heuristicName(HeuristicType h) {
    switch (h) {
    case HeuristicType::Manhattan: return "Manhattan";
    case HeuristicType::Euclidean: return "Euclidean";
    case HeuristicType::Chebyshev: return "Chebyshev";
    case HeuristicType::Zero: return "Zero";
    default: return "Unknown";
    }
}

// Настройки визуализации.
struct AnimationSettings {
    bool visualizeSearch = true;   // показывать процесс обхода клеток.
    bool animateRobot = true;      // показывать движение по найденному пути.
    int searchDelayMs = 20;        // задержка между шагами поиска.
    int moveDelayMs = 100;         // задержка между шагами робота.
};

// Статистика работы алгоритма.
struct SearchStats {
    bool found = false;
    int visitedCount = 0;      // сколько клеток было извлечено/обработано алгоритмом.
    int pathLength = 0;        // длина пути в шагах.
    int pathCost = 0;          // стоимость найденного маршрута.
    double elapsedMs = 0.0;    // время работы.

    Pos reachedExit{};         // фактически выбранный выход.
    int reachedExitIndex = -1; // индекс выхода в массиве exits.

    std::string algorithmName;
    std::string heuristicUsed; // важно для A* и пакетного тестирования.
};

// Проверка: является ли клетка одним из выходов.
inline bool isExit(const Pos exits[MAX_EXITS], int exitCount, Pos p) {
    for (int i = 0; i < exitCount; ++i) {
        if (exits[i] == p) return true;
    }
    return false;
}

inline int findExitIndex(const Pos exits[MAX_EXITS], int exitCount, Pos p) {
    for (int i = 0; i < exitCount; ++i) {
        if (exits[i] == p) return i;
    }
    return -1;
}

// Стоимость входа в клетку.
// 0 - свободно, цена 1
// 1 - стена, недоступно
// 2 - песок, цена 3
// 3 - вода, цена 5
inline int cellCost(int value) {
    switch (value) {
    case 0: return 1;
    case 2: return 3;
    case 3: return 5;
    default: return INF_COST;
    }
}

