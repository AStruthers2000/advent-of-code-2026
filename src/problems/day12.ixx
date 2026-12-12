////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 12 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
module;
#include <glm/glm.hpp>
export module problems.day12;

import std;
import aoc;

export namespace AoC::Problems
{

class Day12
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Example)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(12, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        int blank_line_count{ 0 };

        Room room{};
        std::vector<std::string_view> grid_lines{};

        auto build_recursive = [&]()
        {
            room.recursive_mode = AoC::Grid::Grid<char>(grid_lines, [](char const& c){ return c; });
        };

        auto build_mundane = [&]()
        {
            room.mundane_mode = AoC::Grid::Grid<Tile>(grid_lines, [](char const& c)
            {
                if (c == '#')
                {
                    return Tile::Wall;
                }
                else
                {
                    return Tile::EmptySpace;
                }
            });
        };

        for (auto const& line : m_lines)
        {
            if (AoC::Parse::starts_with(line, "Room"))
            {
                // Two blank lines follow the mundane grid, so the previous room is complete.
                if (blank_line_count == 4)
                {
                    blank_line_count = 0;
                    populate_mundane_distances(room);
                    rooms[room.name] = room;
                    room = Room{};
                    grid_lines.clear();
                }

                room.name = AoC::Parse::split(line, "\"")[1][0];
                continue;
            }

            if (line.empty())
            {
                blank_line_count++;

                if (!grid_lines.empty())
                {
                    if (blank_line_count == 2)
                    {
                        build_recursive();
                    }
                    else
                    {
                        build_mundane();
                    }

                    grid_lines.clear();
                }

                continue;
            }

            grid_lines.push_back(line);
        }

        // The final room has no trailing blank lines, so its mundane grid is still pending
        if (!grid_lines.empty())
        {
            build_mundane();
        }

        populate_mundane_distances(room);
        rooms[room.name] = room;
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        // std::println("Rooms: {}", rooms.size());
        // for (auto const& [name, room] : rooms)
        // {
        //     std::println("Room: {}", name);

        //     room.recursive_mode.print_grid([](char const& element){ return element; });
        //     room.mundane_mode.print_grid([](Tile const& element)
        //     {
        //         switch (element)
        //         {
        //             case Tile::EmptySpace: return '.';
        //             case Tile::Wall: return '#';
        //         }
        //         return '?';
        //     });
        // }
        for (auto& [name, room] : rooms)
        {
            std::println("Room: {}", name);
            std::println("Distance between  left and right: {}", room.mundane_astar[Doors::LeftRight]);
            std::println("Distance between  left and    up: {}", room.mundane_astar[Doors::LeftUp]);
            std::println("Distance between  left and  down: {}", room.mundane_astar[Doors::LeftDown]);
            std::println("Distance between right and    up: {}", room.mundane_astar[Doors::RightUp]);
            std::println("Distance between right and  down: {}", room.mundane_astar[Doors::RightDown]);
            std::println("Distance between    up and  down: {}", room.mundane_astar[Doors::UpDown]);
            std::println();
        }
        return std::nullopt; // TODO: implement day 12 part 1
    }

    std::optional<std::uint64_t> part2()
    {
        return std::nullopt; // TODO: implement day 12 part 2
    }

private:
    enum class Tile
    {
        EmptySpace,
        Wall,
    };

    enum class Doors
    {
        LeftRight,
        LeftUp,
        LeftDown,
        RightUp,
        RightDown,
        UpDown,
    };

    struct Room
    {
        char name{};
        AoC::Grid::Grid<char> recursive_mode{};
        AoC::Grid::Grid<Tile> mundane_mode{};
        std::map<Doors, std::uint64_t> mundane_astar
        {
            { Doors::LeftRight, 0 },
            { Doors::LeftUp, 0 },
            { Doors::LeftDown, 0 },
            { Doors::RightUp, 0 },
            { Doors::RightDown, 0 },
            { Doors::UpDown, 0 },
        };
    };

    struct Node
    {
        int f;
        int g;
        glm::ivec2 pos;
    };

    struct NodeCompare
    {
        bool operator()(Node const& a, Node const& b) const noexcept
        {
            return a.f != b.f ? a.f > b.f : a.g < b.g;
        }
    };

    std::optional<std::size_t> mundane_astar(Room const& room, glm::ivec2 const& start, glm::ivec2 const& end)
    {
        std::priority_queue<Node, std::vector<Node>, NodeCompare> open_list;
        std::unordered_map<glm::ivec2, int, AoC::Math::VecHash> closed_list;

        closed_list[start] = 0;
        open_list.push({ AoC::Math::manhattan_distance(start, end), 0, start });

        while (!open_list.empty())
        {
            Node current = open_list.top();
            open_list.pop();

            if (current.g > closed_list[current.pos]) continue;

            if (AoC::Math::manhattan_distance(current.pos, end) == 0)
            {
                return static_cast<std::size_t>(current.g);
            }

            for (auto const& [neighbor, pos, dir] : room.mundane_mode.get_neighbors(current.pos, false))
            {
                int const g = current.g + 1;
                if (neighbor == Tile::EmptySpace && (!closed_list.contains(pos) || g < closed_list[pos]))
                {
                    closed_list[pos] = g;
                    int const f = g + AoC::Math::manhattan_distance(pos, end);
                    open_list.push({ f, g, std::move(pos) });
                }
            }
        }

        return std::nullopt;
    }

    void populate_mundane_distances(Room& room)
    {
        int const mid_row  = static_cast<int>(room.mundane_mode.get_row_count()) / 2;
        int const mid_col  = static_cast<int>(room.mundane_mode.get_col_count()) / 2;
        int const last_row = static_cast<int>(room.mundane_mode.get_row_count()) - 1;
        int const last_col = static_cast<int>(room.mundane_mode.get_col_count()) - 1;

        glm::ivec2 left{ mid_row, 0 };
        glm::ivec2 right{ mid_row, last_col };
        glm::ivec2 up{ 0, mid_col };
        glm::ivec2 down{ last_row, mid_col };

        room.mundane_astar[Doors::LeftRight] = mundane_astar(room,  left, right).value_or(999'999'999'999);
        room.mundane_astar[Doors::LeftUp]    = mundane_astar(room,  left,    up).value_or(999'999'999'999);
        room.mundane_astar[Doors::LeftDown]  = mundane_astar(room,  left,  down).value_or(999'999'999'999);
        room.mundane_astar[Doors::RightUp]   = mundane_astar(room, right,    up).value_or(999'999'999'999);
        room.mundane_astar[Doors::RightDown] = mundane_astar(room, right,  down).value_or(999'999'999'999);
        room.mundane_astar[Doors::UpDown]    = mundane_astar(room,    up,  down).value_or(999'999'999'999);
    }

    std::vector<std::string> m_lines{};
    std::map<char, Room> rooms{};
};

} // namespace AoC::Problems
