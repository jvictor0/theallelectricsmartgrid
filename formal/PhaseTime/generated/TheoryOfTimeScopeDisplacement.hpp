#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.scopeDisplacement. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeScopeDisplacement
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename Input>
    static float Evaluate([[maybe_unused]] const Input& input)
    {
        const double v0 = (input.m_modulatedPhase - input.m_unmodulatedPhase);
        const float v1 = static_cast<float>(v0);
        return v1;
    }

};
