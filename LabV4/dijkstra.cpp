#include "dijkstra.h"
#include "console_ui.h"
#include "grid.h"
#include "path_utils.h"

#include <chrono>
#include <queue>
#include <vector>

struct DNode {
    int dist;
    Pos p;
    bool operator<(const DNode& other) const { return dist > other.dist; }
};

SearchStats runDijkstra(
    int N, int M,
    const int field[MAX_N][MAX_M],
    Pos start,
    const Pos exits[MAX_EXITS],
    int exitCount,
    const AnimationSettings& anim
) {
    SearchStats stats;
    stats.algorithmName = "Dijkstra";

    int dist[MAX_N][MAX_M];
    bool closed[MAX_N][MAX_M]{};
    bool pathMask[MAX_N][MAX_M]{};
    Pos parent[MAX_N][MAX_M]{};
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < M; ++x)
            dist[y][x] = INF_COST;

    std::priority_queue<DNode> pq;
    dist[start.y][start.x] = 0;
    parent[start.y][start.x] = start;
    pq.push({ 0, start });

    Pos foundExit{};
    bool found = false;
    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };

    auto t0 = std::chrono::high_resolution_clock::now();

    while (!pq.empty()) {
        DNode node = pq.top(); pq.pop();
        Pos cur = node.p;
        if (closed[cur.y][cur.x]) continue;
        closed[cur.y][cur.x] = true;
        ++stats.visitedCount;

        if (isExit(exits, exitCount, cur)) {
            found = true;
            foundExit = cur;
            break;
        }

        if (anim.visualizeSearch) {
            clearScreen();
            renderGrid(N, M, field, start, exits, exitCount, cur, Direction::Right, closed, pathMask, "Dijkstra: процесс поиска");
            sleepMs(anim.searchDelayMs);
        }

        for (int dir = 0; dir < 4; ++dir) {
            int nx = cur.x + dx[dir];
            int ny = cur.y + dy[dir];
            if (nx < 0 || ny < 0 || nx >= M || ny >= N) continue;
            if (field[ny][nx] == 1) continue;
            int w = cellCost(field[ny][nx]);
            int nd = dist[cur.y][cur.x] + w;
            if (nd < dist[ny][nx]) {
                dist[ny][nx] = nd;
                parent[ny][nx] = cur;
                pq.push({ nd, { nx, ny } });
            }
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
    stats.pathCost = dist[foundExit.y][foundExit.x];

    if (anim.animateRobot) {
        for (int i = 0; i < pathLen; ++i) {
            clearScreen();
            renderGrid(N, M, field, start, exits, exitCount, path[i], Direction::Right, closed, pathMask, "Dijkstra: движение робота по пути");
            sleepMs(anim.moveDelayMs);
        }
    }

    return stats;
}
