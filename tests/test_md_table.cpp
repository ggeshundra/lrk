#include "lr_automaton.hpp"
#include "lr_table.hpp"
#include <gtest/gtest.h>

#include <sstream>

using namespace lr;

TEST(LRTests, LRMDTable) {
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
    LRAutomaton automaton{grammar};
    LRTable automaton_table{grammar, automaton};

    std::ostringstream out;
    out << automaton_table;

    std::istringstream in(out.str());
    LRTable md_table{in};

    EXPECT_EQ(automaton.GetStates().size(), 7);
    EXPECT_EQ(md_table.FindActionColumnsAmount(), 13);

    for (std::size_t row = 0; row < 7; ++row) {
        for (std::size_t column = 0; column < 13; ++column) {
            EXPECT_EQ(
                automaton_table.GetActionCell(row, column),
                md_table.GetActionCell(row, column)
            );
        }
    }
    for (std::size_t row = 0; row < 7; ++row) {
        for (std::size_t column = 0; column < 4; ++column) {
            EXPECT_EQ(
                automaton_table.GetGotoCell(row, column),
                md_table.GetGotoCell(row, column)
            );
        }
    }
}
