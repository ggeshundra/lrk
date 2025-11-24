#include <sstream>

#include "lr_table.hpp"

namespace lr {

    void LRTable::MDFillTerminals(std::istringstream &line_stream) {
        std::string buffer;

        while (line_stream >> buffer) {
            Symbol term{GetNameWithoutEscaping(buffer), true};
            std::size_t terminal_code = terminal_encoding.size() + 1;
            terminal_encoding.insert({term, terminal_code});
            terminal_decoding.insert({terminal_code, term});
        }
    }

    void LRTable::MDFillNonterminals(std::istringstream &line_stream) {
        std::string buffer;

        while (line_stream >> buffer) {
            Symbol nonterm{GetNameWithoutEscaping(buffer), false};
            std::size_t nonterminal_code = nonterminal_encoding.size();
            nonterminal_encoding.insert({nonterm, nonterminal_code});
            nonterminal_decoding.insert({nonterminal_code, nonterm});
        }
    }

    void LRTable::MDFillProduction(std::istringstream &line_stream) {
        std::string buffer;
        Symbol lhs{""};
        std::vector<lr::Symbol> rhs;
        line_stream >> buffer; // [

        while (line_stream >> buffer) {
            Symbol prod_sym{GetNameWithoutEscaping(buffer), true};
            bool is_terminal = terminal_encoding.contains(prod_sym);
            Symbol actual_symbol{prod_sym.GetName(), is_terminal};

            if (lhs.GetName().empty()) {
                lhs = actual_symbol;
                line_stream >> buffer; // ->
            } else {
                rhs.push_back(actual_symbol);
            }
        }

        rhs.pop_back(); // ]
        Production to_add{lhs, rhs, productions.size()};
        productions.push_back(to_add);
    }

    void LRTable::MDFillAction(
        std::istringstream &line_stream,
        std::size_t action_columns
    ) {
        action_table.push_back(std::vector<LRTable::ActionCell>(action_columns));

        std::string buffer;
        line_stream >> buffer >> buffer >> buffer; // | state |

        for (std::size_t curr_column = 0; line_stream >> buffer; ++curr_column) {
            if (buffer == "|") {
                continue;
            }
            if (buffer == "acc") {
                action_table.back()[curr_column].action_type =
                    LRTable::ActionType::Accept;
            } else {
                if (buffer[0] == 's') {
                    action_table.back()[curr_column].action_type =
                        LRTable::ActionType::Shift;
                } else {
                    action_table.back()[curr_column].action_type =
                        LRTable::ActionType::Reduce;
                }

                buffer.erase(buffer.begin()); // Action type
                action_table.back()[curr_column].action_number = std::stoul(buffer);
            }
            line_stream >> buffer;            // |
        }
    }

    void LRTable::MDFillGoto(
        std::istringstream &line_stream,
        std::size_t goto_columns
    ) {
        goto_table.push_back(std::vector<LRTable::GotoCell>(goto_columns));

        std::string buffer;
        line_stream >> buffer >> buffer >> buffer; // | state |

        for (std::size_t curr_column = 0; line_stream >> buffer; ++curr_column) {
            if (buffer == "|") {
                continue;
            }

            goto_table.back()[curr_column].goto_state = std::stoul(buffer);
            line_stream >> buffer; // |
        }
    }

    LRTable::LRTable(std::istream &in) :
        lookahead_size([&in]() {
            std::string line;
            std::getline(in, line);
            std::istringstream line_stream(line);
            std::string buffer;
            line_stream >> buffer >> buffer >> buffer >> buffer; // # k = SIZE
            return std::stoul(buffer);
        }()) {
        enum class ParseStage { Term,
                                Nonterm,
                                Prod,
                                Action,
                                Goto };

        try {
            ParseStage curr_stage = ParseStage::Term;
            std::string line;
            std::size_t action_columns = 0;
            std::size_t goto_columns   = 0;

            while (std::getline(in, line)) {
                if (line.empty()) {
                    continue;
                }
                if (line == "## TERMINALS") {
                    curr_stage = ParseStage::Term;
                    continue;
                }
                if (line == "## NONTERMINALS") {
                    curr_stage = ParseStage::Nonterm;
                    continue;
                }
                if (line == "## PRODUCTIONS") {
                    curr_stage = ParseStage::Prod;
                    continue;
                }
                if (line == "## ACTION") {
                    curr_stage     = ParseStage::Action;
                    action_columns = FindActionColumnsAmount();
                    std::getline(in, line), std::getline(in, line); // header
                    continue;
                }
                if (line == "## GOTO") {
                    curr_stage   = ParseStage::Goto;
                    goto_columns = nonterminal_encoding.size();
                    std::getline(in, line), std::getline(in, line); // header
                    continue;
                }

                std::istringstream line_stream(line);
                switch (curr_stage) {
                case ParseStage::Term: {
                    MDFillTerminals(line_stream);
                } break;
                case ParseStage::Nonterm: {
                    MDFillNonterminals(line_stream);
                } break;
                case ParseStage::Prod: {
                    MDFillProduction(line_stream);
                } break;
                case ParseStage::Action: {
                    MDFillAction(line_stream, action_columns);
                } break;
                case ParseStage::Goto: {
                    MDFillGoto(line_stream, goto_columns);
                } break;
                }
            }
        } catch (...) {
            throw std::invalid_argument(
                "LR Table markdown file was improperly modified"
            );
        }
    }

} // namespace lr
