#include "item.hpp"

#include <iostream>

namespace lr {

    std::ostream &operator<<(std::ostream &out, const Symbol &sym) {
        out << sym.GetNameWithEscaping();
        return out;
    }

    std::ostream &operator<<(std::ostream &out, const Lookahead &lookahead) {
        for (std::size_t i = 0; i < lookahead.GetLookaheadSize(); ++i) {
            if (i < lookahead.symbols.size()) {
                out << lookahead.symbols[i];
            } else {
                out << "$";
            }
            if (i + 1 != lookahead.GetLookaheadSize()) {
                out << " ";
            }
        }
        return out;
    }

    std::ostream &operator<<(std::ostream &out, const Production &prod) {
        out << "[ " << prod.lhs << " -\\> ";

        for (const Symbol &sym : prod.rhs) {
            out << sym << " ";
        }
        if (prod.rhs.empty()) {
            out << "ε ";
        }
        out << "]";
        return out;
    }

    std::ostream &operator<<(std::ostream &out, const Item &item) {
        out << "[ " << item.production->GetLHS() << " -\\> ";
        const std::vector<Symbol> &rhs = item.production->GetRHS();
        for (std::size_t i = 0; i < rhs.size(); ++i) {
            if (i == item.dot_position) {
                out << "• ";
            }
            out << rhs[i] << " ";
        }
        if (item.dot_position == rhs.size()) {
            out << "• ";
        }
        if (!item.lookaheads.empty() && item.lookaheads.begin()->GetLookaheadSize() != 0) {
            out << "\\| ";
            std::size_t idx                                 = 0;
            const std::unordered_set<Lookahead> &lookaheads = item.lookaheads;
            for (const Lookahead &lookahead : lookaheads) {
                out << lookahead << " ";
                if (++idx != lookaheads.size()) {
                    out << "¦ ";
                }
            }
        }
        out << "]";
        return out;
    }

} // namespace lr
