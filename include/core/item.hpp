#pragma once

#include "lookahead.hpp"
#include "production.hpp"

namespace lr {

    struct Item {
        const Production *production;
        std::size_t dot_position;
        std::unordered_set<Lookahead> lookaheads;

        friend std::ostream &operator<<(std::ostream &out, const Item &item);

        bool operator==(const Item &other) const;
    };

    struct ItemNoLookahead {
        const Production *production;
        std::size_t dot_position;

        bool operator==(const ItemNoLookahead &other) const;
    };

} // namespace lr

namespace std {

    template <>
    struct hash<lr::Item> {
        size_t operator()(const lr::Item &item) const noexcept {
            return hash<const lr::Production *>()(item.production) ^
                   hash<size_t>()(item.dot_position) ^
                   hash<unordered_set<lr::Lookahead>>()(item.lookaheads);
        }
    };

    template <>
    struct hash<lr::ItemNoLookahead> {
        size_t operator()(const lr::ItemNoLookahead &item) const noexcept {
            return hash<const lr::Production *>()(item.production) ^
                   hash<size_t>()(item.dot_position);
        }
    };

    template <>
    struct hash<unordered_set<lr::Item>> {
        size_t operator()(const unordered_set<lr::Item> &items) const noexcept {
            size_t seed = 0;

            for (const lr::Item &item : items) {
                seed ^= hash<lr::Item>()(item);
            }

            return seed;
        }
    };

} // namespace std
