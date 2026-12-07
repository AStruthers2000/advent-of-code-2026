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
        m_nodes.clear();
        for (auto const& line : m_lines)
        {
            auto classification = classify_line(line);
            m_nodes[classification.node_name] = std::move(classification);
            // if (classification.relativity == Relativity::ExactLocation)
            // {
            //     glm::ivec2 pos = std::get<glm::ivec2>(classification.relativity_info);
            //     m_known[classification.node_name] = pos;
            // }
            // else
            // {
            //     m_constraints.push_back(std::move(classification));
            // }
        }

        // solve_nodes();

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
        // glm::ivec2 loc = m_known["X"];
        // std::println("X location=({}, {})", loc.x, loc.y);
        return std::nullopt;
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
        auto node = std::string{ AoC::Parse::split(line, " ")[0] } ;
        auto ints = AoC::Parse::extract_ints<int>(line);
        if (ints.empty())
        {
            auto split = AoC::Parse::split(line, " ");
            return { node, Relativity::Between, std::array<std::string, 2>{ std::string{ split[3] }, std::string{ split[5] } }, std::nullopt };
        }
        else
        {
            if (line.contains("at")) return { node, Relativity::ExactLocation, glm::ivec2{ ints[0], ints[1] }, std::nullopt };
            else return { node, Relativity::Offset, glm::ivec2{ ints[0], ints[1] }, std::string{ AoC::Parse::split(line, " ")[4] } };
        }
    }

    glm::ivec2 get_node_coords(std::string const& node_name)
    {
        if (m_positions.contains(node_name)) return m_positions[node_name];

        if (!m_nodes.contains(node_name))
        {
            std::println("We don't know anything about node {}", node_name);
            return {};
        }

        Classification node = m_nodes[node_name];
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
                auto between = std::get<std::array<std::string, 2>>(node.relativity_info);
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

    // void solve_nodes()
    // {
    //     bool progress = true;
    //     while (progress)
    //     {
    //         progress = false;
    //         for (auto const& node : m_constraints)
    //         {
    //             if (node.relativity == Relativity::Offset)
    //             {
    //                 std::string const& parent = node.offset_from_node.value();
    //                 glm::ivec2 offset = std::get<glm::ivec2>(node.relativity_info);
    //                 if (m_known.contains(node.node_name) && !m_known.contains(parent))
    //                 {
    //                     m_known[parent] = m_known[node.node_name] - offset;
    //                     progress = true;
    //                 }
    //                 else if (m_known.contains(parent) && !m_known.contains(node.node_name))
    //                 {
    //                     m_known[node.node_name] = m_known[parent] + offset;
    //                     progress = true;
    //                 }
    //             }
    //             else if (node.relativity == Relativity::Between)
    //             {
    //                 auto between = std::get<std::array<std::string, 2>>(node.relativity_info);
    //                 std::string const& left = between[0];
    //                 std::string const& right = between[1];
    //                 if (m_known.contains(left) && m_known.contains(right) && !m_known.contains(node.node_name))
    //                 {
    //                     glm::ivec2 a = m_known[left];
    //                     glm::ivec2 b = m_known[right];
    //                     m_known[node.node_name] = glm::ivec2{ (a.x + b.x) / 2, (a.y + b.y) / 2 };
    //                     progress = true;
    //                 }
    //                 else if (m_known.contains(node.node_name) && m_known.contains(left) && !m_known.contains(right))
    //                 {
    //                     glm::ivec2 c = m_known[node.node_name];
    //                     glm::ivec2 a = m_known[left];
    //                     m_known[right] = 2 * c - a;
    //                     progress = true;
    //                 }
    //                 else if (m_known.contains(node.node_name) && m_known.contains(right) && !m_known.contains(left))
    //                 {
    //                     glm::ivec2 c = m_known[node.node_name];
    //                     glm::ivec2 b = m_known[right];
    //                     m_known[left] = 2 * c - b;
    //                     progress = true;
    //                 }
    //             }
    //         }
    //     }
    // }

    std::vector<std::string> m_lines{};
    std::map<std::string, Classification> m_nodes{};
    std::map<std::string, glm::ivec2> m_positions{};


    // std::vector<Classification> m_constraints{};
    // std::map<std::string, glm::ivec2> m_known{};
};

} // namespace AoC::Problems
