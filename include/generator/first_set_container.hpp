#pragma once

#include <unordered_map>

#include "item.hpp"

namespace lr {

    // Structure used to evaluate FIRST function of individual grammar Symbols and
    // suffixes of Productions, represented as ItemNoLookahead instances. Is an
    // integral part of Grammar
    struct FirstSetContainer {
        std::unordered_map<Symbol, std::unordered_set<Lookahead>>
            first_set_by_symbol; // each Lookahead is at most lookahead_size
        std::unordered_map<ItemNoLookahead, std::unordered_set<Lookahead>>
            first_set_by_suffix; // each Lookahead is at most lookahead_size
        const std::size_t lookahead_size;

        void InitializeBySymbol(
            const std::unordered_set<Symbol> &terminals,
            const std::unordered_set<Symbol> &nonterminals,
            const std::vector<Production> &productions
        );

        void InitializeBySuffix(const std::vector<Production> &productions);

        void Initialize(
            const std::unordered_set<Symbol> &terminals,
            const std::unordered_set<Symbol> &nonterminals,
            const std::vector<Production> &productions
        );

        FirstSetContainer(std::size_t lookahead_size);
    };

} // namespace lr
