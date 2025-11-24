#include "parse_tree.hpp"

namespace lr {

    ParseTree::Node::Node(const Symbol &sym) : sym(sym) {
    }

    ParseTree::Node::~Node() {
        for (Node *child : children) {
            delete child;
        }
    }

    void ParseTree::ApplyProduction(const Production &prod) {
        Node *lhs_node = new Node{prod.GetLHS()};

        for (std::size_t i = top_level_nodes.size() - prod.GetRHS().size();
             i < top_level_nodes.size();
             ++i) {
            top_level_nodes[i]->parent = lhs_node;
            lhs_node->children.push_back(top_level_nodes[i]);
        }

        for (std::size_t i = 0; i < prod.GetRHS().size(); ++i) {
            top_level_nodes.pop_back();
        }

        top_level_nodes.push_back(lhs_node);
    }

    void ParseTree::PushTerminal(const Symbol &term) {
        top_level_nodes.push_back(new Node{term});
    }

    ParseTree::~ParseTree() {
        for (Node *node : top_level_nodes) {
            delete node;
        }
    }

} // namespace lr
