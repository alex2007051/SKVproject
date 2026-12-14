#include "input.hpp"

namespace connect4 {

std::string trim(const std::string& value) {
    std::size_t first = value.find_first_not_of(" \t\r");
    if (first == std::string::npos) {
        return "";
    }
    std::size_t last = value.find_last_not_of(" \t\r");
    return value.substr(first, last - first + 1);
}

bool validName(const std::string& name) {
    if (name.empty() || name.size() > 100 || trim(name) != name) {
        return false;
    }
    if (name == "/q" || name == "/m") {
        return false;
    }
    // Табуляция разделяет имена в файле, а другие управляющие коды мешают выводу.
    for (unsigned char byte : name) {
        if (byte < 32 || byte == 127) {
            return false;
        }
    }
    return true;
}

} // namespace connect4
