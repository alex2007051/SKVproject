#pragma once
#include <string>
#include <vector>

namespace connect4 {

struct Score {
    std::string name;
    unsigned long long wins;
};

void recordWin(std::vector<Score>& scores, const std::string& name, unsigned long long points = 1);
void showScores(const std::vector<Score>& scores);

} // namespace connect4
