#include "manual.h"
#include "console_ui.h"
#include "grid.h"

#include <iostream>

void runManualMode(
    int N, int M,
    const int field[MAX_N][MAX_M],
    Pos start,
    const Pos exits[MAX_EXITS],
    int exitCount
) {
    bool visited[MAX_N][MAX_M]{};
    bool pathMask[MAX_N][MAX_M]{};
    Pos robot = start;
    Direction dir = Direction::Right;

    while (true) {
        clearScreen();
        renderGrid(N, M, field, start, exits, exitCount, robot, dir, visited, pathMask,
            "Ручной режим: W A S D - движение, Q - выход");

        if (isExit(exits, exitCount, robot)) {
            std::cout << "\nРобот достиг выхода!\n";
            break;
        }

        char c;
        std::cin >> c;
        int nx = robot.x;
        int ny = robot.y;
        if (c == 'q' || c == 'Q') break;
        if (c == 'w' || c == 'W') { ny--; dir = Direction::Up; }
        if (c == 's' || c == 'S') { ny++; dir = Direction::Down; }
        if (c == 'a' || c == 'A') { nx--; dir = Direction::Left; }
        if (c == 'd' || c == 'D') { nx++; dir = Direction::Right; }

        if (nx >= 0 && ny >= 0 && nx < M && ny < N && field[ny][nx] != 1) {
            robot = { nx, ny };
            visited[robot.y][robot.x] = true;
        }
    }
}
