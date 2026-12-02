#pragma once

// Generated from DSP.GrainManager.write. Do not edit.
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
struct LiveGrainWrite
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        Vector m_sample;
        size_t m_hostSample;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = (static_cast<size_t>(input.m_hostSample) % static_cast<size_t>(16777216));
        const double v1 = static_cast<double>(input.m_hostSample);
        const bool v2 = (v1 < state.m_firstSampleTime);
        double v3;
        if (v2)
        {
            v3 = v1;
        }
        else
        {
            v3 = state.m_firstSampleTime;
        }

        const Vector v4 = input.m_sample;
        state.m_delayLine[v0] = v4;
        state.m_firstSampleTime = v3;
        state.m_latestSampleTime = v1;
    }

};
