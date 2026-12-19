# Sudoku Solver (C++17)

[![CI](https://github.com/AyushDwivediCodes/sudoku-solver-cpp/actions/workflows/ci.yml/badge.svg)](https://github.com/AyushDwivediCodes/sudoku-solver-cpp/actions/workflows/ci.yml)

A terminal-based Sudoku Solver in C++17 using **bitmask-accelerated backtracking** to validate constraints and **exhaustively generate all valid solutions** for both unique-solution and under-constrained (multi-solution) 9x9 boards.

## Features
- **Exhaustive Multi-Solution Support (Standout Feature):** Unlike standard solvers that halt after finding the first valid grid, this solver explores the full valid search space to enumerate **all distinct solutions** (supports both a configurable cap `N` and unlimited `0` = ALL mode, plus reports how many cells differ across solutions).
- **Bitmask Constraint Checking:** Tracks used digits in rows, columns, and 3x3 subgrids using 9-bit integer masks for $O(1)$ conflict checks during backtracking.
- **Interactive Terminal Input & Validation:** Validates row length, allowed characters (`1-9`, `0` or `.` for empty), and incremental row/column/box constraints as you type.

## Sample Multi-Solution Output
```text
Multi-solution board: Found 2 distinct valid solutions (6 cell(s) differ across solutions):
```

## Project Structure
```text
sudoku-solver-cpp/
├── src/
│   ├── SudokuSolver.hpp
│   ├── SudokuSolver.cpp
│   └── main.cpp
├── tests/
│   └── test_solver.cpp
├── .gitignore
└── README.md
```

## Build & Run

Using `clang++` (or `g++`):

```bash
# Build main interactive app
clang++ -std=c++17 -O2 -Wall -Wextra src/main.cpp src/SudokuSolver.cpp -o sudoku_solver.exe
./sudoku_solver.exe

# Build and run tests
clang++ -std=c++17 -O2 -Wall -Wextra tests/test_solver.cpp src/SudokuSolver.cpp -o test_solver.exe
./test_solver.exe
```
