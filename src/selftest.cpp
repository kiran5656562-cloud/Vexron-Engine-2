#include "engine.h"

namespace vexron {

bool runSelfTests() {
    const Position start = startPosition();
    if (start.board[0] != 'R' || start.board[4] != 'K') return false;
    if (start.board[60] != 'k' || start.board[63] != 'r') return false;
    if (start.board[8] != 'P' || start.board[55] != 'p') return false;
    if (evaluateMaterial(start) != 0) return false;
    if (squareName(0) != "a1" || squareName(63) != "h8") return false;
    return true;
}

} // namespace vexron
