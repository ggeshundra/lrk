#include <fstream>
#include <iostream>
#include <sstream>

#include "automata_format.hpp"
#include "cxxopts.hpp"
#include "table_format.hpp"

auto ParseArguments(int argc, char **argv) {
    cxxopts::Options options("LRGen", "Generator of LR compiler");
    options.add_options()("l,lookahead", "Lookahead size", cxxopts::value<std::size_t>()->default_value("1"))(
        "in", "Path to input file with grammar productions in specified format", cxxopts::value<std::string>()
    )(
        "out-automaton", "Path to output file with LR automaton in dot format", cxxopts::value<std::string>()->default_value("lr-aut.dot")
    )(
        "out-table", "Path to output file with LR table in md format", cxxopts::value<std::string>()->default_value("lr-table.md")
    )(
        "h,help", "Print help page"
    );
    return options.parse(argc, argv);
}

void HelpPage() {
    std::cout << "-l --lookahead\nLookahead size, default is 1\n";
    std::cout << "--in\nPath to input file with grammar productions format, "
                 "specified in README.md\n";
    std::cout << "--out-automaton\nPath to output file with LR automaton in dot "
                 "format, default is \'lr-aut.dot\'\n";
    std::cout << "--out-table\nPath to output file with LR table in md format, "
                 "default is \'lr-table.md\'\n";
    std::cout << "-h --help\nPrint help page\n";
}

void ThrowProductionPresentationException(const std::string &line) {
    throw std::invalid_argument("Production presentation error in line \'" + line + "\'\nFormat of valid grammar productions is "
                                                                                    "specified in the README.md\nExample of a valid "
                                                                                    "production declaration:\n S -> a | b S | ε");
}

void PushProduction(std::vector<lr::Production> &productions, lr::Symbol &lhs, std::vector<lr::Symbol> &rhs, const std::string &line) {
    if (rhs.empty()) {
        ThrowProductionPresentationException(line);
    }
    productions.push_back(lr::Production{lhs, rhs, 0});
    rhs.clear();
}

std::vector<lr::Production> ParseProductions(const std::string &in_path) {
    std::vector<lr::Production> productions;

    std::ifstream in_file(in_path);
    std::string line;
    while (std::getline(in_file, line)) {
        if (line.empty()) {
            continue;
        }
        std::istringstream line_stream(line);
        lr::Symbol lhs{"placeholder"};
        std::string arrow;
        // Left to right evaluation
        if (!(line_stream >> lhs.name)) {
            ThrowProductionPresentationException(line);
        }
        if (lhs.name == "|") {
            if (productions.empty()) {
                ThrowProductionPresentationException(line);
            }
            lhs = productions.back().lhs;
        } else {
            std::string arrow;
            if (!(line_stream >> arrow) || arrow != "->") {
                ThrowProductionPresentationException(line);
            }
        }

        std::vector<lr::Symbol> rhs;
        lr::Symbol rhs_part{"placeholder"};
        while (line_stream >> rhs_part.name) {
            if (rhs_part.name == "|") {
                PushProduction(productions, lhs, rhs, line);
                continue;
            }
            rhs.push_back(rhs_part);
        }
        PushProduction(productions, lhs, rhs, line);
    }
    return productions;
}

int Generate(std::size_t lookahead_size, const std::string &in_path, const std::string &out_automaton, const std::string &out_table) {
    std::vector<lr::Production> productions = ParseProductions(in_path);
    std::cout << "Productions parsed successfully\n";
    lr::Grammar grammar{productions, lookahead_size};
    std::cout << "Grammar analyzed\n";
    lr::LRAutomaton automaton{grammar};
    std::cout << "Automaton constructed\n";
    lr::LRTable table{automaton};
    std::cout << "Table constructed\n";

    std::ofstream out_automaton_file{out_automaton};
    out_automaton_file << automaton << "\n";
    std::cout << "LR(" << lookahead_size << ")-automaton is saved to \'"
              << out_automaton << "\'\n";

    std::ofstream out_table_file{out_table};
    out_table_file << table << "\n";
    std::cout << "LR(" << lookahead_size << ")-table is saved to \'" << out_table
              << "\'\n";
    return 0;
}

// The main function of the LRGen executable, which generates the LR-k
// Automaton and the LR-k Table. Takes in the following arguments:
//  -l --lookahead
//    Lookahead size, default is 1
//  --in
//    Path to input file with grammar productions in format specified in
//    README.md
//  --out-automaton
//    Path to output file with LR automaton in dot format, default is
//    'lr-aut.dot'
//  --out-table
//    Path to output file with LR table in md format, default is 'lr-table.md'
//  -h --help
//    Print help page
int main(int argc, char *argv[]) {
    try {
        auto options_parsed = ParseArguments(argc, argv);
        if (options_parsed.contains("help")) {
            HelpPage();
            return 0;
        }
        if (!options_parsed.contains("in")) {
            std::cerr << "Please, enter path to file with grammar productions with "
                         "--in flag or use -h to show the help page\n";
            return 1;
        }

        std::size_t lookahead_size = options_parsed["lookahead"].as<std::size_t>();
        std::string in_path        = options_parsed["in"].as<std::string>();
        std::string out_automaton =
            options_parsed["out-automaton"].as<std::string>();
        std::string out_table = options_parsed["out-table"].as<std::string>();

        return Generate(lookahead_size, in_path, out_automaton, out_table);
    } catch (const std::exception &e) {
        std::cerr << "ERROR: " << e.what() << "\n";
        return 1;
    } catch (...) {
        std::cerr << "Unexpected exception\n";
        return 2;
    }
}
