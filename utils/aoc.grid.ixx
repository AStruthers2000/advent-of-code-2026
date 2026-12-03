////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Utilities for Grid<T>, directions, neighbors
////////////////////////////////////////////////////////////////////////////////////////////////////
module;

#include <cassert>
#include <glm/glm.hpp>

//--------------------------------------------------------------------------------------------------
export module aoc.grid;

import std;

export namespace AoC::Grid
{

enum class GridDirection
{
    UP,
    DOWN,
    LEFT,
    RIGHT,
    UP_LEFT,
    UP_RIGHT,
    DOWN_LEFT,
    DOWN_RIGHT,
};

auto to_string(GridDirection dir) -> std::string
{
    switch (dir)
    {
        case GridDirection::UP: return "UP";
        case GridDirection::DOWN: return "DOWN";
        case GridDirection::LEFT: return "LEFT";
        case GridDirection::RIGHT: return "RIGHT";
        case GridDirection::UP_LEFT: return "UP_LEFT";
        case GridDirection::UP_RIGHT: return "UP_RIGHT";
        case GridDirection::DOWN_LEFT: return "DOWN_LEFT";
        case GridDirection::DOWN_RIGHT: return "DOWN_RIGHT";
    }
    return "UNKNOWN";
}

template<typename TGrid>
class Grid
{
public:
    Grid() = default;

    Grid (glm::vec2 dims) : Grid(dims, TGrid{}) {}

    Grid(glm::vec2 dims, TGrid default_val)
    : m_dims(dims)
    {
        m_data.resize(dims.x * dims.y);
        std::fill(m_data.begin(), m_data.end(), default_val);
    }

    template<std::ranges::random_access_range TLines>
        requires std::convertible_to<std::ranges::range_reference_t<TLines>, std::string_view>
    Grid(TLines const& lines, std::function<TGrid(char)> translation_function)
    {
        std::size_t rows = std::ranges::size(lines);
        std::size_t cols = rows > 0 ? std::string_view{lines[0]}.size() : 0;
        m_dims = glm::vec2{ static_cast<float>(rows), static_cast<float>(cols) };

        m_data.resize(rows * cols);
        for (std::size_t i = 0; i < rows; ++i)
        {
            std::string_view line{lines[i]};
            assert(line.size() == cols);
            for (std::size_t j = 0; j < line.size(); ++j)
            {
                m_data[i * cols + j] = translation_function(line[j]);
            }
        }
    }

    std::optional<TGrid> at(glm::vec2 const& pos) const
    {
        int idx = flatten(pos);
        if (idx < 0 || idx >= m_data.size())
        {
            return std::nullopt;
        }
        return m_data[idx];
    }

    std::optional<std::vector<TGrid>> get_row(std::size_t row_num) const
    {
        std::size_t const start_idx = flatten({ row_num, 0 });
        std::size_t const count = m_dims.y;

        if (start_idx < 0 || start_idx + count >= m_data.size())
        {
            return std::nullopt;
        }

        std::vector<TGrid> row{ m_data.begin() + start_idx, m_data.begin() + start_idx + count };
        return row;
    }

    std::optional<std::vector<TGrid>> get_col(std::size_t col_num) const
    {
        std::size_t const start_idx = flatten({ 0, col_num });

        if (start_idx < 0 || start_idx >= m_dims.y)
        {
            return std::nullopt;
        }

        std::vector<TGrid> col{};
        for (std::size_t i = 0; i < m_dims.x; ++i)
        {
            col.push_back(m_data[flatten({ i, col_num })]);
        }
        return col;
    }

    std::size_t get_row_count() const
    {
        return m_dims.x;
    }

    std::size_t get_col_count() const
    {
        return m_dims.y;
    }

    bool in_bounds(glm::vec2 pos) const
    {
        int idx = flatten(pos);
        if (idx < 0 || idx >= m_data.size())
        {
            return false;
        }
        return true;
    }

    void for_each(std::function<void(TGrid&, glm::vec2)> process_element)
    {
        for (std::size_t i = 0; i < m_data.size(); ++i)
        {
            process_element(m_data[i], dimensionize(i));
        }
    }

    std::vector<std::tuple<TGrid, glm::vec2, GridDirection>> get_neighbors(glm::vec2 position, bool include_diagonals) const
    {
        if (!(position.x >= 0 && position.x < m_dims.x && position.y >= 0 && position.y < m_dims.y) ||
            std::floor(position.x) != position.x || std::floor(position.y) != position.y)
        {
            return {};
        }

        std::vector<std::pair<glm::vec2, GridDirection>> neighbor_offsets = {
                {{-1, 0},  GridDirection::UP},
                {{1,  0},  GridDirection::DOWN},
                {{0,  -1}, GridDirection::LEFT},
                {{0,  1},  GridDirection::RIGHT},
        };
        if (include_diagonals)
        {
            neighbor_offsets.push_back({{-1, -1}, GridDirection::UP_LEFT});
            neighbor_offsets.push_back({{-1,  1}, GridDirection::UP_RIGHT});
            neighbor_offsets.push_back({{1,  -1}, GridDirection::DOWN_LEFT});
            neighbor_offsets.push_back({{1,   1}, GridDirection::DOWN_RIGHT});
        }

        std::vector<std::tuple<TGrid, glm::vec2, GridDirection>> neighbors{};
        for (auto const& [offset, direction] : neighbor_offsets)
        {
            glm::vec2 pos{ position.x + offset.x, position.y + offset.y };
            if (pos.x >= 0 && pos.x < m_dims.x && pos.y >= 0 && pos.y < m_dims.y)
            {
                auto idx = flatten(pos);
                if (idx >= 0 && static_cast<std::size_t>(idx) < m_data.size())
                {
                    neighbors.emplace_back(m_data[idx], pos, direction);
                }
            }
        }

        return neighbors;
    }

private:
    int flatten(glm::vec2 pos) const
    {
        return static_cast<int>(m_dims.y * pos.x + pos.y);
    }

    glm::vec2 dimensionize(int idx) const
    {
        int const cols = static_cast<int>(m_dims.y);
        return glm::vec2{ static_cast<float>(idx / cols), static_cast<float>(idx % cols) };
    }

    glm::vec2 m_dims{};
    std::vector<TGrid> m_data{};
};

} // namespace AoC::Grid
