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

/// @brief T satisfies Problem if it can load its raw input, parse it, and solve both parts. load()
///        only reads the file (I/O); parse() turns the loaded input into the shared state used by
///        part1() and part2(), and must be safe to call repeatedly. No common base class required
template<typename T>
concept Problem = requires(T problem)
{
    { problem.load() } -> std::convertible_to<bool>;
    { problem.parse() } -> std::convertible_to<bool>;
    { problem.part1() } -> std::convertible_to<Answer>;
    { problem.part2() } -> std::convertible_to<Answer>;
};

/// @brief Elapsed time, in seconds, for each stage of solving a problem
struct Timing
{
    double load_seconds{};
    double parse_seconds{};
    double part1_seconds{};
    double part2_seconds{};

    [[nodiscard]] double total_seconds() const
    {
        return load_seconds + parse_seconds + part1_seconds + part2_seconds;
    }
};

/// @brief Answers and timing information for one solved day
struct Result
{
    std::uint32_t day{};
    bool load_success{}; // input was both loaded and parsed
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
        m_parse = [owned]() { return owned->parse(); };
        m_part1 = [owned]() { return owned->part1(); };
        m_part2 = [owned]() { return owned->part2(); };
    }

    [[nodiscard]] std::uint32_t day() const { return m_day; }
    [[nodiscard]] bool load() const { return m_load(); }
    [[nodiscard]] bool parse() const { return m_parse(); }
    [[nodiscard]] Answer part1() const { return m_part1(); }
    [[nodiscard]] Answer part2() const { return m_part2(); }

private:
    std::uint32_t m_day{};
    std::function<bool()> m_load;
    std::function<bool()> m_parse;
    std::function<Answer()> m_part1;
    std::function<Answer()> m_part2;
};

/// @brief Parses the already loaded input and times parsing and both parts of a single problem
///        case (no file I/O). Parts are skipped (and left unsolved) if parsing fails
auto solve_case(ProblemCase const& problem_case) -> Result
{
    auto [parse_success, parse_time] = time_call([&] { return problem_case.parse(); });

    Answer part1{};
    Answer part2{};
    double part1_time{};
    double part2_time{};
    if (parse_success)
    {
        std::tie(part1, part1_time) = time_call([&] { return problem_case.part1(); });
        std::tie(part2, part2_time) = time_call([&] { return problem_case.part2(); });
    }

    return Result{
        .day = problem_case.day(),
        .load_success = parse_success,
        .part1 = part1,
        .part2 = part2,
        .timing = Timing{ .parse_seconds = parse_time, .part1_seconds = part1_time, .part2_seconds = part2_time },
    };
}

/// @brief Loads, parses, solves, and times both parts of a single problem case. Parsing and the
///        parts are skipped (and left unsolved) if loading fails
auto run_case(ProblemCase const& problem_case) -> Result
{
    auto const [load_success, load_time] = time_call([&] { return problem_case.load(); });
    if (!load_success)
    {
        return Result{
            .day = problem_case.day(),
            .load_success = false,
            .timing = Timing{ .load_seconds = load_time },
        };
    }

    auto result = solve_case(problem_case);
    result.timing.load_seconds = load_time;
    return result;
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
    std::println("||----------------------+------------------------+----------------------||");
    std::println("||  Loading             |  {:011.9f}           |  {:06.3f}%             ||", result.timing.load_seconds, percent_of(result.timing.load_seconds));
    std::println("||  Parsing             |  {:011.9f}           |  {:06.3f}%             ||", result.timing.parse_seconds, percent_of(result.timing.parse_seconds));
    std::println("||  Part 1              |  {:011.9f}           |  {:06.3f}%             ||", result.timing.part1_seconds, percent_of(result.timing.part1_seconds));
    std::println("||  Part 2              |  {:011.9f}           |  {:06.3f}%             ||", result.timing.part2_seconds, percent_of(result.timing.part2_seconds));
    std::println("||----------------------+------------------------+----------------------||");
    std::println("||  Total time          |  {:011.9f}           |======================||", total);
    std::println("\\\\======================================================================//");
}

