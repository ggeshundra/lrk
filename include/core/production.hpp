#pragma once

#include "symbol.hpp"

namespace lr {

    class Production {
        Symbol lhs;
        std::vector<Symbol> rhs;
        std::size_t index; // Is actually initialized and stops being raw
                           // in the Grammar constructor

      public:
        bool operator==(const Production &other) const;

        friend std::ostream &operator<<(std::ostream &out, const Production &prod);

        const Symbol &GetLHS() const;

        const std::vector<Symbol> &GetRHS() const;

        std::size_t GetIndex() const;

        // When rhs is a single Epsilon Symbol, rhs becomes an empty vector
        Production(
            const Symbol &lhs,
            const std::vector<Symbol> &rhs,
            std::size_t index
        );
    };

} // namespace lr

namespace std {

    template <>
    struct hash<lr::Production> {
        size_t operator()(const lr::Production &prod) const noexcept {
            size_t seed = hash<lr::Symbol>()(prod.GetLHS()) ^
                          hash<size_t>()(prod.GetIndex());

            const std::vector<lr::Symbol> &rhs = prod.GetRHS();
            for (const lr::Symbol &sym : rhs) {
                lr::GeneralizedHashMutation(seed, sym);
            }

            return seed;
        }
    };

} // namespace std
