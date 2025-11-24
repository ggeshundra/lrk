#pragma once

#include "grammar.hpp"

namespace lr {

    // DFA for the construction of LRTable
    class LRAutomaton {
        struct State {
            std::unordered_set<Item> kernel_items;
            std::unordered_set<Item> closure_items; // Are saved not to recompute when formatting
                                                    // and constructing LRTable
            std::unordered_map<Symbol, std::size_t> transitions = {};
        };

        const Grammar &grammar;
        std::vector<State> states;
        // Start state is always state 0, accepting state is always state 1

        // Evaluates kernel items of all the GOTO functions for all symbols
        static void FillGotoSets(
            const std::unordered_set<Item> &closure,
            std::unordered_map<
                Symbol,
                std::unordered_set<Item>> &goto_set_by_symbol
        );

        void FillCanonicalItems();

      public:
        friend std::ostream &operator<<(std::ostream &out, const LRAutomaton &automaton);

        const Grammar &GetGrammar() const;

        const std::vector<State> &GetStates() const;

        LRAutomaton(const Grammar &grammar);
    };

} // namespace lr
