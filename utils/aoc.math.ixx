////////////////////////////////////////////////////////////////////////////////////////////////////
/// Copyright (C) 2026 AStruthers2000 - All Rights Reserved
////////////////////////////////////////////////////////////////////////////////////////////////////
/// @brief Utilities for integer math, number theory, intervals, and GLM vector helpers
////////////////////////////////////////////////////////////////////////////////////////////////////
module;

#include <glm/glm.hpp>
#include <glm/ext/vector_int2_sized.hpp>
#include <glm/ext/vector_int3_sized.hpp>

//--------------------------------------------------------------------------------------------------
export module aoc.math;

import std;

export namespace AoC::Math
{

using IVec2 = glm::ivec2;
using IVec3 = glm::ivec3;
using I64Vec2 = glm::i64vec2;
using I64Vec3 = glm::i64vec3;

template<typename T>
concept Integer = std::integral<T> && !std::same_as<T, bool>;

namespace detail
{

//--------------------------------------------------------------------------------------------------
template<typename T>
constexpr bool is_negative(T value)
{
    if constexpr (std::is_signed_v<T>)
    {
        return value < T{0};
    }
    else
    {
        return false;
    }
}

//--------------------------------------------------------------------------------------------------
template<Integer T>
constexpr auto magnitude(T value) -> std::make_unsigned_t<T>
{
    using U = std::make_unsigned_t<T>;
    return is_negative(value) ? static_cast<U>(U{0} - static_cast<U>(value)) : static_cast<U>(value);
}

//--------------------------------------------------------------------------------------------------
template<typename T>
constexpr T abs_diff(T a, T b)
{
    return a > b ? static_cast<T>(a - b) : static_cast<T>(b - a);
}

//--------------------------------------------------------------------------------------------------
constexpr std::int64_t add_mod(std::int64_t a, std::int64_t b, std::int64_t m)
{
    // a and b are already in [0, m)
    return a >= m - b ? a - (m - b) : a + b;
}

} // namespace detail

//--------------------------------------------------------------------------------------------------
// Signs and safe division
//--------------------------------------------------------------------------------------------------

/// @return -1, 0, or 1 depending on the sign of @p value
template<typename T> requires std::is_arithmetic_v<T>
constexpr int sign(T value)
{
    if constexpr (std::is_signed_v<T>)
    {
        return (T{0} < value) - (value < T{0});
    }
    else
    {
        return value != T{0} ? 1 : 0;
    }
}

/// @return true only when both values are non-zero and share a sign
template<typename T> requires std::is_arithmetic_v<T>
constexpr bool is_same_sign(T left, T right)
{
    return sign(left) != 0 && sign(left) == sign(right);
}

/// @return numerator / denominator, or 0 when |denominator| <= tolerance
template<typename T> requires std::is_arithmetic_v<T>
constexpr T safe_divide(T numerator, T denominator, T tolerance = std::numeric_limits<T>::epsilon() * 2)
{
    T const abs_denominator = detail::is_negative(denominator) ? static_cast<T>(-denominator) : denominator;
    return abs_denominator <= tolerance ? T{0} : numerator / denominator;
}

//--------------------------------------------------------------------------------------------------
// Floor/ceiling division and modulo (denominator must be non-zero)
//--------------------------------------------------------------------------------------------------

/// Division rounded toward negative infinity
template<Integer T>
constexpr T floor_div(T numerator, std::type_identity_t<T> denominator)
{
    T quotient = numerator / denominator;
    T const remainder = numerator % denominator;
    if (remainder != 0 && detail::is_negative(remainder) != detail::is_negative(denominator))
    {
        --quotient;
    }
    return quotient;
}

/// Division rounded toward positive infinity
template<Integer T>
constexpr T ceil_div(T numerator, std::type_identity_t<T> denominator)
{
    T quotient = numerator / denominator;
    T const remainder = numerator % denominator;
    if (remainder != 0 && detail::is_negative(remainder) == detail::is_negative(denominator))
    {
        ++quotient;
    }
    return quotient;
}

/// Modulo whose result takes the sign of the divisor, so it is in [0, modulus) for modulus > 0.
/// Satisfies value == floor_div(value, modulus) * modulus + floor_mod(value, modulus).
template<Integer T>
constexpr T floor_mod(T value, std::type_identity_t<T> modulus)
{
    T remainder = value % modulus;
    if (remainder != 0 && detail::is_negative(remainder) != detail::is_negative(modulus))
    {
        remainder += modulus;
    }
    return remainder;
}

//--------------------------------------------------------------------------------------------------
// Wrapping and rounding
//--------------------------------------------------------------------------------------------------

template<Integer T>
struct WrapResult
{
    T value;  ///< The input wrapped into [lower, upper]
    T wraps;  ///< Signed number of full ranges crossed: negative when wrapped below, positive above
};

/// Wraps @p value into the inclusive range [lower, upper] in constant time
template<Integer T>
constexpr WrapResult<T> clamp_with_wrap(T value, std::type_identity_t<T> lower, std::type_identity_t<T> upper)
{
    T const range = static_cast<T>(upper - lower + 1);
    T const offset = static_cast<T>(value - lower);
    return { static_cast<T>(lower + floor_mod(offset, range)), floor_div(offset, range) };
}

/// @return the smallest multiple of @p multiple that is >= @p value
template<Integer T>
constexpr T round_up_to_nearest_multiple(T value, std::type_identity_t<T> multiple)
{
    return static_cast<T>(ceil_div(value, multiple) * multiple);
}

/// @return the largest multiple of @p multiple that is <= @p value
template<Integer T>
constexpr T round_down_to_nearest_multiple(T value, std::type_identity_t<T> multiple)
{
    return static_cast<T>(floor_div(value, multiple) * multiple);
}

//--------------------------------------------------------------------------------------------------
// Digits (the sign of the number is ignored)
//--------------------------------------------------------------------------------------------------

template<Integer T>
constexpr std::size_t digit_count(T value, int base = 10)
{
    using U = std::make_unsigned_t<T>;
    auto magnitude = detail::magnitude(value);
    std::size_t count = 1;
    while (magnitude >= static_cast<U>(base))
    {
        magnitude /= static_cast<U>(base);
        ++count;
    }
    return count;
}

/// @return the digits from most to least significant; 0 yields {0}
template<Integer T>
constexpr std::vector<int> digits(T value, int base = 10)
{
    using U = std::make_unsigned_t<T>;
    auto magnitude = detail::magnitude(value);
    std::vector<int> result{};
    do
    {
        result.push_back(static_cast<int>(magnitude % static_cast<U>(base)));
        magnitude /= static_cast<U>(base);
    } while (magnitude != 0);
    std::ranges::reverse(result);
    return result;
}

/// Inverse of digits(): digits are given from most to least significant
template<Integer T = std::int64_t, std::ranges::input_range R>
constexpr T from_digits(R&& range, int base = 10)
{
    T result{0};
    for (auto const digit : range)
    {
        result = static_cast<T>(result * base + digit);
    }
    return result;
}

template<Integer T>
constexpr int digit_sum(T value, int base = 10)
{
    int sum = 0;
    for (int const digit : digits(value, base))
    {
        sum += digit;
    }
    return sum;
}

//--------------------------------------------------------------------------------------------------
// GCD, LCM, min, and max over ranges (std::gcd and std::lcm already handle two values)
//--------------------------------------------------------------------------------------------------

/// @return the gcd of all values; 0 for an empty range
template<std::ranges::input_range R> requires Integer<std::ranges::range_value_t<R>>
constexpr auto gcd_all(R&& range)
{
    std::ranges::range_value_t<R> result{0};
    for (auto const value : range)
    {
        result = std::gcd(result, value);
    }
    return result;
}

/// @return the lcm of all values (1 for an empty range, 0 if any value is 0)
/// @throws std::overflow_error if the result does not fit in the value type
template<std::ranges::input_range R> requires Integer<std::ranges::range_value_t<R>>
constexpr auto lcm_all(R&& range)
{
    using T = std::ranges::range_value_t<R>;
    using U = std::make_unsigned_t<T>;
    constexpr U max_value = static_cast<U>(std::numeric_limits<T>::max());

    U result{1};
    for (auto const value : range)
    {
        U const magnitude = detail::magnitude(value);
        if (magnitude == 0)
        {
            return T{0};
        }

        U const step = magnitude / std::gcd(result, magnitude);
        if (result > max_value / step)
        {
            throw std::overflow_error("lcm_all overflow");
        }
        result *= step;
    }
    return static_cast<T>(result);
}

/// @return the smallest element, or std::nullopt for an empty range
template<std::ranges::input_range R> requires std::totally_ordered<std::ranges::range_value_t<R>>
constexpr auto min_of(R&& range) -> std::optional<std::ranges::range_value_t<R>>
{
    auto it = std::ranges::begin(range);
    auto const end = std::ranges::end(range);
    if (it == end) return std::nullopt;

    std::ranges::range_value_t<R> best = *it;
    for (++it; it != end; ++it)
    {
        if (*it < best) best = *it;
    }
    return best;
}

/// @return the largest element, or std::nullopt for an empty range
template<std::ranges::input_range R> requires std::totally_ordered<std::ranges::range_value_t<R>>
constexpr auto max_of(R&& range) -> std::optional<std::ranges::range_value_t<R>>
{
    auto it = std::ranges::begin(range);
    auto const end = std::ranges::end(range);
    if (it == end) return std::nullopt;

    std::ranges::range_value_t<R> best = *it;
    for (++it; it != end; ++it)
    {
        if (best < *it) best = *it;
    }
    return best;
}

//--------------------------------------------------------------------------------------------------
// Modular arithmetic and the Chinese remainder theorem (64-bit, moduli must be positive)
//--------------------------------------------------------------------------------------------------

/// (a * b) % m without overflow, result in [0, m)
constexpr std::int64_t mul_mod(std::int64_t a, std::int64_t b, std::int64_t m)
{
    a = floor_mod(a, m);
    b = floor_mod(b, m);

    // Below floor(sqrt(2^63)) the product of two residues cannot overflow
    if (m <= 3037000499) return a * b % m;

    std::int64_t result = 0;
    while (b > 0)
    {
        if (b & 1) result = detail::add_mod(result, a, m);
        a = detail::add_mod(a, a, m);
        b >>= 1;
    }
    return result;
}

/// (base ^ exponent) % modulus for exponent >= 0, result in [0, modulus)
constexpr std::int64_t mod_pow(std::int64_t base, std::int64_t exponent, std::int64_t modulus)
{
    std::int64_t result = 1 % modulus;
    base = floor_mod(base, modulus);
    while (exponent > 0)
    {
        if (exponent & 1) result = mul_mod(result, base, modulus);
        base = mul_mod(base, base, modulus);
        exponent >>= 1;
    }
    return result;
}

/// Bezout coefficients: a * x + b * y == g, where g == gcd(a, b) >= 0
struct ExtGcd
{
    std::int64_t g;
    std::int64_t x;
    std::int64_t y;
};

constexpr ExtGcd ext_gcd(std::int64_t a, std::int64_t b)
{
    std::int64_t old_r = a, r = b;
    std::int64_t old_x = 1, x = 0;
    std::int64_t old_y = 0, y = 1;

    while (r != 0)
    {
        std::int64_t const q = old_r / r;
        std::int64_t const next_r = old_r - q * r;
        std::int64_t const next_x = old_x - q * x;
        std::int64_t const next_y = old_y - q * y;
        old_r = r; r = next_r;
        old_x = x; x = next_x;
        old_y = y; y = next_y;
    }

    if (old_r < 0) return { -old_r, -old_x, -old_y };
    return { old_r, old_x, old_y };
}

/// @return x in [0, modulus) with (a * x) % modulus == 1, or std::nullopt if a is not invertible
constexpr std::optional<std::int64_t> mod_inverse(std::int64_t a, std::int64_t modulus)
{
    auto const [g, x, y] = ext_gcd(floor_mod(a, modulus), modulus);
    if (g != 1) return std::nullopt;
    return floor_mod(x, modulus);
}

/// Represents all x satisfying x % modulus == remainder
struct Congruence
{
    std::int64_t remainder;
    std::int64_t modulus;
};

/// Combines two congruences; the moduli do not need to be coprime.
/// @return the combined congruence (modulus is the lcm), or std::nullopt if there is no solution
///         or the lcm overflows 64 bits
constexpr std::optional<Congruence> crt(Congruence a, Congruence b)
{
    auto const [g, p, q] = ext_gcd(a.modulus, b.modulus); // a.modulus * p + b.modulus * q == g
    std::int64_t const diff = b.remainder - a.remainder;
    if (diff % g != 0) return std::nullopt;

    std::int64_t const reduced_modulus = b.modulus / g;
    if (a.modulus > std::numeric_limits<std::int64_t>::max() / reduced_modulus) return std::nullopt;

    std::int64_t const lcm = a.modulus * reduced_modulus;
    std::int64_t const k = mul_mod(diff / g, p, reduced_modulus);
    return Congruence{ floor_mod(a.remainder + a.modulus * k, lcm), lcm };
}

/// Combines all congruences; an empty list yields {0, 1}
constexpr std::optional<Congruence> crt(std::span<Congruence const> congruences)
{
    Congruence result{ 0, 1 };
    for (auto const& congruence : congruences)
    {
        auto const combined = crt(result, congruence);
        if (!combined) return std::nullopt;
        result = *combined;
    }
    return result;
}

//--------------------------------------------------------------------------------------------------
// Intervals (inclusive on both ends)
//--------------------------------------------------------------------------------------------------

template<Integer T>
struct Interval
{
    T lo{};
    T hi{};

