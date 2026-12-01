#include <CppUTest/CommandLineTestRunner.h>

#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>

// Translates `--day N` / `-d N` / `--day=N` into CppUTest's `-sg DayNNTests` group filter, so
// `aoc_tests --day 1` runs only day 1's tests. May be repeated to select several days.
// All other arguments are passed through to CppUTest untouched.
namespace
{
bool parseDay(char const* text, std::string& groupOut)
{
    char* end = nullptr;
    long const day = std::strtol(text, &end, 10);
    if (end == text || *end != '\0' || day < 1 || day > 25)
    {
        std::fprintf(stderr, "Invalid day '%s' (expected a number from 1 to 25)\n", text);
        return false;
    }

    char name[32];
    std::snprintf(name, sizeof(name), "Day%02ldTests", day);
    groupOut = name;
    return true;
}
} // namespace

int main(int argc, char** argv)
{
    std::vector<std::string> storage;
    storage.reserve(static_cast<std::size_t>(argc) * 2);
    storage.emplace_back(argc > 0 ? argv[0] : "aoc_tests");

    for (int i = 1; i < argc; ++i)
    {
        char const* arg = argv[i];
        char const* value = nullptr;

        if (std::strcmp(arg, "--day") == 0 || std::strcmp(arg, "-d") == 0)
        {
            if (i + 1 >= argc)
            {
                std::fprintf(stderr, "Option '%s' requires a day number\n", arg);
                return 1;
            }
            value = argv[++i];
        }
        else if (std::strncmp(arg, "--day=", 6) == 0)
        {
            value = arg + 6;
        }

        if (value == nullptr)
        {
            storage.emplace_back(arg);
            continue;
        }

        std::string group;
        if (!parseDay(value, group))
        {
            return 1;
        }
        storage.emplace_back("-sg");
        storage.emplace_back(std::move(group));
    }

    std::vector<char const*> args;
    args.reserve(storage.size());
    for (auto const& s : storage)
    {
        args.push_back(s.c_str());
    }

    return CommandLineTestRunner::RunAllTests(static_cast<int>(args.size()), args.data());
}
