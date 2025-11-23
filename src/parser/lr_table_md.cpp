#include <sstream>

#include "lr_table.hpp"

namespace lr {

LRTable::LRTable(std::istream& in)
    : lookahead_size([&in]() {
        std::string line;
        std::getline(in, line);
        std::istringstream line_stream(line);
        std::string buffer;
        line_stream >> buffer >> buffer >> buffer >> buffer;
        return std::stoul(buffer);
      }()) {
  enum class ParseStage { Term, Nonterm, Prod, Action, Goto };

  try {
    ParseStage curr_stage;
    std::string line;
    std::size_t action_columns = 0;
    std::size_t goto_columns = 0;
    int curr_row = -1;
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
        curr_stage = ParseStage::Action;
        action_columns = FindActionColumnsAmount();
        std::getline(in, line), std::getline(in, line);
        continue;
      }
      if (line == "## GOTO") {
        curr_stage = ParseStage::Goto;
        goto_columns = nonterminal_encoding.size();
        std::getline(in, line), std::getline(in, line);
        curr_row = -1;
        continue;
      }
      if (curr_stage == ParseStage::Action || curr_stage == ParseStage::Goto) {
        ++curr_row;
      }
      std::istringstream line_stream(line);
      std::string part;
      switch (curr_stage) {
        case ParseStage::Term: {
          while (line_stream >> part) {
            Symbol term{part, true};
            term.name = term.GetNameWithoutEscaping();
            std::size_t terminal_code = terminal_encoding.size() + 1;
            terminal_encoding.insert({term, terminal_code});
            terminal_decoding.insert({terminal_code, term});
          }
        } break;
        case ParseStage::Nonterm: {
          while (line_stream >> part) {
            Symbol nonterm{part, false};
            nonterm.name = nonterm.GetNameWithoutEscaping();
            std::size_t nonterminal_code = nonterminal_encoding.size();
            nonterminal_encoding.insert({nonterm, nonterminal_code});
            nonterminal_decoding.insert({nonterminal_code, nonterm});
          }
        } break;
        case ParseStage::Prod: {
          Symbol lhs{"placeholder"};
          std::vector<lr::Symbol> rhs;
          line_stream >> part;
          while (line_stream >> part) {
            Symbol prod_sym{part, true};
            prod_sym.name = prod_sym.GetNameWithoutEscaping();
            prod_sym.is_terminal = terminal_encoding.contains(prod_sym);
            if (lhs.name == "placeholder") {
              lhs = prod_sym;
              line_stream >> part;
            } else {
              rhs.push_back(prod_sym);
            }
          }
          rhs.pop_back();
          Production to_add{lhs, rhs, productions.size()};
          productions.push_back(to_add);
        } break;
        case ParseStage::Action: {
          action_table.push_back(
              std::vector<LRTable::ActionCell>(action_columns));
          line_stream >> part >> part >> part;
          for (std::size_t curr_column = 0; line_stream >> part;
               ++curr_column) {
            if (part == "|") {
              continue;
            }
            if (part == "acc") {
              action_table[curr_row][curr_column].action_type =
                  LRTable::ActionType::Accept;
            } else {
              if (part[0] == 's') {
                action_table[curr_row][curr_column].action_type =
                    LRTable::ActionType::Shift;
              } else {
                action_table[curr_row][curr_column].action_type =
                    LRTable::ActionType::Reduce;
              }
              std::string action_number_string;
              for (std::uint8_t c : part) {
                if (!isdigit(c)) {
                  continue;
                }
                action_number_string += c;
              }
              action_table[curr_row][curr_column].action_number =
                  std::stoul(action_number_string);
            }
            line_stream >> part;
          }
        } break;
        case ParseStage::Goto: {
          goto_table.push_back(std::vector<LRTable::GotoCell>(goto_columns));
          line_stream >> part >> part >> part;
          for (std::size_t curr_column = 0; line_stream >> part;
               ++curr_column) {
            if (part == "|") {
              continue;
            }
            goto_table[curr_row][curr_column].goto_state = std::stoul(part);
            line_stream >> part;
          }
        } break;
      }
    }
  } catch (...) {
    throw std::invalid_argument(
        "LR Table markdown file was improperly modified");
  }
}

}  // namespace lr
