#include "lr_automaton.hpp"
#include "lr_table.hpp"

namespace lr {

void LRTable::FillTables(const LRAutomaton& automaton) {
  const Grammar& grammar = automaton.grammar;
  // ACCEPT
  action_table[1][GetActionColumn({lookahead_size})] =
      ActionCell{ActionType::Accept};

  Item accept_item = *automaton.states[0].kernel_items.begin();
  accept_item.dot_position = 1;

  for (std::size_t i = 0; i < automaton.states.size(); ++i) {
    const LRAutomaton::State& state = automaton.states[i];
    for (const Item& item : state.closure_items) {
      if (item == accept_item) {
        continue;
      }
      // REDUCE
      if (item.dot_position == item.production->rhs.size()) {
        if (lookahead_size == 0) {
          for (std::size_t column = 0; column < action_table[0].size();
               ++column) {
            UpdateCell(action_table[i][column],
                       ActionCell{ActionType::Reduce, item.production->index});
          }
        } else {
          for (const Lookahead& lookahead : item.lookaheads) {
            std::size_t column = GetActionColumn(lookahead);
            UpdateCell(action_table[i][column],
                       ActionCell{ActionType::Reduce, item.production->index});
          }
        }
        continue;
      }

      const Symbol& sym = item.production->rhs[item.dot_position];
      // SHIFT
      if (sym.is_terminal) {
        if (lookahead_size == 0) {
        }
        Lookahead first_set_sequence{
            std::max(1ul, lookahead_size),
            std::ranges::subrange(
                item.production->rhs.begin() + item.dot_position,
                item.production->rhs.end())};
        std::unordered_set<Lookahead> first_set =
            grammar.GetFirstSet(first_set_sequence);
        first_set = LookaheadSetsConcat(first_set, item.lookaheads);

        for (const Lookahead& shift_read : first_set) {
          std::size_t column = GetActionColumn(shift_read);
          UpdateCell(action_table[i][column],
                     ActionCell{ActionType::Shift, state.transitions.at(sym)});
        }
      }
      // GOTO
      else {
        std::size_t column = nonterminal_encoding[sym];
        goto_table[i][column] = GotoCell{state.transitions.at(sym)};
      }
    }
  }
}

LRTable::LRTable(const LRAutomaton& automaton)
    : lookahead_size(automaton.grammar.lookahead_size) {
  const Grammar& grammar = automaton.grammar;
  for (const Symbol& term : grammar.terminals) {
    std::size_t terminal_code = terminal_encoding.size() + 1;
    terminal_encoding[term] = terminal_code;
    terminal_decoding[terminal_code] = term;
  }
  for (const Symbol& nonterm : grammar.nonterminals) {
    std::size_t nonterminal_code = nonterminal_encoding.size();
    nonterminal_encoding[nonterm] = nonterminal_code;
    nonterminal_decoding[nonterminal_code] = nonterm;
  }
  std::size_t action_column_amount = [this]() {
    std::size_t columns = 1;
    std::size_t power = terminal_encoding.size();
    for (std::size_t i = 0; i < std::max(1ul, lookahead_size); ++i) {
      columns += power;
      power *= terminal_encoding.size();
    }
    return columns;
  }();

  action_table.resize(automaton.states.size(),
                      std::vector<ActionCell>(action_column_amount));
  goto_table.resize(automaton.states.size(),
                    std::vector<GotoCell>(grammar.nonterminals.size()));

  FillTables(automaton);
}
}  // namespace lr
