#pragma once

#include <unordered_map>
#include <unordered_set>

#include "production.hpp"
#include "symbol.hpp"

namespace lr {

struct Grammar {
  std::unordered_set<Symbol> terminals;
  std::unordered_set<Symbol> nonterminals;
  std::unordered_set<Symbol> symbols;
  std::vector<Production> productions;
  std::unordered_map<Symbol, std::vector<Production>> productions_derived_from;
  std::unordered_map<Symbol, std::unordered_set<Lookahead>> first_sets;
  Symbol start_symbol;
  const std::size_t lookahead_size;

  std::unordered_set<Lookahead> LookaheadConcat(
      const std::unordered_set<Lookahead>& first,
      const std::unordered_set<Lookahead>& second);

  void InitializeFirstSets();

  Grammar(const std::vector<Production>& prods, std::size_t lookahead_size);
};

}  // namespace lr
