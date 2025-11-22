#include "tokenizer.hpp"

#include <stdexcept>

namespace lr {

Tokenizer::TrieNode::~TrieNode() {
  for (const auto& [_, child] : children) {
    delete child;
  }
}

std::vector<Symbol> Tokenizer::Tokenize(const std::string& input) const {
  TrieNode* curr_node = trie_root;
  std::vector<Symbol> result;
  auto safe_pushback = [&]() {
    if (curr_node == trie_root) {
      return;
    }
    if (curr_node->end_of_symbol == nullptr) {
      throw std::invalid_argument{
          "Invalid string \'" + input +
          "\' - cannot be greedy tokenized into given terminals"};
    }
    result.push_back(*curr_node->end_of_symbol);
    curr_node = trie_root;
  };
  for (u_char c : input) {
    if (c == ' ' || !curr_node->children.contains(c)) {
      safe_pushback();
    }
    if (c != ' ' && curr_node->children.contains(c)) {
      curr_node = curr_node->children[c];
      continue;
    }
  }
  safe_pushback();
  return result;
}

Tokenizer::Tokenizer(const std::unordered_set<Symbol>& terminals)
    : terminals(terminals), trie_root(new TrieNode) {
  for (const Symbol& term : terminals) {
    TrieNode* curr_node = trie_root;
    for (u_char c : term.name) {
      if (!curr_node->children.contains(c)) {
        curr_node->children[c] = new TrieNode;
      }
      curr_node = curr_node->children[c];
    }
    curr_node->end_of_symbol = &term;
  }
}

Tokenizer::~Tokenizer() { delete trie_root; }

}  // namespace lr
