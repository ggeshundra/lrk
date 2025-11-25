#include "tokenizer.hpp"
#include <gtest/gtest.h>

#include <sstream>

using namespace lr;

TEST(LRTests, Tokenizer) {
    std::unordered_set<Symbol> terminals = {
        {"id", true}, {"d", true}, {"+", true}
    };

    Tokenizer tokenizer(terminals);

    std::string input = " id + d ++idd  +";

    std::vector<Tokenizer::Token> expected = {
        {{"id", true}, 1},
        {{"+", true}, 1},
        {{"d", true}, 1},
        {{"+", true}, 1},
        {{"+", true}, 0},
        {{"id", true}, 0},
        {{"d", true}, 0},
        {{"+", true}, 2}
    };
    std::vector<Tokenizer::Token> actual = tokenizer.Tokenize(input);

    EXPECT_EQ(expected.size(), actual.size());
    for (std::size_t i = 0; i < expected.size(); ++i) {
        EXPECT_EQ(expected[i].sym, actual[i].sym);
        EXPECT_EQ(expected[i].whitespaces_before, actual[i].whitespaces_before);
    }
}
