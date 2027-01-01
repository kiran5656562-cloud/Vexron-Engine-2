# Vexron Engine ♟️

An independent C++ chess-engine project for Android, developed for Vexron Chess.

**Goal:** grow into a strong amateur chess engine through incremental, tested development.

## Current status

This repository contains the initial C++ project structure, a basic board representation, material evaluation, a UCI protocol shell, and automated build workflows.

**Important:** FEN parsing, legal move generation, and search are not implemented yet. The current UCI shell is a development scaffold and is not yet a playable chess engine.

## Build

### Linux
```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build --parallel
./build/vexron-engine --selftest
```

### Android ARM64
GitHub Actions builds an Android `arm64-v8a` binary using the Android NDK. Open the **Actions** tab, select the latest successful workflow run, and download the `vexron-engine-android-arm64` artifact.

## Architecture

- `include/engine.h` — shared engine types and interfaces
- `src/board.cpp` — initial board and square helpers
- `src/movegen.cpp` — move-generation module (next implementation milestone)
- `src/evaluation.cpp` — material evaluation baseline
- `src/search.cpp` — search module (to be implemented)
- `src/main.cpp` — UCI command loop
- `.github/workflows/build.yml` — Linux tests and Android ARM64 build

## Roadmap

1. FEN parsing and legal move generation
2. Make/unmake moves, check, castling, en passant, and promotion
3. Alpha-beta search, quiescence, and iterative deepening
4. Move ordering and transposition tables
5. Time management, UCI options, and Android integration

## License

MIT. See [LICENSE](LICENSE).
