#pragma once

#include "types.h"

void clearScreen();
void sleepMs(int ms);
void waitForEnter();
void printHeader(const char* title);
const char* robotGlyph(Direction dir);

