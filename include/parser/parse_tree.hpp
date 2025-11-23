#pragma once

#include "production.hpp"

namespace lr {

struct ParseTree {
  struct Node {
    Symbol sym;
    Node* parent = nullptr;
    std::vector<Node*> children = {};

    ~Node();
  };

  std::vector<Node*> top_level_nodes;

  // Applies a production to the rightmost top level nodes. The sequence of
  // applied productions is expected to be a correct right derivation
  void ApplyProduction(const Production& prod);

  // Adds a terminal as a leaf node in the sequence of current top level nodes.
  void PushTerminal(const Symbol& term);

  ~ParseTree();
};

}  // namespace lr
