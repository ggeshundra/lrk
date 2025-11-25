#include "lr_parser.hpp"
#include <gtest/gtest.h>

#include <sstream>

using namespace lr;

TEST(LRTests, LRParser) {
    std::string input_table = "# k = 2\n"
                              "## TERMINALS\n"
                              "c b a \n"
                              "## NONTERMINALS\n"
                              "S' B C A \n"
                              "## PRODUCTIONS\n"
                              "[ S' -\\> A ]\n"
                              "[ A -\\> a B ]\n"
                              "[ B -\\> b C ]\n"
                              "[ C -\\> c ]\n"
                              "## ACTION\n"
                              "| state | $ $ | c $ | b $ | a $ | c c | b c | a c | c b | b b | a b | c a | b a | a a | \n"
                              "|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|:-:|\n"
                              "| 0 |  |  |  |  |  |  |  |  |  | s2 |  |  |  | \n"
                              "| 1 | acc |  |  |  |  |  |  |  |  |  |  |  |  | \n"
                              "| 2 |  |  |  |  |  | s3 |  |  |  |  |  |  |  | \n"
                              "| 3 |  | s5 |  |  |  |  |  |  |  |  |  |  |  | \n"
                              "| 4 | r1 |  |  |  |  |  |  |  |  |  |  |  |  | \n"
                              "| 5 | r3 |  |  |  |  |  |  |  |  |  |  |  |  | \n"
                              "| 6 | r2 |  |  |  |  |  |  |  |  |  |  |  |  | \n"
                              "## GOTO\n"
                              "| state | S' | B | C | A | \n"
                              "|:-:|:-:|:-:|:-:|:-:|\n"
                              "| 0 |  |  |  | 1 | \n"
                              "| 1 |  |  |  |  | \n"
                              "| 2 |  | 4 |  |  | \n"
                              "| 3 |  |  | 6 |  | \n"
                              "| 4 |  |  |  |  | \n"
                              "| 5 |  |  |  |  | \n"
                              "| 6 |  |  |  |  | \n"
                              "\n";

    std::istringstream in(input_table);
    LRTable table{in};

    std::unordered_set<lr::Symbol> terminals = table.GetTerminals();
    Tokenizer tokenizer(terminals);

    std::string input                    = "a bc";
    std::vector<Tokenizer::Token> tokens = tokenizer.Tokenize(input);

    LRParser parser;
    ParseTree parse_tree = parser.Parse(table, tokens);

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
