#pragma once

// Generated from DSP.SourceMixer.capture. Do not edit.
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
struct SourceMixerSnapshot
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_highPass;

        struct
        {
            Vector m_k;
            Vector m_a1;
            Vector m_a2;
            Vector m_a3;
        } m_lowPass;

    };

    template<typename State>
    static Output Process(State& state)
    {
        static_assert(Size == 4);
        Vector v92{};
        for (std::size_t v93 = 0; v93 < 4; ++v93)
        {
            const Number v94 = state.m_sources[v93].m_state.m_strip.m_highPass.m_k;
            v92[v93] = v94;
        }

        static_assert(Size == 4);
        Vector v117{};
        for (std::size_t v118 = 0; v118 < 4; ++v118)
        {
            const Number v120 = state.m_sources[v118].m_state.m_strip.m_highPass.m_a1;
            v117[v118] = v120;
        }

        static_assert(Size == 4);
        Vector v142{};
        for (std::size_t v143 = 0; v143 < 4; ++v143)
        {
            const Number v146 = state.m_sources[v143].m_state.m_strip.m_highPass.m_a2;
            v142[v143] = v146;
        }

        static_assert(Size == 4);
        Vector v167{};
        for (std::size_t v168 = 0; v168 < 4; ++v168)
        {
            const Number v172 = state.m_sources[v168].m_state.m_strip.m_highPass.m_a3;
            v167[v168] = v172;
        }

        static_assert(Size == 4);
        Vector v192{};
        for (std::size_t v193 = 0; v193 < 4; ++v193)
        {
            const Number v200 = state.m_sources[v193].m_state.m_strip.m_lowPass.m_k;
            v192[v193] = v200;
        }

        static_assert(Size == 4);
        Vector v217{};
        for (std::size_t v218 = 0; v218 < 4; ++v218)
        {
            const Number v226 = state.m_sources[v218].m_state.m_strip.m_lowPass.m_a1;
            v217[v218] = v226;
        }

        static_assert(Size == 4);
        Vector v242{};
        for (std::size_t v243 = 0; v243 < 4; ++v243)
        {
            const Number v252 = state.m_sources[v243].m_state.m_strip.m_lowPass.m_a2;
            v242[v243] = v252;
        }

        static_assert(Size == 4);
        Vector v267{};
        for (std::size_t v268 = 0; v268 < 4; ++v268)
        {
            const Number v278 = state.m_sources[v268].m_state.m_strip.m_lowPass.m_a3;
            v267[v268] = v278;
        }

        Output output;
        output.m_highPass.m_k = v92;
        output.m_highPass.m_a1 = v117;
        output.m_highPass.m_a2 = v142;
        output.m_highPass.m_a3 = v167;
        output.m_lowPass.m_k = v192;
        output.m_lowPass.m_a1 = v217;
        output.m_lowPass.m_a2 = v242;
        output.m_lowPass.m_a3 = v267;
        return output;
    }

};
