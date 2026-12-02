#pragma once

// Generated from DSP.SpectralModel.willAnalyze1. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct PartialMachineClockHost32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Input>
    static bool Evaluate([[maybe_unused]] const Input& input)
    {
        const bool v0 = (input.m_subSample == 0);
        bool v1;
        if (v0)
        {
            v1 = true;
        }
        else
        {
            v1 = false;
        }

        bool v8;
        if (v1)
        {
            const bool v2 = (input.m_hostIndex < 4095);
            size_t v4;
            if (v2)
            {
                const size_t v3 = (static_cast<size_t>(input.m_hostIndex) + static_cast<size_t>(1));
                v4 = v3;
            }
            else
            {
                v4 = 0;
            }

            const size_t v5 = (static_cast<size_t>(v4) % static_cast<size_t>(1024));
            const bool v6 = (v5 == 0);
            bool v7;
            if (v6)
            {
                v7 = true;
            }
            else
            {
                v7 = false;
            }

            v8 = v7;
        }
        else
        {
            v8 = false;
        }

        return v8;
    }

};
