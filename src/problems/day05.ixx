////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 05 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day05;

import std;
import aoc;

export namespace AoC::Problems
{

class Day05
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(5, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        std::string_view line = m_lines[0];
        auto commands = AoC::Parse::split_any(line, " []");
        std::erase_if(commands, [](std::string_view cmd){ return cmd.empty(); });

        m_buttons.clear();
        m_buttons.reserve(commands.size());
        for (auto cmd : commands)
        {
            m_buttons.push_back(make_button(cmd));
        }
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::vector<std::uint64_t> values;
        values.reserve(1024);
        explore(Display{}, 3, values);

        std::ranges::sort(values);
        auto const unique_end = std::ranges::unique(values).begin();
        return std::accumulate(values.begin(), unique_end, std::uint64_t{ 0 });
    }

    std::optional<std::uint64_t> part2()
    {
        constexpr std::size_t max_len = 4;
        std::vector<bool> seen(10'000 * max_len, false);
        auto const key = [](Display d) { return static_cast<std::size_t>(d.value) * max_len + (d.length - 1); };

        std::vector<Display> pending;
        pending.reserve(seen.size());
        pending.push_back(Display{});
        seen[key(pending.front())] = true;

        std::uint64_t answer{ 0 };
        for (std::size_t head = 0; head < pending.size(); ++head)
        {
            Display const current = pending[head];
            answer += current.value;

            for (auto const& button : m_buttons)
            {
                Display const next = press(current, button);
                if (next.length > max_len) continue;

                auto const k = key(next);
                if (seen[k]) continue;

                seen[k] = true;
                pending.push_back(next);
            }
        }
        return answer;
    }

private:
    enum class ButtonType
    {
        Number,
        Multiply,
        Divide,
        Transform,
        Oct,
        Bksp,
    };
    
    struct Display
    {
        std::uint64_t value{ 0 };
        std::uint32_t length{ 1 };
    };

    struct Button
    {
        ButtonType type{};
        std::uint64_t operand{ 0 };   // Number: literal value, Multiply/Divide: factor, Transform: 'from' digit
        std::uint64_t operand2{ 0 };  // Number: digit count, Transform: 'to' digit
    };

    static std::uint32_t digit_count(std::uint64_t value)
    {
        std::uint32_t count = 1;
        while (value >= 10)
        {
            value /= 10;
            ++count;
        }
        return count;
    }

    static std::uint64_t pow10(std::uint32_t exponent)
    {
        std::uint64_t result = 1;
        while (exponent-- > 0) result *= 10;
        return result;
    }

    static Button make_button(std::string_view button)
    {
        if (auto number = AoC::Parse::to_int<std::uint64_t>(button))
        {
            return { ButtonType::Number, *number, button.size() };
        }

        if (button[0] == '*') return { ButtonType::Multiply, static_cast<std::uint64_t>(button[1] - '0') };
        if (button[0] == '/') return { ButtonType::Divide, static_cast<std::uint64_t>(button[1] - '0') };
        if (button[1] == '-') return { ButtonType::Transform, static_cast<std::uint64_t>(button[0] - '0'), static_cast<std::uint64_t>(button[3] - '0') };
        if (button == "oct") return { ButtonType::Oct };
        return { ButtonType::Bksp };
    }

    static Display from_value(std::uint64_t value)
    {
        return { value, digit_count(value) };
    }

    static Display press(Display display, Button const& button)
    {
        switch (button.type)
        {
            case ButtonType::Number:
                if (display.value == 0) return { button.operand, static_cast<std::uint32_t>(button.operand2) };
                return { display.value * pow10(static_cast<std::uint32_t>(button.operand2)) + button.operand, display.length + static_cast<std::uint32_t>(button.operand2) };

            case ButtonType::Multiply:
                return from_value(display.value * button.operand);

            case ButtonType::Divide:
                return from_value(display.value / button.operand);

            case ButtonType::Transform:
            {
                std::uint64_t result = 0;
                std::uint64_t place = 1;
                std::uint64_t rest = display.value;
                for (std::uint32_t i = 0; i < display.length; ++i)
                {
                    std::uint64_t digit = rest % 10;
                    rest /= 10;
                    if (digit == button.operand) digit = button.operand2;
                    result += digit * place;
                    place *= 10;
                }
                return { result, display.length };
            }

            case ButtonType::Oct:
            {
                std::uint64_t result = 0;
                std::uint64_t place = 1;
                for (std::uint64_t rest = display.value; rest != 0; rest >>= 3)
                {
                    result += (rest & 7) * place;
                    place *= 10;
                }
                return from_value(result);
            }

            case ButtonType::Bksp:
                if (display.length == 1) return {};
                return { display.value / 10, display.length - 1 };
        }
        return display;
    }

    void explore(Display display, std::size_t depth, std::vector<std::uint64_t>& values) const
    {
        if (depth == 0) return;
        for (auto const& button : m_buttons)
        {
            Display const next = press(display, button);
            values.push_back(next.value);
            explore(next, depth - 1, values);
        }
    }

    std::vector<std::string> m_lines{};
    std::vector<Button> m_buttons{};
};

} // namespace AoC::Problems
