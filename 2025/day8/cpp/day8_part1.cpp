#include <algorithm>
#include <charconv>
#include <cmath>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>

#include "input_reader.hpp"

struct Node {
  int x;
  int y;
  int z;
};

int main(int argc, char *argv[]) {
  // "test" -> test_input.txt, "cjl" -> cjl_input.txt, "brina" ->
  // brina_input.txt
  const std::string_view input_path = argc > 1 ? argv[1] : "test";

  const auto inputs = aoc::InputReader::get_input<std::string>(input_path);

  std::vector<Node> nodes;
  nodes.reserve(inputs.size());

  // Parse input
  for (const std::string_view line : inputs) {
    Node node;
    const char *p = line.data();
    const char *end = line.data() + line.size();
    for (auto *field : {&node.x, &node.y, &node.z}) {
      auto [next, ec] = std::from_chars(p, end, *field);
      if (ec != std::errc{}) {
        throw std::runtime_error("Bad line: " + std::string(line));
      }
      p = next;
      if (p != end && *p == ',') {
        ++p;
      }
    }
    nodes.push_back(node);
  }

  // for (const auto& node : nodes) {
  //   std::println("{}, {}, {}", node.x, node.y, node.z);
  // }

  // Generate pairs
  struct Pair {
    int n1;
    int n2;
    long long d;
  };

  std::vector<Pair> pairs;
  pairs.reserve(nodes.size() * 0.5);
  for (auto [curr_idx, curr_node] : std::views::enumerate(nodes)) {
    int idx{-1};
    long long dist{std::numeric_limits<long long>::max()};
    for (auto [id, node] : std::views::enumerate(nodes)) {
      if (id == curr_idx)
        continue;

      long long curr_dist = std::pow(curr_node.x - node.x, 2) +
                            std::pow(curr_node.y - node.y, 2) +
                            std::pow(curr_node.z - node.z, 2);

      if (dist > curr_dist) {
        idx = id;
        dist = curr_dist;
      }
    }
    pairs.emplace_back(curr_idx > idx ? idx : curr_idx,
                       curr_idx > idx ? curr_idx : idx, dist);
  }

  std::println("Pairing...");
  for (const auto &pair : pairs) {
    std::println("{} - {}, dist: {}", pair.n1, pair.n2, pair.d);
  }

  // Sort
  std::ranges::sort(pairs, {}, &Pair::d);
  std::println("Sorting...");
  for (const auto &pair : pairs) {
    std::println("{} - {}, dist: {}", pair.n1, pair.n2, pair.d);
  }

  // Unique
  auto [first, last] =
      std::ranges::unique(pairs, [](const Pair &p1, const Pair &p2) {
        return p1.n1 == p2.n1 && p1.n2 == p2.n2;
      });
  pairs.erase(first, last);

  std::println("Unique...");
  for (const auto &pair : pairs) {
    std::println("{} - {}, dist: {}", pair.n1, pair.n2, pair.d);
  }

  // long long result{0};
  return 0;
}
