#!/usr/bin/env bash
# Set up the files for a new Advent of Code 2025 day.
#
# Usage: new_day.bash <day> [--title "Puzzle Title"]
#
# Creates dayN/cpp/ with part1/part2 starting code, CMakeLists.txt and empty
# input files, registers it in 2025/CMakeLists.txt and, when --title is given,
# adds the day to README.md.
set -euo pipefail

usage() {
  cat <<'EOF'
Usage: new_day.bash <day> [--title "Puzzle Title"]

  <day>          Day number, 1-25
  --title TITLE  Puzzle title; adds a "Day NN: TITLE" entry to README.md

Example: ./new_day.bash 8 --title "Playground"
EOF
}

die() {
  echo "error: $*" >&2
  exit 1
}

day=""
title=""
while [[ $# -gt 0 ]]; do
  case "$1" in
    -h|--help) usage; exit 0 ;;
    -t|--title)
      [[ $# -ge 2 ]] || { usage >&2; die "--title needs a value"; }
      title="$2"; shift 2 ;;
    -*) usage >&2; die "unknown option: $1" ;;
    *)
      [[ -z "$day" ]] || { usage >&2; die "unexpected argument: $1"; }
      day="$1"; shift ;;
  esac
done

[[ -n "$day" ]] || { usage >&2; exit 1; }
[[ "$day" =~ ^[0-9]+$ ]] || die "day must be a number, got '$day'"
day=$((10#$day))
(( day >= 1 && day <= 25 )) || die "day must be between 1 and 25, got $day"

year_dir="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
repo_dir="$(dirname "$year_dir")"
year="$(basename "$year_dir")"
name="day${day}"
day_dir="${year_dir}/${name}"
cpp_dir="${day_dir}/cpp"

[[ ! -e "$day_dir" ]] || die "${year}/${name} already exists, not overwriting"

mkdir -p "$cpp_dir"

# Starting code for both parts
for part in 1 2; do
  cat > "${cpp_dir}/${name}_part${part}.cpp" <<'EOF'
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
EOF
done

# CMakeLists.txt for the day
{
  cat <<EOF
cmake_minimum_required(VERSION 3.5)
project(${name})

set(CMAKE_CXX_STANDARD 23)
EOF
  for part in 1 2; do
    target="${name}_part${part}"
    cat <<EOF

# part${part}
add_executable(${target} ${target}.cpp)
target_include_directories(${target} PUBLIC ../../common)
target_link_libraries(${target} PRIVATE TBB::tbb mdspan)

add_test(NAME ${target}_test COMMAND ${target})
set_tests_properties(${target}_test PROPERTIES WORKING_DIRECTORY "\${CMAKE_CURRENT_SOURCE_DIR}")
add_test(NAME ${target}_cjl COMMAND ${target} cjl)
set_tests_properties(${target}_cjl PROPERTIES WORKING_DIRECTORY "\${CMAKE_CURRENT_SOURCE_DIR}")
EOF
  done
} > "${cpp_dir}/CMakeLists.txt"

# Empty input files to paste into
: > "${cpp_dir}/test_input.txt"
: > "${cpp_dir}/cjl_input.txt"

# Register the day in the year's CMakeLists.txt
printf '\n# Add %s\nadd_subdirectory(%s/cpp)\n' "$name" "$name" >> "${year_dir}/CMakeLists.txt"

# README entry, inserted at the end of this year's <details> section
readme="${repo_dir}/README.md"
readme_msg="README.md: skipped (no --title given)"
if [[ -n "$title" ]]; then
  day_padded="$(printf '%02d' "$day")"
  if grep -q "^- Day ${day_padded}:" "$readme"; then
    readme_msg="README.md: skipped (Day ${day_padded} already listed)"
  elif ! grep -q "/tree/master/${year}\"" "$readme"; then
    readme_msg="README.md: skipped (no ${year} section found)"
  else
    base_url="https://github.com/BruceChanJianLe/aoc/blob/master/${year}/${name}/cpp"
    tmp="$(mktemp)"
    ENTRY_TITLE="$title" awk \
      -v year="$year" -v day="$day_padded" -v url="$base_url" -v name="$name" '
      function flush() { for (i = 0; i < blanks; i++) print ""; blanks = 0 }
      index($0, "/tree/master/" year "\"") { in_year = 1 }
      in_year && !done && $0 == "" { blanks++; next }
      in_year && !done && $0 == "</details>" {
        print "- Day " day ": " ENVIRON["ENTRY_TITLE"]
        print "  - cpp"
        print "    - [Part 1](" url "/" name "_part1.cpp)"
        print "    - [Part 2](" url "/" name "_part2.cpp)"
        flush(); print; done = 1; next
      }
      { flush(); print }
      END { flush() }
    ' "$readme" > "$tmp"
    cat "$tmp" > "$readme"
    rm -f "$tmp"
    readme_msg="README.md: added Day ${day_padded}: ${title}"
  fi
fi

cat <<EOF
Created ${year}/${name}/cpp/
  ${name}_part1.cpp
  ${name}_part2.cpp
  CMakeLists.txt
  test_input.txt (empty)
  cjl_input.txt (empty)
${year}/CMakeLists.txt: added add_subdirectory(${name}/cpp)
${readme_msg}

Next:
  cmake -S ${year} -B ${year}/build
  cmake --build ${year}/build --target ${name}_part1 ${name}_part2
  ctest --test-dir ${year}/build -R ${name} --output-on-failure
EOF
