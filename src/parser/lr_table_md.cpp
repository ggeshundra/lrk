#include <sstream>

#include "lr_table.hpp"

namespace lr {

LRTable::LRTable(std::istream& in, std::size_t lookahead_size)
    : lookahead_size(lookahead_size) {
  enum class ParseStage { Term, Nonterm, Prod, Action, Goto };
  auto deescape = [](std::string name) {
    if (name[0] == '\\') {
      name.erase(name.begin());
    }
    return name;
  };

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
      if (line == "# TERMINALS") {
        curr_stage = ParseStage::Term;
        continue;
      }
      if (line == "# NONTERMINALS") {
        curr_stage = ParseStage::Nonterm;
        continue;
      }
      if (line == "# PRODUCTIONS") {
        curr_stage = ParseStage::Prod;
        continue;
      }
      if (line == "# ACTION") {
        curr_stage = ParseStage::Action;
        action_columns = FindActionColumnsAmount();
        std::getline(in, line), std::getline(in, line);
        continue;
      }
      if (line == "# GOTO") {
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
            part = deescape(part);
            Symbol term = Symbol{part, true};
            std::size_t term_code = terminal_encoding.size() + 1;
            terminal_encoding[term] = term_code;
            terminal_decoding[term_code] = term;
          }
        } break;
        case ParseStage::Nonterm: {
          while (line_stream >> part) {
            part = deescape(part);
            Symbol nonterm = Symbol{part, false};
            std::size_t nonterm_code = nonterminal_encoding.size();
            nonterminal_encoding[nonterm] = nonterm_code;
            nonterminal_decoding[nonterm_code] = nonterm;
          }
        } break;
        case ParseStage::Prod: {
          Production to_add{{}, {}, productions.size()};
          line_stream >> part;
          while (line_stream >> part) {
            part = deescape(part);
            if (to_add.lhs.name.empty()) {
              to_add.lhs = Symbol{part, false};
              line_stream >> part;
            } else {
              bool is_term = terminal_encoding.contains(Symbol{part, true});
              to_add.rhs.push_back(Symbol{part, is_term});
            }
          }
          to_add.rhs.pop_back();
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
              for (u_char c : part) {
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
