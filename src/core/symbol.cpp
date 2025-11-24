#include "symbol.hpp"

#include <algorithm>

namespace lr {

    bool Symbol::operator==(const Symbol &other) const {
        return name == other.name && is_terminal == other.is_terminal;
    }

    bool Symbol::IsEpsilon() const {
        return epsilon_characters.contains(name);
    }

    std::string Symbol::GetNameWithEscaping() const {
        std::string result;
        for (std::uint8_t c : name) { // Safe, since ASCII bytes are < 0x80,
                                      // multibyte chars are >= 0x80
            if (escaping_characters.contains(c)) {
                result += '\\';
            }
            result += c;
        }
        return result;
    }

    std::string Symbol::GetNameWithoutEscaping() const {
        std::string result;
        bool prev_backslash = false;
        for (std::uint8_t c : name) { // Safe, since ASCII bytes are < 0x80,
            // multibyte chars are >= 0x80
            if (!prev_backslash && c == '\\') {
                prev_backslash = true;
                continue;
            }
            prev_backslash = false;
            result += c;
        }
        return result;
    }

    std::size_t Symbol::GetUTF8StringLength() const {
        std::size_t length = 0;
        for (std::uint8_t c : name) {
            if ((c & 0xC0) != 0x80) {
                ++length;
            }
        }
        return length;
    }

    Symbol::Symbol(const std::string &name, bool is_terminal) :
        name(name),
        is_terminal(is_terminal) {
    }

    bool Lookahead::operator==(const Lookahead &other) const {
        return symbols == other.symbols && lookahead_size == other.lookahead_size;
    }

    std::unordered_set<Lookahead> LookaheadSetsConcat(
        const std::unordered_set<Lookahead> &first,
        const std::unordered_set<Lookahead> &second
    ) {
        std::unordered_set<Lookahead> result;
        result.reserve(first.size() * std::max<std::size_t>(1, second.size()));
        for (const Lookahead &first_part : first) {
            std::size_t lookahead_size = first_part.lookahead_size;
            // Simple case is processed here
            if (first_part.symbols.size() == lookahead_size) {
                result.insert(first_part);
                continue;
            }
            for (const Lookahead &second_part : second) {
                Lookahead concatenated(lookahead_size, first_part.symbols, second_part.symbols);
                result.insert(concatenated);
            }
        }
        return result;
    }

} // namespace lr
