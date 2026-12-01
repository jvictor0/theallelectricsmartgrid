#pragma once

// Generated from PhaseTime.ClockRuntime.prepare. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimePrepare
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        double m_phase;
        double m_periodSamples;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_restart == true);
        double v1;
        if (v0)
        {
            v1 = 0.0;
        }
        else
        {
            v1 = input.m_phase;
        }

        const bool v2 = (input.m_running == true);
        double v4;
        if (v2)
        {
            const double v3 = (v1 + input.m_frequency);
            v4 = v3;
        }
        else
        {
            v4 = 0.0;
        }

        const double v5 = (1.0 / input.m_frequency);
        Output output;
        output.m_phase = v4;
        output.m_periodSamples = v5;
        return output;
    }

};
