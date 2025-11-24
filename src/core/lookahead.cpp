#include "lookahead.hpp"

namespace lr {

    bool Lookahead::operator==(const Lookahead &other) const {
        return symbols == other.symbols && lookahead_size == other.lookahead_size;
    }

    bool Lookahead::InsertSymbol(const Symbol &sym) {
        if (only_terminals && symbols.size() >= lookahead_size) {
            return false;
        }
        if (!sym.IsTerminal()) {
            only_terminals = false;
        }
        symbols.push_back(sym);
        return true;
    }

    std::unordered_set<Lookahead> LookaheadSetsConcat(
        const std::unordered_set<Lookahead> &first, const std::unordered_set<Lookahead> &second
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
