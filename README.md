# Formal Languages 2025

| Student | Pronikov Artem |
|---------|-----|
| Group   | B05-415 |

# `LR-k` Parser

This project is an implementation of the `LR-k` parsing algorithm, divided into two distinct parts:

* The generation of the compiler, consisting of `LR-k DFA` and `LR-k Table`, used by the parser.

* Parsing of the input expression according to the generated `LR-k Table`.

This `README` will thoroughly describe the build process of the project and the usage of said algorithms.

### Build

Simply execute the following commands in project directory to build the executables

```bash
cmake -S . -B build
cmake --build build
```

You must have `CMake` and `C++23` compiler preinstalled.

This will generate 2 executables in `./bin` directory: `./bin/lrgen` and `./bin/lr`

To build the executables with sanitizers and extra debugging instead use this command

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
cmake --build build
```

A mutually exclusive option is to build with `lr-tests` executable for testing and coverage report.

```bash
cmake -S . -B build -TESTS=On
cmake --build build
cmake --build build --target tests
```

Then the coverage file `coverage.html` will appear in the `build/` directory

```bash
google-chrome ./build/coverage.html
```

### `LRGen`

`LRGen` executable generates the `LR-k Automaton` and the `LR-k Table`. `Automaton` is output in `dot` format and can be examined at `https://dreampuf.github.io/GraphvizOnline`. `Table` is output in `md` format.

#### `Automaton`

Each node corresponds to a certain set of `LR-k` items. Kernel items are displayed above a dividing line, and all the other items from the closure are below the line. The input state and the accepting state are marked respectively.

#### `Table`

The `md` file lists all the parsed terminals, nonterminals and productions from the input file with productions to the `LRGen` executable. It also puts in an augmented start state to the said list. Then the `ACTION` and `GOTO` tables are constructed with all the information about the `LR-k` compiler.

#### Arguments

The `LRGen` executable takes in the following arguments:

* (Default: 1) -l --lookahead

  - How many symbols is `LR-k Parser` is allowed to parse in advance. High values will also exponentially explode computation time and the size of output files. For many grammars, the lookahead of 1 is enough.

* (Required) --in

  - Path to input file with grammar productions in a specific format, described in the next section.

* (Default: 'lr-aut.dot') --out-automaton

  - Path to output file with `LR Automaton` in dot format

* (Default: 'lr-table.md') --out-table

  - Path to output file with `LR Table` in md format

#### Input file format

Format is the same as at `https://cyberzhg.github.io/toolbox/lr0`. The main requirements for declaring productions are the following:

* Each line is either empty or describes productions
* The declarations may be oneline or multiline
* Oneline declarations take the following form:

  - `A` -> `B` | `C` | `D` ...

  where `A` is a contiguous string of `UTF-8` symbols without whitespace ' ' characters. -> delimits the left hand and right hand sides of production. `B`, `C` and so on are `UTF-8` strings of characters, each whitespace ' ' separates the distinct tokens. Different right hand sides are denoted by |, separated with whitespaces. Epsilon character is any of the following:

  - ε ɛ ϵ ⲉ 𝛆 𝛜 𝜀 𝜖 𝜺 𝝐 𝝴 𝞊 𝞮 𝟄

  Epsilon character on the right hand side of a production denotes an empty right hand side. `A` cannot be an epsilon character. There cannot be 2 or more epsilon character tokens on the right hand side of one production.

* Multiline declarations consist of a oneline declaration immediately followed by 1 or more leading right hand sides. Each leading right hand side begins with | and continues the list of right hand sides derived from `A`.

* Nonterminals are all `UTF-8` string-tokens, that appear at least once on the left hand side of a production

* Terminals are all the other `UTF-8` string-tokens that appear at least once in any production declaration.

* Starting nonterminal is the left hand side nonterminal of the first declared production.

## `LR`

`LR` executable takes in the generated `LR-k Table` and reads a line from `cin`. If there exists a derivation from the start nonterminal to the read line, then `Parse Tree` is generated. Otherwise, a parse error occurs.

(WARNING) If a user improperly modifies the generated `LR-k Table`, then the behavior of `LR` is undefined.

#### `Parse Tree`

Parse tree file is generated in `dot` format, and represents the derivation from the start nonterminal of the expression. Terminals are colored green, nonterminals are colored yellow, and the empty productions are colored red.

#### `Errors`

There can be 2 types of errors when analyzing the input expression: lexical and syntax.

* Lexical errors occur when the input string cannot be broken into terminal tokens of the grammar. The lexer is implemented as a simple greedy tokenizer, for not being a part of the project. 1 symbol at a time it will try to find the longest string that is a prefix of some terminal token. At whitespaces it will abrupt the current token analyzing. When it fails to find a corresponding terminal, it will throw a lexical error.

* Parse errors occur after the tokenization and they appear only in case the terminal string is not a part of the grammar. An error describes at what position the parsing cannot be done, and which terminal tokens cause the error to happen.

#### Arguments

The `LR` executable takes in the following arguments:

* (Required) --in

  - Path to input file with `LR Table` in `md` format. It has to had been generated by `LRGen` executable. In case of improper modification, the behavior is undefined

* (Default: 'parse-tree.dot') --out

  - Path to output file with `Parse Tree` in `dot` format
