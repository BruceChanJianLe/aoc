#include <iostream>
#include <string>
#include <string_view>

#include "input_reader.hpp"

int main(int argc, char *argv[]) {
  // "test" -> test_input.txt, "cjl" -> cjl_input.txt, "brina" -> brina_input.txt
  const std::string_view input_path = argc > 1 ? argv[1] : "test";

  const auto inputs = aoc::InputReader::get_input<std::string>(input_path);

  long long result{0};
  for ([[maybe_unused]] const auto& line : inputs) {
    // TODO: solve
  }

  std::cout << "result: " << result << std::endl;

  return 0;
}
