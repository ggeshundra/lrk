#include "item.hpp"

namespace lr {

    bool Item::operator==(const Item &other) const {
        return production == other.production &&
               dot_position == other.dot_position &&
               lookaheads == other.lookaheads;
    }

    bool ItemNoLookahead::operator==(const ItemNoLookahead &other) const {
        return production == other.production &&
               dot_position == other.dot_position;
    }

} // namespace lr
