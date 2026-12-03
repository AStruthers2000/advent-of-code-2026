////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 09 example-input tests
////////////////////////////////////////////////////////////////////////////////////////////////////
#include <CppUTest/TestHarness.h>

import std;
import aoc;
import problems;

TEST_GROUP(Day09Tests)
{
    AoC::Problems::Day09 problem{};

    void setup() override
    {
        bool const loaded = problem.load(AoC::IO::InputType::Example);
        CHECK_TRUE(loaded);
        CHECK_TRUE(problem.parse());
    }
};

TEST(Day09Tests, Part1ExampleAnswer)
{
    auto const result = problem.part1();
    CHECK_TRUE(result.has_value());
    CHECK_EQUAL(0, *result); // TODO: replace with day 09's known example answer for part 1
}

TEST(Day09Tests, Part2ExampleAnswer)
{
    auto const result = problem.part2();
    CHECK_TRUE(result.has_value());
    CHECK_EQUAL(0, *result); // TODO: replace with day 09's known example answer for part 2
}
