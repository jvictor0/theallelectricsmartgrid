#pragma once

// Generated from DSP.WhiteNoise.generate. Do not edit.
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
struct WhiteNoiseGenerate
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        MultiChannelNumber<std::uint32_t, Size> m_bits;
    };

    template<typename State>
    static Vector Process(State& state)
    {
        const MultiChannelNumber<std::uint32_t, Size> v0 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_bits.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v1 = MultiChannelNumber<std::uint32_t, Size>::FromVector(state.m_bits.Load() ^ v0.Load());
        const MultiChannelNumber<std::uint32_t, Size> v2 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v1.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v3 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v1.Load() ^ v2.Load());
        const MultiChannelNumber<std::uint32_t, Size> v4 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v3.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v5 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v3.Load() ^ v4.Load());
        const MultiChannelNumber<std::uint32_t, Size> v6 = (13 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() << 13) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v7 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() ^ v6.Load());
        const MultiChannelNumber<std::uint32_t, Size> v8 = (17 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v7.Load() >> 17) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v9 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v7.Load() ^ v8.Load());
        const MultiChannelNumber<std::uint32_t, Size> v10 = (5 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v9.Load() << 5) : MultiChannelNumber<std::uint32_t, Size>());
        const MultiChannelNumber<std::uint32_t, Size> v11 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v9.Load() ^ v10.Load());
        const MultiChannelNumber<std::uint32_t, Size> v12 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v13 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() & v12.Load());
        const Vector v14 = v13.template Convert<Number>();
        const MultiChannelNumber<std::uint32_t, Size> v15 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v5.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v16 = v15.template Convert<Number>();
        const Vector v17 = (v14 + v16);
        const MultiChannelNumber<std::uint32_t, Size> v18 = MultiChannelNumber<std::uint32_t, Size>::Splat(static_cast<std::uint32_t>(65535));
        const MultiChannelNumber<std::uint32_t, Size> v19 = MultiChannelNumber<std::uint32_t, Size>::FromVector(v11.Load() & v18.Load());
        const Vector v20 = v19.template Convert<Number>();
        const Vector v21 = (v17 + v20);
        const MultiChannelNumber<std::uint32_t, Size> v22 = (16 < 32 ? MultiChannelNumber<std::uint32_t, Size>::FromVector(v11.Load() >> 16) : MultiChannelNumber<std::uint32_t, Size>());
        const Vector v23 = v22.template Convert<Number>();
        const Vector v24 = (v21 + v23);
        const Vector v28 = (v24 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xffff00p-7f : 0x1fffe000000000p-36)));
        const Vector v29 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x93cd3ap-40f : 0x1279a74590331cp-69)));
        state.m_bits = v11;
        return v29;
    }

};
