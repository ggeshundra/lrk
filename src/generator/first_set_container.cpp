#include "first_set_container.hpp"

namespace lr {

    void FirstSetContainer::InitializeBySymbol(
        const std::unordered_set<Symbol> &terminals,
        const std::unordered_set<Symbol> &nonterminals,
        const std::vector<Production> &productions
    ) {
        for (const Symbol &term : terminals) {
            first_set_by_symbol[term].insert({lookahead_size, term});
        }
        for (const Symbol &nonterm : nonterminals) {
            first_set_by_symbol[nonterm] = {};
        }

        bool changed = true;
        while (changed) {
            changed = false;

            for (const Production &prod : productions) {
                std::unordered_set<Lookahead> found_lookaheads = {{lookahead_size}};
                const std::vector<Symbol> &rhs                 = prod.GetRHS();

                for (const Symbol &sym : rhs) {
                    found_lookaheads = LookaheadSetsConcat(
                        found_lookaheads,
                        first_set_by_symbol[sym]
                    );
                }

                for (const Lookahead &lookahead : found_lookaheads) {
                    bool new_key =
                        first_set_by_symbol[prod.GetLHS()].insert(lookahead).second;
                    if (new_key) {
                        changed = true;
                    }
                }
            }
        }
    }

    void FirstSetContainer::InitializeBySuffix(
        const std::vector<Production> &productions
    ) {
        for (const Production &prod : productions) {
            std::unordered_set<Lookahead> propagating_first_set = {{lookahead_size}};
            const std::vector<Symbol> &rhs                      = prod.GetRHS();

            for (int dot_pos = static_cast<int>(rhs.size());
                 dot_pos > -1;
                 --dot_pos) {
                ItemNoLookahead item{&prod, static_cast<std::size_t>(dot_pos)};

                if (item.dot_position < rhs.size()) {
                    propagating_first_set = LookaheadSetsConcat(
                        first_set_by_symbol[rhs[item.dot_position]],
                        propagating_first_set
                    );
                }

                first_set_by_suffix[item] = propagating_first_set;
            }
        }
    }

    void FirstSetContainer::Initialize(
        const std::unordered_set<Symbol> &terminals,
        const std::unordered_set<Symbol> &nonterminals,
        const std::vector<Production> &productions
    ) {
        InitializeBySymbol(terminals, nonterminals, productions);
        InitializeBySuffix(productions);
    }

    const std::unordered_set<Lookahead> &FirstSetContainer::FirstOfSymbol(
        const Symbol &sym
    ) const {
        return first_set_by_symbol.at(sym);
    }

    const std::unordered_set<Lookahead> &FirstSetContainer::FirstOfSuffix(
        const ItemNoLookahead &suffix
    ) const {
        return first_set_by_suffix.at(suffix);
    }

    FirstSetContainer::FirstSetContainer(std::size_t lookahead_size) :
        lookahead_size(lookahead_size) {
    }

} // namespace lr
