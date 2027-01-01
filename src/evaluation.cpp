#include "engine.h"
#include <cctype>

namespace vexron {

int evaluateMaterial(const Position& position) {
    constexpr int values[6] = {100, 320, 330, 500, 900, 0};
    int score = 0;
    for (char piece : position.board) {
        if (piece == '.') continue;
        const bool white = std::isupper(static_cast<unsigned char>(piece)) != 0;
        const char lower = static_cast<char>(
            std::tolower(static_cast<unsigned char>(piece)));
        int value = 0;
        switch (lower) {
            case 'p': value = values[0]; break;
            case 'n': value = values[1]; break;
            case 'b': value = values[2]; break;
            case 'r': value = values[3]; break;
            case 'q': value = values[4]; break;
            case 'k': value = values[5]; break;
            default: continue;
        }
        score += white ? value : -value;
    }
    return position.whiteToMove ? score : -score;
}

} // namespace vexron
