#pragma once

// Generated from SmartGridOne.RandomLFO.resetProcessor. Do not edit.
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
struct GangedRandomLFOResetProcessor
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        std::uint64_t m_seed;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        std::array<float, 4> v0;
        for (std::size_t v1 = 0; v1 < 4; ++v1)
        {
            v0[v1] = 0.0f;
        }

        std::array<double, 4> v2;
        for (std::size_t v3 = 0; v3 < 4; ++v3)
        {
            v2[v3] = 0.0;
        }

        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const WideVector v7 = WideVector::Splat(0.0);
        const WideVector v8 = WideVector::Splat(0.0);
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const size_t v13 = 32;
        const size_t v14 = 0;
        const double v15 = 0.0;
        const double v16 = 0.0;
        const bool v17 = false;
        const std::uint64_t v18 = input.m_seed;
        const double v19 = 0.0;
        const size_t v20 = 0;
        const size_t v21 = 0;
        state.m_round.m_seed = v18;
        state.m_round.m_source = v0;
        state.m_round.m_target = v0;
        state.m_round.m_shape = v0;
        state.m_round.m_waitingIncrement = v2;
        state.m_round.m_movingIncrement = v2;
        state.m_round.m_waitingSamples = v2;
        state.m_round.m_laneEndSamples = v2;
        state.m_round.m_roundSamples = v19;
        state.m_round.m_initialFrameStart = v20;
        state.m_round.m_initialPosition = v21;
        state.m_playback.m_source = v4;
        state.m_playback.m_target = v5;
        state.m_playback.m_shape = v6;
        state.m_playback.m_waitingSamples = v7;
        state.m_playback.m_movingIncrement = v8;
        state.m_playback.m_frameStart = v9;
        state.m_playback.m_frameEnd = v10;
        state.m_playback.m_frameDelta = v11;
        state.m_playback.m_output = v12;
        state.m_playback.m_framePosition = v13;
        state.m_playback.m_frameStartSamples = v14;
        state.m_playback.m_roundSamples = v15;
        state.m_playback.m_sampleRate = v16;
        state.m_playback.m_hasRound = v17;
    }

};
