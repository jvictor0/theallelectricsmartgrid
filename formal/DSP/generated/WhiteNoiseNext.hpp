#pragma once

// Generated from DSP.WhiteNoise.next. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct WhiteNoiseNext
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static MultiChannelNumber<std::uint32_t, Size> Process(State& state)
    {
        const MultiChannelNumber<std::uint32_t, Size> v0 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v1 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_bits.Load() ^ v0.Load());
        const MultiChannelNumber<std::uint32_t, Size> v2 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v1.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v3 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v1.Load() ^ v2.Load());
        const MultiChannelNumber<std::uint32_t, Size> v4 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v3.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v5 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v3.Load() ^ v4.Load());
        state.m_bits = v5;
        return v5;
    }

};
