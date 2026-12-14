#include "console.hpp"
#include <iostream>

int main() {
    try {
        connect4::run();
        return 0;
    } catch (const char* message) {
        std::cerr << "Игра остановлена. " << message << '\n';
        return 1;
    }
}
