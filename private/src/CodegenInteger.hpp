#pragma once

#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>

namespace CodegenInteger
{
// The Lean callers prove a positive divisor.
//
inline int64_t FloorDiv(int64_t value, int64_t positiveDivisor)
{
    return value / positiveDivisor - (value % positiveDivisor < 0 ? 1 : 0);
}

inline int64_t FloorMod(int64_t value, int64_t positiveDivisor)
{
    const int64_t remainder = value % positiveDivisor;
    return remainder < 0 ? remainder + positiveDivisor : remainder;
}

template<typename Number>
std::uint64_t SaturatingToWord(Number value)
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

inline int64_t SaturatingFromFloat(double value)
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
