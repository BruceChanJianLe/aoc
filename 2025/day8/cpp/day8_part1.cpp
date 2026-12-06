#include <algorithm>
#include <charconv>
#include <cmath>
#include <functional>
#include <numeric>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string>
#include <string_view>
#include <system_error>
#include <vector>

#include "input_reader.hpp"

struct Node {
  int x;
  int y;
  int z;
};

int main(int argc, char *argv[]) {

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
  pairs.reserve(nodes.size() * (nodes.size() - 1) / 2);

  auto vnodes = std::span(nodes);
  for (auto [i, curr_node] : std::views::enumerate(vnodes)) {
    for (auto [j, node] : std::views::enumerate(vnodes.subspan(i + 1))) {
      const long long dx = curr_node.x - node.x;
      const long long dy = curr_node.y - node.y;
      const long long dz = curr_node.z - node.z;
      pairs.emplace_back(i, j + i + 1, dx * dx + dy * dy + dz * dz);
    }
  }

  // std::println("Pairing...");
  // for (const auto &pair : pairs) {
  //   std::println("{} - {}, dist: {}", pair.n1, pair.n2, pair.d);
  // }

  // Sort
  std::ranges::sort(pairs, {}, &Pair::d);

  std::println("Sorting...");
  for (const auto &pair : pairs) {
    std::println("{} - {}, dist: {}", pair.n1, pair.n2, pair.d);
  }

  // Kruskal minimum spanning tree
  struct UnionFind {
    std::vector<int> parents;

    explicit UnionFind(const int n) : parents(n, -1) {}

    // Find the root of x with path compression
    int find(const int x) {
      if (parents[x] < 0) {
        return x;
      } else {
        return parents[x] = find(parents[x]);
      }
    }

    bool unite(int a, int b) {
      a = find(a);
      b = find(b);

      // Cycle detection
      if (a == b) {
        return false;
      }

      if (parents[a] > parents[b]) {
        std::swap(a, b);
      }
      parents[a] += parents[b];
      parents[b] = a;
      return true;
    }
  };

  auto connect = [](int connections, const int size,
                    std::vector<Pair> &pairs) -> std::vector<int> {
    UnionFind uf(size);
    for (auto i = 0; i < connections; ++i) {
      uf.unite(pairs[i].n1, pairs[i].n2);
    }

    return uf.parents;
  };

  std::vector<int> parents;
  if (input_path == "test") {
    parents = connect(10, nodes.size(), pairs);
  } else {
    parents = connect(1000, nodes.size(), pairs);
  }

  std::ranges::sort(parents);

  std::println("result: {}",
               std::abs(std::accumulate(parents.begin(), parents.begin() + 3, 1,
                                        std::multiplies<>{})));

  return 0;
}
