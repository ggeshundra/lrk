#include "first_set_container.hpp"
#include <gtest/gtest.h>

using namespace lr;

TEST(LRTests, FirstSetContainer) {
    std::unordered_set<Symbol> terminals = {
        {"a", true}, {"b", true}, {"c", true}
    };
    std::unordered_set<Symbol> nonterminals = {
        {"A", false}, {"B", false}, {"C", false}
    };
    std::vector<Production> productions = {
        Production{
            {"A", false},
            {{"a", true}, {"B", false}},
            0
        },
        Production{
            {"B", false},
            {{"b", true}, {"C", false}},
            1
        },
        Production{
            {"C", false},
            {},
            2
        }
    };
    FirstSetContainer first{2};
    first.Initialize(terminals, nonterminals, productions);

    std::unordered_set<Lookahead> expected_symbol = {
        Lookahead{
            2, Symbol{"a", true}, Symbol{"b", true}
        }
    };
    std::unordered_set<Lookahead> actual_symbol = first.FirstOfSymbol({"A", false});
    EXPECT_EQ(expected_symbol, actual_symbol);

    std::unordered_set<Lookahead> expected_suffix = {
        Lookahead{
            2
        }
    };
    std::unordered_set<Lookahead> actual_suffix = first.FirstOfSuffix({&productions[1], 1});
    EXPECT_EQ(expected_suffix, actual_suffix);
}
