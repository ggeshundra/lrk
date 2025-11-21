#pragma once

#include <unordered_set>

#include "production.hpp"
#include "symbol.hpp"

namespace lr {

struct Item {
  const Production* production;
  std::size_t dot_position;
  std::unordered_set<Lookahead> lookaheads;

  bool operator==(const Item& other) const;
};

struct ItemNoLookahead {
  const Production* production;
  std::size_t dot_position;

  bool operator==(const ItemNoLookahead& other) const;
};

}  // namespace lr

namespace std {

template <>
struct hash<lr::Item> {
  std::size_t operator()(const lr::Item& item) const noexcept {
    std::size_t hash = std::hash<const lr::Production*>()(item.production) ^
                       std::hash<std::size_t>()(item.dot_position);
    for (const lr::Lookahead& lookahead : item.lookaheads) {
      hash ^= std::hash<lr::Lookahead>()(lookahead);
    }
    return hash;
  }
};

template <>
struct hash<lr::ItemNoLookahead> {
  std::size_t operator()(const lr::ItemNoLookahead& item) const noexcept {
    return std::hash<const lr::Production*>()(item.production) ^
           std::hash<std::size_t>()(item.dot_position);
  }
};

template <>
struct hash<std::unordered_set<lr::Item>> {
  std::size_t operator()(
      const std::unordered_set<lr::Item>& items) const noexcept {
    std::size_t hash = 0;
    for (const lr::Item& item : items) {
      hash ^= std::hash<lr::Item>()(item);
    }
    return hash;
  }
};

}  // namespace std
