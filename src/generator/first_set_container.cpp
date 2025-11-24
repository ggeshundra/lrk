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
                for (const Symbol &sym : prod.rhs) {
                    found_lookaheads =
                        LookaheadSetsConcat(found_lookaheads, first_set_by_symbol[sym]);
                }
                for (const Lookahead &lookahead : found_lookaheads) {
                    if (first_set_by_symbol[prod.lhs].insert(lookahead).second) {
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
            for (int dot_position = static_cast<int>(prod.rhs.size());
                 dot_position > -1;
                 --dot_position) {
                ItemNoLookahead item{&prod, static_cast<std::size_t>(dot_position)};
                if (item.dot_position < prod.rhs.size()) {
                    propagating_first_set = LookaheadSetsConcat(
                        first_set_by_symbol[prod.rhs[item.dot_position]],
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

    FirstSetContainer::FirstSetContainer(std::size_t lookahead_size) :
        lookahead_size(lookahead_size) {
    }

} // namespace lr
