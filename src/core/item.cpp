#include "item.hpp"

#include <queue>

namespace lr {

bool Item::operator==(const Item& other) const {
  return production == other.production && dot_position == other.dot_position &&
         lookaheads == other.lookaheads;
}

}  // namespace lr
