#include "lr_automaton.hpp"
#include "lr_table.hpp"
#include <gtest/gtest.h>

using namespace lr;

TEST(LRTests, LRAutomatonTable) {
    std::unordered_map<Symbol, std::size_t> terminals = {
        {{"a", true}, 3},
        {{"b", true}, 2},
        {{"c", true}, 1}
    };
    std::unordered_map<Symbol, std::size_t> nonterminals = {
        {{"S'", false}, 0},
        {{"A", false}, 3},
        {{"B", false}, 1},
        {{"C", false}, 2}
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
    LRAutomaton automaton{grammar};
    LRTable table{grammar, automaton};

    for (const auto &[term, code] : terminals) {
        EXPECT_EQ(code, table.GetActionColumn(Lookahead{1, term}));
    }

    std::vector<std::vector<LRTable::ActionCell>> expected_action =
        {{{}, {}, {}, {}, {}, {}, {}, {}, {}, {LRTable::ActionType::Shift, 2}},
         {{LRTable::ActionType::Accept}},
         {{}, {}, {}, {}, {}, {LRTable::ActionType::Shift, 3}},
         {{}, {LRTable::ActionType::Shift, 5}},
         {{LRTable::ActionType::Reduce, 1}},
         {{LRTable::ActionType::Reduce, 3}},
         {{LRTable::ActionType::Reduce, 2}}};

    for (std::size_t row = 0; row < expected_action.size(); ++row) {
        for (std::size_t column = 0; column < expected_action[row].size(); ++column) {
            EXPECT_EQ(expected_action[row][column], table.GetActionCell(row, column));
        }
    }

    for (const auto &[nonterm, code] : nonterminals) {
        EXPECT_EQ(code, table.GetGotoColumn(nonterm));
    }

    std::vector<std::vector<LRTable::GotoCell>> expected_goto =
        {{{}, {}, {}, {1}},
         {{}},
         {{}, {4}},
         {{}, {}, {6}}};

    for (std::size_t row = 0; row < expected_goto.size(); ++row) {
        for (std::size_t column = 0; column < expected_goto[row].size(); ++column) {
            EXPECT_EQ(expected_goto[row][column], table.GetGotoCell(row, column));
        }
    }
}
