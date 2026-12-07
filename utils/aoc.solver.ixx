////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Simplex/ILP solver utilities
////////////////////////////////////////////////////////////////////////////////////////////////////
export module aoc.solver;

import std;

export namespace AoC::Solver
{

/// @brief Reduced row echelon form of a linear system A·x = B, where B may have several columns.
struct LinearSystem
{
    /// Non-zero rows of the RREF, each laid out as [coefficients (num_variables) | right-hand sides].
    std::vector<std::vector<double>> rows;

    /// pivot_columns[i] is the variable solved by rows[i].
    std::vector<std::size_t> pivot_columns;
    std::size_t num_variables{};
    double epsilon{};

    std::size_t rank() const { return pivot_columns.size(); }

    /// @brief A variable is uniquely determined if it is a pivot and its row involves no free variables.
    bool is_determined(std::size_t variable) const { return determining_row(variable).has_value(); }

    /// @brief Value of a uniquely determined variable, one entry per right-hand-side column.
    std::optional<std::vector<double>> value(std::size_t variable) const
    {
        auto const row = determining_row(variable);
        if (!row) return std::nullopt;

        auto const& r = rows[*row];
        return std::vector<double>(r.begin() + static_cast<std::ptrdiff_t>(num_variables), r.end());
    }

private:
    std::optional<std::size_t> determining_row(std::size_t variable) const
    {
        auto const it = std::ranges::find(pivot_columns, variable);
        if (it == pivot_columns.end()) return std::nullopt;

        auto const row = static_cast<std::size_t>(it - pivot_columns.begin());
        for (std::size_t col = 0; col < num_variables; ++col)
        {
            if (col != variable && std::abs(rows[row][col]) > epsilon) return std::nullopt;
        }
        return row;
    }
};

////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Gauss-Jordan elimination with partial pivoting.
///
/// Works for square, over-determined and under-determined systems. The system is not required to
/// have a unique solution; use LinearSystem::is_determined / value to query individual variables.
///
/// @param augmented_matrix - Rows of [A | B]. A has num_variables columns; every remaining column
///                           is a right-hand side solved simultaneously (e.g. x and y coordinates).
/// @param num_variables    - Number of coefficient columns.
/// @param epsilon          - Tolerance used to treat values as zero.
///
/// @return The reduced system, or std::nullopt if the input is malformed or the equations are
///         inconsistent.
////////////////////////////////////////////////////////////////////////////////////////////////////
std::optional<LinearSystem> solve_linear_system(std::vector<std::vector<double>> augmented_matrix,
                                                std::size_t num_variables,
                                                double epsilon = 1e-9)
{
    if (augmented_matrix.empty() || num_variables == 0) return std::nullopt;

    auto const num_rows = augmented_matrix.size();
    auto const num_cols = augmented_matrix.front().size();
    if (num_cols <= num_variables) return std::nullopt;
    if (std::ranges::any_of(augmented_matrix, [&](auto const& row) { return row.size() != num_cols; }))
        return std::nullopt;

    LinearSystem system{ .num_variables = num_variables, .epsilon = epsilon };

    // Columns where the current pivot row is non-zero. Pivot rows are usually sparse, so updating
    // only these columns skips most of the work
    std::vector<std::size_t> pivot_nonzeros;
    pivot_nonzeros.reserve(num_cols);

    std::size_t pivot_row = 0;
    for (std::size_t col = 0; col < num_variables && pivot_row < num_rows; ++col)
    {
        std::size_t best = pivot_row;
        for (std::size_t row = pivot_row + 1; row < num_rows; ++row)
        {
            if (std::abs(augmented_matrix[row][col]) > std::abs(augmented_matrix[best][col])) best = row;
        }

        if (std::abs(augmented_matrix[best][col]) <= epsilon) continue; // free variable
        std::swap(augmented_matrix[pivot_row], augmented_matrix[best]);

        auto& pivot = augmented_matrix[pivot_row];
        double const scale = 1.0 / pivot[col];
        pivot_nonzeros.clear();
        for (std::size_t c = col; c < num_cols; ++c)
        {
            if (pivot[c] == 0.0) continue;
            pivot[c] *= scale;
            pivot_nonzeros.push_back(c);
        }
        pivot[col] = 1.0;

        for (std::size_t row = 0; row < num_rows; ++row)
        {
            if (row == pivot_row) continue;

            auto& target = augmented_matrix[row];
            double const factor = target[col];
            if (factor == 0.0) continue;

            for (std::size_t const c : pivot_nonzeros)
            {
                target[c] -= factor * pivot[c];
                if (std::abs(target[c]) <= epsilon) target[c] = 0.0;
            }
        }

        system.pivot_columns.push_back(col);
        ++pivot_row;
    }

    // Rows below the last pivot have all-zero coefficients, so any non-zero right-hand side is a contradiction.
    for (std::size_t row = pivot_row; row < num_rows; ++row)
    {
        for (std::size_t c = num_variables; c < num_cols; ++c)
        {
            if (std::abs(augmented_matrix[row][c]) > epsilon) return std::nullopt;
        }
    }

    augmented_matrix.resize(pivot_row);
    system.rows = std::move(augmented_matrix);
    return system;
}

} // namespace AoC::Solver
