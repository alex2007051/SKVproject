#pragma once
#include "game.hpp"
#include "scores.hpp"

namespace connect4 {

struct State {
    Game game;
    bool active = false;
    std::vector<Score> scores;
};

void startGame(State& state, const Names& names);
bool applyMove(State& state, int column);

} // namespace connect4
