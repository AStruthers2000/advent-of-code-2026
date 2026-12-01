#include <ctre.hpp>

#include <cassert>

import std;
import aoc;

int main()
{
    // using AoC::IO::read_file;
    // using AoC::IO::input_path;
    // using AoC::IO::InputType;
    // auto lines = read_file(input_path(10, InputType::Example));
    // for (auto const& line : lines)
    // {
    //     std::println("{}", line);
    // }

    // std::string line = "HelloSPLIT HEREworld!";
    // auto split = AoC::Parse::split_any("Hello world,this-is|a*sentence_with+weird/delims", " ,-|*_+/");
    // for (auto word : split)
    // {
    //     std::println("{}", word);
    // }

    // auto trim = AoC::Parse::trim(" \r\r\r\r\r\r\r\n\t\n  \t\r  Hello\n\n\nworld   !\t\r\n\t");
    // std::println("trim={}=", trim);

    // auto str = AoC::Parse::replace("Please_help_me_to_understand.", "_", " ");
    // std::println("|{}|", str);

    // auto i = AoC::Parse::to_int<std::uint64_t>("12345").value_or(0);
    // std::println("Value = {}", i);

    // auto nums = AoC::Parse::extract_ints<std::uint64_t>("x=-5, 11-22 abc3 -7- 8 99999999999 -99999999999 4 -");
    // for (auto const& i : nums)
    // {
    //     std::println("{}", i);
    // }

    // std::string line = "aaa: bbb ccc ddd";
    // if (auto match = ctre::match<R"((?<src>[a-z]{3}): (.*)$)">(line))
    // {
    //     std::println("{}\n", match.get<"src">().to_view());

    //     for (auto word : ctre::range<R"([a-z]{3})">(match.get<2>().to_view()))
    //     {
    //         std::println("{}", word.to_view());
    //     }
    // }

    using AoC::IO::read_file;
    using AoC::IO::input_path;
    using AoC::IO::InputType;
    using AoC::Grid::Grid;

    auto lines = read_file(input_path(1, InputType::Example));
    Grid<char> grid(lines, [](char c) { return c; });
    assert('.' == grid.at({0, 0}).value_or('\0'));
    assert('x' == grid.at({7, 1}).value_or('\0'));
    auto row = grid.get_row(-1);
    auto col = grid.get_col(9);

    grid.for_each([](char& e, glm::vec2 pos)
    {
        std::println("Element={} @ ({}, {})", e, pos.x, pos.y);
    });

    std::println("");

    auto neighbors = grid.get_neighbors({7, 1}, true);
    for (auto const& neighbor : neighbors)
    {
        auto [element, pos, dir] = neighbor;
        std::println("Element={}, pos=({}, {}), dir={}", element, pos.x, pos.y, AoC::Grid::to_string(dir));
    }


    return 0;
}
