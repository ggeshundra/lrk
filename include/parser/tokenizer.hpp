#pragma once

#include <unordered_map>

#include "symbol.hpp"

namespace lr {

    // Simple, greedy tokenizer based on trie
    class Tokenizer {
        struct TrieNode {
            std::unordered_map<std::uint8_t, TrieNode *> children;
            const Symbol *end_of_symbol = nullptr;

            TrieNode() = default;

            TrieNode(const TrieNode &other) = delete;

            TrieNode(TrieNode &&other) = default;

            TrieNode &operator=(const TrieNode &other) = delete;

            TrieNode &operator=(TrieNode &&other) = default;

            ~TrieNode();
        };

        TrieNode *trie_root;

      public:
        struct Token {
            Symbol sym;
            std::size_t whitespaces_before = 0;
        };

        std::vector<Token> Tokenize(const std::string &input) const;

        Tokenizer(const std::unordered_set<Symbol> &terminals);

        Tokenizer(const Tokenizer &other) = delete;

        Tokenizer(Tokenizer &&other) = default;

        Tokenizer &operator=(const Tokenizer &other) = delete;

        Tokenizer &operator=(Tokenizer &&other) = default;

        ~Tokenizer();
    };

} // namespace lr
