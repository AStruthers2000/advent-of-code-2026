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

        m_line = std::move(lines[0]);
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        m_current_position = 'r';

        std::size_t dist{ 0 };
        for (auto const& c : m_line)
        {
            dist += static_cast<std::uint64_t>(next_step(c));
        }

        return dist;
    }

    std::optional<std::uint64_t> part2()
    {
        m_current_position = 'r';

        std::string program = m_line;
        get_next_max(program, 0);

        std::size_t dist{ 0 };
        for (auto const& c : program)
        {
            dist += static_cast<std::uint64_t>(next_step(c));
        }

        return dist;
    }

private:
    std::size_t distance(char curr, char next)
    {
        std::size_t dist = 0;

        static std::string pattern = "roygbvroygbv";
        std::size_t start = pattern.find_first_of(curr);
        std::size_t jump = pattern.find_first_of(next, start + 1);
        dist = jump - start;

        return dist;
    }

    std::size_t next_step(char next)
    {
        auto dist = distance(m_current_position, next);
        m_current_position = next;
        return dist;
    }

    void get_next_max(std::string& program, std::size_t pos)
    {
        static std::string search_order = "rvbgyo";

        bool no_more_chars{ false };
        int i = 0;
        std::size_t next{};
        while ((next = program.find_first_of(search_order[i], pos)) == std::string::npos)
        {
            ++i;
            if (i >= search_order.size())
            {
                no_more_chars = true;
                break;
            }
        }

        if (no_more_chars)
        {
            return;
        }

        std::swap(program[pos], program[next]);
        get_next_max(program, pos+1);
    }

    std::string m_line{};
    char m_current_position = 'r';
};

} // namespace AoC::Problems
