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

Lookahead::Lookahead() = default;

}  // namespace lr
