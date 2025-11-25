#include "symbol.hpp"

#include <algorithm>

namespace lr {

    bool Symbol::operator==(const Symbol &other) const {
        return name == other.name &&
               is_terminal == other.is_terminal;
    }

    bool Symbol::IsEpsilon() const {
        return epsilon_characters.contains(name);
    }

    const std::string &Symbol::GetName() const {
        return name;
    }

    bool Symbol::IsTerminal() const {
        return is_terminal;
    }

    std::string Symbol::GetNameWithEscaping() const {
        std::string result;

        for (char character : name) { // Safe, since ASCII bytes are < 0x80,
                                      // multibyte chars are >= 0x80
            if (escaping_characters.contains(character)) {
                result += '\\';
            }
            result += character;
        }

        return result;
    }

    std::string GetNameWithoutEscaping(const std::string &name) {
        std::string result;

        bool prev_backslash = false;
        for (char character : name) { // Safe, since ASCII bytes are < 0x80,
                                      // multibyte chars are >= 0x80
            if (!prev_backslash && character == '\\') {
                prev_backslash = true;
                continue;
            }
            prev_backslash = false;
            result += character;
        }

        return result;
    }

    std::size_t Symbol::GetUTF8StringLength() const {
        std::size_t length = 0;

        for (std::uint8_t character : name) {
            if ((character & 0xC0) != 0x80) {
                ++length;
            }
        }

        return length;
    }

    Symbol::Symbol(
        const std::string &name,
        bool is_terminal
    ) :
        name(name),
        is_terminal(is_terminal) {
    }

} // namespace lr
