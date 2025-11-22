#include "grammar.hpp"

#include <queue>
#include <stdexcept>

namespace lr {

std::unordered_set<Item> Grammar::GetClosure(
    const std::unordered_set<Item>& kernel_items) const {
  std::unordered_set<Item> closure = kernel_items;
  std::unordered_map<ItemNoLookahead, std::unordered_set<Lookahead>>
      lookaheads_by_item;
  std::queue<Item> to_process;
  for (const Item& item : kernel_items) {
    lookaheads_by_item[{item.production, item.dot_position}] = item.lookaheads;
    to_process.push(item);
  }

  while (!to_process.empty()) {
    Item curr_item = to_process.front();
    to_process.pop();
    if (curr_item.dot_position >= curr_item.production->rhs.size()) {
      continue;
    }
    Symbol nonterm = curr_item.production->rhs[curr_item.dot_position];
    if (nonterm.is_terminal) {
      continue;
    }

    Lookahead production_part_lookahead(
        lookahead_size,
        std::ranges::subrange(
            curr_item.production->rhs.begin() + curr_item.dot_position + 1,
            curr_item.production->rhs.end()));
    std::unordered_set<Lookahead> possible_lookaheads =
        GetFirstSet(production_part_lookahead);
    possible_lookaheads =
        LookaheadSetsConcat(possible_lookaheads, curr_item.lookaheads);

    for (const Production* prod : productions_derived_from.at(nonterm)) {
      Item new_item{prod, 0, possible_lookaheads};
      ItemNoLookahead unique_item{prod, 0};
      if (lookaheads_by_item.contains(unique_item)) {
        Item same_item_in_closure{prod, 0, lookaheads_by_item[unique_item]};
        for (const Lookahead& existing_lookahead :
             same_item_in_closure.lookaheads) {
          new_item.lookaheads.erase(existing_lookahead);
        }  // Finding actually new lookaheads
        if (new_item.lookaheads.empty()) {
          continue;
        }
        closure.erase(same_item_in_closure);
        same_item_in_closure.lookaheads.insert(new_item.lookaheads.begin(),
                                               new_item.lookaheads.end());
        lookaheads_by_item[unique_item] = same_item_in_closure.lookaheads;
        closure.insert(same_item_in_closure);
        to_process.push(new_item);
      } else {
        closure.insert(new_item);
        lookaheads_by_item[unique_item] = new_item.lookaheads;
        to_process.push(new_item);
      }
    }
  }

  return closure;
}

void Grammar::AugmentStartSymbol() {
  std::unordered_set<std::size_t> apostrophes_taken;
  auto detect_conflicting_start_symbol = [](const Symbol& sym) {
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
    if (detect_conflicting_start_symbol(sym)) {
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
  productions[0] = Production{new_start, {start_symbol}, 0};
  start_symbol = new_start;
}

Grammar::Grammar(const std::vector<Production>& prods,
                 std::size_t lookahead_size)
    : start_symbol("placeholder"), lookahead_size(lookahead_size) {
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

  productions.push_back(Production{
      {"placeholder"}, {}, 0});  // Placeholder for augmented start symbol
  for (const Production& prod : prods) {
    Production to_add = prod;
    to_add.index = productions.size();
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
