#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <limits>
#include <numeric>
#include <type_traits>

namespace CodegenInteger
{
template<typename I>
I Add(I a, I b)
{
    constexpr I x_min = std::numeric_limits<I>::min();
    constexpr I x_max = std::numeric_limits<I>::max();
    if constexpr (std::is_unsigned_v<I>)
    {
        if (a > x_max - b)
        {
            std::abort();
        }
    }
    else if ((b > 0 && a > x_max - b) || (b < 0 && a < x_min - b))
    {
        std::abort();
    }

    return a + b;
}

inline int64_t Subtract(int64_t a, int64_t b)
{
    constexpr auto x_min = std::numeric_limits<int64_t>::min();
    constexpr auto x_max = std::numeric_limits<int64_t>::max();
    if ((b > 0 && a < x_min + b) || (b < 0 && a > x_max + b))
    {
        std::abort();
    }

    return a - b;
}

inline int64_t Negate(int64_t value)
{
    return Subtract(0, value);
}

inline int64_t FloorDiv(int64_t value, int64_t positiveDivisor)
{
    return value / positiveDivisor - (value % positiveDivisor < 0 ? 1 : 0);
}

inline int64_t EuclideanDiv(int64_t value, int64_t divisor)
{
    if (divisor > 0)
    {
        return FloorDiv(value, divisor);
    }

    if (divisor == 0)
    {
        return 0;
    }

    if (divisor == -1)
    {
        return Negate(value);
    }

    const int64_t quotient = value / divisor;
    return quotient + (value % divisor < 0 ? 1 : 0);
}

inline int64_t EuclideanMod(int64_t value, int64_t divisor)
{
    if (divisor == 0)
    {
        return value;
    }

    if (divisor == -1)
    {
        return 0;
    }

    const int64_t remainder = value % divisor;
    if (remainder < 0)
    {
        return divisor > 0 ? remainder + divisor : remainder - divisor;
    }

    return remainder;
}

inline size_t NatDiv(size_t value, size_t divisor)
{
    return divisor == 0 ? 0 : value / divisor;
}

inline size_t NatMod(size_t value, size_t divisor)
{
    return divisor == 0 ? value : value % divisor;
}

inline int64_t FromIndex(size_t value)
{
    if (value > static_cast<uint64_t>(std::numeric_limits<int64_t>::max()))
    {
        std::abort();
    }

    return static_cast<int64_t>(value);
}

inline size_t ToIndex(int64_t value)
{
    if (value <= 0)
    {
        return 0;
    }

    if (static_cast<uint64_t>(value) > std::numeric_limits<size_t>::max())
    {
        std::abort();
    }

    return static_cast<size_t>(value);
}

template<typename Number>
std::uint64_t ToWord(Number value)
{
    if (!(value > 0))
    {
        return 0;
    }

    if (value >= static_cast<Number>(0x1p64))
    {
        return std::numeric_limits<std::uint64_t>::max();
    }

    return static_cast<std::uint64_t>(value);
}

inline int64_t FromFloat(double value)
{
    constexpr double x_upperBound = 0x1p63;
    if (std::isnan(value))
    {
        return 0;
    }

    if (value >= x_upperBound)
    {
        return std::numeric_limits<int64_t>::max();
    }

    if (value <= -x_upperBound)
    {
        return std::numeric_limits<int64_t>::min();
    }

    return static_cast<int64_t>(value);
}
}
