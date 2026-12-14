#pragma once
#include <string>

namespace connect4 {

constexpr int rows = 6, columns = 7;

// Индекс 0 принадлежит игроку X, индекс 1 — игроку O.
// Структура позволяет скопировать сразу оба имени при начале новой партии.
struct Names {
    std::string player[2]{"Игрок 1", "Игрок 2"};
};

// Поле, имена и число ходов полностью задают состояние партии в памяти.
struct Game {
    Names names;
    // Первая координата — строка сверху вниз, вторая — столбец слева направо.
    // Пустые фигурные скобки заполняют клетки нулевым символом. При печати это точка.
    char board[rows][columns]{};
    int moves = 0;
    bool won = false;
    int turn() const;
    bool drop(int col);
    bool finished() const;

private:
    int count(int row, int col, int dr, int dc, char token) const;
};

} // namespace connect4
