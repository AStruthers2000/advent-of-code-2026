////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Problem runner: loads, solves, times, and prints the answers for each day
////////////////////////////////////////////////////////////////////////////////////////////////////
export module aoc.runner;

import std;

export namespace AoC::Runner
{

using Answer = std::optional<std::uint64_t>;

/// @brief T satisfies Problem if it can load its own input and solve both parts. No common base
///        class required
template<typename T>
concept Problem = requires(T problem)
{
    { problem.load() } -> std::convertible_to<bool>;
    { problem.part1() } -> std::convertible_to<Answer>;
    { problem.part2() } -> std::convertible_to<Answer>;
};

/// @brief Elapsed time, in seconds, for each stage of solving a problem
struct Timing
{
    double load_seconds{};
    double part1_seconds{};
    double part2_seconds{};

    [[nodiscard]] double total_seconds() const
    {
        return load_seconds + part1_seconds + part2_seconds;
    }
};

/// @brief Answers and timing information for one solved day
struct Result
{
    std::uint32_t day{};
    bool load_success{};
    Answer part1{};
    Answer part2{};
    Timing timing{};
};

/// @brief Times a callable and returns its result alongside the elapsed seconds
template<typename F>
auto time_call(F&& func) -> std::pair<std::invoke_result_t<F>, double>
{
    auto const start = std::chrono::high_resolution_clock::now();
    auto result = std::invoke(std::forward<F>(func));
    auto const end = std::chrono::high_resolution_clock::now();
    double const seconds = std::chrono::duration<double>(end - start).count();
    return { std::move(result), seconds };
}

/// @brief Type-erased wrapper so any type satisfying Problem can be stored and run uniformly,
///        without requiring a common base class
class ProblemCase
{
public:
    template<Problem T>
    ProblemCase(std::uint32_t day, T problem) : m_day(day)
    {
        auto owned = std::make_shared<T>(std::move(problem));
        m_load = [owned]() { return owned->load(); };
        m_part1 = [owned]() { return owned->part1(); };
        m_part2 = [owned]() { return owned->part2(); };
    }

    [[nodiscard]] std::uint32_t day() const { return m_day; }
    [[nodiscard]] bool load() const { return m_load(); }
    [[nodiscard]] Answer part1() const { return m_part1(); }
    [[nodiscard]] Answer part2() const { return m_part2(); }

private:
    std::uint32_t m_day{};
    std::function<bool()> m_load;
    std::function<Answer()> m_part1;
    std::function<Answer()> m_part2;
};

/// @brief Loads, solves, and times both parts of a single problem case. Parts are skipped (and left
///        unsolved) if loading fails
auto run_case(ProblemCase const& problem_case) -> Result
{
    auto [load_success, load_time] = time_call([&] { return problem_case.load(); });

    Answer part1{};
    Answer part2{};
    double part1_time{};
    double part2_time{};
    if (load_success)
    {
        std::tie(part1, part1_time) = time_call([&] { return problem_case.part1(); });
        std::tie(part2, part2_time) = time_call([&] { return problem_case.part2(); });
    }

    return Result{
        .day = problem_case.day(),
        .load_success = load_success,
        .part1 = part1,
        .part2 = part2,
        .timing = Timing{ load_time, part1_time, part2_time },
    };
}

/// @brief Renders an Answer for display, reporting unsolved parts explicitly
auto to_string(Answer const& answer) -> std::string
{
    return answer.has_value() ? std::to_string(*answer) : std::string{ "<unsolved>" };
}

/// @brief Prints one day's answers and timing breakdown in a boxed table
auto print_result(Result const& result) -> void
{
    double const total = result.timing.total_seconds();
    auto const percent_of = [total](double seconds) { return total > 0.0 ? (seconds / total) * 100.0 : 0.0; };

    std::println("//==============================================\\\\");
    std::println("||  Day {:02d}              |  Answer               ||", result.day);
    std::println("||----------------------+-----------------------||");
    if (!result.load_success)
    {
        std::println("||  Failed to load input                       ||");
    }
    else
    {
        std::println("||  Part 1              |  {:<20} ||", to_string(result.part1));
        std::println("||  Part 2              |  {:<20} ||", to_string(result.part2));
    }
    std::println("\\\\==============================================//\n");

    std::println("//======================================================================\\\\");
    std::println("||  Stage               |  Runtime (seconds)     |  Percent of runtime  ||");
    std::println("||----------------------+------------------------+-----------------------||");
    std::println("||  Loading/parsing     |  {:011.9f}           |  {:06.3f}%             ||", result.timing.load_seconds, percent_of(result.timing.load_seconds));
    std::println("||  Part 1              |  {:011.9f}           |  {:06.3f}%             ||", result.timing.part1_seconds, percent_of(result.timing.part1_seconds));
    std::println("||  Part 2              |  {:011.9f}           |  {:06.3f}%             ||", result.timing.part2_seconds, percent_of(result.timing.part2_seconds));
    std::println("||----------------------+------------------------+-----------------------||");
    std::println("||  Total time          |  {:011.9f}           |=======================||", total);
    std::println("\\\\======================================================================//");
}

/// @brief Owns and runs all registered problem cases for the year
class ProblemRunner
{
public:
    /// @brief Registers a day's problem under the given day number
    template<Problem T>
    void add(std::uint32_t day, T problem)
    {
        m_cases.emplace_back(day, std::move(problem));
    }

    /// @brief Runs, times, and prints every registered day in insertion order
    auto run_all() const -> std::vector<Result>
    {
        std::vector<Result> results{};
        results.reserve(m_cases.size());
        for (auto const& problem_case : m_cases)
        {
            auto result = run_case(problem_case);
            print_result(result);
            std::println("\n||----------------------------------------------------------------------||\n");
            results.push_back(std::move(result));
        }
        return results;
    }

    /// @brief Runs, times, and prints a single registered day
    /// @return The day's Result, or std::nullopt if no problem is registered for that day
    auto run_day(std::uint32_t day) const -> std::optional<Result>
    {
        auto const it = std::ranges::find(m_cases, day, &ProblemCase::day);
        if (it == m_cases.end()) return std::nullopt;

        auto result = run_case(*it);
        print_result(result);
        return result;
    }

private:
    std::vector<ProblemCase> m_cases{};
};

} // namespace AoC::Runner
