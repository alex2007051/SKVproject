#include "scores.hpp"
#include <iostream>

namespace connect4 {

bool comesBefore(const Score& player, const Score& other) {
    if (player.wins == other.wins) {
        return player.name < other.name;
    }
    return player.wins > other.wins;
}

void recordWin(std::vector<Score>& scores, const std::string& name, unsigned long long points) {
    std::size_t position = 0;
    while (position < scores.size()) {
        if (scores[position].name == name) {
            break;
        }
        ++position;
    }

    if (position == scores.size()) {
        scores.push_back({name, 0});
    }

    Score winner = scores[position];
    winner.wins += points;
    // При переполнении счётчик станет меньше прежнего.
    if (winner.wins < scores[position].wins) {
        throw "Слишком большое число побед.";
    }

    // Сдвигаем вниз только тех игроков, которых обогнал победитель.
    while (position > 0 && comesBefore(winner, scores[position - 1])) {
        scores[position] = scores[position - 1];
        --position;
    }
    scores[position] = winner;
}

void showScores(const std::vector<Score>& scores) {
    std::cout << "Рейтинг по числу побед\n";
    if (scores.empty()) {
        std::cout << "Пока нет победителей.\n";
    }
    for (const Score& player : scores) {
        std::cout << player.name << " — " << player.wins << '\n';
    }
}

} // namespace connect4
