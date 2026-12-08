////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Day 08 problem implementation
////////////////////////////////////////////////////////////////////////////////////////////////////
export module problems.day08;

import std;
import aoc;

export namespace AoC::Problems
{

class Day08
{
public:
    bool load(AoC::IO::InputType input_type = AoC::IO::InputType::Input)
    {
        auto lines = AoC::IO::read_file(AoC::IO::input_path(8, input_type));
        if (lines.empty()) return false;

        m_lines = std::move(lines);
        return true;
    }

    bool parse()
    {
        password.seed = AoC::Parse::split(m_lines[0], " ")[1];
        password.start = AoC::Parse::extract_ints<std::size_t>(m_lines[1])[0];
        password.length = AoC::Parse::extract_ints<std::size_t>(m_lines[2])[0];
        return true;
    }

    std::optional<std::uint64_t> part1()
    {
        std::string candidate = password.seed;
        std::size_t const min_password_length{ password.start + password.length };

        int n = 1;
        while (candidate.size() < min_password_length)
        {
            std::string sub = candidate.substr(n - 1, n);
            std::reverse(sub.begin(), sub.end());
            candidate += std::string{ sub };
            n++;
        }

        std::string p = candidate.substr(password.start - 1, password.length);

        std::println("Password={}", p);
        return 0;
    }

    std::optional<std::uint64_t> part2()
    {
        Password new_password = password;
        new_password.start += 100000000000000;
        std::string candidate = new_password.seed;
        std::size_t const min_password_length{ new_password.start + new_password.length };

        int n = 1;
        while (candidate.size() < min_password_length)
        {
            std::string sub = candidate.substr(n - 1, n);
            std::reverse(sub.begin(), sub.end());
            candidate += std::string{ sub };
            n++;
        }

        std::string p = candidate.substr(new_password.start - 1, new_password.length);

        std::println("Password={}", p);
        return 0;
    }

private:
    struct Password
    {
        std::string seed{};
        std::size_t start{};
        std::size_t length{};
    };

    std::vector<std::string> m_lines{};
    Password password{};
};

} // namespace AoC::Problems
