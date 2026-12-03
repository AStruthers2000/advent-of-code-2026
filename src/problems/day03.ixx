////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 03 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day03;

import std;
import aoc;

export namespace AoC::Problems
{

class Day03
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(3, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        m_grid = AoC::Grid::Grid<Tile>(m_lines, [](char c)
        {
            if (c == '#') return Tile::Tree;
            else return Tile::Ground;
        });
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::uint64_t square_count{ 0 };
        m_grid.for_each([&square_count, this](Tile& tile, glm::vec2 pos)
        {
            if (tile == Tile::Tree)
            {
                auto const row = static_cast<std::size_t>(pos.x);
                auto const col = static_cast<std::size_t>(pos.y);
                auto const max_side = std::min(m_grid.get_row_count() - row, m_grid.get_col_count() - col);

                for (std::size_t idx = 1; idx < max_side; ++idx)
                {
                    if (m_grid.at({ row, col + idx }) == Tile::Tree &&
                        m_grid.at({ row + idx, col }) == Tile::Tree &&
                        m_grid.at({ row + idx, col + idx }) == Tile::Tree)
                    {
                        ++square_count;
                    }
                }
            }
        });

        return square_count;
    }

    std::optional<std::uint64_t> part2()
    {
        std::uint64_t square_count{ 0 };
        m_grid.for_each([&square_count, this](Tile& tile, glm::vec2 pos)
        {
            if (tile == Tile::Tree)
            {
                auto const row = static_cast<std::size_t>(pos.x);
                auto const col = static_cast<std::size_t>(pos.y);

                for (std::size_t r_idx = row; r_idx < m_grid.get_row_count(); ++r_idx)
                {
                    for (std::size_t c_idx = 0; c_idx < col; ++c_idx)
                    {
                        if (m_grid.at({ r_idx, c_idx }) == Tile::Tree)
                        {
                            glm::vec2 delta = { r_idx - row, col - c_idx };
                            glm::vec2 rot = { delta.y, delta.x };

                            glm::vec2 r{ r_idx + rot.x, c_idx + rot.y };
                            glm::vec2 s{ r.x - delta.x, r.y + delta.y };
                            if (r.x >= 0 && r.x < m_grid.get_row_count() &&
                                s.x >= 0 && s.x < m_grid.get_row_count() &&
                                r.y >= 0 && r.y < m_grid.get_col_count() &&
                                s.y >= 0 && s.y < m_grid.get_col_count())
                            {
                                if (m_grid.at(r) == Tile::Tree &&
                                    m_grid.at(s) == Tile::Tree)
                                {
                                    square_count++;
                                }
                            }
                        }
                    }
                }
            }
        });

        return square_count;
    }

private:
    enum class Tile
    {
        Tree,
        Ground
    };

    std::vector<std::string> m_lines{};
    AoC::Grid::Grid<Tile> m_grid{};
};

} // namespace AoC::Problems
