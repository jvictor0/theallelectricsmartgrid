#pragma once

// Generated from PhaseTime.ClockRuntime.transportPhase. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct PhaseClockTransportPhase
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename Input>
    static double Evaluate([[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_running == true);
        double v2;
        if (v0)
        {
            v2 = input.m_musicalPhase;
        }
        else
        {
            const double v1 = (input.m_phase - input.m_transportOrigin);
            v2 = v1;
        }

        return v2;
    }

};
