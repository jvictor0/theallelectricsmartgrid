#pragma once

// Generated from SmartGridOne.Nonagon.init. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "TimeWarpInverter.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct NonagonModuleInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Number m_minimum;
        double m_externalFrequency;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Number v0 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v1 = input.m_minimum;
        state.m_tempo.m_previous = v0;
        state.m_tempo.m_mapped = v1;
        const std::int64_t v2 = static_cast<std::int64_t>(0LL);
        const size_t v3 = 0;
        const double v4 = input.m_externalFrequency;
        const unsigned v5 = 0u;
        state.m_processor.m_core.m_externalClock.m_processor.m_samplesSinceLastClock = v2;
        state.m_processor.m_core.m_externalClock.m_processor.m_ticksOffset = v3;
        state.m_processor.m_core.m_externalClock.m_processor.m_freqOut = v4;
        state.m_processor.m_core.m_externalClock.m_processor.m_mode = v5;
    }

};
