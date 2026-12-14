#pragma once
#include "game.hpp"
#include "scores.hpp"

namespace connect4 {

// run владеет этим объектом весь сеанс. При возврате из play поле остаётся в памяти.
struct State {
    Game game;
    // Если false, содержимое game игнорируется. Новая партия всегда начинается
    // с Game{}, поэтому фишки предыдущей игры в неё не переносятся.
    bool active = false;
    Scores scores;
};

bool applyMove(State& state, int column);

} // namespace connect4
