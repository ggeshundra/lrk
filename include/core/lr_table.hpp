#pragma once

#include <unordered_map>

#include "item.hpp"

namespace lr {

struct Grammar;

struct LRAutomaton;

struct LRTable {
  enum class ActionType { Shift, Reduce, Accept, Error };

  struct ActionCell {
    ActionType action_type = ActionType::Error;
    std::size_t action_number = 0;

    bool operator==(const ActionCell& other) const;

    bool operator!=(const ActionCell& other) const;
  };

  struct GotoCell {
    std::size_t goto_state = -1;
  };

  std::vector<std::vector<ActionCell>> action_table;
  std::vector<std::vector<GotoCell>> goto_table;
  std::unordered_map<Symbol, std::size_t> terminal_encoding;  // 1-Indexation
  std::unordered_map<std::size_t, Symbol> terminal_decoding;
  std::unordered_map<Symbol, std::size_t> nonterminal_encoding;  // 0-Indexation
  std::unordered_map<std::size_t, Symbol> nonterminal_decoding;
  const std::size_t lookahead_size;

  void UpdateCell(ActionCell& dst, ActionCell src);

  std::size_t GetActionColumn(const Lookahead& lookahead) const;

  Lookahead GetActionLookahead(std::size_t column) const;

  void FillTables(const LRAutomaton& automaton);

  LRTable(const LRAutomaton& automaton);
};

}  // namespace lr
