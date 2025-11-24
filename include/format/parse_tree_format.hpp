#pragma once

#include "core_format.hpp"
#include "parse_tree.hpp"

namespace lr {

    std::ostream &operator<<(std::ostream &out, const ParseTree &parse_tree);

} // namespace lr
