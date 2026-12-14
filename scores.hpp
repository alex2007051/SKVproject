#pragma once
#include <string>

namespace connect4 {

// Рейтинг восстанавливается из сыгранных партий. Для каждого победителя выделяется один узел.
// Список всегда упорядочен по убыванию числа побед, при равенстве — по имени.
class Scores {
    // next указывает на следующего игрока. nullptr обозначает конец списка.
    struct Entry {
        std::string name;
        unsigned long long wins;
        Entry* next;
    };
    Entry* first = nullptr;

public:
    Scores() = default;
    // Узлы принадлежат одной таблице. Копирование продублировало бы указатели.
    Scores(const Scores&) = delete;
    Scores& operator=(const Scores&) = delete;

    ~Scores();
    void recordWin(const std::string& name, unsigned long long points = 1);
    void show() const;
};

} // namespace connect4
