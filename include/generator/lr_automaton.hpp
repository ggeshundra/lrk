#pragma once

#include "grammar.hpp"

namespace lr {

// DFA for LR parsing
struct LRAutomaton {
  struct State {
    std::unordered_set<Item> kernel_items;
    std::unordered_set<Item> closure_items;
    std::unordered_map<Symbol, std::size_t> transitions;
  };

  const Grammar& grammar;
  std::vector<State> states;
  // Start state is always state 0, accepting state is always state 1

  // Returns kernel items of the GOTO state
  std::unordered_set<Item> Goto(const std::unordered_set<Item>& items,
                                const Symbol& sym) const;

  void FillCanonicalItems();

  LRAutomaton(const Grammar& grammar);
};

}  // namespace lr
