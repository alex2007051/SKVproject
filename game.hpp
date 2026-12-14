#pragma once
#include <string>

namespace connect4 {

constexpr int rows = 6;
constexpr int columns = 7;
constexpr char tokens[2] = {'X', 'O'};

struct Names {
    std::string player[2]{"Игрок 1", "Игрок 2"};
};

struct Game {
    Names names;
    char board[rows][columns]{};
    int moves = 0;
    bool won = false;
};

int currentPlayer(const Game& game);
bool dropToken(Game& game, int column);
bool isFinished(const Game& game);

} // namespace connect4
