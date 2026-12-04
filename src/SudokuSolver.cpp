#include "SudokuSolver.hpp"

#include <iostream>
#include <sstream>

int SudokuSolver::boxIndex(int row, int col) {
    return (row / 3) * 3 + (col / 3);
}

bool SudokuSolver::parseRow(const std::string& input, std::array<int, SIZE>& outRow, std::string& errorMessage) {
    std::string cleaned;
    cleaned.reserve(input.size());
    for (char ch : input) {
        if (ch == ' ' || ch == '\t' || ch == '\r') {
            continue;
        }
        cleaned.push_back(ch);
    }

    if (static_cast<int>(cleaned.size()) != SIZE) {
        errorMessage = "Expected exactly 9 characters (digits 1-9, or 0/'.' for empty).";
        return false;
    }

    for (int col = 0; col < SIZE; ++col) {
        char ch = cleaned[col];
        if (ch == '.') {
            outRow[col] = 0;
        } else if (ch >= '0' && ch <= '9') {
            outRow[col] = ch - '0';
        } else {
            errorMessage = std::string("Invalid character '") + ch + "'. Use digits 0-9 or '.'.";
            return false;
        }
    }
    return true;
}

SudokuSolver::ValidationResult SudokuSolver::validateBoard(const Board& board) {
    std::array<int, SIZE> rowMask{};
    std::array<int, SIZE> colMask{};
    std::array<int, SIZE> boxMask{};

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            int val = board[r][c];
            if (val < 0 || val > 9) {
                std::ostringstream oss;
                oss << "Invalid value " << val << " at (" << (r + 1) << ", " << (c + 1) << ").";
                return {false, oss.str()};
            }
            if (val == 0) {
                continue;
            }

            int bit = 1 << (val - 1);
            int b = boxIndex(r, c);

            if (rowMask[r] & bit) {
                std::ostringstream oss;
                oss << "Duplicate digit " << val << " in row " << (r + 1) << ".";
                return {false, oss.str()};
            }
            if (colMask[c] & bit) {
                std::ostringstream oss;
                oss << "Duplicate digit " << val << " in column " << (c + 1) << ".";
                return {false, oss.str()};
            }
            if (boxMask[b] & bit) {
                std::ostringstream oss;
                oss << "Duplicate digit " << val << " in 3x3 box " << (b + 1) << ".";
                return {false, oss.str()};
            }

            rowMask[r] |= bit;
            colMask[c] |= bit;
            boxMask[b] |= bit;
        }
    }

    return {true, ""};
}

void SudokuSolver::backtrack(
    Board& board,
    std::array<int, SIZE>& rowMask,
    std::array<int, SIZE>& colMask,
    std::array<int, SIZE>& boxMask,
    const std::vector<std::pair<int, int>>& emptyCells,
    size_t idx,
    int maxSolutions,
    std::vector<Board>& solutions
) {
    if (maxSolutions > 0 && static_cast<int>(solutions.size()) >= maxSolutions) {
        return;
    }

    if (idx == emptyCells.size()) {
        solutions.push_back(board);
        return;
    }

    int r = emptyCells[idx].first;
    int c = emptyCells[idx].second;
    int b = boxIndex(r, c);

    int usedMask = rowMask[r] | colMask[c] | boxMask[b];

    for (int num = 1; num <= 9; ++num) {
        int bit = 1 << (num - 1);
        if (usedMask & bit) {
            continue;
        }

        board[r][c] = num;
        rowMask[r] |= bit;
        colMask[c] |= bit;
        boxMask[b] |= bit;

        backtrack(board, rowMask, colMask, boxMask, emptyCells, idx + 1, maxSolutions, solutions);

        board[r][c] = 0;
        rowMask[r] ^= bit;
        colMask[c] ^= bit;
        boxMask[b] ^= bit;

        if (maxSolutions > 0 && static_cast<int>(solutions.size()) >= maxSolutions) {
            return;
        }
    }
}

std::vector<SudokuSolver::Board> SudokuSolver::solveAll(const Board& initialBoard, int maxSolutions) {
    std::vector<Board> solutions;
    if (!validateBoard(initialBoard).valid) {
        return solutions;
    }

    Board board = initialBoard;
    std::array<int, SIZE> rowMask{};
    std::array<int, SIZE> colMask{};
    std::array<int, SIZE> boxMask{};
    std::vector<std::pair<int, int>> emptyCells;

    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            int val = board[r][c];
            if (val == 0) {
                emptyCells.emplace_back(r, c);
            } else {
                int bit = 1 << (val - 1);
                rowMask[r] |= bit;
                colMask[c] |= bit;
                boxMask[boxIndex(r, c)] |= bit;
            }
        }
    }

    backtrack(board, rowMask, colMask, boxMask, emptyCells, 0, maxSolutions, solutions);
    return solutions;
}

bool SudokuSolver::isSolvedBoardValid(const Board& board) {
    for (int r = 0; r < SIZE; ++r) {
        for (int c = 0; c < SIZE; ++c) {
            if (board[r][c] < 1 || board[r][c] > 9) {
                return false;
            }
        }
    }
    return validateBoard(board).valid;
}

void SudokuSolver::printBoard(const Board& board) {
    std::cout << "+-------+-------+-------+\n";
    for (int r = 0; r < SIZE; ++r) {
        std::cout << "| ";
        for (int c = 0; c < SIZE; ++c) {
            if (board[r][c] == 0) {
                std::cout << ". ";
            } else {
                std::cout << board[r][c] << ' ';
            }
            if ((c + 1) % 3 == 0) {
                std::cout << "| ";
            }
        }
        std::cout << '\n';
        if ((r + 1) % 3 == 0) {
            std::cout << "+-------+-------+-------+\n";
        }
    }
}
