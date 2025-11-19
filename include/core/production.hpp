#pragma once

#include <vector>

#include "symbol.hpp"

namespace lr {

struct Production {
  Symbol lhs;
  std::vector<Symbol> rhs;
  std::size_t index;

  Production(const Symbol& lhs, const std::vector<Symbol>& rhs,
             std::size_t index);
};

}  // namespace lr
