#include "session.hpp"

namespace connect4 {

void startGame(State& state, const Names& names) {
    state.game = Game{};
    state.game.names = names;
    state.active = true;
}

bool applyMove(State& state, int column) {
    if (!state.active) {
        return false;
    }

    Game& game = state.game;
    // После хода очередь перейдёт к сопернику.
    int player = currentPlayer(game);
    if (!dropToken(game, column)) {
        return false;
    }

    if (game.won) {
        recordWin(state.scores, game.names.player[player]);
    }
    if (isFinished(game)) {
        state.active = false;
    }
    return true;
}

} // namespace connect4
