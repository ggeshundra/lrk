#pragma once

#include "production.hpp"

namespace lr {

    class ParseTree {
        struct Node {
            Symbol sym;
            Node *parent = nullptr;
            std::vector<Node *> children;

            Node(const Symbol &sym);

            Node(const Node &other) = delete;

            Node(Node &&other) = default;

            Node &operator=(const Node &other) = delete;

            Node &operator=(Node &&other) = default;

            ~Node();
        };

        std::vector<Node *> top_level_nodes;

      public:
        // Applies a production to the rightmost top level nodes. The sequence of
        // applied productions is expected to be a correct rightmost derivation
        void ApplyProduction(const Production &prod);

        // Adds a terminal as a rightmost leaf node in the sequence of current top
        // level nodes. Expected to be a part of a correct rightmost derivation
        void PushTerminal(const Symbol &term);

        friend std::ostream &operator<<(std::ostream &out, const ParseTree &parse_tree);

        ParseTree() = default;

        ParseTree(const ParseTree &other) = delete;

        ParseTree(ParseTree &&other) = default;

        ParseTree &operator=(const ParseTree &) = delete;

        ParseTree &operator=(ParseTree &&) = default;

        ~ParseTree();
    };

} // namespace lr
