#include "console.hpp"
#include "input.hpp"
#include "save.hpp"
#include <iostream>

namespace connect4 {

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        return "/q";
    }
    return trim(line);
}

void printCell(char token, bool color) {
    if (token == 0) {
        std::cout << '.';
    } else if (!color) {
        std::cout << token;
    } else if (token == 'X') {
        std::cout << "\033[96mX\033[0m";
    } else {
        std::cout << "\033[93mO\033[0m";
    }
}

void draw(const Game& game, bool color) {
    std::cout << "\n  1 2 3 4 5 6 7\n";
    for (int row = 0; row < rows; ++row) {
        std::cout << '|';
        for (int column = 0; column < columns; ++column) {
            std::cout << ' ';
            printCell(game.board[row][column], color);
        }
        std::cout << " |\n";
    }
    std::cout << "+---------------+\n";
}

bool play(State& state, bool color) {
    std::cout << "Столбец 1–7. /m — меню, /q — выход. Ходы сохраняются автоматически.\n";
    Game& game = state.game;
    std::string playerName;
    while (state.active) {
        draw(game, color);
        int player = currentPlayer(game);
        playerName = game.names.player[player];
        std::string command = readLine(playerName + " (" + tokens[player] + ")> ");
        if (command == "/q") {
            return false;
        }
        if (command == "/m") {
            return true;
        }
        if (command.size() != 1 || command[0] < '1' || command[0] > '7') {
            std::cout << "Нужен номер столбца от 1 до 7.\n";
            continue;
        }

        // На экране столбцы начинаются с 1, в массиве с 0.
        int column = command[0] - '1';
        if (!applyMove(state, column)) {
            std::cout << "Столбец заполнен. Выберите другой.\n";
            continue;
        }
        appendRecord(command);
    }

    draw(game, color);
    if (game.won) {
        std::cout << "Победа! Победитель — " << playerName << '\n';
    } else {
        std::cout << "Ничья!\n";
    }
    return true;
}

bool enterNames(Names& names) {
    // При отмене ввода сохраняем прежнюю пару имён.
    Names next;
    int player = 0;
    while (player < 2) {
        std::cout << "Имя игрока " << tokens[player];
        std::string name = readLine("> ");
        if (name == "/q") {
            return false;
        }
        if (name == "/m") {
            return true;
        }
        if (!validName(name) || (player == 1 && name == next.player[0])) {
            std::cout << "Введите разные непустые имена длиной до 100 байт.\n";
            continue;
        }
        next.player[player] = name;
        ++player;
    }
    names = next;
    return true;
}

void showMenu(const Names& names, bool color) {
    std::cout << "\nЧЕТЫРЕ В РЯД\n";
    std::cout << "Новая партия: X — " << names.player[0] << ", O — " << names.player[1] << '\n';
    std::cout << "1. Ввести имена\n2. Начать игру\n3. Продолжить партию\n4. Рейтинг\n";
    if (color) {
        std::cout << "5. Выключить цвет\n";
    } else {
        std::cout << "5. Включить цвет\n";
    }
    std::cout << "0. Выйти\n/m — меню, /q — выход в любой момент\n";
}

bool newGame(State& state, const Names& names, bool color) {
    if (state.active) {
        std::string answer = readLine("Заменить текущую партию? Введите «да» для замены> ");
        if (answer == "/q") {
            return false;
        }
        if (answer != "да") {
            return true;
        }
    }
    appendRecord("N\t" + names.player[0] + "\t" + names.player[1]);
    startGame(state, names);
    return play(state, color);
}

void run() {
    State state;
    restore(state);
    Names names = state.game.names;
    bool color = true;
    // Команда /q из любого подменю завершает общий цикл.
    bool running = true;
    while (running) {
        showMenu(names, color);
        std::string command = readLine("> ");
        if (command == "0" || command == "/q") {
            return;
        } else if (command == "1") {
            running = enterNames(names);
        } else if (command == "2") {
            running = newGame(state, names, color);
        } else if (command == "3") {
            if (state.active) {
                running = play(state, color);
            } else {
                std::cout << "Нет незаконченной партии.\n";
            }
        } else if (command == "4") {
            showScores(state.scores);
        } else if (command == "5") {
            color = !color;
        } else if (command != "/m") {
            std::cout << "Выберите пункт меню.\n";
        }
    }
}

} // namespace connect4
