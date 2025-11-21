#pragma once

#include <unordered_map>
#include <unordered_set>

#include "item.hpp"
#include "production.hpp"
#include "symbol.hpp"

namespace lr {

struct Grammar {
  std::unordered_set<Symbol> terminals;
  std::unordered_set<Symbol> nonterminals;
  std::unordered_set<Symbol> symbols;
  std::vector<Production> productions;
  std::unordered_map<Symbol, std::vector<const Production*>>
      productions_derived_from;
  mutable std::unordered_map<Symbol, std::unordered_set<Lookahead>> first_sets;
  Symbol start_symbol;
  const std::size_t lookahead_size;

  void InitializeFirstSets() const;

  // Evaluate the FIRST function for a string of symbols. Lookahead class is
  // used as a convenient wrapper for symbols, so it may contain non-terminals
  std::unordered_set<Lookahead> GetFirstSet(const Lookahead& lookahead) const;

  // Evaluate the CLOSURE function
  std::unordered_set<Item> GetClosure(
      const std::unordered_set<Item>& kernel_items) const;

  void AugmentStartSymbol();

  Grammar(const std::vector<Production>& prods, std::size_t lookahead_size);
};

}  // namespace lr
