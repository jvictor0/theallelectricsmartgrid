#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.scopeAxis. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeScopeAxis
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        double m_origin;
        double m_period;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        [[maybe_unused]] size_t loop_v0;
        loop_v0 = 0;
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const bool v2 = (v1 < input.m_modulator.m_lfo.m_size);
            bool v3;
            if (v2)
            {
                v3 = true;
            }
            else
            {
                v3 = false;
            }

            bool v6;
            if (v3)
            {
                const bool v4 = (input.m_modulator.m_lfo.m_weights[v1] == 0.0f);
                const bool v5 = !v4;
                v6 = v5;
            }
            else
            {
                v6 = false;
            }

            const bool v7 = (v6 == true);
            size_t v9;
            if (v7)
            {
                const size_t v8 = std::gcd<size_t, size_t>(loop_v0, std::get<2>(input.m_base.m_sample.m_loops[v1]));
                v9 = v8;
            }
            else
            {
                v9 = loop_v0;
            }

            loop_v0 = v9;
        }

        const bool v10 = (loop_v0 == 0);
        bool v11;
        if (v10)
        {
            v11 = true;
        }
        else
        {
            v11 = false;
        }

        const bool v12 = (v11 == true);
        double v16;
        if (v12)
        {
            v16 = 1.0;
        }
        else
        {
            const std::int64_t v13 = static_cast<std::int64_t>(loop_v0);
            const double v14 = static_cast<double>(v13);
            const double v15 = (1.0 / v14);
            v16 = v15;
        }

        Output output;
        output.m_origin = input.m_base.m_unmodulatedPhaseClock.m_transportOrigin;
        output.m_period = v16;
        return output;
    }

};
