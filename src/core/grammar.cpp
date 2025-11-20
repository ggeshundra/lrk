#include "grammar.hpp"

#include <iostream>
#include <queue>
#include <stdexcept>

namespace lr {

// Concatenate two sets of lookahead symbol sequences, ensuring that the
// concatenated sequences do not exceed the lookahead size.
std::unordered_set<Lookahead> Grammar::LookaheadConcat(
    const std::unordered_set<Lookahead>& first,
    const std::unordered_set<Lookahead>& second) const {
  std::unordered_set<Lookahead> result;
  for (const Lookahead& first_part : first) {
    // Simple case is processed here
    if (first_part.Size() == lookahead_size) {
      result.insert(first_part);
      continue;
    }
    for (const Lookahead& second_part : second) {
      Lookahead concatenated;
      std::size_t concat_size =
          std::min(first_part.Size() + second_part.Size(), lookahead_size);
      // concatenated.symbols.reserve(concat_size);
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

void Grammar::InitializeFirstSets() const {
  for (const Symbol& term : terminals) {
    first_sets[term].insert(Lookahead({term}));
  }
  for (const Symbol& nonterm : nonterminals) {
    first_sets[nonterm] = {};
  }

  std::unordered_map<Lookahead, std::unordered_set<Lookahead>> last_iteration;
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

// Get the Closure
std::unordered_set<Item> Grammar::GetClosure(
    const std::unordered_set<Item>& kernel_items) const {
  std::unordered_set<Item> closure = kernel_items;
  std::queue<Item> to_process;
  for (const Item& item : kernel_items) {
    to_process.push(item);
  }
  while (!to_process.empty()) {
    Item curr_item = to_process.front();
    to_process.pop();
    if (curr_item.dot_position >= curr_item.production->rhs.size()) {
      continue;
    }
    Symbol next_symbol = curr_item.production->rhs[curr_item.dot_position];
    if (next_symbol.is_terminal) {
      continue;
    }

    std::unordered_set<Lookahead> possible_lookaheads = {{}};
    for (std::size_t i = curr_item.dot_position + 1;
         i < curr_item.production->rhs.size(); ++i) {
      Symbol lookahead_sym = curr_item.production->rhs[i];
      possible_lookaheads =
          LookaheadConcat(possible_lookaheads, first_sets[lookahead_sym]);
    }
    possible_lookaheads =
        LookaheadConcat(possible_lookaheads, curr_item.lookaheads);

    std::vector<const Production*> derived_productions =
        productions_derived_from.at(next_symbol);
    for (const Production* prod : derived_productions) {
      Item new_item{prod, 0, possible_lookaheads};
      closure.insert(new_item);
      to_process.push(new_item);
    }
  }

  return closure;
}

void Grammar::AugmentStartSymbol() {
  std::unordered_set<std::size_t> apostrophes_taken;
  auto detect_conflicting_symbol = [](const Symbol& sym) {
    if (sym.name[0] != 'S') {
      return false;
    }
    for (std::size_t i = 1; i < sym.name.size(); ++i) {
      if (sym.name[i] != '\'') {
        return false;
      }
    }
    return true;
  };
  for (const Symbol& sym : symbols) {
    if (detect_conflicting_symbol(sym)) {
      apostrophes_taken.insert(sym.name.size() - 1);
    }
  }
  std::size_t apostrophe_new_start = 1;
  for (std::size_t apostrophe_count : apostrophes_taken) {
    apostrophe_new_start = std::max(apostrophe_count + 1, apostrophe_new_start);
  }
  Symbol new_start{"S", false};
  new_start.name.append(apostrophe_new_start, '\'');
  nonterminals.insert(new_start);
  symbols.insert(new_start);
  productions.push_back(Production{new_start, {start_symbol}, 0});
  start_symbol = new_start;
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

  start_symbol = prods[0].lhs;
  start_symbol.is_terminal = false;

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
  }

  AugmentStartSymbol();

  for (const Production& prod : productions) {
    productions_derived_from[prod.lhs].push_back(&prod);
  }

  InitializeFirstSets();
};

}  // namespace lr
