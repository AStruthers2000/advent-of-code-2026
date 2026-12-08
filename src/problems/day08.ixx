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
        std::string p = extract(password);
        std::println("Password={}", p);
        return p.size();
    }

    std::optional<std::uint64_t> part2()
    {
        Password new_password = password;
        new_password.start += 100000000000000;
        std::string p = extract(new_password);
        std::println("Password={}", p);
        return p.size();
    }

private:
    struct Password
    {
        std::string seed{};
        std::size_t start{};
        std::size_t length{};
    };

    // Step n only ever reads the first ~2n characters. Build just that prefix, then compute the
    // target window directly in a sliding-window fashion.
    static std::string extract(Password const& p)
    {
        // Get start and end indices of required password 
        std::size_t const first_idx = p.start - 1;
        std::size_t const last_idx  = first_idx + p.length;

        // total will be equal to the length of the string after last_n steps. Step n appends n
        // characters, so total == seed.size() at the start. Each iteration of the loop, we add 1
        // more to total, so +1, +2, +3, ... Also has the convenient side effect that, since the
        // loop stops when total >= last_idx, last_n is the step whose block contains the final
        // target character. Thus, in the next loop, we only have to loop last_n - 1 times (since we
        // start with n = 1)
        //
        // Example with seed abcde (L=5) and window first=9, last=12:
        // n	total after step	block covers positions
        // 1	6	                [5, 6)
        // 2	8	                [6, 8)
        // 3	11	                [8, 11)
        // 4	15	                [11, 15)
        //
        // total reaches >= 12 at n=4, so last_n = 4.
        std::size_t last_n = 0;
        for (std::size_t total = p.seed.size(); total < last_idx;) total += ++last_n;

        // No step up to last_n ever needs to read longer than 2*last_n
        std::size_t const max_length = 2 * last_n;

        // Variable for tracking the absolute position where step n's block starts
        std::size_t block_begin = p.seed.size();

        std::string prefix = p.seed;
        std::string result;
        result.reserve(p.length);
        
        for (std::size_t n = 1; n <= last_n; ++n)
        {
            // block n occupies [block_begin, block_end)
            std::size_t const block_end = block_begin + n;

            // Iterate over every i that is in both [block_begin, block_end) and the target window
            // [first_idx, last_idx)
            for (std::size_t i = std::max(block_begin, first_idx); i < std::min(block_end, last_idx); ++i)
            {
                // Offset within the block
                std::size_t k = i - block_begin;

                // Step n appended reverse(prefix[n-1 .. 2n-2]). The slice from step n runs from n-1
                // to 2n-2, and since the slice is reversed, offset k of the block holds the slice
                // element at (2n-2) - k.
                result += prefix[2 * n - 2 - k];
            }

            // Original algorithm before I realized I'd need like 10TB to build the full string
            if (prefix.size() < max_length)
            {
                std::string sub = prefix.substr(n - 1, n);
                std::reverse(sub.begin(), sub.end());
                prefix += sub;
            }

            // Step into next block
            block_begin = block_end;
        }

        return result;
    }

    std::vector<std::string> m_lines{};
    Password password{};
};

} // namespace AoC::Problems
