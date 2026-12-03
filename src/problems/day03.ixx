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

        m_trees.clear();
        m_grid.for_each([this](Tile& tile, glm::ivec2 pos)
        {
            if (tile == Tile::Tree)
            {
                m_trees.push_back(pos);
            }
        });
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::uint64_t square_count{ 0 };
        for (auto const& pos : m_trees)
        {
            for (int idx = 1; ; ++idx)
            {
                glm::ivec2 const right{ pos.x, pos.y + idx };
                glm::ivec2 const down{ pos.x + idx, pos.y };
                glm::ivec2 const diag{ pos.x + idx, pos.y + idx };
                if (!m_grid.in_bounds(diag))
                {
                    break;
                }

                if (m_grid.at(right) == Tile::Tree &&
                    m_grid.at(down) == Tile::Tree &&
                    m_grid.at(diag) == Tile::Tree)
                {
                    ++square_count;
                }
            }
        }
        return square_count;
    }

    std::optional<std::uint64_t> part2()
    {
        std::uint64_t square_count{ 0 };
        int const rows = static_cast<int>(m_grid.get_row_count());

        for (auto const& pos : m_trees)
        {
            for (int r_idx = pos.x; r_idx < rows; ++r_idx)
            {
                for (int c_idx = 0; c_idx < pos.y; ++c_idx)
                {
                    if (m_grid.at({ r_idx, c_idx }) == Tile::Tree)
                    {
                        glm::ivec2 delta = { r_idx - pos.x, pos.y - c_idx };
                        glm::ivec2 rot = { delta.y, delta.x };

                        glm::ivec2 r{ r_idx + rot.x, c_idx + rot.y };
                        glm::ivec2 s{ r.x - delta.x, r.y + delta.y };
                        if (m_grid.in_bounds(r) && m_grid.in_bounds(s))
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
    std::vector<glm::ivec2> m_trees{};
};

} // namespace AoC::Problems
