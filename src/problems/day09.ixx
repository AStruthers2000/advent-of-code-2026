////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 09 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
module;
#include <glm/glm.hpp>
export module problems.day09;

import std;
import aoc;

export namespace AoC::Problems
{

class Day09
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(9, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        mainboard = AoC::Grid::Grid<Trace>(m_lines, [](char const& c)
        {
            if (c == '#') return Trace::Obstruction;
            if (c == '.') return Trace::DamagedTrace;
            if (c == '|') return Trace::VerticalTrace;
            if (c == '-') return Trace::HorizontalTrace;
            if (c == 'F') return Trace::DownAndRightCorner;
            if (c == '7') return Trace::DownAndLeftCorner;
            if (c == 'L') return Trace::UpAndRightCorner;
            if (c == 'J') return Trace::UpAndLeftCorner;
            return Trace::OutOfBounds;
        });

        top_left = { 0, 0 };
        top_right = { 0, mainboard.get_row_count() - 1 };
        bottom_left = { mainboard.get_col_count() - 1, 0 };
        bottom_right = { mainboard.get_col_count() - 1, mainboard.get_row_count() - 1 };

        if (mainboard.at(top_left) == Trace::DamagedTrace) mainboard.set(top_left, Trace::DownAndRightCorner);
        if (mainboard.at(top_right) == Trace::DamagedTrace) mainboard.set(top_right, Trace::DownAndLeftCorner);
        if (mainboard.at(bottom_left) == Trace::DamagedTrace) mainboard.set(bottom_left, Trace::UpAndRightCorner);
        if (mainboard.at(bottom_right) == Trace::DamagedTrace) mainboard.set(bottom_right, Trace::UpAndLeftCorner);

        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        place_traces();
        auto score = score_grid();
        return score;
    }

    std::optional<std::uint64_t> part2()
    {
        return std::nullopt; // TODO: implement day 09 part 2
    }

private:
    enum class Trace : std::uint64_t
    {
        Obstruction         = 0,
        DamagedTrace        = 1,
        VerticalTrace       = 2,
        HorizontalTrace     = 3,
        DownAndRightCorner  = 5,
        DownAndLeftCorner   = 7,
        UpAndRightCorner    = 11,
        UpAndLeftCorner     = 13,
        OutOfBounds,
    };

    void place_traces()
    {
        bool update = true;
        while (update)
        {
            update = false;

            mainboard.for_each([&update, this](Trace& element, glm::ivec2 const& pos)
            {
                if (element == Trace::DamagedTrace)
                {
                    auto options = determine_tile_options(pos);
                    if (options.size() == 1)
                    {
                        element = *options.begin();
                        update = true;
                    }
                }
            });
        }
    }

