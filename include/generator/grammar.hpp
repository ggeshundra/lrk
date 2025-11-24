#pragma once

#include "first_set_container.hpp"

namespace lr {

    struct Grammar {
        std::unordered_set<Symbol> terminals;
        std::unordered_set<Symbol> nonterminals;
        std::unordered_set<Symbol> symbols;
        std::vector<Production> productions; // productions[0] is augmented grammar
        std::unordered_map<Symbol, std::vector<const Production *>>
            productions_derived_from;
        Symbol start_symbol;
        FirstSetContainer first;
        const std::size_t lookahead_size;

        // Evaluate the CLOSURE function
        std::unordered_set<Item> GetClosure(
            const std::unordered_set<Item> &kernel_items
        ) const;

        void AugmentStartSymbol();

        Grammar(const std::vector<Production> &prods, std::size_t lookahead_size);
    };

} // namespace lr
