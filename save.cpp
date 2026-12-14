#include "save.hpp"
#include "input.hpp"
#include <fstream>

namespace connect4 {

namespace {

// Журнал состоит из строк двух видов: начало партии и номер столбца.
// При загрузке повторяем ходы через Game::drop, поэтому правила построения
// поля, смены игрока и определения победы одинаковы для игры и восстановления.
constexpr const char* dataFile = "connect4.dat";

// В прежнем формате имена и ходы заключены в кавычки. Обратная косая черта
// означает, что следующий символ входит в имя буквально, включая кавычку.
bool readQuoted(std::istream& input, std::string& value) {
    input >> std::ws;
    if (input.get() != '"') return false;
    value.clear();
    char ch;
    while (input.get(ch)) {
        if (ch == '"') return true;
        if (ch == '\\' && !input.get(ch)) return false;
        value += ch;
    }
    return false;
}

// Восстанавливаем начальные данные, если файл создала предыдущая версия.
// После них могут идти новые строки журнала, добавленные при следующих играх.
void readLegacy(std::istream& in, State& state, const std::string& header) {
    state.active = header == "CONNECT4_V1 1";
    if (state.active) {
        auto& names = state.game.names.player;
        std::string moves;
        if (!readQuoted(in, names[0]) || !readQuoted(in, names[1]) ||
            !validName(names[0]) || !validName(names[1]) || names[0] == names[1] ||
            !readQuoted(in, moves)) throw "Повреждена сохранённая партия.";
        for (char move : moves) {
            if (!state.game.drop(move - '1') || state.game.finished())
                throw "Ошибка в истории сохранённых ходов.";
        }
    }
    // Записи прежнего рейтинга начинаются с кавычки. Первая строка журнала
    // начинается с буквы N или цифры, поэтому её обработает основной цикл.
    while (in >> std::ws && in.peek() == '"') {
        std::string name;
        unsigned long long wins;
        if (!readQuoted(in, name) || !validName(name) || !(in >> std::ws) ||
            in.peek() < '0' || in.peek() > '9' || !(in >> wins) || wins == 0)
            throw "Ошибка сохранённого рейтинга.";
        state.scores.recordWin(name, wins);
    }
}

} // namespace

// Добавляем одну законченную запись. Сообщение об успехе допустимо только
// после закрытия потока: часть данных могла оставаться в буфере.
void appendRecord(const std::string& record) {
    std::ofstream out(dataFile, std::ios::app);
    out << record << '\n';
    out.close();
    if (!out) throw "Не удалось записать ход в connect4.dat.";
}

// Новый журнал начинается со строки N, затем через табуляцию записаны два
// имени. validName запрещает табуляцию в имени, так что разделитель однозначен.
void restore(State& state) {
    // Открытие в режиме добавления создаст пустой файл при первом запуске
    // и сохранит существующий. Ошибка доступа не маскируется под пустую игру.
    std::ofstream(dataFile, std::ios::app).close();
    std::ifstream in(dataFile);
    if (!in) throw "Не удалось открыть connect4.dat.";
    bool firstLine = true;
    std::string line;
    while (std::getline(in, line)) {
        if (in.eof()) throw "Последняя запись в connect4.dat оборвана.";
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (firstLine && (line == "CONNECT4_V1 0" || line == "CONNECT4_V1 1")) {
            readLegacy(in, state, line);
        } else if (line.compare(0, 2, "N\t") == 0) {
            auto separator = line.find('\t', 2);
            if (separator == std::string::npos) throw "В записи партии нет второго имени.";
            Names names{{line.substr(2, separator - 2), line.substr(separator + 1)}};
            if (!validName(names.player[0]) || !validName(names.player[1]) ||
                names.player[0] == names.player[1]) throw "Ошибка имён в connect4.dat.";
            state.game = Game{};
            state.game.names = names;
            state.active = true;
        } else if (line.size() != 1 || !applyMove(state, line[0] - '1')) {
            throw "Недопустимый ход в connect4.dat.";
        }
        firstLine = false;
    }
    if (in.bad()) throw "Ошибка чтения connect4.dat.";
}

} // namespace connect4
