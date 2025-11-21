#include <fstream>
#include <iostream>

#include "automata_format.hpp"
#include "cxxopts.hpp"
#include "lr_automaton.hpp"

auto ParseArguments(int argc, char** argv) {
  cxxopts::Options options("LRGen", "Generator of LR compiler");
  options.add_options()("l,lookahead", "Lookahead size",
                        cxxopts::value<std::size_t>()->default_value("1"))(
      "in", "Input file path with grammar productions",
      cxxopts::value<std::string>())(
      "out-automaton", "Output file path with LR automaton in dot format",
      cxxopts::value<std::string>()->default_value("lr-aut.dot"))(
      "h,help", "Print help page");
  return options.parse(argc, argv);
}

void HelpPage() {
  std::cout << "-l --lookahead\nLookahead size\n";
  std::cout << "--in\nInput file path with grammar productions\n";
  std::cout
      << "--out-automaton\nOutput file path with LR automaton in dot format\n";
  std::cout << "-h --help\nPrint help page\n";
}

void ThrowProductionPresentationException() {
  throw std::invalid_argument(
      "Example of valid grammar productions format:\n S -> a | b S | ε");
}

void PushProduction(std::vector<lr::Production>& productions, lr::Symbol& lhs,
                    std::vector<lr::Symbol>& rhs) {
  static std::size_t index = 1;

  if (rhs.empty()) {
    ThrowProductionPresentationException();
  }
  productions.push_back(lr::Production{lhs, rhs, index});
  rhs.clear();

  ++index;
}

std::vector<lr::Production> ParseProductions(const std::string& in_path) {
  std::vector<lr::Production> productions;

  std::ifstream in_file(in_path);
  std::string line;
  while (std::getline(in_file, line)) {
    bool lhs_reading = true;
    int arrow_pieces_to_find = 2;
    lr::Symbol lhs{""};
    std::vector<lr::Symbol> rhs;
    lr::Symbol rhs_buffer{""};
    for (char c : line) {
      if (c == ' ') {
        if (lhs_reading) {
          if (!lhs.name.empty()) {
            lhs_reading = false;
          }
          continue;
        }
        if (rhs_buffer.name == "|") {
          PushProduction(productions, lhs, rhs);
          rhs_buffer.name.clear();
          continue;
        }
        if (!rhs_buffer.name.empty()) {
          rhs.push_back(rhs_buffer);
          rhs_buffer.name.clear();
        }
        continue;
      }
      if (lhs_reading) {
        lhs.name.push_back(c);
        continue;
      }
      if (arrow_pieces_to_find == 2) {
        if (c != '-') {
          ThrowProductionPresentationException();
        }
        --arrow_pieces_to_find;
        continue;
      }
      if (arrow_pieces_to_find == 1) {
        if (c != '>') {
          ThrowProductionPresentationException();
        }
        --arrow_pieces_to_find;
        continue;
      }
      rhs_buffer.name.push_back(c);
    }
    if (!rhs_buffer.name.empty()) {
      rhs.push_back(rhs_buffer);
    }
    PushProduction(productions, lhs, rhs);
  }
  return productions;
}

int Generate(std::size_t lookahead, const std::string& in_path,
             const std::string& out_automaton) {
  try {
    std::vector<lr::Production> productions = ParseProductions(in_path);
    lr::Grammar grammar{productions, lookahead};
    lr::LRAutomaton automaton{grammar};

    std::ofstream out_automaton_file{out_automaton};
    out_automaton_file << automaton << "\n";

    std::cout << "LR(" << lookahead << ")-automaton is saved to \'"
              << out_automaton << "\'\n";
  } catch (std::exception& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
  return 0;
}

int main(int argc, char* argv[]) {
  try {
    auto options_parsed = ParseArguments(argc, argv);
    if (options_parsed.contains("help")) {
      HelpPage();
      return 0;
    }
    if (!options_parsed.contains("in")) {
      std::cerr << "Please, enter file with grammar productions with --in flag "
                   "or use -h to show the help page\n";
      return 1;
    }

    std::size_t lookahead = options_parsed["lookahead"].as<std::size_t>();
    std::string in_path = options_parsed["in"].as<std::string>();
    std::string out_automaton =
        options_parsed["out-automaton"].as<std::string>();

    return Generate(lookahead, in_path, out_automaton);
  } catch (std::exception& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}