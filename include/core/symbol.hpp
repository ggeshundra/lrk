#pragma once

#include <deque>
#include <string>
#include <unordered_set>
#include <vector>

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
  const std::size_t lookahead_size;

  std::size_t Size() const;

  bool operator==(const Lookahead& other) const;

  template <typename Iterable>
  void InsertSymbols(const Iterable& iterable) {
    if constexpr (std::is_same_v<std::decay_t<Iterable>, Symbol>) {
      if (Size() >= lookahead_size) {
        return;
      }
      symbols.push_back(iterable);
    } else {
      for (const auto& sym : iterable) {
        if (Size() >= lookahead_size) {
          return;
        }
        symbols.push_back(sym);
      }
    }
  }

  Lookahead(std::size_t lookahead_size);

  template <typename... Iterables>
    requires((!std::is_same_v<std::decay_t<Iterables>, Lookahead>) && ...)
  Lookahead(std::size_t lookahead_size, const Iterables&... other)
      : lookahead_size(lookahead_size) {
    (InsertSymbols(other), ...);
  }
};

// Concatenate two sets of lookahead symbol sequences, ensuring that the
// concatenated sequences do not exceed the lookahead size.
std::unordered_set<Lookahead> LookaheadSetsConcat(
    const std::unordered_set<Lookahead>& first,
    const std::unordered_set<Lookahead>& second);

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
struct hash<std::vector<lr::Symbol>> {
  std::size_t operator()(
      const std::vector<lr::Symbol>& symbols) const noexcept {
    std::size_t hash = 0;
    for (const lr::Symbol& sym : symbols) {
      hash <<= 1;
      hash ^= std::hash<lr::Symbol>()(sym);
    }
    return hash;
  }
};

template <>
struct hash<lr::Lookahead> {
  std::size_t operator()(const lr::Lookahead& lookahead) const noexcept {
    std::size_t hash = std::hash<std::size_t>()(lookahead.lookahead_size);
    for (const lr::Symbol& sym : lookahead.symbols) {
      hash <<= 1;
      hash ^= std::hash<lr::Symbol>()(sym);
    }
    return hash;
  }
};

}  // namespace std
