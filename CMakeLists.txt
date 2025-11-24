cmake_minimum_required(VERSION 3.14)
project(lrk LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)

include_directories(${CMAKE_SOURCE_DIR}/include/core
                    ${CMAKE_SOURCE_DIR}/include/format
                    ${CMAKE_SOURCE_DIR}/include/generator
                    ${CMAKE_SOURCE_DIR}/include/parser
                    ${CMAKE_SOURCE_DIR}/include/external)

set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

include(FetchContent)

message("Downloading the required external libraries...")

FetchContent_Declare(
  cxxopts
  GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
  GIT_TAG        v3.3.1
)

FetchContent_MakeAvailable(cxxopts)

FetchContent_Declare(
  googletest
  GIT_REPOSITORY https://github.com/google/googletest
  GIT_TAG        v1.17.0
)
FetchContent_MakeAvailable(googletest)


message("Success!")

if (CMAKE_BUILD_TYPE MATCHES "Debug")
  set(SANITIZERS -fsanitize=address,undefined)
  set(WARNINGS -Wall -Wextra -Wpedantic -Werror)

  add_compile_options(${SANITIZERS} -g ${WARNINGS} )
  add_link_options(${SANITIZERS} -g)
endif()

add_executable(lrgen
  src/core/symbol.cpp
  src/core/lookahead.cpp
  src/core/production.cpp
  src/core/item.cpp
  src/generator/first_set_container.cpp
  src/generator/grammar.cpp
  src/generator/lr_automaton.cpp
  src/core/lr_table.cpp
  src/generator/lr_table_automaton.cpp
  src/format/core_format.cpp
  src/format/automata_format.cpp
  src/format/table_format.cpp
  src/generator/gen_main.cpp
)

add_executable(lr
  src/core/symbol.cpp
  src/core/lookahead.cpp
  src/core/production.cpp
  src/core/lr_table.cpp
  src/parser/lr_table_md.cpp
  src/parser/tokenizer.cpp
  src/parser/parse_tree.cpp
  src/parser/lr_parser.cpp
  src/format/core_format.cpp
  src/format/parse_tree_format.cpp
  src/parser/parser_main.cpp
)

# add_executable(lr-tests
#   src/core/symbol.cpp
#   src/core/production.cpp
#   src/core/item.cpp
#   src/generator/first_set_container.cpp
  
#   tests/test_first_set.cpp
# )

target_link_libraries(lrgen PRIVATE cxxopts)
target_link_libraries(lr PRIVATE cxxopts)

# target_link_libraries(lr-tests PRIVATE gtest_main)

# enable_testing()
# include(GoogleTest)
# gtest_discover_tests(lr-tests)
