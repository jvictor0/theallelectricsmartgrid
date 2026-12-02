#pragma once

// Generated from DSP.SpectralModel.panView. Do not edit.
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

struct PartialMachinePan32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        float m_x;
        float m_y;
        struct
        {
            float m_leftFront;
            float m_rightFront;
            float m_rightBack;
            float m_leftBack;
        } m_quad;

    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        const float v0 = (0x800000p-22f * input.m_radius);
        const float v1 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(input.m_angle))[0];
        const float v2 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(input.m_angle))[0];
        const float v3 = (v0 * v1);
        const float v4 = (v0 * v2);
        const float v5 = (v3 * v3);
        const float v6 = (v5 + 0xd80000p-19f);
        const float v7 = (v3 * v6);
        const float v8 = (v3 * 0x900000p-20f);
        const float v9 = std::fma(v8, v3, 0xd80000p-19f);
        const float v10 = (v7 / v9);
        const float v11 = (-1.0f);
        const bool v12 = (v11 < v10);
        float v14;
        if (v12)
        {
            v14 = v10;
        }
        else
        {
            const float v13 = (-1.0f);
            v14 = v13;
        }

        const bool v15 = (v14 < 1.0f);
        float v20;
        if (v15)
        {
            const float v16 = (-1.0f);
            const bool v17 = (v16 < v10);
            float v19;
            if (v17)
            {
                v19 = v10;
            }
            else
            {
                const float v18 = (-1.0f);
                v19 = v18;
            }

            v20 = v19;
        }
        else
        {
            v20 = 1.0f;
        }

        const float v21 = (0x800000p-24f * v20);
        const float v22 = (0x800000p-24f + v21);
        const float v23 = (v4 * v4);
        const float v24 = (v23 + 0xd80000p-19f);
        const float v25 = (v4 * v24);
        const float v26 = (v4 * 0x900000p-20f);
        const float v27 = std::fma(v26, v4, 0xd80000p-19f);
        const float v28 = (v25 / v27);
        const float v29 = (-1.0f);
        const bool v30 = (v29 < v28);
        float v32;
        if (v30)
        {
            v32 = v28;
        }
        else
        {
            const float v31 = (-1.0f);
            v32 = v31;
        }

        const bool v33 = (v32 < 1.0f);
        float v38;
        if (v33)
        {
            const float v34 = (-1.0f);
            const bool v35 = (v34 < v28);
            float v37;
            if (v35)
            {
                v37 = v28;
            }
            else
            {
                const float v36 = (-1.0f);
                v37 = v36;
            }

            v38 = v37;
        }
        else
        {
            v38 = 1.0f;
        }

        const float v39 = (0x800000p-24f * v38);
        const float v40 = (0x800000p-24f + v39);
        const float v41 = (1.0f - v22);
        const float v42 = (1.0f - v40);
        const float v43 = (v41 * v40);
        const float v44 = (v43 / 0x800000p-21f);
        const float v45 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v44))[0];
        const float v46 = (v22 * v40);
        const float v47 = (v46 / 0x800000p-21f);
        const float v48 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v47))[0];
        const float v49 = (v22 * v42);
        const float v50 = (v49 / 0x800000p-21f);
        const float v51 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v50))[0];
        const float v52 = (v41 * v42);
        const float v53 = (v52 / 0x800000p-21f);
        const float v54 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v53))[0];
        Output output;
        output.m_x = v22;
        output.m_y = v40;
        output.m_quad.m_leftFront = v45;
        output.m_quad.m_rightFront = v48;
        output.m_quad.m_rightBack = v51;
        output.m_quad.m_leftBack = v54;
        return output;
    }

};
