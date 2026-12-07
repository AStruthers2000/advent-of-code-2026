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
        for (auto const& line : m_lines)
        {
            auto classification = classify_line(line);
            m_nodes[classification.node_name] = std::move(classification);
        }

        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        glm::ivec2 loc = get_node_coords("SHOVEL");
        std::println("SHOVEL location=({}, {})", loc.x, loc.y);
        return 0;
    }

    std::optional<std::uint64_t> part2()
    {
        glm::ivec2 loc = get_node_coords("X");
        std::println("X location=({}, {})", loc.x, loc.y);
        return 0;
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

    std::vector<std::string> m_lines{};
    std::map<std::string, Classification> m_nodes{};
    std::map<std::string, glm::ivec2> m_positions{};
};

} // namespace AoC::Problems
