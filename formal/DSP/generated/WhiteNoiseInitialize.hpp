#pragma once

// Generated from DSP.WhiteNoise.reseed. Do not edit.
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
struct WhiteNoiseInitialize
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    using Input = size_t;

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const MultiChannelNumber<std::uint32_t, Size> v0 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(1));
        const MultiChannelNumber<std::uint32_t, Size> v1 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(input));
        const MultiChannelNumber<std::uint32_t, Size> v2 = MultiChannelNumber<std::uint32_t, Size>::LaneIndices();
        const MultiChannelNumber<std::uint32_t, Size> v3 = (v1 + v2);
        const MultiChannelNumber<std::uint32_t, Size> v4 = (v3 + v0);
        const MultiChannelNumber<std::uint32_t, Size> v5 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(2654435761));
        const MultiChannelNumber<std::uint32_t, Size> v6 = (v4 * v5);
        const MultiChannelNumber<std::uint32_t, Size> v7 = MultiChannelNumber<std::uint32_t, Size>::IfLess(v6, v0, v0, v6);
        state.m_bits = v7;
    }

};
