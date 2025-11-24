#include "item.hpp"
#include "lr_automaton.hpp"

#include <iostream>

namespace lr {

    std::ostream &operator<<(std::ostream &out, const LRAutomaton &automaton) {
        const auto &states = automaton.GetStates();

        out << "digraph LRAutomaton {\n  node [shape=record]\n";

        for (std::size_t i = 0; i < states.size(); ++i) {
            const auto &state = states[i];

            out << "  " << i << " [label=\"{I" << i << "\\n";

            std::size_t idx = 0;
            for (const Item &item : state.kernel_items) {
                out << item;
                if (++idx != state.kernel_items.size()) {
                    out << "\\n";
                }
            }

            out << "|";

            idx = 0;
            for (const Item &item : state.closure_items) {
                if (state.kernel_items.contains(item)) {
                    continue;
                }
                out << item;
                if (++idx + state.kernel_items.size() != state.closure_items.size()) {
                    out << "\\n";
                }
            }

            out << "}\"]\n";
        }

        out << "  start [shape=none,label=\"\"]\n";
        out << "  start -> 0\n";
        out << "  accept [shape=none]\n";
        out << "  1 -> accept [label=\"$\"]\n";

        for (std::size_t i = 0; i < states.size(); ++i) {
            const auto &state = states[i];

            for (const auto &[label, to] : state.transitions) {
                out << "  " << i << " -> " << to << " [label=\"" << label << "\"]\n";
            }
        }

        out << "}\n";
        return out;
    }

} // namespace lr
