#include "path_utils.h"
#include "grid.h"

int buildPath(
    Pos start,
    Pos finish,
    const Pos parent[MAX_N][MAX_M],
    Pos outPath[MAX_N * MAX_M]
) {
    int len = 0;
    Pos cur = finish;
    while (true) {
        outPath[len++] = cur;
        if (cur == start) break;
        cur = parent[cur.y][cur.x];
    }
    for (int i = 0; i < len / 2; ++i) {
        Pos tmp = outPath[i];
        outPath[i] = outPath[len - 1 - i];
        outPath[len - 1 - i] = tmp;
    }
    return len;
}

void fillPathMask(
    const Pos path[MAX_N * MAX_M],
    int pathLen,
    bool pathMask[MAX_N][MAX_M],
    int N,
    int M
) {
    resetBoolMask(pathMask, N, M);
    for (int i = 0; i < pathLen; ++i) {
        pathMask[path[i].y][path[i].x] = true;
    }
}

int computePathCost(const Pos path[MAX_N * MAX_M], int pathLen, const int field[MAX_N][MAX_M]) {
    int cost = 0;
    for (int i = 1; i < pathLen; ++i) {
        cost += cellCost(field[path[i].y][path[i].x]);
    }
    return cost;
}
