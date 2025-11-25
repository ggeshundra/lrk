#include "grammar.hpp"
#include <gtest/gtest.h>

using namespace lr;

TEST(LRTests, Grammar) {
    std::unordered_set<Symbol> terminals = {
        {"a", true}, {"b", true}, {"c", true}
    };
    std::unordered_set<Symbol> nonterminals = {
        {"S'", false}, {"A", false}, {"B", false}, {"C", false}
    };
    std::vector<Production> productions = {
        Production{
            {"A", true},
            {{"a", true}, {"B", true}},
            0
        },
        Production{
            {"B", true},
            {{"b", true}, {"C", true}},
            0
        },
        Production{
            {"C", true},
            {{"c", true}},
            0
        }
    };
    Grammar grammar{productions, 2};

    Item test_item{
        &grammar.GetProductions()[1],
        1,
        {Lookahead{2, Symbol{"b", true}}}
    };

    std::unordered_set<Item> expected = {
        {test_item},
        Item{
            &grammar.GetProductions()[2],
            0,
            {Lookahead{2, Symbol{"b", true}}}
        }
    };
    std::unordered_set<Item> actual = grammar.GetClosure({test_item});

    EXPECT_EQ(terminals, grammar.GetTerminals());
    EXPECT_EQ(nonterminals, grammar.GetNonterminals());
    EXPECT_EQ(expected, actual);
}
