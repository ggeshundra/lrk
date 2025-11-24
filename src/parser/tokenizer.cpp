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
        auto throw_specific_exception = [&input]() {
            throw std::invalid_argument{
                "Invalid string \'" +
                input +
                "\' - cannot be greedy tokenized into given terminals"
            };
        };
        std::size_t whitespace_counter = 0;

        auto safe_pushback = [&]() {
            if (curr_node == trie_root) {
                return;
            }
            if (curr_node->end_of_symbol == nullptr) {
                throw_specific_exception();
            }

            result.push_back(
                {*curr_node->end_of_symbol,
                 whitespace_counter}
            );
            whitespace_counter = 0;
            curr_node          = trie_root;
        };

        for (std::uint8_t character : input) {
            if (character == ' ') {
                safe_pushback();
                ++whitespace_counter;
                continue;
            }

            if (!curr_node->children.contains(character)) {
                safe_pushback();
                if (!curr_node->children.contains(character)) {
                    throw_specific_exception(); // None of the terminals begin with character
                }
            }

            curr_node = curr_node->children[character];
        }
        safe_pushback();

        return result;
    }

    Tokenizer::Tokenizer(const std::unordered_set<Symbol> &terminals) :
        trie_root(new TrieNode) {
        for (const Symbol &term : terminals) {
            TrieNode *curr_node = trie_root;

            std::string name = term.GetName();
            for (std::uint8_t character : name) {
                if (!curr_node->children.contains(character)) {
                    curr_node->children[character] = new TrieNode;
                }
                curr_node = curr_node->children[character];
            }

            curr_node->end_of_symbol = &term;
        }
    }

    Tokenizer::~Tokenizer() {
        delete trie_root;
    }

} // namespace lr
