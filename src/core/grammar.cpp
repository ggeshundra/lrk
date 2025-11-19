#include "grammar.hpp"

#include <iostream>
#include <stdexcept>

namespace lr {

// Concatenate two sets of lookahead symbol sequences, ensuring that the
// concatenated sequences do not exceed the lookahead size.
std::unordered_set<Lookahead> Grammar::LookaheadConcat(
    const std::unordered_set<Lookahead>& first,
    const std::unordered_set<Lookahead>& second) {
  std::unordered_set<Lookahead> result;
  for (const Lookahead& first_part : first) {
    for (const Lookahead& second_part : second) {
      Lookahead concatenated;
      std::size_t concat_size =
          std::min(first_part.Size() + second_part.Size(), lookahead_size);
      concatenated.symbols.reserve(concat_size);
      auto inserter = [&concatenated, concat_size](const Lookahead& part) {
        for (const Symbol& sym : part.symbols) {
          if (concatenated.Size() >= concat_size) {
            break;
          }
          concatenated.symbols.push_back(sym);
        }
      };
      inserter(first_part);
      inserter(second_part);
      result.insert(concatenated);
    }
  }
  return result;
}

void Grammar::InitializeFirstSets() {
  for (const Symbol& term : terminals) {
    first_sets[term].insert(Lookahead({term}));
  }
  for (const Symbol& nonterm : nonterminals) {
    first_sets[nonterm] = {};
  }

  std::unordered_map<Symbol, std::unordered_set<Lookahead>> last_iteration = {};
  while (last_iteration != first_sets) {
    last_iteration = first_sets;

    for (const Production& prod : productions) {
      std::unordered_set<Lookahead> found_lookaheads = {{}};

      for (const Symbol& sym : prod.rhs) {
        found_lookaheads = LookaheadConcat(found_lookaheads, first_sets[sym]);
      }

      first_sets[prod.lhs].insert(found_lookaheads.begin(),
                                  found_lookaheads.end());
    }
  }
}

Grammar::Grammar(const std::vector<Production>& prods,
                 std::size_t lookahead_size)
    : start_symbol("S"), lookahead_size(lookahead_size) {
  if (prods.empty()) {
    throw std::invalid_argument("Production list cannot be empty");
  }

  for (const Production& prod : prods) {
    Symbol nonterm = prod.lhs;
    nonterm.is_terminal = false;
    nonterminals.insert(nonterm);
  }  // This is where we determine non-terminals
  symbols = nonterminals;

  if (!nonterminals.contains(Symbol{"S", false})) {
    throw std::invalid_argument(
        "Start symbol 'S' must be a non-terminal, i.e. it must appear on the "
        "LHS of at least one production");
  }

  for (const Production& prod : prods) {
    Production to_add = prod;
    to_add.lhs.is_terminal = false;
    for (Symbol& sym : to_add.rhs) {
      sym.is_terminal = false;
      if (!nonterminals.contains(sym)) {
        sym.is_terminal = true;
        terminals.insert(sym);
        symbols.insert(sym);
      }
    }
    productions.push_back(to_add);
    productions_derived_from[prod.lhs].push_back(to_add);
  }

  start_symbol = productions[0].lhs;

  InitializeFirstSets();
};

}  // namespace lr
