#pragma once
#include "session.hpp"

namespace connect4 {

void appendRecord(const std::string& record);
void restore(State& state);

} // namespace connect4
