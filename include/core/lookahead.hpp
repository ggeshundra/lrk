#pragma once

#include "symbol.hpp"

#include <deque>
#include <type_traits>

namespace lr {

    // A wrapper class for a string of symbols. Is a proper lookahead_size
    // lookahead sequence, if all the inserted symbols are terminals. If
    // nonterminals are inserted, then the struct may only be used in order to get
    // first sets from the FirstSetContainer class
    class Lookahead {
        std::deque<Symbol> symbols; // To insert Symbols in front for parsing
        std::size_t lookahead_size;
        bool only_terminals = true;

      public:
        bool operator==(const Lookahead &other) const;

        friend std::ostream &operator<<(std::ostream &out, const Lookahead &lookahead);

        std::size_t GetLookaheadSize() const;

        const std::deque<Symbol> &GetSymbols() const;
        std::deque<Symbol> &GetSymbols();

        // Inserts a single Symbol. If the Symbol is terminal and prior to that only terminals were
        // inserted, then the size doesn't exceed the lookahead_size. Returns true or false whether
        // the Symbol was inserted.
        bool InsertSymbol(const Symbol &sym);

        // Inserts symbols from an iterable entity. If the Lookahead instance contains
        // only terminal Symbols, then the size doesn't exceed the lookahead_size
        template <typename Iterable>
        void InsertSymbols(const Iterable &iterable) {
            if constexpr (std::is_same_v<std::decay_t<Iterable>, Symbol>) {
                InsertSymbol(iterable);
            } else {
                for (const Symbol &sym : iterable) {
                    if (!InsertSymbol(sym)) {
                        return;
                    }
                }
            }
        }

        // A variadic constructor that iterates over all the iterable entities and
        // inserts the symbols from them. If the Lookahead instance contains only
        // terminal Symbols, then the size doesn't exceed the lookahead_size
        template <typename... Iterables>
        Lookahead(
            std::size_t lookahead_size,
            const Iterables &...other
        ) :
            lookahead_size(lookahead_size) {
            (InsertSymbols(other), ...);
        }
    };

    // Concatenate two sets of lookahead symbol sequences, ensuring that the
    // concatenated sequences do not exceed the lookahead size. Lookahead size is
    // retrieved from the first set of Lookaheads
    std::unordered_set<Lookahead> LookaheadSetsConcat(
        const std::unordered_set<Lookahead> &first,
        const std::unordered_set<Lookahead> &second
    );

} // namespace lr

namespace std {

    template <>
    struct hash<lr::Lookahead> {
        size_t operator()(const lr::Lookahead &lookahead) const noexcept {
            size_t seed = hash<size_t>()(lookahead.GetLookaheadSize());

            const std::deque<lr::Symbol> &symbols = lookahead.GetSymbols();
            for (const lr::Symbol &sym : symbols) {
                lr::GeneralizedHashMutation(seed, sym);
            }

            return seed;
        }
    };

    template <>
    struct hash<unordered_set<lr::Lookahead>> {
        size_t operator()(const unordered_set<lr::Lookahead> &lookaheads) const noexcept {
            size_t seed = 0;

            for (const lr::Lookahead &lookahead : lookaheads) {
                seed ^= hash<lr::Lookahead>()(lookahead);
            }

            return seed;
        }
    };

} // namespace std
