#pragma once

// Generated from PhaseTime.ClockRuntime.modulatorControls. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeModulatorControls
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        float m_attack;
        std::array<float, 6> m_weights;
        double m_phase;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        std::array<float, 6> v0;
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const double v2 = static_cast<double>(input.m_loops[v1].m_cycleRatio);
            const double v3 = (1.0 / v2);
            const float v4 = static_cast<float>(v3);
            v0[v1] = v4;
        }

        bool v7;
        if (input.m_running)
        {
            bool v6;
            if (input.m_restart)
            {
                v6 = true;
            }
            else
            {
                const bool v5 = !input.m_wasRunning;
                v6 = v5;
            }

            v7 = v6;
        }
        else
        {
            v7 = false;
        }

        const bool v8 = (v7 == true);
        double v9;
        if (v8)
        {
            v9 = 0.0;
        }
        else
        {
            v9 = input.m_phase;
        }

        const float v10 = (0xcccccdp-24f * input.m_attack);
        const float v11 = (0xcccccdp-27f + v10);
        Output output;
        output.m_attack = v11;
        output.m_weights = v0;
        output.m_phase = v9;
        return output;
    }

};
