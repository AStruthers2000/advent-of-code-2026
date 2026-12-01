add_library(problems_modules)
target_sources(problems_modules
    PUBLIC
        FILE_SET CXX_MODULES FILES
            problems.ixx
            day01.ixx
            day02.ixx
            day03.ixx
            day04.ixx
            day05.ixx
            day06.ixx
            day07.ixx
            day08.ixx
            day09.ixx
            day10.ixx
            day11.ixx
            day12.ixx
)

target_link_libraries(problems_modules
    PUBLIC
        aoc_modules
)
