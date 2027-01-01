#pragma once

#include <array>
#include <string>

namespace vexron {

struct Position {
    // a1 = 0, h8 = 63. Uppercase pieces are White.
    std::array<char, 64> board{};
    bool whiteToMove = true;
    int halfmoveClock = 0;
    int fullmoveNumber = 1;
};

struct Move {
    int from = -1;
    int to = -1;
    char promotion = 0;
};

Position startPosition();
int evaluateMaterial(const Position& position);
std::string squareName(int square);
bool runSelfTests();

} // namespace vexron
