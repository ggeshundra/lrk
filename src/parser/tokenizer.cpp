#include "tokenizer.hpp"

#include <stdexcept>

namespace lr {

    Tokenizer::TrieNode::~TrieNode() {
        for (const auto &[_, child] : children) {
            delete child;
        }
    }

    std::vector<Tokenizer::Token> Tokenizer::Tokenize(const std::string &input) const {
        TrieNode *curr_node = trie_root;
        std::vector<Token> result;
        std::invalid_argument exception{
            "Invalid string \'" + input + "\' - cannot be greedy tokenized into given terminals"
        };
        std::size_t whitespace_counter = 0;

        auto safe_pushback = [&]() {
            if (curr_node == trie_root) {
                return;
            }
            if (curr_node->end_of_symbol == nullptr) {
                throw exception;
            }
            result.push_back({*curr_node->end_of_symbol, whitespace_counter});
            whitespace_counter = 0;
            curr_node          = trie_root;
        };
        for (std::uint8_t c : input) {
            if (c == ' ') {
                safe_pushback();
                ++whitespace_counter;
                continue;
            }
            if (!curr_node->children.contains(c)) {
                safe_pushback();
                if (!curr_node->children.contains(c)) {
                    throw exception; // None of the terminals begin with c
                }
            }
            curr_node = curr_node->children[c];
        }
        safe_pushback();
        return result;
    }

    Tokenizer::Tokenizer(const std::unordered_set<Symbol> &terminals) : trie_root(new TrieNode) {
        for (const Symbol &term : terminals) {
            TrieNode *curr_node = trie_root;
            std::string name    = term.GetName();
            for (std::uint8_t c : name) {
                if (!curr_node->children.contains(c)) {
                    curr_node->children[c] = new TrieNode;
                }
                curr_node = curr_node->children[c];
            }
            curr_node->end_of_symbol = &term;
        }
    }

    Tokenizer::~Tokenizer() {
        delete trie_root;
    }

} // namespace lr
