////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 04 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day04;

import std;
import aoc;

export namespace AoC::Problems
{

class Day04
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(4, input_type));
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
        std::size_t min_instructions{ 0 };
        for (auto const& line : m_lines)
        {
            if (line.empty()) continue;
            auto count_chars = [](std::string_view str, char c)
            {
                std::size_t count{ 0 };
                std::for_each(str.begin(), str.end(), [&c, &count](char curr){ if (curr == c) count++; });
                return count;
            };

            auto compare_instructions = [](std::string_view orig_instruction, std::string_view new_instruction)
            {
                if (orig_instruction.size() != new_instruction.size()) return false;
                bool equal{ true };
                for (std::size_t i = 0; i < orig_instruction.size(); ++i)
                {
                    if (orig_instruction[i] != new_instruction[i] && orig_instruction[i] != '?')
                    {
                        equal = false;
                        break;
                    }
                }
                return equal;
            };

            if (count_chars(line, '?') == line.size()) min_instructions++;
            else
            {
                for (std::size_t substr_length = 1; substr_length <= line.size(); ++substr_length)
                {
                    std::string substr = line.substr(0, substr_length);
                    bool pattern_could_work{ true };
                    while (substr.find('?') != std::string::npos)
                    {
                        std::size_t q_pos = substr.find_first_of('?');
                        if (q_pos != std::string::npos)
                        {
                            bool all_same_candidates{ true };
                            char first_real_letter{ '?' };
                            while (q_pos < line.size())
                            {
                                if (first_real_letter == '?') first_real_letter = line[q_pos];
                                if (line[q_pos] != '?' && line[q_pos] != first_real_letter)
                                {
                                    all_same_candidates = false;
                                }
                                q_pos += substr.size();
                            }

                            if (all_same_candidates)
                            {
                                if (first_real_letter == '?') first_real_letter = 'r';
                                substr[substr.find_first_of('?')] = first_real_letter;
                            }
                            else
                            {
                                pattern_could_work = false;
                                break;
                            }
                        }
                    }
                    if (!pattern_could_work) continue;

                    std::string test_str{ substr };
                    while (test_str.size() < line.size())
                    {
                        test_str += substr;
                    }
                    test_str = test_str.substr(0, line.size());
                    if (compare_instructions(line, test_str))
                    {
                        min_instructions += substr.size();
                        break;
                    }
                }
            }
        }
        return min_instructions;
    }

    std::optional<std::uint64_t> part2()
    {
        std::size_t min_instructions{ 0 };
        std::string line{};
        for (auto const& part : m_lines)
        {
            line += part;
        }

        auto count_chars = [](std::string_view str, char c)
        {
            std::size_t count{ 0 };
            std::for_each(str.begin(), str.end(), [&c, &count](char curr){ if (curr == c) count++; });
            return count;
        };

        auto compare_instructions = [](std::string_view orig_instruction, std::string_view new_instruction)
        {
            if (orig_instruction.size() != new_instruction.size()) return false;
            bool equal{ true };
            for (std::size_t i = 0; i < orig_instruction.size(); ++i)
            {
                if (orig_instruction[i] != new_instruction[i] && orig_instruction[i] != '?')
                {
                    equal = false;
                    break;
                }
            }
            return equal;
        };

        if (count_chars(line, '?') == line.size()) min_instructions++;
        else
        {
            for (std::size_t substr_length = 1; substr_length <= line.size(); ++substr_length)
            {
                std::string substr = line.substr(0, substr_length);
                bool pattern_could_work{ true };
                while (substr.find('?') != std::string::npos)
                {
                    std::size_t q_pos = substr.find_first_of('?');
                    if (q_pos != std::string::npos)
                    {
                        bool all_same_candidates{ true };
                        char first_real_letter{ '?' };
                        while (q_pos < line.size())
                        {
                            if (first_real_letter == '?') first_real_letter = line[q_pos];
                            if (line[q_pos] != '?' && line[q_pos] != first_real_letter)
                            {
                                all_same_candidates = false;
                            }
                            q_pos += substr.size();
                        }

                        if (all_same_candidates)
                        {
                            if (first_real_letter == '?') first_real_letter = 'r';
                            substr[substr.find_first_of('?')] = first_real_letter;
                        }
                        else
                        {
                            pattern_could_work = false;
                            break;
                        }
                    }
                }
                if (!pattern_could_work) continue;

                std::string test_str{ substr };
                while (test_str.size() < line.size())
                {
                    test_str += substr;
                }
                test_str = test_str.substr(0, line.size());
                if (compare_instructions(line, test_str))
                {
                    min_instructions += substr.size();
                    break;
                }
            }
        }

        return min_instructions;
    }

private:
    std::vector<std::string> m_lines{};
};

} // namespace AoC::Problems
