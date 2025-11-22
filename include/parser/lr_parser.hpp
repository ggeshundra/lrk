#pragma once

#include "lr_table.hpp"
#include "parse_tree.hpp"

namespace lr {

struct LRParser {
  struct StackObject {
    std::size_t state;
    Symbol sym;
  };

  const LRTable& table;

  ParseTree Parse(const std::vector<Symbol>& symbols) const;

  LRParser(const LRTable& table);
};

}  // namespace lr
