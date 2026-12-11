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
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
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
        std::set<std::int64_t> location_ids{};
        go_backwards(2026, static_cast<int>(m_lines.size()) - 1, location_ids);
        return static_cast<std::uint64_t>(location_ids.size());
    }

private:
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

    void go_backwards(std::int64_t acc, int idx, std::set<std::int64_t>& location_ids)
    {
        // if (memo.contains(acc)) return;

        if (idx < 0)
        {
            location_ids.emplace(acc);
            // memo.emplace(acc);
            return;
        }

        auto split = AoC::Parse::split(m_lines[idx], " ");
        if (split.size() != 5 && split.size() != 9) return;

        bool const acc_is_lvalue = "acc" == split[2];
        bool const operator_is_addition = "+" == split[3];

        std::int64_t new_val{ acc };
        if (acc_is_lvalue && operator_is_addition)
        {
            new_val = acc - AoC::Parse::to_int<std::int64_t>(split[4]).value();
        }
        else if (acc_is_lvalue && !operator_is_addition)
        {
            new_val = acc + AoC::Parse::to_int<std::int64_t>(split[4]).value();
        }
        else if (!acc_is_lvalue && operator_is_addition)
        {
            new_val = AoC::Parse::to_int<std::int64_t>(split[2]).value() + acc;
        }
        else if (!acc_is_lvalue && !operator_is_addition)
        {
            new_val = AoC::Parse::to_int<std::int64_t>(split[2]).value() - acc;
        }

        bool new_val_valid{ true };
        bool acc_valid{ false };
        if (split.size() == 9)
        {
            auto comp = AoC::Parse::to_int<std::int64_t>(split[8]);
            if (!comp.has_value()) return;
            auto comp_value = comp.value();

            if (split[7] == "<")
            {
                new_val_valid = new_val < comp_value;
                acc_valid = acc >= comp_value;
            }
            else if (split[7] == ">")
            {
                new_val_valid = new_val > comp_value;
                acc_valid = acc <= comp_value;
            }
        }

        if (new_val_valid)
        {
            // location_ids.emplace(new_val);
            go_backwards(new_val, idx - 1, location_ids);
            // memo.emplace(new_val);
        }
        
        if (acc_valid)
        {
            // location_ids.emplace(acc);
            go_backwards(acc, idx - 1, location_ids);
            // memo.emplace(acc);
        }
    }

    std::vector<std::string> m_lines{};
    // std::set<std::int64_t> memo{};
};

} // namespace AoC::Problems
