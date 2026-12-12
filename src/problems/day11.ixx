////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 11 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day11;

import std;
import aoc;

export namespace AoC::Problems
{

class Day11
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Example)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(11, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        return evaluate(2026);
    }

    std::optional<std::uint64_t> part2()
    {
        return count_preimages(2026);
    }

private:
    using Interval = AoC::Math::Interval<std::int64_t>;

    struct Segment
    {
        Interval range;
        std::int64_t count;
    };

    static constexpr std::int64_t k_inf = 1'000'000'000'000'000'000LL;

    // Flip to true to trace count_preimages step by step (best used with the example input)
    static constexpr bool k_debug{ true };

    static std::string fmt(std::int64_t value)
    {
        if (value <= -k_inf) return "-inf";
        if (value >= k_inf) return "+inf";
        return std::to_string(value);
    }

    static std::string fmt(Interval const& range)
    {
        return std::format("[{}, {}]", fmt(range.lo), fmt(range.hi));
    }

    static void print_segments(std::string_view title, std::vector<Segment> const& segments)
    {
        std::println("  {} ({} segments):", title, segments.size());
        for (auto const& segment : segments)
        {
            std::println("    acc in {:<28} reached by {} location(s) each", fmt(segment.range), segment.count);
        }
    }

    // Tracks, for every possible starting value, how many inputs reach it after running the program prefix.
    // The count is piecewise constant, so it is stored as a small list of segments instead of enumerating values.
    std::optional<std::uint64_t> count_preimages(std::int64_t target)
    {
        std::vector<Segment> ranges{ { { -k_inf, k_inf }, 1 } };

        if constexpr (k_debug)
        {
            std::println("Counting locations that end at acc = {}", target);
            print_segments("Before any instruction", ranges);
        }

        for (auto const& line : m_lines)
        {
            auto split = AoC::Parse::split(line, " ");
            if (split.size() != 5 && split.size() != 9) return std::nullopt;

            // Figure out lvalue and operand ordering
            bool const acc_is_lvalue = "acc" == split[2];
            auto const operand = AoC::Parse::to_int<std::int64_t>(acc_is_lvalue ? split[4] : split[2]);
            if (!operand.has_value()) return std::nullopt;
            std::int64_t const x = operand.value();

            // Find which range of values the conditional would evaluate to true with. Analogous to
            // the condition checking logic lines in part 1.
            Interval runs{ -k_inf, k_inf };
            bool const conditional = split.size() == 9;
            if (conditional)
            {
                auto const comp = AoC::Parse::to_int<std::int64_t>(split[8]);
                if (!comp.has_value()) return std::nullopt;
                if (split[7] == "<")
                {
                    runs.hi = comp.value() - 1;
                }
                else if (split[7] == ">")
                {
                    runs.lo = comp.value() + 1;
                }
            }
            // Now runs is the range of values for which this line of instructions runs.

            if constexpr (k_debug)
            {
                std::println("\nInstruction: {}", line);
                std::println("  runs when acc in {}; acc is {} the operand ({})",
                             fmt(runs), acc_is_lvalue ? "shifted by" : "reflected around", x);
            }

            std::map<std::int64_t, std::int64_t> events{};
            auto add_range = [&events](Interval const& range, std::int64_t count)
            {
                events[range.lo] += count;
                events[range.hi + 1] -= count;
            };

            for (auto const& range : ranges)
            {
                if constexpr (k_debug)
                {
                    std::println("  segment {} (count {}):", fmt(range.range), range.count);
                }

                if (auto const executed = AoC::Math::intersect(range.range, runs))
                {
                    Interval const moved = acc_is_lvalue ? Interval{ executed->lo + x, executed->hi + x }
                                                         : Interval{ x - executed->hi, x - executed->lo };
                    Interval const clipped{ std::max(moved.lo, -k_inf), std::min(moved.hi, k_inf) };
                    add_range(clipped, range.count);

                    if constexpr (k_debug)
                    {
                        std::println("    runs on {} -> moves to {}", fmt(*executed), fmt(clipped));
                    }
                }

                if (conditional)
                {
                    // Values below or above the run range are left untouched
                    for (auto const& skipped : { Interval{ -k_inf, runs.lo - 1 }, Interval{ runs.hi + 1, k_inf } })
                    {
                        if (auto const untouched = AoC::Math::intersect(range.range, skipped))
                        {
                            add_range(*untouched, range.count);

                            if constexpr (k_debug)
                            {
                                std::println("    skipped on {} -> stays put", fmt(*untouched));
                            }
                        }
                    }
                }
            }

            if constexpr (k_debug)
            {
                std::println("  sweep-line events (position: change in count):");
                for (auto const& [position, delta] : events)
                {
                    std::println("    {:>6}: {:+}", fmt(position), delta);
                }
            }

            std::vector<Segment> next{};
            std::int64_t running{ 0 };
            for (auto it = events.begin(); it != events.end(); ++it)
            {
                running += it->second;
                auto const following = std::next(it);
                if (running == 0 || following == events.end()) continue;

                Interval const range{ it->first, following->first - 1 };
                if (!next.empty() && next.back().range.hi + 1 == range.lo && next.back().count == running)
                {
                    next.back().range.hi = range.hi;
                }
                else
                {
                    next.push_back({ range, running });
                }
            }
            ranges = std::move(next);

            if constexpr (k_debug)
            {
                print_segments("After instruction", ranges);
            }
        }

        for (auto const& range : ranges)
        {
            if (range.range.contains(target))
            {
                if constexpr (k_debug)
                {
                    std::println("\nTarget {} lies in {} -> answer {}", target, fmt(range.range), range.count);
                }
                return static_cast<std::uint64_t>(range.count);
            }
        }

        if constexpr (k_debug)
        {
            std::println("\nTarget {} is not in any segment -> answer 0", target);
        }
        return 0;
    }

    std::int64_t evaluate(std::int64_t iv)
    {
        std::int64_t acc{ iv };
        for (auto const& line : m_lines)
        {
            acc = calc_opcode(line, acc);
        }
        return acc;
    }

    std::int64_t calc_opcode(std::string_view line, std::int64_t acc)
    {
        auto split = AoC::Parse::split(line, " ");
        if (split.size() != 5 && split.size() != 9) return 0;

        bool condition{ true };
        if (split.size() == 9)
        {
            auto comp = AoC::Parse::to_int<std::int64_t>(split[8]);
            if (!comp.has_value()) return 0;
            auto comp_value = comp.value();

            if (split[7] == "<")
            {
                condition = acc < comp_value;
            }
            else if (split[7] == ">")
            {
                condition = acc > comp_value;
            }
        }

        if (condition)
        {
            bool const acc_is_lvalue = "acc" == split[2];
            bool const operator_is_addition = "+" == split[3];

            if (acc_is_lvalue && operator_is_addition)
            {
                return acc + AoC::Parse::to_int<std::int64_t>(split[4]).value();
            }
            else if (acc_is_lvalue && !operator_is_addition)
            {
                return acc - AoC::Parse::to_int<std::int64_t>(split[4]).value();
            }
            else if (!acc_is_lvalue && operator_is_addition)
            {
                return AoC::Parse::to_int<std::int64_t>(split[2]).value() + acc;
            }
            else if (!acc_is_lvalue && !operator_is_addition)
            {
                return AoC::Parse::to_int<std::int64_t>(split[2]).value() - acc;
            }
            else
            {
                return 0;
            }
        }
        else
        {
            return acc;
        }
    }

    std::vector<std::string> m_lines{};
};

} // namespace AoC::Problems