/// @brief Running sum/min/max of one stage's per-iteration time, so no samples need to be stored
struct StageStats
{
    double sum{};
    double min{ std::numeric_limits<double>::infinity() };
    double max{};

    void add(double seconds)
    {
        sum += seconds;
        min = std::min(min, seconds);
        max = std::max(max, seconds);
    }

    [[nodiscard]] double mean(std::size_t count) const
    {
        return sum / static_cast<double>(count);
    }
};

/// @brief Aggregated timing of every measured (non warm-up) benchmark iteration
struct BenchmarkStats
{
    std::size_t iterations{};
    std::size_t warmup_iterations{};
    StageStats parse{};
    StageStats part1{};
    StageStats part2{};
    StageStats total{};
};

/// @brief Formats a duration with a unit chosen to keep the number readable
auto format_duration(double seconds) -> std::string
{
    if (seconds >= 1.0) return std::format("{:.3f}s", seconds);
    if (seconds >= 1e-3) return std::format("{:.3f}ms", seconds * 1e3);
    if (seconds >= 1e-6) return std::format("{:.3f}us", seconds * 1e6);
    return std::format("{:.3f}ns", seconds * 1e9);
}

/// @brief Prints the mean/min/max of each stage across all measured benchmark iterations
auto print_benchmark_result(std::uint32_t day, BenchmarkStats const& stats) -> void
{
    auto const row = [&](std::string_view label, StageStats const& stage)
    {
        std::println("{:<17}{:>13}{:>13}{:>13}", label,
            format_duration(stage.mean(stats.iterations)),
            format_duration(stage.min),
            format_duration(stage.max));
    };

    std::println("Day {:02d} benchmark: {} iterations ({} warm-up)", day, stats.iterations, stats.warmup_iterations);
    std::println("{:<17}{:>13}{:>13}{:>13}", "Stage", "Mean", "Min", "Max");
    std::println("{}", std::string(56, '-'));
    row("Parsing", stats.parse);
    row("Part 1", stats.part1);
    row("Part 2", stats.part2);
    std::println("{}", std::string(56, '-'));
    row("Total", stats.total);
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

    /// @brief Loads a single registered day's input once, then repeatedly parses and solves it and
    ///        prints the mean/min/max of each stage. File I/O is excluded from the timings.
    ///        Warm-up iterations run first and are discarded so cold caches (CPU, allocator) don't
    ///        skew the measured iterations
    /// @return false if no problem is registered for that day or its input fails to load/parse
    template<std::size_t TIterations, std::size_t TWarmup = 5>
    auto benchmark_day(std::uint32_t day) const -> bool
    {
        static_assert(TIterations > 0, "A benchmark needs at least one measured iteration");

        auto const it = std::ranges::find(m_cases, day, &ProblemCase::day);
        if (it == m_cases.end())
        {
            std::println("No problem registered for day {:02d}", day);
            return false;
        }

        if (!it->load())
        {
            std::println("Failed to load input for day {:02d}", day);
            return false;
        }

        for (auto const _ : std::views::iota(std::size_t{ 0 }, TWarmup))
        {
            if (!solve_case(*it).load_success)
            {
                std::println("Failed to parse input for day {:02d}", day);
                return false;
            }
        }

        BenchmarkStats stats{ .iterations = TIterations, .warmup_iterations = TWarmup };
        for (auto const i : std::views::iota(std::size_t{ 0 }, TIterations))
        {
            auto const result = solve_case(*it);
            if (!result.load_success)
            {
                std::println("Failed to parse input for day {:02d}", day);
                return false;
            }

            stats.parse.add(result.timing.parse_seconds);
            stats.part1.add(result.timing.part1_seconds);
            stats.part2.add(result.timing.part2_seconds);
            stats.total.add(result.timing.total_seconds());

            // std::println("Iteration={}", i);
        }

        print_benchmark_result(day, stats);
        return true;
    }

private:
    std::vector<ProblemCase> m_cases{};
};

} // namespace AoC::Runner
