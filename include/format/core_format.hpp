#pragma once

#include <iostream>

#include "item.hpp"
#include "symbol.hpp"

namespace lr {

std::ostream& operator<<(std::ostream& out, const Symbol& sym);

std::ostream& operator<<(std::ostream& out, const Lookahead& lookahead);

std::ostream& operator<<(std::ostream& out, const Production& prod);

std::ostream& operator<<(std::ostream& out, const Item& item);

}  // namespace lr
