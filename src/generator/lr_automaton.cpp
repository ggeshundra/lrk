#include "lr_automaton.hpp"

#include <queue>

namespace lr {

void LRAutomaton::FillGotoSets(
    const std::unordered_set<Item>& closure,
    std::unordered_map<Symbol, std::unordered_set<Item>>& goto_set_by_symbol)
    const {
  for (const Item& item : closure) {
    if (item.dot_position >= item.production->rhs.size()) {
      continue;
    }
    goto_set_by_symbol[item.production->rhs[item.dot_position]].insert(
        {item.production, item.dot_position + 1, item.lookaheads});
  }
}

void LRAutomaton::FillCanonicalItems() {
  Item start_item{&grammar.productions[0], 0, {{grammar.lookahead_size}}};
  State start_state{{start_item}, grammar.GetClosure({start_item})};

  std::unordered_map<std::unordered_set<Item>, std::size_t>
      kernel_item_set_to_state_index;
  kernel_item_set_to_state_index[{start_item}] = 0;
  states.push_back(start_state);

  std::queue<std::size_t> to_process;
  to_process.push(0);
  while (!to_process.empty()) {
    std::size_t curr_index = to_process.front();
    to_process.pop();

    std::unordered_map<Symbol, std::unordered_set<Item>> goto_set_by_symbol;
    FillGotoSets(states[curr_index].closure_items, goto_set_by_symbol);

    if (curr_index == 0) {
      const std::unordered_set<Item>& accept_items =
          goto_set_by_symbol[start_item.production->rhs[0]];
      State accept_state{accept_items, grammar.GetClosure({accept_items})};
      kernel_item_set_to_state_index[{accept_items}] = 1;
      states.push_back(accept_state);
      to_process.push(1);
    }

    for (const Symbol& sym : grammar.symbols) {
      const std::unordered_set<Item>& goto_set = goto_set_by_symbol[sym];
      if (goto_set.empty()) {
        continue;
      }
      if (!kernel_item_set_to_state_index.contains(goto_set)) {
        kernel_item_set_to_state_index[goto_set] = states.size();
        to_process.push(states.size());
        states.push_back({goto_set, grammar.GetClosure(goto_set)});
      }
      states[curr_index].transitions[sym] =
          kernel_item_set_to_state_index[goto_set];
    }
  }
}

LRAutomaton::LRAutomaton(const Grammar& grammar) : grammar(grammar) {
  FillCanonicalItems();
}

}  // namespace lr
