////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 02 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day02;

import std;
import aoc;

export namespace AoC::Problems
{

class Day02
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(2, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        return std::nullopt; // TODO: implement day 02 part 1
    }

    std::optional<std::uint64_t> part2()
    {
        return std::nullopt; // TODO: implement day 02 part 2
    }

private:
    std::vector<std::string> m_lines{};
};

} // namespace AoC::Problems
