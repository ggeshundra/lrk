#pragma once

#include "core_format.hpp"
#include "lr_automaton.hpp"

namespace lr {

    std::ostream &operator<<(std::ostream &out, const LRAutomaton &automaton);

} // namespace lr
