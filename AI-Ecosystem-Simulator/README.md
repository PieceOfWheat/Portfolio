# AI Ecosystem Simulator

[![CI](https://github.com/PieceOfWheat/Portfolio/actions/workflows/ai-ecosystem.yml/badge.svg)](https://github.com/PieceOfWheat/Portfolio/actions/workflows/ai-ecosystem.yml)

This simulation is a procedurally generated 2D world where creatures from competing AI "tribes" (state machine, neural network, etc.) live in the same open world. The idea is to see how different tribes live, grow, evolve, and interact with each other and the world it lives in. This project is written in C++20.

The focus is the architecture rather than the graphics: the world is to be implemented in a naive OOP way, later a data-oriented approach will be implemented as well.

> **Status:** early development, Phase 1 (foundations). See [ROADMAP.md](ROADMAP.md).

## Building

**Requirements:** CMake 3.25+, Ninja, and one of:

- Windows: MSVC (Visual Studio 2026 or Build Tools), run from a _Developer PowerShell_
- Linux: GCC or Clang with C++20 support

Dependencies (Catch2) are downloaded automatically by CMake.

```sh
cmake --preset msvc-debug        # or gcc-debug / clang-debug on Linux
cmake --build --preset msvc-debug
ctest --preset msvc-debug
```

Run `cmake --list-presets` to see the presets available on your platform.

## Project layout

```
src/core/       simulation library (ecosim_core), no rendering
src/headless/   command-line runner, used for benchmarks and training
tests/          unit tests (Catch2)
```

## Tooling

- Warnings as errors on all compilers (`/W4 /WX`, `-Wall -Wextra -Wpedantic -Werror`)
- clang-format enforced in CI
- CI builds and tests on MSVC, GCC and Clang for every push
