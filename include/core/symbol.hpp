#pragma once

#include <deque>
#include <string>
#include <unordered_set>
#include <vector>

namespace lr {

struct Symbol {
  std::string name;
  bool is_terminal = true;

  inline static const std::unordered_set<u_char> escaping_characters{
      '\\', '\"', '|', '{', '}', '[', ']', '<', '>'};
  inline static const std::unordered_set<std::string> epsilon_characters{
      "ε", "ɛ", "ϵ", "ⲉ", "𝛆", "𝛜", "𝜀", "𝜖", "𝜺", "𝝐", "𝝴", "𝞊", "𝞮", "𝟄"};

  bool operator==(const Symbol& other) const;

  bool IsEpsilon() const;

  // Get an escaped name of the Symbol for safe output in md and dot formats
  std::string GetNameWithEscaping() const;

  // Get a deescaped name of the Symbol for safe input from md format
  std::string GetNameWithoutEscaping() const;

  // Returns an amount of UTF-8 code points in the name
  std::size_t GetUTF8StringLength() const;

  Symbol(const std::string& name = "", bool is_terminal = true);
};

// A wrapper class for a string of symbols. Is a proper lookahead_size
// lookahead sequence, if all the inserted symbols are terminals. If
// nonterminals are inserted, then the struct may only be used in passing to
// GetFirstSet() function in Grammar class
struct Lookahead {
  std::deque<Symbol> symbols;
  const std::size_t lookahead_size;
  bool only_terminals = true;

  std::size_t Size() const;

  bool operator==(const Lookahead& other) const;

  template <typename Iterable>
  void InsertSymbols(const Iterable& iterable) {
    if constexpr (std::is_same_v<std::decay_t<Iterable>, Symbol>) {
      if (only_terminals && Size() >= lookahead_size) {
        return;
      }
      if (!iterable.is_terminal) {
        only_terminals = false;
      }
      symbols.push_back(iterable);
    } else {
      for (const Symbol& sym : iterable) {
        if (only_terminals && Size() >= lookahead_size) {
          return;
        }
        if (!sym.is_terminal) {
          only_terminals = false;
        }
        symbols.push_back(sym);
      }
    }
  }

  Lookahead(std::size_t lookahead_size);

  template <typename... Iterables>
  Lookahead(std::size_t lookahead_size, const Iterables&... other)
      : lookahead_size(lookahead_size) {
    (InsertSymbols(other), ...);
  }
};

// Concatenate two sets of lookahead symbol sequences, ensuring that the
// concatenated sequences do not exceed the lookahead size. Lookahead size is
// retrieved from the first set of Lookaheads
std::unordered_set<Lookahead> LookaheadSetsConcat(
    const std::unordered_set<Lookahead>& first,
    const std::unordered_set<Lookahead>& second);

}  // namespace lr

namespace std {
template <>
struct hash<lr::Symbol> {
  size_t operator()(const lr::Symbol& sym) const noexcept {
    return hash<string>()(sym.name) ^ hash<bool>()(sym.is_terminal);
  }
};

template <>
struct hash<vector<lr::Symbol>> {
  size_t operator()(const vector<lr::Symbol>& symbols) const noexcept {
    size_t h = 0;
    for (const lr::Symbol& sym : symbols) {
      h <<= 1;
      h ^= hash<lr::Symbol>()(sym);
    }
    return h;
  }
};

template <>
struct hash<lr::Lookahead> {
  size_t operator()(const lr::Lookahead& lookahead) const noexcept {
    size_t h = hash<size_t>()(lookahead.lookahead_size);
    for (const lr::Symbol& sym : lookahead.symbols) {
      h <<= 1;
      h ^= hash<lr::Symbol>()(sym);
    }
    return h;
  }
};

template <>
struct hash<unordered_set<lr::Lookahead>> {
  size_t operator()(
      const unordered_set<lr::Lookahead>& lookaheads) const noexcept {
    size_t h = 0;
    for (const lr::Lookahead& lookahead : lookaheads) {
      h ^= hash<lr::Lookahead>()(lookahead);
    }
    return h;
  }
};

}  // namespace std
