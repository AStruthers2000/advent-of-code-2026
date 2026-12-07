find_package(CppUTest CONFIG REQUIRED)

add_executable(aoc_tests
    ${CMAKE_CURRENT_SOURCE_DIR}/main.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/math_tests.cpp
    ${CMAKE_CURRENT_SOURCE_DIR}/utils/solver_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day01_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day02_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day03_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day04_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day05_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day06_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day07_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day08_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day09_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day10_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day11_tests.cpp
    # ${CMAKE_CURRENT_SOURCE_DIR}/problems/day12_tests.cpp
)

target_link_libraries(aoc_tests
    PRIVATE
        cpputest::cpputest
        aoc_modules
        problems_modules
)

# Each test loads its day's input/dayXX/example.txt, so tests must run with the project root
# (not the build directory) as the working directory.
set_target_properties(aoc_tests PROPERTIES
    VS_DEBUGGER_WORKING_DIRECTORY ${PROJECT_SOURCE_DIR}
)

enable_testing()
add_test(NAME aoc_tests COMMAND aoc_tests WORKING_DIRECTORY ${PROJECT_SOURCE_DIR})
