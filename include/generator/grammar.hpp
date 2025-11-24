#pragma once

#include "first_set_container.hpp"

namespace lr {

    class Grammar {
        std::unordered_set<Symbol> terminals;
        std::unordered_set<Symbol> nonterminals;
        std::unordered_set<Symbol> symbols;
        std::vector<Production> productions; // productions[0] is augmented grammar
        std::unordered_map<Symbol, std::vector<const Production *>> productions_derived_from;
        Symbol start_symbol;
        FirstSetContainer first_set_container;
        std::size_t lookahead_size;

        void AugmentStartSymbol();

      public:
        // Evaluate the CLOSURE function
        std::unordered_set<Item> GetClosure(const std::unordered_set<Item> &kernel_items) const;

        const std::unordered_set<Symbol> &GetTerminals() const;

        const std::unordered_set<Symbol> &GetNonterminals() const;

        const std::vector<Production> &GetProductions() const;

        const FirstSetContainer &GetFirstSetContainer() const;

        std::size_t GetLookaheadSize() const;

        Grammar(
            const std::vector<Production> &prods,
            std::size_t lookahead_size
        );
    };

} // namespace lr
