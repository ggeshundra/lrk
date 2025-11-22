#include <fstream>

#include "cxxopts.hpp"
#include "lr_parser.hpp"
#include "parse_tree_format.hpp"
#include "tokenizer.hpp"

auto ParseArguments(int argc, char** argv) {
  cxxopts::Options options("LR", "LR Parser");
  options.add_options()("l,lookahead", "Lookahead size",
                        cxxopts::value<std::size_t>())(
      "in", "Input path to file with generated LR table in md format",
      cxxopts::value<std::string>())(
      "out", "Output path to file with parse tree in dot format",
      cxxopts::value<std::string>()->default_value("parse-tree.dot"))(
      "h,help", "Print help page");
  return options.parse(argc, argv);
}

void HelpPage() {
  std::cout << "-l --lookahead\nLookahead size\n";
  std::cout
      << "--in\nInput path to file with generated LR table in md format\n";
  std::cout << "--out\nOutput path to file with parse tree in dot format, "
               "default is \'parse-tree.dot\'\n";
  std::cout << "-h --help\nPrint help page\n";
}

int Parse(std::size_t lookahead, const std::string& in_path,
          const std::string& out_path) {
  std::ifstream in_file{in_path};
  lr::LRTable table{in_file, lookahead};
  std::cout << "Table parsed successfully\n";
  std::unordered_set<lr::Symbol> terminals;
  for (const auto& [sym, _] : table.terminal_encoding) {
    terminals.insert(sym);
  }
  lr::Tokenizer tokenizer{terminals};
  std::cout << "Tokenizer constructed\n";
  lr::LRParser parser{table};
  std::cout << "Parser constructed\n";

  std::string line;
  std::getline(std::cin, line);
  std::vector<lr::Symbol> symbols = tokenizer.Tokenize(line);
  lr::ParseTree parse_tree = parser.Parse(symbols);
  std::cout << "Parse tree constructed\n";

  std::ofstream out_parse_tree_file(out_path);
  out_parse_tree_file << parse_tree << "\n";
  std::cout << "Parse tree is saved to \'" << out_path << "\'\n";
  return 0;
}

int main(int argc, char* argv[]) {
  try {
    auto options_parsed = ParseArguments(argc, argv);
    if (options_parsed.contains("help")) {
      HelpPage();
      return 0;
    }
    if (!options_parsed.contains("in") ||
        !options_parsed.contains("lookahead")) {
      std::cerr << "Please, enter path to markdown file with the generated LR "
                   "table with --in flag and the used lookahead size with "
                   "-l,--lookahead flag, or use -h to show the help page\n";
      return 1;
    }

    std::size_t lookahead = options_parsed["lookahead"].as<std::size_t>();
    std::string in_path = options_parsed["in"].as<std::string>();
    std::string out_path = options_parsed["out"].as<std::string>();
    Parse(lookahead, in_path, out_path);
  } catch (std::exception& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
