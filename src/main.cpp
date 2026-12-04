#include "SudokuSolver.hpp"

#include <iostream>
#include <limits>
#include <string>

namespace {

SudokuSolver::Board getUniqueSamplePuzzle() {
    return {{
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 7, 9}
    }};
}

SudokuSolver::Board getMultiSolutionSamplePuzzle() {
    return {{
        {5, 3, 0, 0, 7, 0, 0, 0, 0},
        {6, 0, 0, 1, 9, 5, 0, 0, 0},
        {0, 9, 8, 0, 0, 0, 0, 6, 0},
        {8, 0, 0, 0, 6, 0, 0, 0, 3},
        {4, 0, 0, 8, 0, 3, 0, 0, 1},
        {7, 0, 0, 0, 2, 0, 0, 0, 6},
        {0, 6, 0, 0, 0, 0, 2, 8, 0},
        {0, 0, 0, 4, 1, 9, 0, 0, 5},
        {0, 0, 0, 0, 8, 0, 0, 0, 0}
    }};
}

SudokuSolver::Board readInteractiveBoard() {
    SudokuSolver::Board board{};
    std::cout << "\nEnter 9 rows (use 1-9 for clues, 0 or '.' for empty cells; spaces optional).\n";

    for (int r = 0; r < SudokuSolver::SIZE; ++r) {
        while (true) {
            std::cout << "Row " << (r + 1) << ": ";
            std::string line;
            if (!std::getline(std::cin, line)) {
                return board;
            }

            std::string errorMsg;
            if (!SudokuSolver::parseRow(line, board[r], errorMsg)) {
                std::cout << "  [Error] " << errorMsg << " Please re-enter Row " << (r + 1) << ".\n";
                continue;
            }

            // Incremental constraint check on rows entered so far.
            SudokuSolver::Board partial{};
            for (int i = 0; i <= r; ++i) {
                partial[i] = board[i];
            }
            auto validation = SudokuSolver::validateBoard(partial);
            if (!validation.valid) {
                std::cout << "  [Constraint Error] " << validation.errorMessage
                          << " Please re-enter Row " << (r + 1) << ".\n";
                continue;
            }
            break;
        }
    }

    return board;
}

void runSolver(const SudokuSolver::Board& board, int maxSolutions) {
    std::cout << "\nInput Board:\n";
    SudokuSolver::printBoard(board);

    auto validation = SudokuSolver::validateBoard(board);
    if (!validation.valid) {
        std::cout << "\nInvalid Sudoku board: " << validation.errorMessage << "\n";
        return;
    }

    auto solutions = SudokuSolver::solveAll(board, maxSolutions);
    if (solutions.empty()) {
        std::cout << "\nNo valid solution exists for this board.\n";
        return;
    }

    std::cout << "\nFound " << solutions.size() << " valid solution(s)";
    if (maxSolutions > 0 && static_cast<int>(solutions.size()) == maxSolutions) {
        std::cout << " (capped at limit " << maxSolutions << ")";
    }
    std::cout << ":\n";

    for (size_t i = 0; i < solutions.size(); ++i) {
        std::cout << "\nSolution #" << (i + 1) << ":\n";
        SudokuSolver::printBoard(solutions[i]);
    }
}

} // namespace

int main() {
    while (true) {
        std::cout << "\n=== Sudoku Solver (C++17) ===\n"
                  << "1. Enter custom Sudoku board\n"
                  << "2. Solve sample unique-solution puzzle\n"
                  << "3. Solve sample multi-solution puzzle (up to 5 solutions)\n"
                  << "4. Exit\n"
                  << "Choose an option: ";

        int choice = 0;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                break;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Enter 1-4.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 1) {
            int limit = 5;
            std::cout << "Max solutions to display (e.g., 1 or 5): ";
            if (!(std::cin >> limit) || limit <= 0) {
                std::cin.clear();
                limit = 5;
            }
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

            auto board = readInteractiveBoard();
            runSolver(board, limit);
        } else if (choice == 2) {
            runSolver(getUniqueSamplePuzzle(), 5);
        } else if (choice == 3) {
            runSolver(getMultiSolutionSamplePuzzle(), 5);
        } else if (choice == 4) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid choice. Enter 1-4.\n";
        }
    }

    return 0;
}
