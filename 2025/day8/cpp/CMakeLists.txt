cmake_minimum_required(VERSION 3.5)
project(day8)

set(CMAKE_CXX_STANDARD 23)

# part1
add_executable(day8_part1 day8_part1.cpp)
target_include_directories(day8_part1 PUBLIC ../../common)
target_link_libraries(day8_part1 PRIVATE TBB::tbb mdspan)

# add_test(NAME day8_part1_test COMMAND day8_part1)
# set_tests_properties(day8_part1_test PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
# add_test(NAME day8_part1_cjl COMMAND day8_part1 cjl)
# set_tests_properties(day8_part1_cjl PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
#
# # part2
# add_executable(day8_part2 day8_part2.cpp)
# target_include_directories(day8_part2 PUBLIC ../../common)
# target_link_libraries(day8_part2 PRIVATE TBB::tbb mdspan)
#
# add_test(NAME day8_part2_test COMMAND day8_part2)
# set_tests_properties(day8_part2_test PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
# add_test(NAME day8_part2_cjl COMMAND day8_part2 cjl)
# set_tests_properties(day8_part2_cjl PROPERTIES WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}")
