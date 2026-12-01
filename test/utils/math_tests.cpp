////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief aoc.math tests
////////////////////////////////////////////////////////////////////////////////////////////////////
#include <CppUTest/TestHarness.h>
#include <glm/glm.hpp>
#include <glm/ext/vector_int3_sized.hpp>

import std;
import aoc;

using namespace AoC::Math;

TEST_GROUP(MathTests)
{
};

TEST(MathTests, SignHelpers)
{
    CHECK_EQUAL(-1, sign(-5));
    CHECK_EQUAL(0, sign(0));
    CHECK_EQUAL(1, sign(2.5));
    CHECK_TRUE(is_same_sign(-1, -7));
    CHECK_FALSE(is_same_sign(0, 0));
    CHECK_FALSE(is_same_sign(-1, 1));
}

TEST(MathTests, FloorCeilDivAndMod)
{
    CHECK_EQUAL(-4, floor_div(-7, 2));
    CHECK_EQUAL(-3, ceil_div(-7, 2));
    CHECK_EQUAL(3, floor_div(7, 2));
    CHECK_EQUAL(4, ceil_div(7, 2));
    CHECK_EQUAL(3, floor_div(-7, -2));
    CHECK_EQUAL(4, ceil_div(7u, 2u));
    CHECK_EQUAL(-4, floor_div(7, -2));

    CHECK_EQUAL(3, floor_mod(-7, 5));
    CHECK_EQUAL(0, floor_mod(-10, 5));
    CHECK_EQUAL(2, floor_mod(7, 5));
    CHECK_EQUAL(-3, floor_mod(7, -5));
}

TEST(MathTests, WrapAndRound)
{
    auto const below = clamp_with_wrap(-1, 0, 99);
    CHECK_EQUAL(99, below.value);
    CHECK_EQUAL(-1, below.wraps);

    auto const above = clamp_with_wrap(250, 0, 99);
    CHECK_EQUAL(50, above.value);
    CHECK_EQUAL(2, above.wraps);

    auto const inside = clamp_with_wrap(42, 0, 99);
    CHECK_EQUAL(42, inside.value);
    CHECK_EQUAL(0, inside.wraps);

    CHECK_EQUAL(10, round_up_to_nearest_multiple(10, 5));
    CHECK_EQUAL(15, round_up_to_nearest_multiple(11, 5));
    CHECK_EQUAL(-5, round_up_to_nearest_multiple(-9, 5));
    CHECK_EQUAL(10, round_down_to_nearest_multiple(14, 5));
    CHECK_EQUAL(-10, round_down_to_nearest_multiple(-6, 5));
}

TEST(MathTests, Digits)
{
    CHECK_EQUAL(1, digit_count(0));
    CHECK_EQUAL(4, digit_count(-1234));
    CHECK_EQUAL(3, digit_count(255, 10));
    CHECK_EQUAL(8, digit_count(255, 2));

    std::vector<int> const expected{ 1, 2, 3 };
    CHECK_TRUE(expected == digits(123));
    CHECK_TRUE(std::vector<int>{ 0 } == digits(0));
    CHECK_EQUAL(123, from_digits(expected));
    CHECK_EQUAL(6, digit_sum(-123));
}

TEST(MathTests, RangeHelpers)
{
    std::vector<int> const values{ 4, 6, 10 };
    CHECK_EQUAL(2, gcd_all(values));
    CHECK_EQUAL(60, lcm_all(values));
    CHECK_EQUAL(1, lcm_all(std::vector<int>{}));
    CHECK_EQUAL(0, lcm_all(std::vector<int>{ 3, 0, 5 }));
    CHECK_EQUAL(4, *min_of(values));
    CHECK_EQUAL(10, *max_of(values));
    CHECK_FALSE(min_of(std::vector<int>{}).has_value());

    bool overflowed = false;
    try
    {
        lcm_all(std::vector<std::int32_t>{ 1 << 20, (1 << 20) - 1 });
    }
    catch (std::overflow_error const&)
    {
        overflowed = true;
    }
    CHECK_TRUE(overflowed);
}

