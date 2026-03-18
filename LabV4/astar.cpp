#include "astar.h"
#include "console_ui.h"
#include "grid.h"
#include "path_utils.h"

#include <chrono>
#include <cmath>
#include <queue>

struct ANode {
    double f;
    int g;
    Pos p;
    bool operator<(const ANode& other) const { return f > other.f; }
};

static double hSingle(Pos a, Pos b, HeuristicType type) {
    int dx = std::abs(a.x - b.x);
    int dy = std::abs(a.y - b.y);
    switch (type) {
    case HeuristicType::Manhattan: return static_cast<double>(dx + dy);
    case HeuristicType::Euclidean: return std::sqrt(static_cast<double>(dx * dx + dy * dy));
    case HeuristicType::Chebyshev: return static_cast<double>((dx > dy) ? dx : dy);
    case HeuristicType::Zero: return 0.0;
    default: return 0.0;
    }
}

static double hClosest(Pos p, const Pos exits[MAX_EXITS], int exitCount, HeuristicType type) {
    double best = 1e18;
    for (int i = 0; i < exitCount; ++i) {
        double h = hSingle(p, exits[i], type);
        if (h < best) best = h;
    }
    return best;
}

SearchStats runAStar(
    int N, int M,
    const int field[MAX_N][MAX_M],
    Pos start,
    const Pos exits[MAX_EXITS],
    int exitCount,
    const AnimationSettings& anim,
    HeuristicType heuristicType
) {
    SearchStats stats;
    stats.algorithmName = "A*";
    stats.heuristicUsed = heuristicName(heuristicType);

    int gScore[MAX_N][MAX_M];
    bool closed[MAX_N][MAX_M]{};
    bool pathMask[MAX_N][MAX_M]{};
    Pos parent[MAX_N][MAX_M]{};
    for (int y = 0; y < N; ++y)
        for (int x = 0; x < M; ++x)
            gScore[y][x] = INF_COST;

    std::priority_queue<ANode> pq;
    gScore[start.y][start.x] = 0;
    parent[start.y][start.x] = start;
    pq.push({ hClosest(start, exits, exitCount, heuristicType), 0, start });

    const int dx[4] = { 1, -1, 0, 0 };
    const int dy[4] = { 0, 0, 1, -1 };
    Pos foundExit{};
    bool found = false;

    auto t0 = std::chrono::high_resolution_clock::now();

    while (!pq.empty()) {
        ANode node = pq.top(); pq.pop();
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
            renderGrid(N, M, field, start, exits, exitCount, cur, Direction::Right, closed, pathMask, "A*: процесс поиска");
            sleepMs(anim.searchDelayMs);
        }

        for (int dir = 0; dir < 4; ++dir) {
            int nx = cur.x + dx[dir];
            int ny = cur.y + dy[dir];
            if (nx < 0 || ny < 0 || nx >= M || ny >= N) continue;
            if (field[ny][nx] == 1) continue;
            int tentative = gScore[cur.y][cur.x] + cellCost(field[ny][nx]);
            if (tentative < gScore[ny][nx]) {
                gScore[ny][nx] = tentative;
                parent[ny][nx] = cur;
                double f = tentative + hClosest({ nx, ny }, exits, exitCount, heuristicType);
                pq.push({ f, tentative, { nx, ny } });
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
    stats.pathCost = gScore[foundExit.y][foundExit.x];

    if (anim.animateRobot) {
        for (int i = 0; i < pathLen; ++i) {
            clearScreen();
            renderGrid(N, M, field, start, exits, exitCount, path[i], Direction::Right, closed, pathMask, "A*: движение робота по пути");
            sleepMs(anim.moveDelayMs);
        }
    }

    return stats;
}
