#pragma once

// Generated from DSP.GangedRandomLFO.forecastFloat. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include "Math.hpp"
#include "MultiChannelNumber.hpp"

struct GangedRandomLFOForecast
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        float m_source;
        float m_target;
        float m_shape;
        double m_progress;
    };

    template<typename Input>
    static float Evaluate([[maybe_unused]] const Input& input)
    {
        const bool v0 = (0.0 < input.m_progress);
        double v1;
        if (v0)
        {
            v1 = input.m_progress;
        }
        else
        {
            v1 = 0.0;
        }

        const bool v2 = (v1 < 1.0);
        double v5;
        if (v2)
        {
            const bool v3 = (0.0 < input.m_progress);
            double v4;
            if (v3)
            {
                v4 = input.m_progress;
            }
            else
            {
                v4 = 0.0;
            }

            v5 = v4;
        }
        else
        {
            v5 = 1.0;
        }

        const float v6 = static_cast<float>(v5);
        const bool v7 = (0.0f < input.m_shape);
        float v8;
        if (v7)
        {
            v8 = input.m_shape;
        }
        else
        {
            v8 = 0.0f;
        }

        const bool v9 = (v8 < 1.0f);
        float v12;
        if (v9)
        {
            const bool v10 = (0.0f < input.m_shape);
            float v11;
            if (v10)
            {
                v11 = input.m_shape;
            }
            else
            {
                v11 = 0.0f;
            }

            v12 = v11;
        }
        else
        {
            v12 = 1.0f;
        }

        const float v13 = (v6 * 0x800000p-24f);
        const float v14 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v13))[0];
        const float v15 = (v14 * 0x800000p-24f);
        const float v16 = (0x800000p-24f - v15);
        const float v17 = (v12 * v16);
        const float v18 = (1.0f - v12);
        const float v19 = (v18 * v6);
        const float v20 = (v17 + v19);
        const float v21 = (input.m_target * v20);
        const float v22 = (1.0f - v20);
        const float v23 = (input.m_source * v22);
        const float v24 = (v21 + v23);
        return v24;
    }

};
