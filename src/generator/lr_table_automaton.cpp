#include "lr_automaton.hpp"
#include "lr_table.hpp"

namespace lr {

    void LRTable::AutomatonFillReduceAction(
        std::size_t row,
        const Item &item
    ) {
        const Production *prod = item.production;

        if (lookahead_size == 0) { // Entire row
            for (std::size_t column = 0; column < action_table[0].size(); ++column) {
                UpdateCell(
                    action_table[row][column],
                    ActionCell{ActionType::Reduce, prod->GetIndex()}
                );
            }
        } else {
            for (const Lookahead &lookahead : item.lookaheads) {
                std::size_t column = GetActionColumn(lookahead);
                UpdateCell(
                    action_table[row][column],
                    ActionCell{ActionType::Reduce, prod->GetIndex()}
                );
            }
        }
    }

    void LRTable::AutomatonFillShiftAction(
        std::size_t row,
        const Item &item,
        const FirstSetContainer &first,
        std::size_t shift_state
    ) {
        const Production *prod = item.production;
        const Symbol &sym      = prod->GetRHS()[item.dot_position];
        std::unordered_set<Lookahead> shift_first_set;

        if (lookahead_size == 0) {
            shift_first_set.insert({1UL, sym});
        } else {
            shift_first_set = first.FirstOfSuffix(
                {prod, item.dot_position}
            );
            shift_first_set = LookaheadSetsConcat(
                shift_first_set,
                item.lookaheads
            );
        }

        for (const Lookahead &shift_read : shift_first_set) {
            std::size_t column = GetActionColumn(shift_read);
            UpdateCell(
                action_table[row][column],
                ActionCell{ActionType::Shift, shift_state}
            );
        }
    }

    void LRTable::FillTables(const LRAutomaton &automaton) {
        const FirstSetContainer &first = automaton.GetGrammar().GetFirstSetContainer();
        const auto &states             = automaton.GetStates();
        // ACCEPT
        action_table[1][GetActionColumn({lookahead_size})] = ActionCell{ActionType::Accept};

        Item accept_item         = *states[0].kernel_items.begin();
        accept_item.dot_position = 1;

        for (std::size_t row = 0; row < states.size(); ++row) {
            const auto &curr_state = states[row];

            for (const Item &item : curr_state.closure_items) {
                if (item == accept_item) {
                    continue;
                }
                const Production *prod = item.production;

                // REDUCE
                if (item.dot_position == prod->GetRHS().size()) {
                    AutomatonFillReduceAction(row, item);
                    continue;
                }

                const Symbol &sym = prod->GetRHS()[item.dot_position];
                // SHIFT
                if (sym.IsTerminal()) {
                    AutomatonFillShiftAction(row, item, first, curr_state.transitions.at(sym));
                }
                // GOTO
                else {
                    std::size_t column      = nonterminal_encoding[sym];
                    goto_table[row][column] = GotoCell{curr_state.transitions.at(sym)};
                }
            }
        }
    }

    LRTable::LRTable(const LRAutomaton &automaton) :
        productions(automaton.GetGrammar().GetProductions()),
        lookahead_size(automaton.GetGrammar().GetLookaheadSize()) {
        const Grammar &grammar = automaton.GetGrammar();
        std::size_t rows       = automaton.GetStates().size();

        for (const Symbol &term : grammar.GetTerminals()) {
            std::size_t terminal_code = terminal_encoding.size() + 1;
            terminal_encoding.insert({term, terminal_code});
            terminal_decoding.insert({terminal_code, term});
        }
        for (const Symbol &nonterm : grammar.GetNonterminals()) {
            std::size_t nonterminal_code = nonterminal_encoding.size();
            nonterminal_encoding.insert({nonterm, nonterminal_code});
            nonterminal_decoding.insert({nonterminal_code, nonterm});
        }

        action_table.resize(
            rows,
            std::vector<ActionCell>(FindActionColumnsAmount())
        );
        goto_table.resize(
            rows,
            std::vector<GotoCell>(grammar.GetNonterminals().size())
        );

        FillTables(automaton);
    }

} // namespace lr
