#include "session.hpp"

namespace connect4 {

// Один успешный ход завершает партию максимум один раз. Эту функцию вызывают
// и живой ввод, и чтение журнала. Во время чтения файл не изменяется.
bool applyMove(State& state, int column) {
    Game& game = state.game;
    const int player = game.turn();
    if (!state.active || !game.drop(column)) return false;
    if (game.finished()) {
        state.active = false;
        if (game.won) state.scores.recordWin(game.names.player[player]);
    }
    return true;
}

} // namespace connect4
