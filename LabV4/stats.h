#pragma once

#include "types.h"
#include <vector>
#include <string>

void showStatsScreen(const SearchStats& stats);
void showCompareScreen(const std::vector<SearchStats>& statsList);
bool saveCompareReportTxt(const char* filename, int N, int M, const std::vector<SearchStats>& statsList);
bool saveCompareReportCsv(const char* filename, const std::vector<SearchStats>& statsList);