    std::set<Trace> determine_tile_options(glm::ivec2 const& pos)
    {
        if (!mainboard.at(pos).has_value()) return {};

        auto my_row = mainboard.get_row(pos.x).value();
        auto my_col = mainboard.get_col(pos.y).value();
        
        Trace element = mainboard.at(pos).value();
        glm::ivec2 dir{};

        std::set<Trace> options
        {
            Trace::VerticalTrace, Trace::HorizontalTrace,
            Trace::DownAndRightCorner, Trace::DownAndLeftCorner,
            Trace::UpAndRightCorner, Trace::UpAndLeftCorner
        };

        Trace up_trace{ Trace::OutOfBounds };
        Trace down_trace{ Trace::OutOfBounds };
        Trace left_trace{ Trace::OutOfBounds };
        Trace right_trace{ Trace::OutOfBounds };

        for (auto const& [neighbor, p, dir] : mainboard.get_neighbors(pos, false))
        {
            if (dir == AoC::Grid::GridDirection::LEFT)
            {
                left_trace = neighbor;
                if (valid_trace(neighbor))
                {
                    if (neighbor == Trace::VerticalTrace || neighbor == Trace::DownAndLeftCorner || neighbor == Trace::UpAndLeftCorner)
                    {
                        options.erase(Trace::HorizontalTrace);
                        options.erase(Trace::DownAndLeftCorner);
                        options.erase(Trace::UpAndLeftCorner);
                    }
                    else if (neighbor == Trace::HorizontalTrace || neighbor == Trace::DownAndRightCorner || neighbor == Trace::UpAndRightCorner)
                    {
                        options.erase(Trace::VerticalTrace);
                        options.erase(Trace::DownAndRightCorner);
                        options.erase(Trace::UpAndRightCorner);
                    }
                }
            }
            else if (dir == AoC::Grid::GridDirection::RIGHT)
            {
                right_trace = neighbor;
                if (valid_trace(neighbor))
                {
                    if (neighbor == Trace::VerticalTrace || neighbor == Trace::DownAndRightCorner || neighbor == Trace::UpAndRightCorner)
                    {
                        options.erase(Trace::HorizontalTrace);
                        options.erase(Trace::DownAndRightCorner);
                        options.erase(Trace::UpAndRightCorner);
                    }
                    else if (neighbor == Trace::HorizontalTrace || neighbor == Trace::DownAndLeftCorner || neighbor == Trace::UpAndLeftCorner)
                    {
                        options.erase(Trace::VerticalTrace);
                        options.erase(Trace::DownAndLeftCorner);
                        options.erase(Trace::UpAndLeftCorner);
                    }
                }
            }
            else if (dir == AoC::Grid::GridDirection::UP)
            {
                up_trace = neighbor;
                if (valid_trace(neighbor))
                {
                    if (neighbor == Trace::VerticalTrace || neighbor == Trace::DownAndRightCorner || neighbor == Trace::DownAndLeftCorner)
                    {
                        options.erase(Trace::HorizontalTrace);
                        options.erase(Trace::DownAndLeftCorner);
                        options.erase(Trace::DownAndRightCorner);
                    }
                    else if (neighbor == Trace::HorizontalTrace || neighbor == Trace::UpAndRightCorner || neighbor == Trace::UpAndLeftCorner)
                    {
                        options.erase(Trace::VerticalTrace);
                        options.erase(Trace::UpAndLeftCorner);
                        options.erase(Trace::UpAndRightCorner);
                    }
                }
            }
            else if (dir == AoC::Grid::GridDirection::DOWN)
            {
                down_trace = neighbor;
                if (valid_trace(neighbor))
                {
                    if (neighbor == Trace::VerticalTrace || neighbor == Trace::UpAndRightCorner || neighbor == Trace::UpAndLeftCorner)
                    {
                        options.erase(Trace::HorizontalTrace);
                        options.erase(Trace::UpAndLeftCorner);
                        options.erase(Trace::UpAndRightCorner);
                    }
                    else if (neighbor == Trace::HorizontalTrace || neighbor == Trace::DownAndRightCorner || neighbor == Trace::DownAndLeftCorner)
                    {
                        options.erase(Trace::VerticalTrace);
                        options.erase(Trace::DownAndLeftCorner);
                        options.erase(Trace::DownAndRightCorner);
                    }
                }
            }
        }

        if (up_trace == Trace::OutOfBounds || up_trace == Trace::Obstruction)
        {
            options.erase(Trace::VerticalTrace);
            options.erase(Trace::UpAndLeftCorner);
            options.erase(Trace::UpAndRightCorner);
        }

        if (down_trace == Trace::OutOfBounds || down_trace == Trace::Obstruction)
        {
            options.erase(Trace::VerticalTrace);
            options.erase(Trace::DownAndLeftCorner);
            options.erase(Trace::DownAndRightCorner);
        }

        if (left_trace == Trace::OutOfBounds || left_trace == Trace::Obstruction)
        {
            options.erase(Trace::HorizontalTrace);
            options.erase(Trace::UpAndLeftCorner);
            options.erase(Trace::DownAndLeftCorner);
        }

        if (right_trace == Trace::OutOfBounds || right_trace == Trace::Obstruction)
        {
            options.erase(Trace::HorizontalTrace);
            options.erase(Trace::UpAndRightCorner);
            options.erase(Trace::DownAndRightCorner);
        }

        return std::move(options);
    }

    std::uint64_t score_grid() const
    {
        std::uint64_t score{ 0 };
        for (std::size_t i = 0; i < mainboard.get_row_count(); ++i)
        {
            for (std::size_t j = 0; j < mainboard.get_col_count(); ++j)
            {
                if (!mainboard.in_bounds({ i, j})) continue;
                Trace element = mainboard.at({ i, j }).value();
                if (valid_trace(element))
                {
                    std::uint64_t factor = static_cast<std::uint64_t>((i + 1) + (j * 1000));
                    std::uint64_t trace_seconds = static_cast<std::uint64_t>(element);
                    score += factor * trace_seconds;
                }
            }
        }
        return score;
    }

    void print_mainboard()
    {
        auto trace_to_char = [](Trace const& element) -> char
        {
            switch (element)
            {
                case Trace::Obstruction:        return '#';
                case Trace::DamagedTrace:       return '.';
                case Trace::VerticalTrace:      return '|';
                case Trace::HorizontalTrace:    return '-';
                case Trace::DownAndRightCorner: return 'F';
                case Trace::DownAndLeftCorner:  return '7';
                case Trace::UpAndRightCorner:   return 'L';
                case Trace::UpAndLeftCorner:    return 'J';
                default: return 'X';
            };
        };

        for (int i = 0; i < mainboard.get_row_count(); ++i)
        {
            for (int j = 0; j < mainboard.get_col_count(); ++j)
            {
                std::print("{}", trace_to_char(mainboard.at({ i, j}).value_or(Trace::OutOfBounds)));
            }
            std::println();
        }
    }

    bool valid_trace(Trace const& element) const
    {
        switch (element)
        {
            case Trace::Obstruction:        return false;
            case Trace::DamagedTrace:       return false;
            case Trace::VerticalTrace:      return true;
            case Trace::HorizontalTrace:    return true;
            case Trace::DownAndRightCorner: return true;
            case Trace::DownAndLeftCorner:  return true;
            case Trace::UpAndRightCorner:   return true;
            case Trace::UpAndLeftCorner:    return true;
            default: return false;
        };
    }

    std::vector<std::string> m_lines{};
    AoC::Grid::Grid<Trace> mainboard;

    glm::ivec2 top_left{ 0, 0 };
    glm::ivec2 top_right{ 0, 0 };
    glm::ivec2 bottom_left{ 0, 0 };
    glm::ivec2 bottom_right{ 0, 0 };
};

} // namespace AoC::Problems
