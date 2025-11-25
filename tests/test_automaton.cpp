#include "lr_automaton.hpp"
#include <gtest/gtest.h>

#include <sstream>

using namespace lr;

TEST(LRTests, LRAutomaton) {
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

    std::string expected = "digraph LRAutomaton {\n"
                           "  node [shape=record]\n"
                           "  0 [label=\"{I0\\n[ S' -\\> • A \\| $ $ ]|[ A -\\> • a B \\| $ $ ]}\"]\n"
                           "  1 [label=\"{I1\\n[ S' -\\> A • \\| $ $ ]|}\"]\n"
                           "  2 [label=\"{I2\\n[ A -\\> a • B \\| $ $ ]|[ B -\\> • b C \\| $ $ ]}\"]\n"
                           "  3 [label=\"{I3\\n[ B -\\> b • C \\| $ $ ]|[ C -\\> • c \\| $ $ ]}\"]\n"
                           "  4 [label=\"{I4\\n[ A -\\> a B • \\| $ $ ]|}\"]\n"
                           "  5 [label=\"{I5\\n[ C -\\> c • \\| $ $ ]|}\"]\n"
                           "  6 [label=\"{I6\\n[ B -\\> b C • \\| $ $ ]|}\"]\n"
                           "  start [shape=none,label=\"\"]\n"
                           "  start -> 0\n"
                           "  accept [shape=none]\n"
                           "  1 -> accept [label=\"$\"]\n"
                           "  0 -> 1 [label=\"A\"]\n"
                           "  0 -> 2 [label=\"a\"]\n"
                           "  2 -> 4 [label=\"B\"]\n"
                           "  2 -> 3 [label=\"b\"]\n"
                           "  3 -> 6 [label=\"C\"]\n"
                           "  3 -> 5 [label=\"c\"]\n"
                           "}\n";

    std::ostringstream out;
    out << automaton;
    std::string actual = out.str();

    EXPECT_EQ(expected, actual);
}
