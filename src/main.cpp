import std;
import aoc;
import problems;

int main()
{
    using AoC::Runner::ProblemRunner;

    ProblemRunner runner{};
    runner.add(1, AoC::Problems::Day01{});
    runner.add(2, AoC::Problems::Day02{});
    runner.add(3, AoC::Problems::Day03{});
    runner.add(4, AoC::Problems::Day04{});
    runner.add(5, AoC::Problems::Day05{});
    runner.add(6, AoC::Problems::Day06{});
    runner.add(7, AoC::Problems::Day07{});
    runner.add(8, AoC::Problems::Day08{});
    runner.add(9, AoC::Problems::Day09{});
    runner.add(10, AoC::Problems::Day10{});
    runner.add(11, AoC::Problems::Day11{});
    runner.add(12, AoC::Problems::Day12{});

#ifdef BENCHMARK_MODE
    std::cout << "Running in benchmark mode" << std::endl;
#else
    std::cout << "Running in normal mode" << std::endl;
#endif

    // runner.run_all();
    runner.run_day(2);

    return 0;
}
