#include "lr_table.hpp"

#include <algorithm>
#include <ranges>
#include <stdexcept>

namespace lr {

    bool LRTable::ActionCell::operator==(const ActionCell &other) const {
        return action_type == other.action_type &&
               action_number == other.action_number;
    }

    bool LRTable::ActionCell::operator!=(const ActionCell &other) const {
        return !(*this == other);
    }

    bool LRTable::GotoCell::operator==(const GotoCell &other) const {
        return goto_state == other.goto_state;
    }

    std::size_t LRTable::FindActionColumnsAmount() const {
        std::size_t columns = 1;
        std::size_t power   = terminal_encoding.size();

        for (std::size_t i = 0; i < std::max(1UL, lookahead_size); ++i) {
            columns += power;
            power *= terminal_encoding.size();
        }

        return columns;
    }

    std::size_t LRTable::GetActionColumn(const Lookahead &lookahead) const {
        std::size_t column = 0;
        std::size_t power  = 1;

        const std::deque<Symbol> &symbols = lookahead.GetSymbols();
        for (const Symbol &sym : symbols) {
            column += terminal_encoding.at(sym) * power;
            power *= terminal_encoding.size();
        }

        return column;
    }

    std::size_t LRTable::GetGotoColumn(const Symbol &sym) const {
        return nonterminal_encoding.at(sym);
    }

    Lookahead LRTable::GetActionLookahead(std::size_t column) const {
        Lookahead out{std::max(1UL, lookahead_size)};
        std::size_t base = terminal_encoding.size(); // The no-terminal-case is sieved during LRGen

        while (column > 0) {
            std::size_t digit = --column % base + 1;
            column /= base;
            const Symbol &sym = terminal_decoding.at(digit);
            out.GetSymbols().push_back(sym);
        }

        return out;
    }

    void LRTable::UpdateCell(ActionCell &dst, ActionCell src) const {
        if (dst.action_type != ActionType::Error && dst != src) {
            throw std::invalid_argument(
                "The grammar is not LR-" +
                std::to_string(lookahead_size) +
                ", there is a conflict in LR table"
            );
        }
        dst = src;
    }

    std::unordered_set<Symbol> LRTable::GetTerminals() const {
        std::unordered_set<lr::Symbol> terminals;

        for (const auto &[sym, _] : terminal_encoding) {
            terminals.insert(sym);
        }

        return terminals;
    }

    std::size_t LRTable::GetLookaheadSize() const {
        return lookahead_size;
    }

    const LRTable::ActionCell &LRTable::GetActionCell(
        std::size_t row,
        std::size_t column
    ) const {
        return action_table[row][column];
    }

    const LRTable::GotoCell &LRTable::GetGotoCell(
        std::size_t row,
        std::size_t column
    ) const {
        return goto_table[row][column];
    }

    const std::vector<Production> &LRTable::GetProductions() const {
        return productions;
    }

} // namespace lr
