#include "table_format.hpp"

#include <map>

#include "core_format.hpp"

namespace lr {

    std::ostream &operator<<(std::ostream &out, const LRTable &table) {
        // For consistent coding of symbols
        std::map<std::size_t, Symbol> sorted_terminals(
            table.terminal_decoding.begin(), table.terminal_decoding.end()
        );
        std::map<std::size_t, Symbol> sorted_nonterminals(
            table.nonterminal_decoding.begin(), table.nonterminal_decoding.end()
        );

        out << "# k = " << table.lookahead_size << "\n";
        out << "## TERMINALS\n";
        for (const auto &[_, term] : sorted_terminals) {
            out << term << " ";
        }
        out << "\n\n## NONTERMINALS\n";
        for (const auto &[_, nonterm] : sorted_nonterminals) {
            out << nonterm << " ";
        }
        out << "\n\n## PRODUCTIONS\n";
        for (const Production &prod : table.productions) {
            out << prod << "\n\n";
        }
        out << "## ACTION\n| state | ";
        for (std::size_t column = 0; column < table.action_table[0].size();
             ++column) {
            Lookahead column_name = table.GetActionLookahead(column);
            out << column_name << " | ";
        }
        out << "\n";

        for (std::size_t column = 0; column <= table.action_table[0].size();
             ++column) {
            out << "|:-:";
        }
        out << "|\n";

        for (std::size_t row = 0; row < table.action_table.size(); ++row) {
            out << "| " << row << " | ";
            for (std::size_t column = 0; column < table.action_table[0].size();
                 ++column) {
                const LRTable::ActionCell &cell = table.action_table[row][column];
                switch (cell.action_type) {
                case LRTable::ActionType::Accept:
                    out << "acc";
                    break;
                case LRTable::ActionType::Reduce:
                    out << "r" << cell.action_number;
                    break;
                case LRTable::ActionType::Shift:
                    out << "s" << cell.action_number;
                    break;
                case LRTable::ActionType::Error:
                    break;
                }
                out << " | ";
            }
            out << "\n";
        }

        out << "\n## GOTO\n| state | ";
        for (std::size_t column = 0; column < table.goto_table[0].size(); ++column) {
            Symbol column_name = table.nonterminal_decoding.at(column);
            out << column_name << " | ";
        }
        out << "\n";

        for (std::size_t column = 0; column <= table.goto_table[0].size(); ++column) {
            out << "|:-:";
        }
        out << "|\n";

        for (std::size_t row = 0; row < table.goto_table.size(); ++row) {
            out << "| " << row << " | ";
            for (std::size_t column = 0; column < table.goto_table[0].size();
                 ++column) {
                const LRTable::GotoCell &cell = table.goto_table[row][column];
                if (cell.goto_state != static_cast<std::size_t>(-1)) {
                    out << cell.goto_state;
                }
                out << " | ";
            }
            out << "\n";
        }
        return out;
    }

} // namespace lr