    constexpr bool empty() const { return lo > hi; }
    constexpr T length() const { return empty() ? T{0} : static_cast<T>(hi - lo + 1); }
    constexpr bool contains(T value) const { return lo <= value && value <= hi; }
    constexpr bool contains(Interval const& other) const { return lo <= other.lo && other.hi <= hi; }
    constexpr bool overlaps(Interval const& other) const { return lo <= other.hi && other.lo <= hi; }

    auto operator<=>(Interval const&) const = default;
};

/// @return the shared part of both intervals, or std::nullopt if they do not overlap
template<Integer T>
constexpr std::optional<Interval<T>> intersect(Interval<T> const& a, Interval<T> const& b)
{
    if (!a.overlaps(b)) return std::nullopt;
    return Interval<T>{ std::max(a.lo, b.lo), std::min(a.hi, b.hi) };
}

/// Sorts the intervals and merges those that overlap or touch (e.g. [1,3] and [4,6] become [1,6])
template<Integer T>
std::vector<Interval<T>> merge_intervals(std::vector<Interval<T>> intervals)
{
    std::ranges::sort(intervals);

    std::vector<Interval<T>> merged{};
    for (auto const& interval : intervals)
    {
        if (!merged.empty() && (interval.lo <= merged.back().hi || interval.lo - merged.back().hi == 1))
        {
            merged.back().hi = std::max(merged.back().hi, interval.hi);
        }
        else
        {
            merged.push_back(interval);
        }
    }
    return merged;
}

//--------------------------------------------------------------------------------------------------
// GLM vector helpers (work with any glm::vec<L, T>, e.g. ivec2, i64vec3, vec2)
//--------------------------------------------------------------------------------------------------

/// Hash usable with unordered containers: std::unordered_set<glm::ivec2, VecHash>
struct VecHash
{
    template<glm::length_t L, typename T, glm::qualifier Q>
    std::size_t operator()(glm::vec<L, T, Q> const& vec) const noexcept
    {
        std::size_t seed = 0;
        for (glm::length_t i = 0; i < L; ++i)
        {
            seed ^= std::hash<T>{}(vec[i]) + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};

/// Sum of the absolute coordinate differences
template<glm::length_t L, typename T, glm::qualifier Q>
constexpr T manhattan_distance(glm::vec<L, T, Q> const& a, glm::vec<L, T, Q> const& b)
{
    T sum{};
    for (glm::length_t i = 0; i < L; ++i)
    {
        sum += detail::abs_diff(a[i], b[i]);
    }
    return sum;
}

/// Exact squared distance in the vector's own type; prefer it over euclidean_distance for comparisons
template<glm::length_t L, typename T, glm::qualifier Q>
constexpr T squared_distance(glm::vec<L, T, Q> const& a, glm::vec<L, T, Q> const& b)
{
    T sum{};
    for (glm::length_t i = 0; i < L; ++i)
    {
        T const diff = detail::abs_diff(a[i], b[i]);
        sum += static_cast<T>(diff * diff);
    }
    return sum;
}

template<glm::length_t L, typename T, glm::qualifier Q>
auto euclidean_distance(glm::vec<L, T, Q> const& a, glm::vec<L, T, Q> const& b) -> double
{
    double sum = 0.0;
    for (glm::length_t i = 0; i < L; ++i)
    {
        double const diff = static_cast<double>(detail::abs_diff(a[i], b[i]));
        sum += diff * diff;
    }
    return std::sqrt(sum);
}

} // namespace AoC::Math
