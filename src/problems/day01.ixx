////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 01 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day01;

import std;
import aoc;

export namespace AoC::Problems
{

class Day01
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(1, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        m_gizmo_counts.clear();
        m_sorted_gizmos.clear();

        for (auto const& line : m_lines)
        {
            int id = AoC::Parse::to_int<int>(line).value_or(0);
            if (m_gizmo_counts.contains(id))
            {
                m_gizmo_counts[id]++;
            }
            else
            {
                m_gizmo_counts[id] = 1;
            }
        }

        for (auto itr = m_gizmo_counts.begin(); itr != m_gizmo_counts.end(); ++itr)
        {
            m_sorted_gizmos.push_back(*itr);
        }

        std::sort(m_sorted_gizmos.begin(), m_sorted_gizmos.end(), [](auto const& left, auto const& right)
        {
            return left.second < right.second;
        });

        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        auto itr = m_sorted_gizmos.rbegin();
        std::uint64_t val = (*itr++).first * (*itr++).first * (*itr++).first;
        return val;
    }

    std::optional<std::uint64_t> part2()
    {
        auto itr = m_sorted_gizmos.begin();
        std::uint64_t val = (*itr++).first * (*itr++).first * (*itr++).first;
        return val;
    }

private:
    std::vector<std::string> m_lines{};
    std::map<int, std::uint64_t> m_gizmo_counts{};
    std::vector<std::pair<int, std::uint64_t>> m_sorted_gizmos{};
};

} // namespace AoC::Problems
