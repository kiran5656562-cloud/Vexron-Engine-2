# Vexron Engine ♟️

Independent C++17 chess engine project for Android ARM64.

## Implemented
- FEN parsing and serialization
- Pseudo-legal move generation filtered by king safety
- Pawn moves, captures, promotions, en passant, castling
- Basic material evaluation
- Alpha-beta negamax search and UCI commands: `uci`, `isready`, `position`, `go depth N`, `ucinewgame`, `quit`
- Linux self-tests and Android NDK build via GitHub Actions

## Build
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/vexron-engine --selftest
```

Search is an early baseline, not yet a strong amateur engine. Planned improvements: quiescence, iterative deepening, move ordering, transposition table, repetition and fifty-move draw handling, and stronger evaluation.
