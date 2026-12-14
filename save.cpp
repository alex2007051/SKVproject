#include "save.hpp"
#include "input.hpp"
#include <fstream>

namespace connect4 {

const std::string dataFile = "connect4.dat";

void appendRecord(const std::string& record) {
    std::ofstream file(dataFile, std::ios::app);
    file << record << '\n';
    file.close();
    if (!file) {
        throw "Не удалось записать ход в connect4.dat.";
    }
}

// В старых сохранениях имена с пробелами записаны в кавычках.
std::string readQuoted(std::istream& file) {
    file >> std::ws;
    if (file.get() != '"') {
        throw "Ожидалась кавычка в сохранении.";
    }
    std::string text;
    char symbol;
    while (file.get(symbol)) {
        if (symbol == '"') {
            return text;
        }
        // После обратной косой черты кавычка входит в само имя.
        if (symbol == '\\' && !file.get(symbol)) {
            break;
        }
        text += symbol;
    }
    throw "Незавершённая строка в сохранении.";
}

void checkNames(const Names& names) {
    if (!validName(names.player[0]) || !validName(names.player[1])) {
        throw "Ошибка имён в connect4.dat.";
    }
    if (names.player[0] == names.player[1]) {
        throw "В файле совпадают имена игроков.";
    }
}

void readOldSave(std::istream& file, State& state, bool active) {
    if (active) {
        Names names;
        names.player[0] = readQuoted(file);
        names.player[1] = readQuoted(file);
        checkNames(names);
        startGame(state, names);
        std::string moves = readQuoted(file);
        for (char move : moves) {
            int column = move - '1';
            bool validMove = applyMove(state, column);
            if (!validMove || !state.active) {
                throw "Ошибка в истории сохранённых ходов.";
            }
        }
    }

    // Кавычка отличает запись старого рейтинга от новых ходов.
    file >> std::ws;
    while (file.peek() == '"') {
        std::string name = readQuoted(file);
        file >> std::ws;
        int firstDigit = file.peek();
        if (!validName(name) || firstDigit < '0' || firstDigit > '9') {
            throw "Ошибка сохранённого рейтинга.";
        }
        unsigned long long wins;
        file >> wins;
        if (!file || wins == 0) {
            throw "Ошибка числа побед.";
        }
        recordWin(state.scores, name, wins);
        file >> std::ws;
    }
}

void readNewGame(State& state, const std::string& line) {
    // Первые два символа — N и табуляция. Следующая табуляция разделяет имена.
    std::size_t separator = line.find('\t', 2);
    if (separator == std::string::npos) {
        throw "В записи партии нет второго имени.";
    }
    Names names;
    names.player[0] = line.substr(2, separator - 2);
    names.player[1] = line.substr(separator + 1);
    checkNames(names);
    startGame(state, names);
}

void restore(State& state) {
    // Режим app создаёт файл при первом запуске и сохраняет старые записи.
    std::ofstream createFile(dataFile, std::ios::app);
    createFile.close();
    std::ifstream file(dataFile);
    if (!file) {
        throw "Не удалось открыть connect4.dat.";
    }
    std::string line;
    bool firstLine = true;
    while (std::getline(file, line)) {
        if (file.eof()) {
            throw "Последняя запись в connect4.dat оборвана.";
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        bool oldFormat = line == "CONNECT4_V1 0" || line == "CONNECT4_V1 1";
        if (firstLine && oldFormat) {
            readOldSave(file, state, line == "CONNECT4_V1 1");
        } else if (line.substr(0, 2) == "N\t") {
            readNewGame(state, line);
        } else if (line.size() == 1) {
            // Повторяем обычный ход, чтобы восстановить и поле, и счёт.
            int column = line[0] - '1';
            if (!applyMove(state, column)) {
                throw "Недопустимый ход в connect4.dat.";
            }
        } else {
            throw "Неизвестная запись в connect4.dat.";
        }
        firstLine = false;
    }
    if (file.bad()) {
        throw "Ошибка чтения connect4.dat.";
    }
}

} // namespace connect4
