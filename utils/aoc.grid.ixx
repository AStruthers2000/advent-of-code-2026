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

    /// Dimensions are (rows, cols); positions are (row, col).
    Grid(glm::ivec2 dims) : Grid(dims, TGrid{}) {}

    Grid(glm::ivec2 dims, TGrid default_val)
    : m_dims(dims)
    {
        assert(dims.x >= 0 && dims.y >= 0);
        m_data.assign(dims.x, std::vector<TGrid>(dims.y, default_val));
    }

    template<std::ranges::random_access_range TLines>
        requires std::convertible_to<std::ranges::range_reference_t<TLines>, std::string_view>
    Grid(TLines const& lines, std::function<TGrid(char)> translation_function)
    {
        std::size_t rows = std::ranges::size(lines);
        std::size_t cols = rows > 0 ? std::string_view{lines[0]}.size() : 0;
        m_dims = glm::ivec2{ static_cast<int>(rows), static_cast<int>(cols) };

        m_data.assign(rows, std::vector<TGrid>(cols));
        for (std::size_t i = 0; i < rows; ++i)
        {
            std::string_view line{lines[i]};
            assert(line.size() == cols);
            for (std::size_t j = 0; j < line.size(); ++j)
            {
                m_data[i][j] = translation_function(line[j]);
            }
        }
    }

    bool in_bounds(glm::ivec2 const& pos) const
    {
        return pos.x >= 0 && pos.x < m_dims.x && pos.y >= 0 && pos.y < m_dims.y;
    }

    std::optional<TGrid> at(glm::ivec2 const& pos) const
    {
        if (!in_bounds(pos))
        {
            return std::nullopt;
        }
        return m_data[pos.x][pos.y];
    }

    TGrid* get(glm::ivec2 const& pos)
    {
        if (!in_bounds(pos))
        {
            return nullptr;
        }
        return &m_data[pos.x][pos.y];
    }

    bool set(glm::ivec2 const& pos, TGrid const& value)
    {
        if (!in_bounds(pos))
        {
            return false;
        }
        m_data[pos.x][pos.y] = value;
        return true;
    }

    std::optional<std::vector<TGrid>> get_row(std::size_t row_num) const
    {
        if (row_num >= m_data.size())
        {
            return std::nullopt;
        }
        return m_data[row_num];
    }

    std::optional<std::vector<TGrid>> get_col(std::size_t col_num) const
    {
        if (col_num >= get_col_count())
        {
            return std::nullopt;
        }

        std::vector<TGrid> col{};
        col.reserve(m_data.size());
        for (auto const& row : m_data)
        {
            col.push_back(row[col_num]);
        }
        return col;
    }

    std::size_t get_row_count() const
    {
        return static_cast<std::size_t>(m_dims.x);
    }

    std::size_t get_col_count() const
    {
        return static_cast<std::size_t>(m_dims.y);
    }

    void for_each(std::function<void(TGrid&, glm::ivec2)> process_element)
    {
        for (int r = 0; r < m_dims.x; ++r)
        {
            for (int c = 0; c < m_dims.y; ++c)
            {
                process_element(m_data[r][c], glm::ivec2{ r, c });
            }
        }
    }

    std::vector<std::tuple<TGrid, glm::ivec2, GridDirection>> get_neighbors(glm::ivec2 position, bool include_diagonals) const
    {
        if (!in_bounds(position))
        {
            return {};
        }

        std::vector<std::pair<glm::ivec2, GridDirection>> neighbor_offsets = {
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

        std::vector<std::tuple<TGrid, glm::ivec2, GridDirection>> neighbors{};
        for (auto const& [offset, direction] : neighbor_offsets)
        {
            glm::ivec2 const pos = position + offset;
            if (in_bounds(pos))
            {
                neighbors.emplace_back(m_data[pos.x][pos.y], pos, direction);
            }
        }

        return neighbors;
    }

    void print_grid(std::function<char(TGrid const&)> const& decode) const
    {
        for (int r = 0; r < m_dims.x; ++r)
        {
            for (int c = 0; c < m_dims.y; ++c)
            {
                std::print("{}", decode(m_data[r][c]));
            }
            std::println();
        }
    }

private:
    glm::ivec2 m_dims{};
    std::vector<std::vector<TGrid>> m_data{};
};

} // namespace AoC::Grid
