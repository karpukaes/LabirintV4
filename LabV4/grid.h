#pragma once

#include "types.h"

void resetBoolMask(bool mask[MAX_N][MAX_M], int N, int M);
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
);

