#include "production.hpp"

#include <stdexcept>

namespace lr {

    const Symbol &Production::GetLHS() const {
        return lhs;
    }

    const std::vector<Symbol> &Production::GetRHS() const {
        return rhs;
    }

    std::size_t Production::GetIndex() const {
        return index;
    }

    bool Production::operator==(const Production &other) const {
        return lhs == other.lhs &&
               rhs == other.rhs &&
               index == other.index;
    }

    Production::Production(
        const Symbol &lhs,
        const std::vector<Symbol> &rhs,
        std::size_t index
    ) :
        lhs(lhs),
        rhs(rhs),
        index(index) {
        if (lhs.IsEpsilon()) {
            throw std::invalid_argument("LHS of a production cannot be ε");
        }

        for (const Symbol &sym : rhs) {
            if (sym.IsEpsilon()) {
                if (rhs.size() != 1) {
                    throw std::invalid_argument(
                        "ε can only appear alone on the RHS of a production"
                    );
                }

                this->rhs.clear();
                break;
            }
        }
    }

} // namespace lr
