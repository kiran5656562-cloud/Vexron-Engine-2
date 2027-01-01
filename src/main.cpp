#include "engine.h"

#include <iostream>
#include <string>

namespace {
void printUciIdentity() {
    std::cout << "id name Vexron Engine" << '\n';
    std::cout << "id author Vexron Chess" << '\n';
    std::cout << "uciok" << std::endl;
}
}

int main(int argc, char**) {
    if (argc > 1) {
        // A small smoke test used by CI.
        return vexron::runSelfTests() ? 0 : 1;
    }

    std::string command;
    while (std::getline(std::cin, command)) {
        if (command == "uci") {
            printUciIdentity();
        } else if (command == "isready") {
            std::cout << "readyok" << std::endl;
        } else if (command == "ucinewgame") {
            // New-game state will be reset when position handling is implemented.
        } else if (command.rfind("position ", 0) == 0) {
            // FEN and move-list parsing are scheduled for the board milestone.
        } else if (command.rfind("go", 0) == 0) {
            std::cout << "info string Vexron search is not implemented yet" << '\n';
            std::cout << "bestmove 0000" << std::endl;
        } else if (command == "quit") {
            break;
        } else if (command == "stop") {
            // Search is currently synchronous and not yet implemented.
        }
    }
    return 0;
}
