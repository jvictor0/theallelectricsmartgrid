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
        Vector v48{};
        for (std::size_t v49 = 0; v49 < 4; ++v49)
        {
            const float v50 = state.m_sources[v49].m_hpFilter.m_state.m_k;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v48[v49] = v50;
        }

        static_assert(Size == 4);
        Vector v62{};
        for (std::size_t v63 = 0; v63 < 4; ++v63)
        {
            const float v65 = state.m_sources[v63].m_hpFilter.m_state.m_a1;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v62[v63] = v65;
        }

        static_assert(Size == 4);
        Vector v76{};
        for (std::size_t v77 = 0; v77 < 4; ++v77)
        {
            const float v80 = state.m_sources[v77].m_hpFilter.m_state.m_a2;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v76[v77] = v80;
        }

        static_assert(Size == 4);
        Vector v90{};
        for (std::size_t v91 = 0; v91 < 4; ++v91)
        {
            const float v95 = state.m_sources[v91].m_hpFilter.m_state.m_a3;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v90[v91] = v95;
        }

        static_assert(Size == 4);
        Vector v104{};
        for (std::size_t v105 = 0; v105 < 4; ++v105)
        {
            const float v112 = state.m_sources[v105].m_lpFilter.m_state.m_k;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v104[v105] = v112;
        }

        static_assert(Size == 4);
        Vector v118{};
        for (std::size_t v119 = 0; v119 < 4; ++v119)
        {
            const float v127 = state.m_sources[v119].m_lpFilter.m_state.m_a1;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v118[v119] = v127;
        }

        static_assert(Size == 4);
        Vector v132{};
        for (std::size_t v133 = 0; v133 < 4; ++v133)
        {
            const float v142 = state.m_sources[v133].m_lpFilter.m_state.m_a2;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v132[v133] = v142;
        }

        static_assert(Size == 4);
        Vector v146{};
        for (std::size_t v147 = 0; v147 < 4; ++v147)
        {
            const float v157 = state.m_sources[v147].m_lpFilter.m_state.m_a3;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v146[v147] = v157;
        }

        Output output;
        output.m_highPass.m_k = v48;
        output.m_highPass.m_a1 = v62;
        output.m_highPass.m_a2 = v76;
        output.m_highPass.m_a3 = v90;
        output.m_lowPass.m_k = v104;
        output.m_lowPass.m_a1 = v118;
        output.m_lowPass.m_a2 = v132;
        output.m_lowPass.m_a3 = v146;
        return output;
    }

};
