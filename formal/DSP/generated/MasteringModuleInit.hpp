#pragma once

// Generated from SmartGridOne.Mastering.initBus. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MasteringModuleInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Number m_minBass;
        Number m_bassLogRatio;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Number v0 = (static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53) * input.m_bassLogRatio);
        const Number v1 = MultiChannelNumber<Number, 1>::Splat(v0).Exp2()[0];
        const Number v2 = (v1 * input.m_minBass);
        const Number v3 = (static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53) * static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50));
        const Number v4 = MultiChannelNumber<Number, 1>::Splat(v3).Exp2()[0];
        const Number v5 = (v4 * static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Number v6 = input.m_minBass;
        const Number v7 = input.m_bassLogRatio;
        state.m_config.m_minBass = v6;
        state.m_config.m_bassLogRatio = v7;
        const Number v8 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v9 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v10 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v11 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v12 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v13 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v14 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v15 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v16 = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53);
        const Number v17 = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53);
        const Number v18 = static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53);
        const Number v19 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v20 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        state.m_processor.m_curves.m_low.m_previous = v8;
        state.m_processor.m_curves.m_low.m_mapped = v9;
        state.m_processor.m_curves.m_lowMid.m_previous = v10;
        state.m_processor.m_curves.m_lowMid.m_mapped = v11;
        state.m_processor.m_curves.m_highMid.m_previous = v12;
        state.m_processor.m_curves.m_highMid.m_mapped = v13;
        state.m_processor.m_curves.m_high.m_previous = v14;
        state.m_processor.m_curves.m_high.m_mapped = v15;
        state.m_processor.m_curves.m_bass.m_previous = v16;
        state.m_processor.m_curves.m_bass.m_mapped = v2;
        state.m_processor.m_curves.m_midFactor.m_previous = v17;
        state.m_processor.m_curves.m_midFactor.m_mapped = v5;
        state.m_processor.m_curves.m_highFactor.m_previous = v18;
        state.m_processor.m_curves.m_highFactor.m_mapped = v5;
        state.m_processor.m_curves.m_gain.m_previous = v19;
        state.m_processor.m_curves.m_gain.m_mapped = v20;
    }

};
