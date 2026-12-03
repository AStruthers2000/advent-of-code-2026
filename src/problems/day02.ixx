////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 02 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
module;

#include <cassert>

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

    bool parse()
    {
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        return static_cast<std::uint64_t>(program_distance(m_lines[0]));
    }

    std::optional<std::uint64_t> part2()
    {
        std::string_view program = m_lines[0];
        std::uint64_t max = program.size() * 6;
        std::uint64_t offset_from_max = 5;
        if (!program.contains('o'))
        {
            offset_from_max--;
            if (!program.contains('y'))
            {
                offset_from_max--;
                if (!program.contains('g'))
                {
                    offset_from_max--;
                    if (!program.contains('b'))
                    {
                        offset_from_max--;
                        if (!program.contains('v'))
                        {
                            offset_from_max--;
                            if (!program.contains('r'))
                            {
                                offset_from_max = max;

                                // program doesn't contain a single recognized letter...
                                assert(false);
                            }
                        }
                    }
                }
            }
        }
        return max - offset_from_max;
    }

private:
    std::size_t program_distance(std::string_view program)
    {
        static auto distance = [](char curr, char next)
        {
            std::size_t dist = 0;

            static std::string pattern = "roygbvroygbv";
            std::size_t start = pattern.find_first_of(curr);
            std::size_t jump = pattern.find_first_of(next, start + 1);
            dist = jump - start;

            return dist;
        };

        char current{ 'r' };
        std::size_t dist{ 0 };
        for (auto const& c : program)
        {
            dist += distance(current, c);
            current = c;
        }
        return dist;
    }

    std::vector<std::string> m_lines{};
};

} // namespace AoC::Problems
