#pragma once

#include <iostream>

#include "lr_table.hpp"

namespace lr {

    std::ostream &operator<<(std::ostream &out, const LRTable &table);

} // namespace lr
