#pragma once

#include <cstdint>
#include <string>
#include <unordered_set>
#include <vector>

namespace lr {

    // A simple wrapper with convenient functions for strings, categorized as atomic
    // tokens - terminals and nonterminals.
    class Symbol {
        std::string name;
        bool is_terminal = true; // Is actually initialized and stops being raw
                                 // in the Grammar constructor

        inline static const std::unordered_set<std::uint8_t> escaping_characters{
            '\\', '\"', '|', '{', '}', '[', ']', '<', '>'
        };
        inline static const std::unordered_set<std::string> epsilon_characters{
            "ε", "ɛ", "ϵ", "ⲉ", "𝛆", "𝛜", "𝜀", "𝜖", "𝜺", "𝝐", "𝝴", "𝞊", "𝞮", "𝟄"
        };

      public:
        bool operator==(const Symbol &other) const;

        friend std::ostream &operator<<(std::ostream &out, const Symbol &sym);

        // Whether this symbol name is exactly one of epsilon_characters
        bool IsEpsilon() const;

        const std::string &GetName() const;

        bool IsTerminal() const;

        // Get an escaped name of the Symbol for safe output in md and dot formats
        std::string GetNameWithEscaping() const;

        // Returns an amount of UTF-8 code points in the name
        std::size_t GetUTF8StringLength() const;

        Symbol(
            const std::string &name,
            bool is_terminal = true
        );
    };

    // Get a deescaped name of the Symbol for safe input from md format
    std::string GetNameWithoutEscaping(const std::string &name);

    // https://stackoverflow.com/questions/20511347/a-good-hash-function-for-a-vector
    template <typename T>
    void GeneralizedHashMutation(std::size_t &hash, const T &key) {
        hash ^= std::hash<T>()(key) +
                0x9E3779B9 +
                (hash << 6) +
                (hash >> 2);
    }

} // namespace lr

namespace std {
    template <>
    struct hash<lr::Symbol> {
        size_t operator()(const lr::Symbol &sym) const noexcept {
            return hash<string>()(sym.GetName()) ^
                   hash<bool>()(sym.IsTerminal());
        }
    };

    template <>
    struct hash<vector<lr::Symbol>> {
        size_t operator()(const vector<lr::Symbol> &symbols) const noexcept {
            size_t seed = 0;

            for (const lr::Symbol &sym : symbols) {
                lr::GeneralizedHashMutation(seed, sym);
            }

            return seed;
        }
    };

} // namespace std
