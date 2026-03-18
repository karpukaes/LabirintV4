#include "io.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

bool loadScenario(
    const char* filename,
    int& N, int& M,
    int field[MAX_N][MAX_M],
    Pos& start,
    Pos exits[MAX_EXITS],
    int& exitCount
) {
    std::ifstream fin(filename);
    if (!fin) return false;

    if (!(fin >> N >> M)) return false;
    if (N <= 0 || N > MAX_N || M <= 0 || M > MAX_M) return false;

    if (!(fin >> start.x >> start.y)) return false;
    if (!(fin >> exitCount)) return false;
    if (exitCount < 1 || exitCount > MAX_EXITS) return false;

    for (int i = 0; i < exitCount; ++i) {
        if (!(fin >> exits[i].x >> exits[i].y)) return false;
    }

    std::string marker;
    if (!(fin >> marker) || marker != "GRID") return false;

    for (int y = 0; y < N; ++y) {
        std::string row;
        if (!(fin >> row)) return false;
        if ((int)row.size() != M) return false;
        for (int x = 0; x < M; ++x) {
            if (row[x] < '0' || row[x] > '3') return false;
            field[y][x] = row[x] - '0';
        }
    }

    return true;
}

bool saveScenario(
    const char* filename,
    int N, int M,
    const int field[MAX_N][MAX_M],
    Pos start,
    const Pos exits[MAX_EXITS],
    int exitCount
) {
    std::ofstream fout(filename);
    if (!fout) return false;

    fout << N << ' ' << M << '\n';
    fout << start.x << ' ' << start.y << '\n';
    fout << exitCount << '\n';
    for (int i = 0; i < exitCount; ++i) {
        fout << exits[i].x << ' ' << exits[i].y << '\n';
    }
    fout << "GRID\n";
    for (int y = 0; y < N; ++y) {
        for (int x = 0; x < M; ++x) fout << field[y][x];
        fout << '\n';
    }
    return true;
}
