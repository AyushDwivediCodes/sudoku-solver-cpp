# Sudoku Solver (C++17)

A terminal-based Sudoku Solver in C++17 using **bitmask-accelerated backtracking** to validate constraints and generate all valid solutions for a given 9x9 board.

## Features
- **All Valid Solutions:** Finds and displays multiple valid solutions (with a configurable cap) for under-constrained puzzles, or the unique solution for standard puzzles.
- **Bitmask Constraint Checking:** Tracks used digits in rows, columns, and 3x3 subgrids using 9-bit integer masks for $O(1)$ conflict checks during backtracking.
- **Interactive Terminal Input & Validation:** Validates row length, allowed characters (`1-9`, `0` or `.` for empty), and incremental row/column/box constraints as you type.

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
