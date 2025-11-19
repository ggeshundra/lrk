#pragma once

#include <string>
#include <vector>

namespace lr {

struct Symbol {
  std::string name;
  bool is_terminal = true;
  bool is_eow = false;  // end_of_word

  bool operator==(const Symbol& other) const;

  bool IsEpsilon() const;

  Symbol(const std::string& name, bool is_terminal = true);
};

struct Lookahead {
  std::vector<Symbol> symbols;

  std::size_t Size() const;

  bool operator==(const Lookahead& other) const;
};

}  // namespace lr

namespace std {

template <>
struct hash<lr::Symbol> {
  std::size_t operator()(const lr::Symbol& sym) const noexcept {
    return std::hash<std::string>()(sym.name) ^
           std::hash<bool>()(sym.is_terminal);
  }
};

template <>
struct hash<lr::Lookahead> {
  std::size_t operator()(const lr::Lookahead& lookahead) const noexcept {
    std::size_t hash = 0;
    for (const lr::Symbol& sym : lookahead.symbols) {
      hash <<= 1;
      hash ^= std::hash<lr::Symbol>()(sym);
    }
    return hash;
  }
};

}  // namespace std
