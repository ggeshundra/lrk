#pragma once

#include "lr_table.hpp"
#include "parse_tree.hpp"
#include "tokenizer.hpp"

#include <stack>

namespace lr {

    class LRParser {
        struct StackObject {
            Symbol sym;
            std::size_t state = 0;
        };

        mutable std::stack<StackObject> stack;
        mutable std::size_t actual_read_size        = 1;
        mutable std::size_t left_border             = 0;
        mutable std::size_t right_border            = 0;
        mutable std::size_t translation_left_border = 1;
        mutable Lookahead lookahead{1};

        void Prepare(
            const LRTable &table,
            const std::vector<Tokenizer::Token> &symbols
        ) const;

        void ReadAnotherToken(const std::vector<Tokenizer::Token> &symbols) const;

      public:
        ParseTree Parse(
            const LRTable &table,
            const std::vector<Tokenizer::Token> &symbols
        ) const;
    };

} // namespace lr
