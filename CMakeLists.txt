cmake_minimum_required(VERSION 4.0)

# Must be set before project() so the toolchain can be probed for `import std` support.
# The activation UUID is an internal CMake implementation detail (see
# Source/cmExperimental.cxx in CMake's repo) that changes between releases, so it has to be
# selected per CMake version. cmake_minimum_required(VERSION 4.0) above already rules out
# anything older than 4.0, which is why there is currently only one branch below.
# If a newer CMake release changes the UUID again, find the new value for the
# "CxxImportStd" feature at
# https://gitlab.kitware.com/cmake/cmake/-/blob/v<version>/Source/cmExperimental.cxx
# and add a matching elseif() branch above the else().
if(CMAKE_VERSION VERSION_GREATER_EQUAL "4.0.0")
    set(CMAKE_EXPERIMENTAL_CXX_IMPORT_STD "d0edc3af-4c50-42ea-a356-e2862fe7a444")
else()
    message(FATAL_ERROR
        "No known CMAKE_EXPERIMENTAL_CXX_IMPORT_STD activation UUID is configured for "
        "CMake ${CMAKE_VERSION}. See the comment above this message in CMakeLists.txt "
        "for how to look up and add the correct value.")
endif()

set(CMAKE_CXX_MODULE_STD ON)

project(advent-of-code-2026 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find external dependencies
find_package(glm CONFIG REQUIRED)
find_package(ctre CONFIG REQUIRED)

# Add utils library CMakeLists
add_subdirectory(utils)

# Main executable (launch target 1)
add_executable(aoc
    ${PROJECT_SOURCE_DIR}/src/main.cpp
)

target_sources(aoc
    PUBLIC
        FILE_SET CXX_MODULES FILES
            src/problems/problems.ixx
            src/problems/day01.ixx
            src/problems/day02.ixx
            src/problems/day03.ixx
            src/problems/day04.ixx
            src/problems/day05.ixx
            src/problems/day06.ixx
            src/problems/day07.ixx
            src/problems/day08.ixx
            src/problems/day09.ixx
            src/problems/day10.ixx
            src/problems/day11.ixx
            src/problems/day12.ixx
)

target_include_directories(aoc
    PUBLIC
        ${PROJECT_SOURCE_DIR}/public
    PRIVATE
        ${PROJECT_SOURCE_DIR}/src
)

target_link_libraries(aoc
    PUBLIC
        glm::glm
        ctre::ctre
    PRIVATE
        aoc_modules
)

# Test executable (launch target 2, only built during local development)
if(BUILD_TESTING)
    add_subdirectory(test)
endif()

# Install engine assets so cmake --install and Conan packaging both work
install(DIRECTORY ${PROJECT_SOURCE_DIR}/input/ DESTINATION input)
