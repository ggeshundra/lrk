#pragma once

#include "lr_table.hpp"
#include "parse_tree.hpp"
#include "tokenizer.hpp"

namespace lr {

    class LRParser {
        struct StackObject {
            Symbol sym;
            std::size_t state = 0;
        };

        const LRTable &table;

      public:
        ParseTree Parse(const std::vector<Tokenizer::Token> &symbols) const;

        LRParser(const LRTable &table);
    };

} // namespace lr
