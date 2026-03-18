#include "grid.h"

#include <iostream>
#include <iomanip>
#include "console_ui.h"

namespace {
    const char* cellGlyph(int value) {
        switch (value) {
        case 1: return "#"; // стена
        case 2: return "s"; // sand
        case 3: return "w"; // water
        default: return ".";
        }
    }
}

void resetBoolMask(bool mask[MAX_N][MAX_M], int N, int M) {
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < M; ++x)
            mask[y][x] = false;
}

void renderGrid(
    int N, int M,
    const int field[MAX_N][MAX_M],
    Pos start,
    const Pos exits[MAX_EXITS],
    int exitCount,
    Pos robot,
    Direction dir,
    const bool visited[MAX_N][MAX_M],
    const bool pathMask[MAX_N][MAX_M],
    const char* statusLine
) {
    std::cout << "    ";
    for (int x = 0; x < M; ++x) std::cout << std::setw(2) << x;
    std::cout << "\n";

    for (int y = 0; y < N; ++y) {
        std::cout << std::setw(3) << y << " ";
        for (int x = 0; x < M; ++x) {
            Pos p{ x, y };
            const char* out = cellGlyph(field[y][x]);

            if (robot == p) {
                out = robotGlyph(dir);
            }
            else if (start == p) {
                out = "S";
            }
            else if (isExit(exits, exitCount, p)) {
                out = "E";
            }
            else if (pathMask[y][x]) {
                out = "*";
            }
            else if (visited[y][x] && field[y][x] != 1) {
                out = "+";
            }

            std::cout << std::setw(2) << out;
        }
        std::cout << "\n";
    }

    std::cout << "\nЛегенда: S-старт E-выход #-стена s-песок w-вода +-обход *-путь\n";
    if (statusLine) std::cout << statusLine << "\n";
}
