#pragma once

// Generated from SmartGridOne.PolyXFader.sharedClock. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct PolyXFaderClock
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
    };

    struct Input
    {
        double m_phase;
        double m_period;
        double m_maxWaveCycles;
        std::array<std::int64_t, 6> m_ratios;
    };

    struct Output
    {
        double m_masterPhase;
        std::array<double, 6> m_cycleRatios;
        float m_minWaveMultLimit;
        std::array<float, 6> m_waveMultLimits;
    };

    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        std::array<double, 6> v0;
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const double v2 = static_cast<double>(input.m_ratios[v1]);
            v0[v1] = v2;
        }

        const double v3 = (input.m_maxWaveCycles * input.m_period);
        std::array<float, 6> v4;
        for (std::size_t v5 = 0; v5 < 6; ++v5)
        {
            const double v6 = (v3 / v0[v5]);
            const float v7 = static_cast<float>(v6);
            v4[v5] = v7;
        }

        [[maybe_unused]] float loop_v8;
        loop_v8 = v4[0];
        for (std::size_t v9 = 0; v9 < 6; ++v9)
        {
            const bool v10 = (loop_v8 < v4[v9]);
            float v11;
            if (v10)
            {
                v11 = loop_v8;
            }
            else
            {
                v11 = v4[v9];
            }

            loop_v8 = v11;
        }

        Output output;
        output.m_masterPhase = input.m_phase;
        output.m_cycleRatios = v0;
        output.m_minWaveMultLimit = loop_v8;
        output.m_waveMultLimits = v4;
        return output;
    }

};
