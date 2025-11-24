#include "core_format.hpp"

namespace lr {

    std::ostream &operator<<(std::ostream &out, const Symbol &sym) {
        out << sym.GetNameWithEscaping();
        return out;
    }

    std::ostream &operator<<(std::ostream &out, const Lookahead &lookahead) {
        for (std::size_t i = 0; i < lookahead.lookahead_size; ++i) {
            if (i < lookahead.symbols.size()) {
                out << lookahead.symbols[i];
            } else {
                out << "$";
            }
            if (i + 1 != lookahead.lookahead_size) {
                out << " ";
            }
        }
        return out;
    }

    std::ostream &operator<<(std::ostream &out, const Production &prod) {
        out << "[ " << prod.GetLHS() << " -\\> ";
        const std::vector<Symbol> &rhs = prod.GetRHS();
        for (const Symbol &sym : rhs) {
            out << sym << " ";
        }
        if (rhs.empty()) {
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
        if (!item.lookaheads.empty() && item.lookaheads.begin()->lookahead_size != 0) {
            out << "\\| ";
            std::size_t idx = 0;
            for (const Lookahead &lookahead : item.lookaheads) {
                out << lookahead << " ";
                if (++idx != item.lookaheads.size()) {
                    out << "¦ ";
                }
            }
        }
        out << "]";
        return out;
    }

} // namespace lr
