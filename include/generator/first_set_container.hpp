#pragma once

#include <unordered_map>

#include "item.hpp"

namespace lr {

// Structure used to evaluate FIRST function. Is an integral part of Grammar
struct FirstSetContainer {
  mutable std::unordered_map<Symbol, std::unordered_set<Lookahead>>
      first_set_by_symbol;  // exactly lookahead_size
  mutable std::unordered_map<ItemNoLookahead, std::unordered_set<Lookahead>>
      first_set_by_suffix;           // exactly lookahead_size
  const std::size_t lookahead_size;  // exactly lookahead_size

  void InitializeBySymbol(const std::unordered_set<Symbol>& terminals,
                          const std::unordered_set<Symbol>& nonterminals,
                          const std::vector<Production>& productions);

  void InitializeBySuffix(const std::vector<Production>& productions);

  // Evaluate the FIRST function for a string of symbols. Lookahead class is
  // used as a convenient wrapper for a sequence of Symbols, so it may contain
  // non-terminals
  std::unordered_set<Lookahead> GetFirstSet(const Lookahead& lookahead) const;

  void Initialize(const std::unordered_set<Symbol>& terminals,
                  const std::unordered_set<Symbol>& nonterminals,
                  const std::vector<Production>& productions);

  FirstSetContainer(std::size_t lookahead_size);
};

}  // namespace lr
