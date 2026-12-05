#include "../src/SudokuSolver.hpp"

#include <cassert>
#include <iostream>

int main() {
    // 1. Unique-solution puzzle
    SudokuSolver::Board uniquePuzzle = {{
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
    auto uniqueSolutions = SudokuSolver::solveAll(uniquePuzzle, 10);
    assert(uniqueSolutions.size() == 1);
    assert(SudokuSolver::isSolvedBoardValid(uniqueSolutions[0]));

    // 2. Multi-solution puzzle (exactly 2 distinct valid solutions)
    SudokuSolver::Board multiPuzzle = uniquePuzzle;
    multiPuzzle[8][7] = 0;
    multiPuzzle[8][8] = 0;
    auto multiSolutions = SudokuSolver::solveAll(multiPuzzle, 10);
    assert(multiSolutions.size() == 2);
    assert(multiSolutions[0] != multiSolutions[1]);
    for (const auto& sol : multiSolutions) {
        assert(SudokuSolver::isSolvedBoardValid(sol));
    }

    // Unlimited mode (-1) on the same multi-solution puzzle also finds both solutions
    auto unlimitedSolutions = SudokuSolver::solveAll(multiPuzzle, -1);
    assert(unlimitedSolutions.size() == 2);
    assert(unlimitedSolutions[0] != unlimitedSolutions[1]);

    // 3. Invalid board (row duplicate)
    SudokuSolver::Board invalidRow = uniquePuzzle;
    invalidRow[0][2] = 5; // duplicate 5 in row 0
    assert(!SudokuSolver::validateBoard(invalidRow).valid);
    assert(SudokuSolver::solveAll(invalidRow, 5).empty());

    // 4. Invalid board (box duplicate)
    SudokuSolver::Board invalidBox = uniquePuzzle;
    invalidBox[1][1] = 8; // duplicate 8 in top-left 3x3 box
    assert(!SudokuSolver::validateBoard(invalidBox).valid);

    // 5. Row parsing validation
    std::array<int, 9> parsed{};
    std::string err;
    assert(SudokuSolver::parseRow("53..7....", parsed, err));
    assert(parsed[0] == 5 && parsed[2] == 0 && parsed[4] == 7);
    assert(!SudokuSolver::parseRow("123", parsed, err));
    assert(!SudokuSolver::parseRow("53a.7....", parsed, err));

    // 6. Under-constrained multi-solution board with cap enforcement & pairwise distinctness
    SudokuSolver::Board sparsePuzzle = uniquePuzzle;
    sparsePuzzle[0][0] = 0;
    sparsePuzzle[0][1] = 0;
    sparsePuzzle[1][0] = 0;
    sparsePuzzle[8][7] = 0;
    sparsePuzzle[8][8] = 0;
    auto cappedSolutions = SudokuSolver::solveAll(sparsePuzzle, 3);
    assert(cappedSolutions.size() == 3);
    for (size_t i = 0; i < cappedSolutions.size(); ++i) {
        assert(SudokuSolver::isSolvedBoardValid(cappedSolutions[i]));
        for (size_t j = i + 1; j < cappedSolutions.size(); ++j) {
            assert(cappedSolutions[i] != cappedSolutions[j]);
        }
    }

    std::cout << "All SudokuSolver tests passed!\n";
    return 0;
}
