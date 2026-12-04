#ifndef SUDOKU_SOLVER_HPP
#define SUDOKU_SOLVER_HPP

#include <array>
#include <string>
#include <utility>
#include <vector>

class SudokuSolver {
public:
    static constexpr int SIZE = 9;
    using Board = std::array<std::array<int, SIZE>, SIZE>;

    struct ValidationResult {
        bool valid;
        std::string errorMessage;
    };

    // Validates that all values are in [0, 9] and no row, column, or 3x3 box
    // contains duplicate non-zero digits.
    static ValidationResult validateBoard(const Board& board);

    // Parses a 9-character row string ('0' or '.' for empty, '1'-'9' for digits).
    static bool parseRow(const std::string& input, std::array<int, SIZE>& outRow, std::string& errorMessage);

    // Finds up to `maxSolutions` valid solutions (pass -1 for unlimited).
    // Returns an empty vector if the initial board is invalid or unsolvable.
    static std::vector<Board> solveAll(const Board& initialBoard, int maxSolutions = 10);

    // Verifies that a completed board has no zeros and satisfies all Sudoku rules.
    static bool isSolvedBoardValid(const Board& board);

    // Pretty-prints a 9x9 board to stdout.
    static void printBoard(const Board& board);

private:
    static int boxIndex(int row, int col);

    static void backtrack(
        Board& board,
        std::array<int, SIZE>& rowMask,
        std::array<int, SIZE>& colMask,
        std::array<int, SIZE>& boxMask,
        const std::vector<std::pair<int, int>>& emptyCells,
        size_t idx,
        int maxSolutions,
        std::vector<Board>& solutions
    );
};

#endif // SUDOKU_SOLVER_HPP
