#include "input.hpp"

namespace connect4 {

// Убирает пробелы по краям команд и имён.
std::string trim(const std::string& value) {
    auto first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) return {};
    return value.substr(first, value.find_last_not_of(" \t\r") - first + 1);
}

// Исключает пустые имена, команды и управляющие символы консоли.
bool validName(const std::string& name) {
    if (name.empty() || name.size() > 100 || trim(name) != name ||
        name == "/q" || name == "/m") return false;

    // UTF-8 кодирует русские буквы несколькими байтами. unsigned char даёт
    // значения 0–255, поэтому байт русской буквы не примем за управляющий код.
    for (unsigned char byte : name) {
        if (byte < 32 || byte == 127) return false;
    }
    return true;
}

} // namespace connect4
