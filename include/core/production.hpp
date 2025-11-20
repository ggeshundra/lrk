#pragma once

#include <vector>

#include "symbol.hpp"

namespace lr {

struct Production {
  Symbol lhs;
  std::vector<Symbol> rhs;
  std::size_t index;

  bool operator==(const Production& other) const;

  Production(const Symbol& lhs, const std::vector<Symbol>& rhs,
             std::size_t index);
};

}  // namespace lr

namespace std {

template <>
struct hash<lr::Production> {
  std::size_t operator()(const lr::Production& prod) const noexcept {
    std::size_t hash = std::hash<std::string>()(prod.lhs.name) ^
                       std::hash<std::size_t>()(prod.index);
    for (const lr::Symbol& sym : prod.rhs) {
      hash <<= 1;
      hash ^= std::hash<lr::Symbol>()(sym);
    }
    return hash;
  }
};

}  // namespace std
