#include "scores.hpp"
#include <iostream>

namespace connect4 {

// Освобождаем узлы по очереди, запоминая соседа перед удалением.
Scores::~Scores() {
    while (first) {
        Entry* next = first->next;
        delete first;
        first = next;
    }
}

// Начисляем победу и возвращаем запись на её новое место в рейтинге.
void Scores::recordWin(const std::string& name, unsigned long long points) {
    // link указывает на ссылку списка: сначала на first, затем на поле
    // next предыдущего узла. Так можно удалить даже первый элемент.
    Entry** link = &first;
    while (*link && (*link)->name != name) link = &(*link)->next;

    Entry* winner = *link;
    if (winner) {
        // Максимум без отдельного заголовка: все биты unsigned равны 1.
        if (points > ~0ULL - winner->wins) throw "Слишком большое число побед.";
        *link = winner->next;
        winner->wins += points;
    } else {
        winner = new Entry{name, points, nullptr};
    }

    // Пропускаем всех, кто должен остаться выше победителя. Остальные
    // узлы уже упорядочены, поэтому полной сортировки здесь не требуется.
    link = &first;
    while (*link && ((*link)->wins > winner->wins ||
           ((*link)->wins == winner->wins && (*link)->name < name))) {
        link = &(*link)->next;
    }
    winner->next = *link;
    *link = winner;
}

// Список хранится в порядке вывода. Просмотр рейтинга не меняет счёт.
void Scores::show() const {
    std::cout << "Рейтинг по числу побед\n";
    if (!first) std::cout << "Пока нет победителей.\n";
    for (const Entry* entry = first; entry; entry = entry->next) {
        std::cout << entry->name << " — " << entry->wins << '\n';
    }
}

} // namespace connect4
