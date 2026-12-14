#include "game.hpp"

namespace connect4 {

int currentPlayer(const Game& game) {
    return game.moves % 2;
}

bool isFinished(const Game& game) {
    return game.won || game.moves == rows * columns;
}

bool hasFour(const Game& game, int row, int column, int rowStep, int columnStep) {
    char token = game.board[row][column];
    // Первая фишка уже найдена. Проверяем ещё три клетки подряд.
    for (int step = 1; step <= 3; ++step) {
        row += rowStep;
        column += columnStep;
        if (row < 0 || row >= rows || column < 0 || column >= columns) {
            return false;
        }
        if (game.board[row][column] != token) {
            return false;
        }
    }
    return true;
}

bool hasWinner(const Game& game) {
    for (int row = 0; row < rows; ++row) {
        for (int column = 0; column < columns; ++column) {
            if (game.board[row][column] == 0) {
                continue;
            }
            bool horizontal = hasFour(game, row, column, 0, 1);
            bool vertical = hasFour(game, row, column, 1, 0);
            bool diagonalRight = hasFour(game, row, column, 1, 1);
            bool diagonalLeft = hasFour(game, row, column, 1, -1);
            if (horizontal || vertical || diagonalRight || diagonalLeft) {
                return true;
            }
        }
    }
    return false;
}

bool dropToken(Game& game, int column) {
    if (column < 0 || column >= columns || isFinished(game)) {
        return false;
    }

    // Идём от дна вверх, чтобы фишка легла на первую свободную клетку.
    for (int row = rows - 1; row >= 0; --row) {
        if (game.board[row][column] == 0) {
            int player = currentPlayer(game);
            game.board[row][column] = tokens[player];
            ++game.moves;
            game.won = hasWinner(game);
            return true;
        }
    }
    return false;
}

} // namespace connect4
