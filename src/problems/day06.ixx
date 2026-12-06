////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 06 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
module;
#include <glm/glm.hpp>
export module problems.day06;

import std;
import aoc;

export namespace AoC::Problems
{

class Day06
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(6, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        // Create edges of graph
        for (auto const& line : m_lines)
        {
            auto split = AoC::Parse::split(line, "-");
            std::optional<int> light = AoC::Parse::to_int<int>(split[0]);
            auto split_connections = AoC::Parse::split(split[1], ",");
            std::vector<std::optional<int>> connections;
            connections.reserve(split_connections.size());
            for (auto const& connection : split_connections)
            {
                connections.push_back(AoC::Parse::to_int<int>(connection));
            }

            if (light.has_value())
            {
                for (auto const& connection : connections)
                {
                    if (connection.has_value())
                    {
                        m_lights[light.value()].emplace(connection.value());
                        m_lights[connection.value()].emplace(light.value());
                    }
                }
            }
        }

        // Calculate distances using BFS
        std::size_t idx{ 0 };
        for (std::size_t i = 0; i < m_lights.size(); ++i)
        {
            if (m_lights[i].size() == 2)
            {
                corners[idx++] = i;
            }
        }

        calc_distances(corners[0], dist_a);
        calc_distances(corners[1], dist_b);
        calc_distances(corners[2], dist_c);
        calc_distances(corners[3], dist_d);

        // Find first diagonal
        diag_1 = {0, 1};
        int max_dist = dist_a[corners[1]];
        for (int j = 2; j <= 3; ++j)
        {
            if (dist_a[corners[j]] > max_dist)
            {
                max_dist = dist_a[corners[j]];
                diag_1.second = j;
            }
        }

        // Find second diagonal
        if (diag_1 == std::pair<int, int>{0, 1})      diag_2 = {2, 3};
        else if (diag_1 == std::pair<int, int>{0, 2}) diag_2 = {1, 3};
        else if (diag_1 == std::pair<int, int>{0, 3}) diag_2 = {1, 2};
        else std::println("Uhh");

        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::array<std::array<int, 2250> const*, 4> dists{ &dist_a, &dist_b, &dist_c, &dist_d };
        auto const& diag_1_a = *dists[diag_1.first];
        auto const& diag_1_b = *dists[diag_1.second];
        auto const& diag_2_a = *dists[diag_2.first];
        auto const& diag_2_b = *dists[diag_2.second];

        int middle = 0;
        for (std::size_t v = 0; v < m_lights.size(); ++v)
        {
            if (!m_lights[v].empty())
            {
                if (diag_1_a[v] == diag_1_b[v] &&
                    diag_2_a[v] == diag_2_b[v])
                {
                    middle = static_cast<int>(v);
                    break;
                }
            }
        }

        return static_cast<std::uint64_t>(middle);
    }

    std::optional<std::uint64_t> part2()
    {
        // Calculate the canonical position for every vertex
        int a    = corners[0];             // local origin
        int p    = corners[diag_2.first];  // corner adjacent to A
        int side = dist_a[p];              // equals n - 1

        std::array<std::array<int, 2250> const*, 4> dists{ &dist_a, &dist_b, &dist_c, &dist_d };
        auto const& dist_p = *dists[diag_2.first];

        auto local_coords = [this, &dist_p, &side](int v) -> glm::ivec2
        {
            int dist_from_a = dist_a[v];
            int dist_from_p = dist_p[v];
            int col = (dist_from_a - dist_from_p + side) / 2;
            int row = dist_from_a - col;
            return glm::ivec2{ row, col };
        };

        // Find the actual orientation from the 3 known anchors
        auto loc_1 = local_coords(1);
        auto loc_2 = local_coords(2);
        auto loc_3 = local_coords(3);

        glm::ivec2 target_1{ 47, 30 };
        glm::ivec2 target_2{ 29, 59 };
        glm::ivec2 target_3{ 56, 35 };

        auto candidate_rotations = [](glm::ivec2 const& coords) -> std::vector<glm::ivec2>
        {
            return { {  coords.x,  coords.y },
                        {  coords.y,  coords.x },
                        { -coords.x,  coords.y },
                        {  coords.x, -coords.y },
                        { -coords.x, -coords.y },
                        { -coords.y,  coords.x },
                        {  coords.y, -coords.x },
                        { -coords.y, -coords.x },
            };
        };

        auto rotations_1 = candidate_rotations(loc_1);
        auto rotations_2 = candidate_rotations(loc_2);
        auto rotations_3 = candidate_rotations(loc_3);

        // found.first = index in candidate rotations map, found.second = candidate translation
        std::pair<std::size_t, glm::ivec2> found{ 0, {} };
        for (std::size_t i = 0; i < rotations_1.size(); ++i)
        {
            glm::ivec2 t = target_1 - rotations_1[i];

            if (t + rotations_2[i] == target_2 && t + rotations_3[i] == target_3)
            {
                found = { i, t };
                break;
            }
        }

        // Place the target vertex with the appropriate rotation
        glm::ivec2 canon_target = local_coords(2026);
        glm::ivec2 rotated_target = found.second + candidate_rotations(canon_target)[found.first];

        // std::println("Coordinates for ID=2026: ({}, {})", rotated_target.x, rotated_target.y);

        return rotated_target.x * 100 + rotated_target.y;
    }

private:
    void calc_distances(int start, std::array<int, 2250>& out)
    {
        std::queue<int> open_list;
        std::unordered_map<int, int> visited;
        std::ranges::fill(out, -1);

        visited[start] = start;
        open_list.push(start);
        out[start] = 0;

        while (!open_list.empty())
        {
            int current_idx = open_list.front();
            open_list.pop();

            for (int const& neighbor : m_lights[current_idx])
            {
                if (!visited.contains(neighbor))
                {
                    open_list.push(neighbor);
                    visited[neighbor] = current_idx;
                    out[neighbor] = out[current_idx] + 1;
                }
            }
        }
    }

    std::vector<std::string> m_lines{};
    std::array<std::set<int>, 2250> m_lights{};
    std::array<int, 4> corners{};
    std::array<int, 2250> dist_a{};
    std::array<int, 2250> dist_b{};
    std::array<int, 2250> dist_c{};
    std::array<int, 2250> dist_d{};
    std::pair<int, int> diag_1{};
    std::pair<int, int> diag_2{};
};

} // namespace AoC::Problems
