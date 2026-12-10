////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 10 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
module;
#include <glm/glm.hpp>
export module problems.day10;

import std;
import aoc;

export namespace AoC::Problems
{

class Day10
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(10, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        grids.clear();

        std::vector<std::vector<std::string>> grid_groups{};
        std::vector<std::string> lines{};
        for (auto const& line : m_lines)
        {
            if (line.empty())
            {
                grid_groups.emplace_back(std::move(lines));
                lines.clear();
                continue;
            }

            lines.emplace_back(std::move(line));
        }

        grid_groups.emplace_back(std::move(lines));
        lines.clear();

        for (auto const& grid_lines : grid_groups)
        {
            grids.emplace_back(grid_lines, [](char const& c)
            {
                if (c == '#') return Tile::Crystal;
                else if (c == '@') return Tile::Robot;
                else if (c == 'S') return Tile::Shelter;
                else return Tile::Path;
            });
        }

        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::uint64_t all_instructions{ 1 };

        for (auto& grid : grids)
        {
            std::uint64_t instructions{ 0 };
            grid.for_each([this, &grid, &instructions](Tile const& element, glm::ivec2 const& pos)
            {
                if (element == Tile::Robot)
                {
                    instructions += gimmie_shelter(pos, grid);
                }
            });
            all_instructions *= instructions;
        }

        return all_instructions;
    }

    std::optional<std::uint64_t> part2()
    {
        std::uint64_t all_instructions{ 1 };
        
        for (auto& grid : grids)
        {
            std::vector<glm::ivec2> start_positions{};
            grid.for_each([this, &grid, &start_positions](Tile const& element, glm::ivec2 const& pos)
            {
                if (element == Tile::Robot) start_positions.push_back(pos);
            });
            all_instructions *= oh_im_gonna_fade_away(start_positions, grid);
        }

        return all_instructions;
    }

private:
    enum class Tile
    {
        Path,
        Crystal,
        Robot,
        Shelter,
    };

    std::size_t gimmie_shelter(glm::ivec2 const& start, AoC::Grid::Grid<Tile> const& grid)
    {
        std::queue<glm::ivec2> open_list;
        std::unordered_map<glm::ivec2, glm::ivec2, AoC::Math::VecHash> visited;
        
        visited[start] = start;
        open_list.push(start);

        while (!open_list.empty())
        {
            glm::ivec2 current_pos = open_list.front();
            open_list.pop();

            if (grid.at(current_pos) == Tile::Shelter)
            {
                std::vector<glm::ivec2> path;
                while (current_pos != start)
                {
                    path.push_back(current_pos);
                    current_pos = visited[current_pos];
                }
                return path.size();
            }

            for (auto const& [neighbor, pos, dir] : grid.get_neighbors(current_pos, false))
            {
                if (!visited.contains(pos) && neighbor != Tile::Crystal)
                {
                    open_list.push(pos);
                    visited[pos] = current_pos;
                }
            }
        }
        return 0;
    }

    using BroadcastCoords = std::vector<glm::ivec2>;

    struct BroadcastCoordsHash
    {
        std::size_t operator()(BroadcastCoords const& coords) const noexcept
        {
            std::size_t seed = 0;
            for (auto const& pos : coords)
            {
                seed ^= AoC::Math::VecHash{}(pos) + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
            }
            return seed;
        }
    };

    std::size_t oh_im_gonna_fade_away(BroadcastCoords const& start, AoC::Grid::Grid<Tile> const& grid)
    {
        auto try_move_robot = [&grid](glm::ivec2 const& pos, AoC::Grid::GridDirection const& dir) -> glm::ivec2
        {
            glm::ivec2 offset{ 0, 0 };
            if (dir == AoC::Grid::GridDirection::LEFT) offset = { 0, -1 };
            else if (dir == AoC::Grid::GridDirection::RIGHT) offset = { 0, 1 };
            else if (dir == AoC::Grid::GridDirection::UP) offset = { -1, 0 };
            else if (dir == AoC::Grid::GridDirection::DOWN) offset = { 1, 0 };

            if (grid.at(pos + offset) != Tile::Crystal) return pos + offset;
            return pos;
        };

        std::queue<BroadcastCoords> open_list;
        std::unordered_map<BroadcastCoords, int, BroadcastCoordsHash> visited;

        visited[start] = 0;
        open_list.push(start);

        while (!open_list.empty())
        {
            BroadcastCoords current = open_list.front();
            open_list.pop();

            // Check if all positions are at a shelter
            bool all_at_shelter{ true };
            for (std::size_t i = 0; i < current.size(); ++i)
            {
                all_at_shelter &= grid.at(current[i]) == Tile::Shelter;
            }
            if (all_at_shelter)
            {
                return visited[current];
            }

            // Add next step
            using AoC::Grid::GridDirection;
            for (auto const& dir : { GridDirection::UP, GridDirection::DOWN, GridDirection::LEFT, GridDirection::RIGHT, })
            {
                std::vector<glm::ivec2> next{};
                next.reserve(current.size());

                for (auto const& pos : current)
                {
                    next.push_back(try_move_robot(pos, dir));
                }

                if (!visited.contains(next))
                {
                    open_list.push(next);
                    visited[next] = visited[current] + 1;
                }
            }
        }

        return 0;
    }

    std::vector<std::string> m_lines{};
    std::vector<AoC::Grid::Grid<Tile>> grids{};
};

} // namespace AoC::Problems
