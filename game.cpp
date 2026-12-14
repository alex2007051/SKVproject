#include "game.hpp"

namespace connect4 {

// Следующий игрок определяется числом уже сделанных ходов.
int Game::turn() const { return moves % 2; }

// Длина непрерывной цепочки от соседней клетки до края или чужой фишки.
int Game::count(int row, int col, int dr, int dc, char token) const {
    int length = 0;
    // (dr, dc) задаёт шаг. Например, (1, -1) ведёт вниз и влево.
    // Начинаем с соседа: поставленную фишку сама функция drop учтёт один раз.
    row += dr;
    col += dc;
    // Сначала проверяем границы. До обращения к массиву дойдём только
    // при допустимых индексах, даже если исходная фишка стоит в углу.
    while (row >= 0 && row < rows && col >= 0 && col < columns &&
           board[row][col] == token) {
        ++length;
        row += dr;
        col += dc;
    }
    return length;
}

// Ставит фишку снизу вверх и проверяет четыре оси через новую клетку.
bool Game::drop(int col) {
    if (won || col < 0 || col >= columns) return false;
    // Строка 5 — дно поля. Первая свободная клетка при поиске вверх
    // находится либо на дне, либо непосредственно над другой фишкой.
    for (int row = rows - 1; row >= 0; --row) {
        if (board[row][col]) continue;
        const char token = turn() == 0 ? 'X' : 'O';
        board[row][col] = token;
        // Увеличиваем счётчик только при успешном ходе. Его чётность
        // теперь указывает на игрока, который будет ходить следующим.
        ++moves;
        // Выигрыш создаёт только последний ход. Для каждой оси складываем
        // длины двух лучей и единицу за новую фишку. Например, ход X в
        // пробел в «X XX» соединяет левую фишку и две правые: 1 + 1 + 2 = 4.
        constexpr int axes[][2] = {{0,1}, {1,0}, {1,1}, {1,-1}};
        for (const auto& axis : axes) {
            if (1 + count(row, col, axis[0], axis[1], token)
                  + count(row, col, -axis[0], -axis[1], token) >= 4) {
                won = true;
                break;
            }
        }
        return true;
    }
    return false;
}

// После заполнения последней клетки сначала проверяется победа.
bool Game::finished() const { return won || moves == rows * columns; }

} // namespace connect4
