#include "first_set_container.hpp"

namespace lr {

void FirstSetContainer::InitializeBySymbol(
    const std::unordered_set<Symbol>& terminals,
    const std::unordered_set<Symbol>& nonterminals,
    const std::vector<Production>& productions) {
  for (const Symbol& term : terminals) {
    first_set_by_symbol[term].insert({std::max(1ul, lookahead_size), term});
  }
  for (const Symbol& nonterm : nonterminals) {
    first_set_by_symbol[nonterm] = lookahead_size == 0
                                       ? std::unordered_set<Lookahead>{{1ul}}
                                       : std::unordered_set<Lookahead>{};
  }
  if (lookahead_size == 0) {
    return;
  }

  bool changed = true;
  while (changed) {
    changed = false;

    for (const Production& prod : productions) {
      std::unordered_set<Lookahead> found_lookaheads = {{lookahead_size}};
      for (const Symbol& sym : prod.rhs) {
        found_lookaheads =
            LookaheadSetsConcat(found_lookaheads, first_set_by_symbol[sym]);
      }
      for (const Lookahead& lookahead : found_lookaheads) {
        if (first_set_by_symbol[prod.lhs].insert(lookahead).second) {
          changed = true;
        }
      }
    }
  }
}

void FirstSetContainer::InitializeBySuffix(
    const std::vector<Production>& productions) {
  for (const Production& prod : productions) {
    for (int dot_position = static_cast<int>(prod.rhs.size());
         dot_position > -1; --dot_position) {
      ItemNoLookahead item{&prod, static_cast<std::size_t>(dot_position)};
      if (lookahead_size == 0 || item.dot_position == prod.rhs.size()) {
        first_set_by_suffix[item] = {{lookahead_size}};
        continue;
      }
    }
  }
}

std::unordered_set<Lookahead> FirstSetContainer::GetFirstSet(
    const Lookahead& lookahead) const {
  std::unordered_set<Lookahead> result_first_set = {{lookahead.lookahead_size}};
  for (const Symbol& sym : lookahead.symbols) {
    result_first_set =
        LookaheadSetsConcat(result_first_set, first_set_by_symbol[sym]);
  }
  return result_first_set;
}

void FirstSetContainer::Initialize(
    const std::unordered_set<Symbol>& terminals,
    const std::unordered_set<Symbol>& nonterminals,
    const std::vector<Production>& productions) {}

FirstSetContainer::FirstSetContainer(std::size_t lookahead_size)
    : lookahead_size(lookahead_size) {}

}  // namespace lr
