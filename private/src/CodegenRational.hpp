#pragma once

#include "CodegenInteger.hpp"

namespace CodegenRational
{
struct Value
{
    std::int64_t m_numerator = 0;
    std::int64_t m_denominator = 1;

    bool operator==(const Value& other) const
    {
        return m_numerator == other.m_numerator && m_denominator == other.m_denominator;
    }
};

// Two signed-word factors and the sum or difference of two cross products
// fit in a signed double-width word with positive signed denominators.
//
using Wide = __int128_t;

inline Value Normalize(Wide numerator, Wide denominator)
{
    Wide dividend = numerator < 0 ? -numerator : numerator;
    Wide divisor = denominator;
    while (divisor != 0)
    {
        const Wide remainder = dividend % divisor;
        dividend = divisor;
        divisor = remainder;
    }

    // The caller proves that the reduced result fits before narrowing.
    //
    return {static_cast<std::int64_t>(numerator / dividend),
        static_cast<std::int64_t>(denominator / dividend)};
}

inline Value FromInt(std::int64_t value)
{
    return {value, 1};
}

inline Value Add(Value left, Value right)
{
    return Normalize(static_cast<Wide>(left.m_numerator) * right.m_denominator +
            static_cast<Wide>(right.m_numerator) * left.m_denominator,
        static_cast<Wide>(left.m_denominator) * right.m_denominator);
}

inline Value Subtract(Value left, Value right)
{
    return Normalize(static_cast<Wide>(left.m_numerator) * right.m_denominator -
            static_cast<Wide>(right.m_numerator) * left.m_denominator,
        static_cast<Wide>(left.m_denominator) * right.m_denominator);
}

inline Value Multiply(Value left, Value right)
{
    return Normalize(static_cast<Wide>(left.m_numerator) * right.m_numerator,
        static_cast<Wide>(left.m_denominator) * right.m_denominator);
}

inline bool Less(Value left, Value right)
{
    return static_cast<Wide>(left.m_numerator) * right.m_denominator <
        static_cast<Wide>(right.m_numerator) * left.m_denominator;
}

inline std::int64_t Floor(Value value)
{
    return CodegenInteger::FloorDiv(value.m_numerator, value.m_denominator);
}

inline double ToFloat(Value value)
{
    return static_cast<double>(value.m_numerator) / static_cast<double>(value.m_denominator);
}
}
