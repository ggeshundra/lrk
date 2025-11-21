#include "lr_automaton.hpp"

#include <queue>

namespace lr {

std::unordered_set<Item> LRAutomaton::Goto(
    const std::unordered_set<Item>& closure, const Symbol& sym) const {
  std::unordered_set<Item> result;
  for (const Item& item : closure) {
    if (item.dot_position >= item.production->rhs.size() ||
        item.production->rhs[item.dot_position] != sym) {
      continue;
    }
    result.insert({item.production, item.dot_position + 1, item.lookaheads});
  }
  return result;
}

void LRAutomaton::FillCanonicalItems() {
  Item start_item{&grammar.productions[0], 0, {{grammar.lookahead_size}}};
  State start_state{{start_item}, grammar.GetClosure({start_item})};
  std::unordered_set<Item> accept_items =
      Goto(start_state.closure_items, start_item.production->rhs[0]);
  State accept_state{accept_items, grammar.GetClosure({accept_items})};

  std::unordered_map<std::unordered_set<Item>, std::size_t> kernel_item_sets;
  kernel_item_sets[{start_item}] = 0;
  kernel_item_sets[{accept_items}] = 1;
  states.push_back(start_state);
  states.push_back(accept_state);

  std::queue<std::size_t> to_process;
  to_process.push(0);
  to_process.push(1);
  while (!to_process.empty()) {
    std::size_t curr_index = to_process.front();
    to_process.pop();

    for (const Symbol& sym : grammar.symbols) {
      std::unordered_set<Item> goto_set =
          Goto(states[curr_index].closure_items, sym);
      if (goto_set.empty()) {
        continue;
      }
      if (!kernel_item_sets.contains(goto_set)) {
        kernel_item_sets[goto_set] = states.size();
        to_process.push(states.size());
        states.push_back({goto_set, grammar.GetClosure(goto_set)});
      }
      states[curr_index].transitions[sym] = kernel_item_sets[goto_set];
    }
  }
}

LRAutomaton::LRAutomaton(const Grammar& grammar) : grammar(grammar) {
  FillCanonicalItems();
}

}  // namespace lr
