#include "symbol.hpp"

namespace lr {

bool Symbol::operator==(const Symbol& other) const {
  return name == other.name && is_terminal == other.is_terminal;
}

bool Symbol::IsEpsilon() const { return epsilon_characters.contains(name); }

std::string Symbol::GetNameWithEscaping() const {
  std::string result;
  for (u_char c : name) {  // Safe, since ASCII bytes are < 128,
                           // multibyte chars are > 127
    if (escaping_characters.contains(c)) {
      result += '\\';
    }
    result += c;
  }
  return result;
}

std::string Symbol::GetNameWithoutEscaping() const {
  std::string result;
  for (u_char c : name) {  // Safe, since ASCII bytes are < 128,
                           // multibyte chars are > 127
    if (escaping_characters.contains(c) && !result.empty() &&
        result.back() == '\\') {
      result.pop_back();
    }
    result += c;
  }
  return result;
}

std::size_t Symbol::GetUTF8StringLength() const {
  std::size_t length = 0;
  for (u_char c : name) {
    if ((c & 0xc0) != 0x80) {
      ++length;
    }
  }
  return length;
}

Symbol::Symbol(const std::string& name, bool is_terminal)
    : name(name), is_terminal(is_terminal) {}

std::size_t Lookahead::Size() const { return symbols.size(); }

bool Lookahead::operator==(const Lookahead& other) const {
  return symbols == other.symbols && lookahead_size == other.lookahead_size;
}

Lookahead::Lookahead(std::size_t lookahead_size)
    : lookahead_size(lookahead_size) {}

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
