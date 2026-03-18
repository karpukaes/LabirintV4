#pragma once

#include "types.h"

int buildPath(
    Pos start,
    Pos finish,
    const Pos parent[MAX_N][MAX_M],
    Pos outPath[MAX_N * MAX_M]
);

void fillPathMask(
    const Pos path[MAX_N * MAX_M],
    int pathLen,
    bool pathMask[MAX_N][MAX_M],
    int N,
    int M
);

int computePathCost(const Pos path[MAX_N * MAX_M], int pathLen, const int field[MAX_N][MAX_M]);

