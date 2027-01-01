#include "engine.h"

namespace vexron {

Position startPosition() {
    Position p;
    p.board.fill('.');
    constexpr char backRank[8] = {'R','N','B','Q','K','B','N','R'};
    for (int file = 0; file < 8; ++file) {
        p.board[file] = backRank[file];
        p.board[8 + file] = 'P';
        p.board[48 + file] = 'p';
        p.board[56 + file] = static_cast<char>(backRank[file] - 'A' + 'a');
    }
    p.whiteToMove = true;
    p.halfmoveClock = 0;
    p.fullmoveNumber = 1;
    return p;
}

std::string squareName(int square) {
    if (square < 0 || square >= 64) return "??";
    std::string name = "a1";
    name[0] = static_cast<char>('a' + square % 8);
    name[1] = static_cast<char>('1' + square / 8);
    return name;
}

} // namespace vexron
