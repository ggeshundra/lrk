#pragma once

#include <deque>
#include <string>

namespace lr {

struct Symbol {
  std::string name;
  bool is_terminal = true;
  // bool is_eow = false;  // end_of_word, deprecated

  bool operator==(const Symbol& other) const;

  bool IsEpsilon() const;

  Symbol(const std::string& name, bool is_terminal = true);
};

struct Lookahead {
  std::deque<Symbol> symbols;

  std::size_t Size() const;

  bool operator==(const Lookahead& other) const;

  template <typename Insertable>
  void InsertSymbols(const Insertable& insertable) {
    if constexpr (std::is_same_v<std::decay_t<Insertable>, Symbol>) {
      symbols.push_back(insertable);
    } else {
      for (const auto& sym : insertable) {
        symbols.push_back(sym);
      }
    }
  }

  Lookahead();

  template <typename First, typename... Other>
  Lookahead(const First& first, const Other&... other) {
    InsertSymbols(first);
    (InsertSymbols(other), ...);
  }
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
