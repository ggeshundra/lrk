#include "parse_tree.hpp"

#include <iostream>
#include <queue>

namespace lr {

    std::ostream &operator<<(std::ostream &out, const ParseTree &parse_tree) {
        std::size_t nodes = 0;
        std::unordered_set<std::size_t> terminal_nodes_idx;

        out << "digraph ParseTree {\n"
               "  node [shape=rectangle, style=filled, fillcolor=khaki1]\n";

        struct QueueObject {
            std::size_t idx;
            ParseTree::Node *node;
        };
        std::queue<QueueObject> process_queue;

        process_queue.push({0, parse_tree.top_level_nodes[0]});

        out << "  " << nodes++ << " [label=\"" << process_queue.front().node->sym << "\"]\n";

        while (!process_queue.empty()) {
            QueueObject curr = process_queue.front();
            process_queue.pop();

            for (ParseTree::Node *child : curr.node->children) {
                process_queue.push({nodes, child});
                out << "  " << nodes++ << " [label=\"" << child->sym << "\"";
                if (child->sym.IsTerminal()) {
                    terminal_nodes_idx.insert(nodes - 1);
                    out << ", fillcolor=lightgreen";
                }
                out << "]\n";
                out << "  " << curr.idx << " -> " << nodes - 1 << "\n";
            }
            if (!curr.node->sym.IsTerminal() && curr.node->children.empty()) {
                out << "  " << nodes++ << " [label=\"ε\", fillcolor=lightcoral]\n";
                out << "  " << curr.idx << " -> " << nodes - 1 << "\n";
                terminal_nodes_idx.insert(nodes - 1);
            }
        }

        out << "  { rank = same; ";
        for (std::size_t idx : terminal_nodes_idx) {
            out << idx << "; ";
        }

        out << "}\n}\n";
        return out;
    }

} // namespace lr
