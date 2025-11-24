#include "lr_automaton.hpp"

namespace lr {

    void LRAutomaton::FillGotoSets(
        const std::unordered_set<Item> &closure,
        std::unordered_map<Symbol, std::unordered_set<Item>> &goto_set_by_symbol
    ) const {
        for (const Item &item : closure) {
            if (item.dot_position >= item.production->GetRHS().size()) {
                continue;
            }
            const Symbol &goto_symbol = item.production->GetRHS()[item.dot_position];
            goto_set_by_symbol[goto_symbol].insert(
                {item.production, item.dot_position + 1, item.lookaheads}
            );
        }
    }

    void LRAutomaton::FillCanonicalItems() {
        Item start_item{&grammar.GetProductions()[0], 0, {{grammar.GetLookaheadSize()}}};
        states.push_back({{start_item}, grammar.GetClosure({start_item})}); // Start state

        std::unordered_map<std::unordered_set<Item>, std::size_t> kernel_item_set_to_state_index;
        kernel_item_set_to_state_index[{start_item}] = 0;

        for (std::size_t i = 0; i < states.size(); ++i) {
            std::unordered_map<Symbol, std::unordered_set<Item>> goto_set_by_symbol;
            FillGotoSets(states[i].closure_items, goto_set_by_symbol);

            if (i == 0) {
                const std::unordered_set<Item> &accept_state_items =
                    goto_set_by_symbol[start_item.production->GetRHS()[0]];
                State accept_state{accept_state_items, grammar.GetClosure(accept_state_items)};
                kernel_item_set_to_state_index[accept_state_items] = 1;
                states.push_back(accept_state);
            } // So that the accepting state is guaranteed to be id 1

            for (const auto &[sym, goto_set] : goto_set_by_symbol) {
                if (!kernel_item_set_to_state_index.contains(goto_set)) {
                    kernel_item_set_to_state_index[goto_set] = states.size();
                    states.push_back({goto_set, grammar.GetClosure(goto_set)});
                }
                states[i].transitions[sym] = kernel_item_set_to_state_index[goto_set];
            }
        }
    }

    const Grammar &LRAutomaton::GetGrammar() const {
        return grammar;
    }
    const std::vector<LRAutomaton::State> &LRAutomaton::GetStates() const {
        return states;
    }

    LRAutomaton::LRAutomaton(const Grammar &grammar) : grammar(grammar) {
        FillCanonicalItems();
    }

} // namespace lr
