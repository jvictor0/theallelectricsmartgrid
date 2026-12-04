#pragma once

// Generated from DSP.VoiceShape.svfSnapshot. Do not edit.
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
struct VoiceShapeSVFSnapshot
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

    struct Output
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_lowPass;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_highPass;

        struct
        {
            Vector m_rate;
        } m_reducer;

    };

    template<typename State>
    static Output Process(State& state)
    {
        const Vector v0 = state.m_lowPass.m_k;
        const Vector v1 = state.m_lowPass.m_a1;
        const Vector v2 = state.m_lowPass.m_a2;
        const Vector v3 = state.m_lowPass.m_a3;
        const Vector v6 = state.m_highPass.m_k;
        const Vector v7 = state.m_highPass.m_a1;
        const Vector v8 = state.m_highPass.m_a2;
        const Vector v9 = state.m_highPass.m_a3;
        const Vector v14 = state.m_reducer.m_freq;
        Output output;
        output.m_lowPass.m_k = v0;
        output.m_lowPass.m_a1 = v1;
        output.m_lowPass.m_a2 = v2;
        output.m_lowPass.m_a3 = v3;
        output.m_highPass.m_k = v6;
        output.m_highPass.m_a1 = v7;
        output.m_highPass.m_a2 = v8;
        output.m_highPass.m_a3 = v9;
        output.m_reducer.m_rate = v14;
        return output;
    }

};
