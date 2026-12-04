#pragma once

// Generated from DSP.VoiceShape.tuneSVF. Do not edit.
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
struct VoiceShapeSVFTuning
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
            Vector m_ic1;
            Vector m_ic2;
        } m_lowPass;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
            Vector m_ic1;
            Vector m_ic2;
        } m_highPass;

        struct
        {
            Vector m_phase;
            Vector m_output;
            Vector m_freq;
        } m_reducer;

        struct
        {
            Vector m_gain;
            Vector m_tanhGain;
        } m_saturation;

    };

    struct Input
    {
        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_lowPass;

        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_highPass;

        Vector m_rate;
        Vector m_gain;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = Math4096::TanPi(input.m_lowPass.m_cutoff);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_lowPass.m_q);
        const Vector v6 = (v0 + v1);
        const Vector v7 = Vector::FusedMultiplyAdd(v0, v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v7);
        const Vector v10 = (v0 + v1);
        const Vector v11 = Vector::FusedMultiplyAdd(v0, v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v12 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v11);
        const Vector v13 = (v0 * v12);
        const Vector v14 = (v0 + v1);
        const Vector v15 = Vector::FusedMultiplyAdd(v0, v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v16 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v15);
        const Vector v17 = (v0 * v16);
        const Vector v18 = (v0 * v17);
        state.m_lowPass.m_k = v1;
        state.m_lowPass.m_a1 = v8;
        state.m_lowPass.m_a2 = v13;
        state.m_lowPass.m_a3 = v18;
        const Vector v27 = Math4096::TanPi(input.m_highPass.m_cutoff);
        const Vector v28 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_highPass.m_q);
        const Vector v33 = (v27 + v28);
        const Vector v34 = Vector::FusedMultiplyAdd(v27, v33, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v34);
        const Vector v37 = (v27 + v28);
        const Vector v38 = Vector::FusedMultiplyAdd(v27, v37, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v38);
        const Vector v40 = (v27 * v39);
        const Vector v41 = (v27 + v28);
        const Vector v42 = Vector::FusedMultiplyAdd(v27, v41, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v42);
        const Vector v44 = (v27 * v43);
        const Vector v45 = (v27 * v44);
        state.m_highPass.m_k = v28;
        state.m_highPass.m_a1 = v35;
        state.m_highPass.m_a2 = v40;
        state.m_highPass.m_a3 = v45;
        const Vector v54 = state.m_saturation.m_gain;
        const bool v56 = (input.m_gain != v54);
        const bool v57 = (v56 == true);
        if (v57)
        {
            const Vector v58 = (input.m_gain * input.m_gain);
            const Vector v59 = (input.m_gain * (v58 + Vector::Splat(27)));
            const Vector v60 = Vector::FusedMultiplyAdd(input.m_gain * Vector::Splat(9), input.m_gain, Vector::Splat(27));
            const Vector v61 = (v59 / v60);
            const Vector v62 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v61));
            const Vector v63 = input.m_gain;
            state.m_saturation.m_gain = v63;
            state.m_saturation.m_tanhGain = v62;
        }
        else
        {
        }

        const Vector v64 = input.m_rate;
        state.m_reducer.m_freq = v64;
    }

};
