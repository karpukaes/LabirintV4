#include "bfs.h"
#include "console_ui.h"
#include "grid.h"
#include "path_utils.h"

#include <chrono>
#include <queue>

SearchStats runBFS(
    int N, int M,
    const int field[MAX_N][MAX_M],
    Pos start,
    const Pos exits[MAX_EXITS],
    int exitCount,
    const AnimationSettings& anim
) {
    SearchStats stats;
    stats.algorithmName = "BFS";

    bool visited[MAX_N][MAX_M]{};
    bool pathMask[MAX_N][MAX_M]{};
    Pos parent[MAX_N][MAX_M]{};

    std::queue<Pos> q;
    q.push(start);
    visited[start.y][start.x] = true;
    parent[start.y][start.x] = start;

    Pos foundExit{};
    bool found = false;

    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    auto t0 = std::chrono::high_resolution_clock::now();

    while (!q.empty()) {
        Pos cur = q.front(); q.pop();
        ++stats.visitedCount;

        if (isExit(exits, exitCount, cur)) {
            found = true;
            foundExit = cur;
            break;
        }

        if (anim.visualizeSearch) {
            clearScreen();
            renderGrid(N, M, field, start, exits, exitCount, cur, Direction::Right, visited, pathMask, "BFS: процесс поиска");
            sleepMs(anim.searchDelayMs);
        }

        for (int dir = 0; dir < 4; ++dir) {
            int nx = cur.x + dx[dir];
            int ny = cur.y + dy[dir];
            if (nx < 0 || ny < 0 || nx >= M || ny >= N) continue;
            if (visited[ny][nx]) continue;
            if (field[ny][nx] == 1) continue;
            visited[ny][nx] = true;
            parent[ny][nx] = cur;
            q.push({ nx, ny });
        }
    }

    auto t1 = std::chrono::high_resolution_clock::now();
    stats.elapsedMs = std::chrono::duration<double, std::milli>(t1 - t0).count();

    if (!found) return stats;

    Pos path[MAX_N * MAX_M]{};
    int pathLen = buildPath(start, foundExit, parent, path);
    fillPathMask(path, pathLen, pathMask, N, M);

    stats.found = true;
    stats.reachedExit = foundExit;
    stats.reachedExitIndex = findExitIndex(exits, exitCount, foundExit);
    stats.pathLength = pathLen - 1;
    stats.pathCost = computePathCost(path, pathLen, field);

    if (anim.animateRobot) {
        for (int i = 0; i < pathLen; ++i) {
            clearScreen();
            renderGrid(N, M, field, start, exits, exitCount, path[i], Direction::Right, visited, pathMask, "BFS: движение робота по пути");
            sleepMs(anim.moveDelayMs);
        }
    }
    else {
        clearScreen();
        renderGrid(N, M, field, start, exits, exitCount, start, Direction::Right, visited, pathMask, "BFS: итоговый путь");
    }

    return stats;
}
