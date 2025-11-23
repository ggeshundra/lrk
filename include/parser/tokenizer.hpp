#pragma once

#include <unordered_map>

#include "symbol.hpp"

namespace lr {

// Simple, greedy tokenizer based on trie
struct Tokenizer {
  struct TrieNode {
    std::unordered_map<u_char, TrieNode*> children;
    const Symbol* end_of_symbol = nullptr;

    ~TrieNode();
  };

  struct Token {
    Symbol sym;
    std::size_t whitespaces_before;
  };

  std::unordered_set<Symbol> terminals;
  TrieNode* trie_root;

  std::vector<Token> Tokenize(const std::string& input) const;

  Tokenizer(const std::unordered_set<Symbol>& terminals);

  ~Tokenizer();
};

}  // namespace lr
