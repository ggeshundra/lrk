#include <fstream>

#include "cxxopts.hpp"
#include "lr_table.hpp"
#include "table_format.hpp"

auto ParseArguments(int argc, char** argv) {
  cxxopts::Options options("LR", "LR Parser");
  options.add_options()("l,lookahead", "Lookahead size",
                        cxxopts::value<std::size_t>())(
      "in", "Input file path with generated LR table in md format",
      cxxopts::value<std::string>())("h,help", "Print help page");
  return options.parse(argc, argv);
}

void HelpPage() {
  std::cout << "-l --lookahead\nLookahead size\n";
  std::cout << "--in\nInput file path with generated LR table in md format\n";
  std::cout << "-h --help\nPrint help page\n";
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
      std::cerr << "Please, enter markdown file path with the generated LR "
                   "table with --in flag and the used lookahead size with "
                   "-l,--lookahead flag, or use -h to show the help page\n";
      return 1;
    }

    std::size_t lookahead = options_parsed["lookahead"].as<std::size_t>();
    std::string in_path = options_parsed["in"].as<std::string>();

    std::ifstream in_file{in_path};

    lr::LRTable table(in_file, lookahead);
    std::cout << table << "\n";
  } catch (std::exception& e) {
    std::cerr << e.what() << "\n";
    return 1;
  }
}
