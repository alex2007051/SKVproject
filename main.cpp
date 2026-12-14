#include "console.hpp"
#include <iostream>

// Точка входа: после выхода из меню локальные объекты освобождаются.
int main() {
    try {
        connect4::run();
        return 0;
    } catch (const char* message) {
        std::cerr << "Игра остановлена. " << message << '\n';
        return 1;
    }
}
