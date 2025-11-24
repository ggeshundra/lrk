#pragma once

#include "lr_table.hpp"
#include "parse_tree.hpp"
#include "tokenizer.hpp"

namespace lr {

    struct LRParser {
        struct StackObject {
            Symbol sym;
            std::size_t state;
        };

        const LRTable &table;

        ParseTree Parse(const std::vector<Tokenizer::Token> &symbols) const;

        LRParser(const LRTable &table);
    };

} // namespace lr
