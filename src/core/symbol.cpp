#include "symbol.hpp"

namespace lr {

bool Symbol::operator==(const Symbol& other) const {
  return name == other.name && is_terminal == other.is_terminal;
}

bool Symbol::IsEpsilon() const { return name == "ε" || name == "ϵ"; }

Symbol::Symbol(const std::string& name, bool is_terminal)
    : name(name), is_terminal(is_terminal) {}

std::size_t Lookahead::Size() const { return symbols.size(); }

bool Lookahead::operator==(const Lookahead& other) const {
  return symbols == other.symbols;
}

Lookahead::Lookahead(std::size_t lookahead_size)
    : lookahead_size(lookahead_size) {}

Lookahead::Lookahead(const Lookahead& other) = default;

// Concatenate two sets of lookahead symbol sequences, ensuring that the
// concatenated sequences do not exceed the lookahead size.
std::unordered_set<Lookahead> LookaheadSetsConcat(
    const std::unordered_set<Lookahead>& first,
    const std::unordered_set<Lookahead>& second) {
  std::unordered_set<Lookahead> result;
  for (const Lookahead& first_part : first) {
    std::size_t lookahead_size = first_part.lookahead_size;
    // Simple case is processed here
    if (first_part.Size() == lookahead_size) {
      result.insert(first_part);
      continue;
    }
    for (const Lookahead& second_part : second) {
      Lookahead concatenated(lookahead_size, first_part.symbols,
                             second_part.symbols);
      result.insert(concatenated);
    }
  }
  return result;
}

}  // namespace lr
