#pragma once

// Generated from DSP.WanderingRandomLFO.process64. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "WanderingRandomLFORefresh64.hpp"
#include "WanderingRandomLFOWrap64.hpp"
struct WanderingRandomLFO64
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename State>
    static double Process(State& state)
    {
        const double v9 = state.m_cubic.m_a;
        const double v10 = state.m_cubic.m_b;
        const double v11 = state.m_cubic.m_c;
        const double v12 = state.m_cubic.m_d;
        const double v13 = state.m_phase;
        const size_t v16 = state.m_frameRemaining;
        const double v19 = std::fma(v9, v13, v10);
        const double v20 = std::fma(v19, v13, v11);
        const double v21 = std::fma(v20, v13, v12);
        const bool v22 = (v16 == 0);
        if (v22)
        {
            WanderingRandomLFORefresh64::Process(state);
            const double v23 = (state.m_phaseIncrement * 1.0);
            const double v24 = (state.m_phase + v23);
            const size_t v25 = 31;
            state.m_phase = v24;
            state.m_frameRemaining = v25;
            const double v39 = state.m_phase;
            const bool v45 = (v39 < 1.0);
            if (v45)
            {
            }
            else
            {
                WanderingRandomLFOWrap64::Process(state);
            }

        }
        else
        {
            const size_t v46 = (static_cast<size_t>(v16) - static_cast<size_t>(1));
            const double v47 = (state.m_phaseIncrement * 1.0);
            const double v48 = (state.m_phase + v47);
            state.m_phase = v48;
            state.m_frameRemaining = v46;
            const double v62 = state.m_phase;
            const bool v68 = (v62 < 1.0);
            if (v68)
            {
            }
            else
            {
                WanderingRandomLFOWrap64::Process(state);
            }

        }

        return v21;
    }

};
