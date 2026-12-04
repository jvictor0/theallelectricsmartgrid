#pragma once

// Generated from DSP.QuadDelay.dampingSnapshot. Do not edit.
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
struct QuadDelayDampingSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                struct
                {
                    Vector m_G;
                    Vector m_s;
                } m_lowPass;

            } m_highPass;

            struct
            {
                Vector m_G;
                Vector m_s;
            } m_lowPass;

        } m_state;

    };

    struct Output
    {
        struct
        {
            Vector m_G;
        } m_highPass;

        struct
        {
            Vector m_G;
        } m_lowPass;

    };

    template<typename State>
    static Output Process(State& state)
    {
        const Vector v0 = state.m_state.m_highPass.m_lowPass.m_G;
        const Vector v2 = state.m_state.m_lowPass.m_G;
        Output output;
        output.m_highPass.m_G = v0;
        output.m_lowPass.m_G = v2;
        return output;
    }

};
