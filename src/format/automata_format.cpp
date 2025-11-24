#include "automata_format.hpp"

namespace lr {

    std::ostream &operator<<(std::ostream &out, const LRAutomaton &automaton) {
        out << "digraph LRAutomaton {\n  node [shape=record]\n";
        for (std::size_t i = 0; i < automaton.states.size(); ++i) {
            const LRAutomaton::State &state = automaton.states[i];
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
                if (++idx != state.closure_items.size() - state.kernel_items.size()) {
                    out << "\\n";
                }
            }
            out << "}\"]\n";
        }

        out << "  start [shape=none,label=\"\"]\n";
        out << "  start -> 0\n";
        out << "  accept [shape=none]\n";
        out << "  1 -> accept [label=\"$\"]\n";
        for (std::size_t i = 0; i < automaton.states.size(); ++i) {
            const LRAutomaton::State &state = automaton.states[i];
            for (const auto &[label, to] : state.transitions) {
                out << "  " << i << " -> " << to << " [label=\"" << label << "\"]\n";
            }
        }
        out << "}\n";
        return out;
    }

} // namespace lr
