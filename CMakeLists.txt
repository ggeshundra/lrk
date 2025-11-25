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

option(TESTS "Enable tests and coverage" OFF)

if (TESTS)
  message("Building with tests and coverage")
  add_compile_options(-O0 -g --coverage)
  add_link_options(--coverage)
endif()

if (CMAKE_BUILD_TYPE MATCHES "Debug" AND NOT TESTS)
  message("Building with sanitizers")
  set(SANITIZERS -fsanitize=address,undefined)
  set(WARNINGS -Wall -Wextra -Wpedantic -Werror)

  add_compile_options(${SANITIZERS} -g ${WARNINGS} )
  add_link_options(${SANITIZERS} -g)
endif()

message("Downloading the required external libraries...")

FetchContent_Declare(
  cxxopts
  GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
  GIT_TAG        v3.3.1
)

FetchContent_MakeAvailable(cxxopts)

if (TESTS)
  FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest
    GIT_TAG        v1.17.0
  )
  FetchContent_MakeAvailable(googletest)
endif()

message("Success!")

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

target_link_libraries(lrgen PRIVATE cxxopts)
target_link_libraries(lr PRIVATE cxxopts)

if (TESTS)

  add_executable(lr-tests
    src/core/symbol.cpp
    src/core/production.cpp
    src/core/lookahead.cpp
    src/core/item.cpp
    src/core/lr_table.cpp
    src/generator/first_set_container.cpp
    src/generator/grammar.cpp
    src/generator/lr_automaton.cpp
    src/generator/lr_table_automaton.cpp
    src/format/core_format.cpp
    src/format/automata_format.cpp
    src/format/table_format.cpp
    src/format/parse_tree_format.cpp
    src/parser/lr_table_md.cpp
    src/parser/parse_tree.cpp
    src/parser/tokenizer.cpp
    src/parser/lr_parser.cpp

    tests/test_first_set.cpp
    tests/test_grammar.cpp
    tests/test_automaton.cpp
    tests/test_automaton_table.cpp
    tests/test_md_table.cpp
    tests/test_parse_tree.cpp
    tests/test_tokenizer.cpp
    tests/test_parser.cpp
  )

  target_link_libraries(lr-tests PRIVATE gtest_main)

  enable_testing()
  include(GoogleTest)
  gtest_discover_tests(lr-tests)

  find_program(GCOVR_EXE gcovr)

  if (GCOVR_EXE)
    add_custom_target(tests
      COMMAND ${CMAKE_CTEST_COMMAND}
      COMMAND ${GCOVR_EXE}
        -r ${CMAKE_SOURCE_DIR}
        --exclude ".*${CMAKE_BINARY_DIR}/_deps.*"
        --exclude ".*googletest-src.*"
        --exclude ".*cxxopts-src.*"
        --exclude ".*tests.*"
        --html --html-details -o ${CMAKE_BINARY_DIR}/coverage.html
        --print-summary
      WORKING_DIRECTORY ${CMAKE_BINARY_DIR}
      COMMENT "Running tests and generating coverage report (coverage.html)"
      VERBATIM
    )
  else()
    message("Install gcovr to use coverage.")
  endif()

endif()
