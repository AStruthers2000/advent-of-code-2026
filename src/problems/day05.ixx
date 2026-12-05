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
        m_commands = AoC::Parse::split_any(line, " []");
        std::erase_if(m_commands, [](std::string_view cmd){ return cmd.empty(); });
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::vector<std::string_view> sequence;
        sequence.reserve(3);

        std::uint64_t answer{ 0 };
        std::set<std::uint64_t> found_numbers{};
        explore("0", sequence, 3, [&](const auto& seq, const std::string& display)
        {
            std::uint64_t num = AoC::Parse::to_int<std::uint64_t>(display).value_or(0);
            if (!found_numbers.contains(num))
            {
                answer += num;
            }
            found_numbers.emplace(num);
        });
        return answer;
    }

    std::optional<std::uint64_t> part2()
    {
        std::set<std::string> displayed_values{ "0" };
        std::queue<std::string> pending_values;
        pending_values.push("0");

        while(!pending_values.empty())
        {
            std::string pending = pending_values.front();
            pending_values.pop();

            for (auto const& cmd : m_commands)
            {
                std::string new_screen = simulate_button_press(pending, cmd);
                if (new_screen.size() > 4)
                {
                    continue;    
                }
                
                if (!displayed_values.contains(new_screen))
                {
                    pending_values.push(new_screen);
                    displayed_values.emplace(new_screen);
                }
            }
        }

        std::uint64_t answer{ 0 };
        for (auto const& value : displayed_values)
        {
            answer += AoC::Parse::to_int<std::uint64_t>(value).value_or(0);
        }
        return answer;
    }

private:
    enum class ButtonType
    {
        None,
        Number,
        Multiply,
        Divide,
        Transform,
        Oct,
        Bksp,
    };

    std::string button_type_to_string(ButtonType type)
    {
        switch (type)
        {
            case ButtonType::None: return "None";
            case ButtonType::Number: return "Number";
            case ButtonType::Multiply: return "Multiply";
            case ButtonType::Divide: return "Divide";
            case ButtonType::Transform: return "Transform";
            case ButtonType::Oct: return "Oct";
            case ButtonType::Bksp: return "Bksp";
            default: return "Unknown";
        }
    }

    ButtonType classify_button(std::string_view button)
    {
        if (AoC::Parse::to_int<int>(button).has_value()) return ButtonType::Number;
        else if (button[0] == '*') return ButtonType::Multiply;
        else if (button[0] == '/') return ButtonType::Divide;
        else if (button[1] == '-') return ButtonType::Transform;
        else if (button == "oct") return ButtonType::Oct;
        else if (button == "bksp") return ButtonType::Bksp;
        else return ButtonType::None;
    }

    std::string simulate_button_press(std::string_view displayed_value, std::string_view button)
    {
        std::string new_display{ displayed_value };
        ButtonType type = classify_button(button);
        switch(type)
        {
            case ButtonType::Number:
            {
                if (AoC::Parse::to_int<std::uint64_t>(displayed_value).value_or(0) == 0)
                {
                    new_display = std::string(button);
                }
                else
                {
                    new_display += std::string(button);
                }
                break;
            }
            case ButtonType::Multiply:
            {
                std::uint64_t current_value = AoC::Parse::to_int<std::uint64_t>(displayed_value).value_or(0);
                std::uint64_t button_value = AoC::Parse::to_int<std::uint64_t>(std::string{ button[1] }).value_or(0);
                new_display = std::to_string(current_value * button_value);
                break;
            }
            case ButtonType::Divide:
            {
                std::uint64_t current_value = AoC::Parse::to_int<std::uint64_t>(displayed_value).value_or(0);
                std::uint64_t button_value = AoC::Parse::to_int<std::uint64_t>(std::string{ button[1] }).value_or(0);
                new_display = std::to_string(current_value / button_value);
                break;
            }
            case ButtonType::Transform:
            {
                char a = button[0];
                char b = button[3];
                for (std::size_t i = 0; i < new_display.size(); ++i)
                {
                    if (new_display[i] == a) new_display[i] = b;
                }
                break;
            }
            case ButtonType::Oct:
            {
                std::stringstream ss;
                ss << std::oct << AoC::Parse::to_int<std::uint64_t>(displayed_value).value_or(0);
                new_display = ss.str();
                break;
            }
            case ButtonType::Bksp:
            {
                if (displayed_value.size() == 1)
                {
                    new_display = "0";
                }
                else
                {
                    new_display = std::string{ displayed_value.begin(), displayed_value.end() - 1 };
                }
                break;
            }
            default:
                std::println("Unrecognized button");
                break;
        }
        return new_display;
    }

    template <typename Visitor>
    void explore(std::string_view display,
                std::vector<std::string_view>& sequence,
                std::size_t max_len,
                Visitor&& visit)
    {
        if (sequence.size() == max_len) return;
        for (auto button : m_commands)
        {
            std::string next = simulate_button_press(display, button);
            sequence.push_back(button);
            visit(sequence, next);
            explore(next, sequence, max_len, visit);
            sequence.pop_back();
        }
    }

    std::vector<std::string> m_lines{};
    std::vector<std::string_view> m_commands{};
};

} // namespace AoC::Problems
