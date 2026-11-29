#pragma once

// Generated from DSP.GangedRandomLFO.tick. Do not edit.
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
struct GangedRandomLFOPlayback
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        Vector m_source;
        Vector m_target;
        Vector m_shape;
        WideVector m_waitingSamples;
        WideVector m_movingIncrement;
        Vector m_frameStart;
        Vector m_frameEnd;
        Vector m_frameDelta;
        Vector m_output;
        size_t m_framePosition;
        size_t m_frameStartSamples;
        double m_roundSamples;
        double m_sampleRate;
        bool m_hasRound;
    };

    template<typename State>
    static bool Process(State& state)
    {
        const Vector v5 = state.m_frameStart;
        const Vector v7 = state.m_frameDelta;
        const size_t v9 = state.m_framePosition;
        const bool v14 = (v9 < 32);
        bool v20;
        if (v14)
        {
            const Vector v15 = Vector::Splat(static_cast<Number>(v9));
            const Vector v16 = (v15 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
            const size_t v17 = (static_cast<size_t>(v9) + static_cast<size_t>(1));
            const Vector v18 = (v7 * v16);
            const Vector v19 = (v5 + v18);
            state.m_output = v19;
            state.m_framePosition = v17;
            v20 = true;
        }
        else
        {
            v20 = false;
        }

        return v20;
    }

};