TEST(MathTests, ModularArithmetic)
{
    CHECK_EQUAL(4, mod_pow(2, 10, 5));
    CHECK_EQUAL(1, mod_pow(7, 0, 13));

    // Moduli above 2^32 exercise the overflow-safe multiplication path
    std::int64_t const big = 4'000'000'007;
    CHECK_EQUAL(0, mul_mod(big, 123456789, big));
    CHECK_EQUAL(mul_mod(mul_mod(123456789, 987654321, big), 5, big), mul_mod(123456789, mul_mod(987654321, 5, big), big));

    auto const gcd = ext_gcd(240, 46);
    CHECK_EQUAL(2, gcd.g);
    CHECK_EQUAL(2, 240 * gcd.x + 46 * gcd.y);

    CHECK_EQUAL(4, *mod_inverse(3, 11));
    CHECK_FALSE(mod_inverse(4, 8).has_value());
}

TEST(MathTests, ChineseRemainderTheorem)
{
    std::vector<Congruence> const coprime{ { 2, 3 }, { 3, 5 }, { 2, 7 } };
    auto const solved = crt(coprime);
    CHECK_TRUE(solved.has_value());
    CHECK_EQUAL(23, solved->remainder);
    CHECK_EQUAL(105, solved->modulus);

    auto const shared_factor = crt(Congruence{ 1, 4 }, Congruence{ 3, 6 });
    CHECK_TRUE(shared_factor.has_value());
    CHECK_EQUAL(9, shared_factor->remainder);
    CHECK_EQUAL(12, shared_factor->modulus);

    CHECK_FALSE(crt(Congruence{ 1, 4 }, Congruence{ 2, 6 }).has_value());
}

TEST(MathTests, Intervals)
{
    Interval<int> const a{ 1, 5 };
    Interval<int> const b{ 4, 9 };
    CHECK_TRUE(a.overlaps(b));
    CHECK_TRUE(a.contains(3));
    CHECK_FALSE(a.contains(b));
    CHECK_EQUAL(5, a.length());

    auto const shared = intersect(a, b);
    CHECK_TRUE(shared.has_value());
    CHECK_TRUE((Interval<int>{ 4, 5 }) == *shared);
    CHECK_FALSE(intersect(a, Interval<int>{ 6, 7 }).has_value());

    auto const merged = merge_intervals<int>({ { 10, 12 }, { 1, 3 }, { 4, 6 }, { 5, 5 }, { 20, 25 } });
    CHECK_EQUAL(3, merged.size());
    CHECK_TRUE((Interval<int>{ 1, 6 }) == merged[0]);
    CHECK_TRUE((Interval<int>{ 10, 12 }) == merged[1]);
    CHECK_TRUE((Interval<int>{ 20, 25 }) == merged[2]);
}

TEST(MathTests, VectorHelpers)
{
    CHECK_EQUAL(7, manhattan_distance(glm::ivec2{ 1, 2 }, glm::ivec2{ -2, -2 }));
    CHECK_EQUAL(6, manhattan_distance(glm::ivec3{ 1, 2, 3 }, glm::ivec3{ 2, 4, 6 }));
    CHECK_EQUAL(25, squared_distance(glm::ivec2{ 0, 0 }, glm::ivec2{ 3, 4 }));
    DOUBLES_EQUAL(5.0, euclidean_distance(glm::vec2{ 0, 0 }, glm::vec2{ 3, 4 }), 1e-9);
    DOUBLES_EQUAL(3.0, euclidean_distance(glm::i64vec3{ 1, 1, 1 }, glm::i64vec3{ 3, 3, 2 }), 1e-9);

    std::unordered_set<glm::ivec2, VecHash> seen{};
    seen.insert({ 1, 2 });
    seen.insert({ 1, 2 });
    seen.insert({ 2, 1 });
    CHECK_EQUAL(2, seen.size());
}
