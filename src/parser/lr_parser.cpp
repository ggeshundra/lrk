#include "lr_parser.hpp"

#include <algorithm>
#include <sstream>
#include <stack>

namespace lr {

    ParseTree LRParser::Parse(const std::vector<Tokenizer::Token> &symbols) const {
        std::stack<StackObject> stack;
        stack.push({Symbol{"placeholder"}, 0});

        std::size_t actual_read_size        = std::max(1UL, table.lookahead_size);
        std::size_t left_border             = 0;
        std::size_t right_border            = 0;
        std::size_t translation_left_border = 1;

        if (!symbols.empty()) {
            translation_left_border += symbols[0].whitespaces_before;
        }

        Lookahead lookahead{actual_read_size};
        for (; right_border < symbols.size() &&
               right_border < actual_read_size;
             ++right_border) {
            lookahead.GetSymbols().push_back(symbols[right_border].sym);
        }

        ParseTree parse_tree;
        bool should_read = false;

        while (true) {
            if (should_read) {
                if (right_border < symbols.size()) {
                    lookahead.GetSymbols().push_back(symbols[right_border].sym);
                }
                if (lookahead.GetSymbols().empty()) {
                    throw std::runtime_error{
                        "Parse error - missing tokens at the end of the line"
                    };
                }

                translation_left_border += symbols[left_border].sym.GetUTF8StringLength();
                lookahead.GetSymbols().pop_front();

                ++left_border;
                ++right_border;

                if (left_border < symbols.size()) {
                    translation_left_border += symbols[left_border].whitespaces_before;
                }
            }

            std::size_t action_column              = table.GetActionColumn(lookahead);
            std::size_t curr_state                 = stack.top().state;
            const LRTable::ActionCell &action_cell = table.action_table[curr_state][action_column];

            switch (action_cell.action_type) {
            case LRTable::ActionType::Accept: {
                return parse_tree;
            }
            case LRTable::ActionType::Error: {
                std::ostringstream osstream;
                osstream << lookahead;

                std::string exception_string{
                    "Parse error at position " +
                    std::to_string(translation_left_border) +
                    " - can't parse tokens \'" +
                    osstream.str() +
                    "\'"
                };
                throw std::runtime_error(exception_string);
            }
            case LRTable::ActionType::Reduce: {
                std::size_t prod_idx   = action_cell.action_number;
                const Production &prod = table.productions[prod_idx];

                for (std::size_t i = 0; i < prod.GetRHS().size(); ++i) {
                    stack.pop();
                }

                curr_state                         = stack.top().state;
                std::size_t goto_column            = table.nonterminal_encoding.at(prod.GetLHS());
                const LRTable::GotoCell &goto_cell = table.goto_table[curr_state][goto_column];

                stack.push({prod.GetLHS(), goto_cell.goto_state});
                parse_tree.ApplyProduction(prod);

                should_read = false;
            } break;
            case LRTable::ActionType::Shift: {
                if (lookahead.GetSymbols().empty()) {
                    throw std::runtime_error{
                        "Parse error - missing tokens at the end of the line"
                    };
                }

                std::size_t shift_state      = action_cell.action_number;
                const Symbol &reading_symbol = lookahead.GetSymbols().front();

                stack.push({reading_symbol, shift_state});
                parse_tree.PushTerminal(reading_symbol);

                should_read = true;
            }
            }
        }
        return parse_tree; // doesn't reach here
    }

    LRParser::LRParser(const LRTable &table) : table(table) {
    }

} // namespace lr
