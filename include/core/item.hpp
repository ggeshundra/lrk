#pragma once

#include "production.hpp"

namespace lr {

struct Item {
  Production* production;
  std::size_t dot_position;
};

}  // namespace lr
