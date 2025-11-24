#include "grammar.hpp"

#include <algorithm>
#include <queue>
#include <stdexcept>

namespace lr {

    void Grammar::AugmentStartSymbol() {
        std::size_t max_apostrophes          = 0;
        auto detect_conflicting_start_symbol = [](const Symbol &sym) {
            if (sym.name.empty() || sym.name[0] != 'S') {
                return false;
            }
            for (std::size_t i = 1; i < sym.name.size(); ++i) {
                if (sym.name[i] != '\'') {
                    return false;
                }
            }
            return true;
        };
        for (const Symbol &sym : symbols) {
            if (detect_conflicting_start_symbol(sym)) {
                max_apostrophes = std::max(sym.name.size() - 1, max_apostrophes);
            }
        }
        Symbol new_start{"S", false};
        new_start.name.append(max_apostrophes + 1, '\'');
        nonterminals.insert(new_start);
        symbols.insert(new_start);
        productions[0] = Production{new_start, {start_symbol}, 0};
        start_symbol   = new_start;
    }

    std::unordered_set<Item>
    Grammar::GetClosure(const std::unordered_set<Item> &kernel_items) const {
        std::unordered_map<ItemNoLookahead, std::unordered_set<Lookahead>> lookaheads_by_item;
        std::queue<Item> to_process;
        for (const Item &item : kernel_items) {
            lookaheads_by_item[{item.production, item.dot_position}] = item.lookaheads;
            to_process.push(item);
        }

        while (!to_process.empty()) {
            Item curr_item = to_process.front();
            to_process.pop();
            if (curr_item.dot_position >= curr_item.production->rhs.size()) {
                continue;
            }
            const Symbol &nonterm = curr_item.production->rhs[curr_item.dot_position];
            if (nonterm.is_terminal) {
                continue;
            }

            ItemNoLookahead production_suffix{curr_item.production, curr_item.dot_position + 1};
            // For items [ A -> α • B β | w] returns FIRST(β) w
            std::unordered_set<Lookahead> possible_lookaheads = LookaheadSetsConcat(
                first_set_container.first_set_by_suffix.at(production_suffix), curr_item.lookaheads
            );

            for (const Production *prod : productions_derived_from.at(nonterm)) {
                Item new_item{prod, 0, possible_lookaheads};
                ItemNoLookahead unique_item{prod, 0};
                if (lookaheads_by_item.contains(unique_item)) {
                    for (const Lookahead &existing_lookahead : lookaheads_by_item[unique_item]) {
                        new_item.lookaheads.erase(existing_lookahead);
                    } // Finding actually new lookaheads
                    if (new_item.lookaheads.empty()) {
                        continue;
                    }
                    lookaheads_by_item[unique_item].insert(
                        new_item.lookaheads.begin(), new_item.lookaheads.end()
                    );
                    to_process.push(new_item);
                } else {
                    lookaheads_by_item[unique_item] = new_item.lookaheads;
                    to_process.push(new_item);
                }
            }
        }

        std::unordered_set<Item> closure;
        closure.reserve(lookaheads_by_item.size());
        for (const auto &[item, lookaheads] : lookaheads_by_item) {
            closure.insert({item.production, item.dot_position, lookaheads});
        }

        return closure;
    }

    const std::unordered_set<Symbol> &Grammar::GetTerminals() const {
        return terminals;
    }

    const std::unordered_set<Symbol> &Grammar::GetNonterminals() const {
        return nonterminals;
    }

    const std::vector<Production> &Grammar::GetProductions() const {
        return productions;
    }

    const FirstSetContainer &Grammar::GetFirstSetContainer() const {
        return first_set_container;
    }

    std::size_t Grammar::GetLookaheadSize() const {
        return lookahead_size;
    }

    Grammar::Grammar(const std::vector<Production> &prods, std::size_t lookahead_size) :
        start_symbol("placeholder"),
        first_set_container(lookahead_size),
        lookahead_size(lookahead_size) {
        if (prods.empty()) {
            throw std::invalid_argument("Production list cannot be empty");
        }

        for (const Production &prod : prods) {
            Symbol nonterm      = prod.lhs;
            nonterm.is_terminal = false;
            nonterminals.insert(nonterm);
        } // This is where we determine non-terminals
        symbols = nonterminals;

        start_symbol             = prods[0].lhs;
        start_symbol.is_terminal = false;

        productions.push_back(
            Production{{"placeholder"}, {}, 0}
        ); // Placeholder for AugmentStartSymbol() production

        for (const Production &prod : prods) {
            Production to_add      = prod;
            to_add.index           = productions.size();
            to_add.lhs.is_terminal = false;
            for (Symbol &sym : to_add.rhs) {
                sym.is_terminal = false;
                if (!nonterminals.contains(sym)) {
                    sym.is_terminal = true;
                    terminals.insert(sym);
                    symbols.insert(sym);
                }
            }
            productions.push_back(to_add);
        } // Makes raw productions ready for usage in context of the entire grammar

        AugmentStartSymbol();

        for (const Production &prod : productions) {
            productions_derived_from[prod.lhs].push_back(&prod);
        }

        first_set_container.Initialize(terminals, nonterminals, productions);
    };

} // namespace lr
