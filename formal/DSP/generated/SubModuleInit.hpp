#pragma once

// Generated from SmartGridOne.Sub.init. Do not edit.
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
struct SubModuleInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_samplePeriod;
        Vector m_gainAlpha;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_shape = v0;
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-26f : 0x10000000000000p-55));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83126fp-33f : 0x10624dd2f1a9fcp-62));
        state.m_processor.m_mapping.m_volume.m_previous = v1;
        state.m_processor.m_mapping.m_volume.m_mapped = v2;
        state.m_processor.m_mapping.m_drive.m_previous = v3;
        state.m_processor.m_mapping.m_drive.m_mapped = v4;
        state.m_processor.m_mapping.m_rise.m_previous = v5;
        state.m_processor.m_mapping.m_rise.m_mapped = v6;
        state.m_processor.m_mapping.m_fall.m_previous = v7;
        state.m_processor.m_mapping.m_fall.m_mapped = v8;
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = input.m_gainAlpha;
        state.m_processor.m_core.m_amp.m_gain = v9;
        state.m_processor.m_core.m_amp.m_alpha = v10;
        const size_t v11 = Size;
        struct loop_v12_Type
        {
        };

        [[maybe_unused]] loop_v12_Type loop_v12;
        for (std::size_t v13 = 0; v13 < v11; ++v13)
        {
            const Number v14 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
            state.m_processor.m_core.m_amp.m_target[v13] = v14;
            const Number v15 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            state.m_processor.m_core.m_amp.m_running[v13] = v15;
        }

        const Vector v16 = (input.m_samplePeriod * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
        const Vector v17 = (-(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xC90FDBp-21f : 0x1921FB54442D18p-50)) * v16));
        const Vector v18 = v17.Exp();
        state.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_alpha = v18;
    }

};
