#include "lr_parser.hpp"
#include <gtest/gtest.h>

#include <sstream>

using namespace lr;

TEST(LRTests, ParseTree) {
    std::vector<Production> productions = {
        Production{
            {"A", false},
            {{"a", true}, {"B", false}},
            1
        },
        Production{
            {"B", false},
            {{"b", true}, {"C", false}},
            2
        },
        Production{
            {"C", false},
            {{"c", true}},
            3
        }
    };

    ParseTree parse_tree;
    parse_tree.PushTerminal({"a"});
    parse_tree.PushTerminal({"b"});
    parse_tree.PushTerminal({"c"});
    parse_tree.ApplyProduction(productions[2]);
    parse_tree.ApplyProduction(productions[1]);
    parse_tree.ApplyProduction(productions[0]);

    std::ostringstream actual;
    actual << parse_tree;

    std::string expected = "digraph ParseTree {\n"
                           "  node [shape=rectangle, style=filled, fillcolor=khaki1]\n"
                           "  0 [label=\"A\"]\n"
                           "  1 [label=\"a\", fillcolor=lightgreen]\n"
                           "  0 -> 1\n"
                           "  2 [label=\"B\"]\n"
                           "  0 -> 2\n"
                           "  3 [label=\"b\", fillcolor=lightgreen]\n"
                           "  2 -> 3\n"
                           "  4 [label=\"C\"]\n"
                           "  2 -> 4\n"
                           "  5 [label=\"c\", fillcolor=lightgreen]\n"
                           "  4 -> 5\n"
                           "  { rank = same; 5; 3; 1; }\n"
                           "}\n";

    EXPECT_EQ(expected, actual.str());
}
