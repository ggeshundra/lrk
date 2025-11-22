#pragma once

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
  size_t operator()(const lr::Production& prod) const noexcept {
    size_t h = hash<string>()(prod.lhs.name) ^ hash<size_t>()(prod.index);
    for (const lr::Symbol& sym : prod.rhs) {
      h <<= 1;
      h ^= hash<lr::Symbol>()(sym);
    }
    return h;
  }
};

}  // namespace std
