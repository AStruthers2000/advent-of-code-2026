////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 07 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
module;
#include <glm/glm.hpp>
export module problems.day07;

import std;
import aoc;

export namespace AoC::Problems
{

class Day07
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(7, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        m_classifications.clear();
        m_classifications.reserve(m_lines.size());
        m_nodes.clear();
        m_all_node_names.clear();
        for (auto const& line : m_lines)
        {
            auto& classification = m_classifications.emplace_back(classify_line(line));

            // Build set of all node names
            m_all_node_names.emplace(classification.node_name);
            if (classification.relativity == Relativity::Between)
            {
                auto const& between = std::get<std::array<std::string, 2>>(classification.relativity_info);
                m_all_node_names.emplace(between[0]);
                m_all_node_names.emplace(between[1]);
            }
            else if (classification.relativity == Relativity::Offset)
            {
                m_all_node_names.emplace(classification.offset_from_node.value());
            }

            // Index of the line that describes this node (if a node has several lines, the last one wins)
            m_nodes[classification.node_name] = m_classifications.size() - 1;
        }

        // Precompute each node's column index (its position in the sorted set) for O(log n) lookups
        m_columns.clear();
        std::size_t column = 0;
        for (auto const& name : m_all_node_names)
        {
            m_columns.emplace(name, column++);
        }

        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        m_positions.clear();
        glm::ivec2 loc = get_node_coords("SHOVEL");
        // std::println("SHOVEL location=({}, {})", loc.x, loc.y);
        return loc.x * 100'000 + loc.y;
    }

    std::optional<std::uint64_t> part2()
    {
        m_system.clear();
        build_system();

        auto solve_for = [this](std::string const& node) -> std::optional<glm::ivec2>
        {
            auto system = AoC::Solver::solve_linear_system(std::move(m_system), m_all_node_names.size());
            if (!system.has_value()) return std::nullopt;

            auto const& solution = *system;

            auto const col = name_to_column(node);
            auto const pos = solution.value(col);
            if (!pos.has_value()) return std::nullopt;
            
            int x = static_cast<int>(std::llround(pos.value()[0]));
            int y = static_cast<int>(std::llround(pos.value()[1]));
            glm::ivec2 coords{ x, y };
            return coords;
        };

        auto val = solve_for("X");
        if (!val.has_value()) return std::nullopt;

        glm::ivec2 loc = val.value();
        // std::println("X location=({}, {})", loc.x, loc.y);
        return loc.x * 100'000 + loc.y;
    }

private:
    enum class Relativity
    {
        ExactLocation,
        Offset,
        Between,
    };

    struct Classification
    {
        std::string node_name;
        Relativity relativity;
        std::variant<glm::ivec2, std::array<std::string, 2>> relativity_info;
        std::optional<std::string> offset_from_node;
    };

    Classification classify_line(std::string_view line) const
    {
        auto const split = AoC::Parse::split(line, " ");
        auto node = std::string{ split[0] };
        auto ints = AoC::Parse::extract_ints<int>(line);
        if (ints.empty())
        {
            return { node, Relativity::Between, std::array<std::string, 2>{ std::string{ split[3] }, std::string{ split[5] } }, std::nullopt };
        }
        else
        {
            if (line.contains("at")) return { node, Relativity::ExactLocation, glm::ivec2{ ints[0], ints[1] }, std::nullopt };
            else return { node, Relativity::Offset, glm::ivec2{ ints[0], ints[1] }, std::string{ split[4] } };
        }
    }

    glm::ivec2 get_node_coords(std::string const& node_name)
    {
        if (auto const it = m_positions.find(node_name); it != m_positions.end()) return it->second;

        auto const node_it = m_nodes.find(node_name);
        if (node_it == m_nodes.end())
        {
            std::println("We don't know anything about node {}", node_name);
            return {};
        }

        Classification const& node = m_classifications[node_it->second];
        switch (node.relativity)
        {
            case Relativity::ExactLocation:
            {
                auto pos = std::get<glm::ivec2>(node.relativity_info);
                m_positions[node_name] = pos;
                return pos;
            }
            case Relativity::Between:
            {
                auto const& between = std::get<std::array<std::string, 2>>(node.relativity_info);
                glm::ivec2 left = get_node_coords(between[0]);
                glm::ivec2 right = get_node_coords(between[1]);
                glm::ivec2 pos{ (left.x + right.x) / 2, (left.y + right.y) / 2 };
                m_positions[node_name] = pos;
                return pos;
            }
            case Relativity::Offset:
            {
                glm::ivec2 parent = get_node_coords(node.offset_from_node.value());
                glm::ivec2 offset = std::get<glm::ivec2>(node.relativity_info);
                glm::ivec2 pos{ parent.x + offset.x, parent.y + offset.y };
                m_positions[node_name] = pos;
                return pos;
            }
            default:
            {
                std::println("Uhh");
                return { 0, 0 };
            }
        }
    }

    void build_system()
    {
        // One row per classified line, with m_all_node_names.size() + 2 columns per row
        m_system.resize(m_classifications.size());

        std::size_t const num_nodes = m_all_node_names.size();
        std::size_t const x_col = num_nodes;
        std::size_t const y_col = x_col + 1;

        for (std::size_t row = 0; row < m_system.size(); ++row)
        {
            m_system[row].resize(num_nodes + 2, 0);
            Classification const& node = m_classifications[row];
            switch (node.relativity)
            {
                case Relativity::ExactLocation:
                {
                    glm::ivec2 pos = std::get<glm::ivec2>(node.relativity_info);
                    m_system[row][name_to_column(node.node_name)] = 1;
                    m_system[row][x_col] = pos.x;
                    m_system[row][y_col] = pos.y;
                    break;
                }
                case Relativity::Between:
                {
                    auto const& between = std::get<std::array<std::string, 2>>(node.relativity_info);
                    m_system[row][name_to_column(node.node_name)] = 2;
                    m_system[row][name_to_column(between[0])] = -1;
                    m_system[row][name_to_column(between[1])] = -1;
                    m_system[row][x_col] = 0;
                    m_system[row][y_col] = 0;
                    break;
                }
                case Relativity::Offset:
                {
                    std::string const& parent = node.offset_from_node.value();
                    glm::ivec2 offset = std::get<glm::ivec2>(node.relativity_info);
                    m_system[row][name_to_column(node.node_name)] = 1;
                    m_system[row][name_to_column(parent)] = -1;
                    m_system[row][x_col] = offset.x;
                    m_system[row][y_col] = offset.y;
                    break;
                }
            }
        }
    }

    std::size_t name_to_column(std::string const& name) const
    {
        return m_columns.at(name);
    }

    std::vector<std::string> m_lines{};
    std::vector<Classification> m_classifications{}; // one per input line, in input order
    std::map<std::string, std::size_t> m_nodes{};    // node name -> index into m_classifications
    std::map<std::string, glm::ivec2> m_positions{};

    std::vector<std::vector<double>> m_system{};
    std::set<std::string> m_all_node_names{};
    std::map<std::string, std::size_t> m_columns{};
};

} // namespace AoC::Problems
