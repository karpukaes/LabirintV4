#include "console_ui.h"

#include <chrono>
#include <iostream>
#include <thread>
#include <limits>

#ifdef _WIN32
#include <windows.h>
#endif

void clearScreen() {
#ifdef _WIN32
    std::system("cls");
#else
    std::system("clear");
#endif
}

void sleepMs(int ms) {
    if (ms <= 0) return;
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

void waitForEnter() {
    std::cout << "\nֽאזלטעו Enter...";
    std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
}

void printHeader(const char* title) {
    std::cout << "============================================================\n";
    std::cout << title << "\n";
    std::cout << "============================================================\n";
}

const char* robotGlyph(Direction dir) {
    switch (dir) {
    case Direction::Up: return "^";
    case Direction::Right: return ">";
    case Direction::Down: return "v";
    case Direction::Left: return "<";
    default: return "R";
    }
}
