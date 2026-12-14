#include "console.hpp"
#include "input.hpp"
#include "save.hpp"
#include <iostream>

namespace connect4 {

namespace {

// Печатает поле сверху вниз; символы различимы и без ANSI-цвета.
void draw(const Game& game, bool color) {
    std::cout << "\n  1 2 3 4 5 6 7\n";
    // Отображение отделено от правил: draw читает поле через const-ссылку.
    // ANSI-код действует до сброса, поэтому цвет отключаем сразу после фишки.
    for (const auto& row : game.board) {
        std::cout << '|';
        for (char token : row) {
            std::cout << ' ';
            if (color && token) std::cout << (token == 'X' ? "\033[96m" : "\033[93m");
            std::cout << (token ? token : '.');
            if (color && token) std::cout << "\033[0m";
        }
        std::cout << " |\n";
    }
    std::cout << "+---------------+\n";
}

// Конец входного потока равносилен команде выхода.
std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    // getline забирает строку целиком: пробелы внутри имени сохраняются,
    // а ввод вроде «3abc» позднее будет отвергнут как единая команда.
    return std::getline(std::cin, line) ? trim(line) : "/q";
}

// Ведёт партию до результата, возврата в меню или выхода.
bool play(State& state, bool color) {
    std::cout << "Введите столбец 1–7. /m — меню, /q — выход. Партия и рейтинг сохраняются в connect4.dat.\n";
    while (state.active) {
        auto& game = state.game;
        draw(game, color);
        // Запоминаем индекс до drop(): после хода очередь изменится, но очко
        // нужно начислить тому, кто только что поставил победную фишку.
        const auto player = game.turn();
        const auto command = readLine(game.names.player[player] + (player == 0 ? " (X)> " : " (O)> "));
        // false просит run завершить программу, true возвращает в главное меню.
        if (command == "/q") return false;
        if (command == "/m") return true;
        if (command.size() != 1 || command[0] < '1' || command[0] > '7') {
            std::cout << "Нужен номер столбца от 1 до 7.\n";
            continue;
        }
        // Вычитание '1' переводит цифры '1'–'7' в индексы массива 0–6.
        // Оба отказа (ошибка ввода и полный столбец) возвращают к приглашению
        // того же игрока, поскольку счётчик успешных ходов не изменился.
        if (!applyMove(state, command[0] - '1')) {
            std::cout << "Столбец заполнен. Выберите другой.\n";
            continue;
        }
        appendRecord(command);
        if (game.finished()) {
            draw(game, color);
            if (game.won) {
                const auto& winner = game.names.player[player];
                std::cout << "Победа! Победитель — " << winner << '\n';
            } else {
                std::cout << "Ничья!\n";
            }
        }
    }
    return true;
}

// Вводит пару имён для следующей партии; /m отменяет весь ввод.
bool enterNames(Names& names) {
    // Собираем оба имени во временной структуре. Если при вводе второго
    // имени нажать /m, пара из главного меню останется целой.
    Names next;
    for (int index = 0; index < 2;) {
        auto name = readLine(index == 0 ? "Имя игрока X> " : "Имя игрока O> ");
        if (name == "/q") return false;
        if (name == "/m") return true;
        if (!validName(name) || (index == 1 && name == next.player[0])) {
            std::cout << "Введите разные непустые имена длиной до 100 байт.\n";
            continue;
        }
        next.player[index++] = name;
    }
    names = next;
    return true;
}

} // namespace

// Обрабатывает главное меню и подтверждение замены незаконченной партии.
void run() {
    State state;
    restore(state);
    Names names = state.game.names;
    bool color = true;
    while (true) {
        std::cout << "\nЧЕТЫРЕ В РЯД\nНовая партия: X — " << names.player[0] << ", O — " << names.player[1]
                  << "\n1. Ввести имена\n2. Начать игру\n3. Продолжить партию\n"
                     "4. Рейтинг\n5. Цвет: " << (color ? "вкл" : "выкл")
                  << "\n0. Выйти\n/m — меню, /q — выход в любой момент\n";
        const auto command = readLine("> ");
        if (command == "0" || command == "/q") return;
        if (command == "1") {
            if (!enterNames(names)) return;
        } else if (command == "2") {
            if (state.active) {
                const auto answer = readLine("Заменить текущую партию? Введите «да» для замены> ");
                if (answer == "/q") return;
                if (answer != "да") continue;
            }
            // Сбрасываем только поле и счётчик ходов. Таблица результатов
            // относится ко всему сеансу и переживает начало новой партии.
            state.game = Game{};
            state.active = true;
            state.game.names = names;
            appendRecord("N\t" + names.player[0] + "\t" + names.player[1]);
            if (!play(state, color)) return;
        } else if (command == "3") {
            if (!state.active) std::cout << "Нет незаконченной партии.\n";
            else if (!play(state, color)) return;
        } else if (command == "4") state.scores.show();
        else if (command == "5") color = !color;
        else if (command != "/m") std::cout << "Выберите пункт меню.\n";
    }
}

} // namespace connect4
