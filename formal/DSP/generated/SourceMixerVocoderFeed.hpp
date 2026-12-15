#pragma once

// Generated from DSP.SourceMixer.vocoderFeed32. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct SourceMixerVocoderFeed
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
    {
        struct
        {
            const Borrowed0& m_value;
        } m_channels;

        struct
        {
            const Borrowed1& m_value;
        } m_sends;

    };

    struct Output
    {
        bool m_enabled;
        float m_signal;
    };

    template<typename Borrowed0, typename Borrowed1>
    static Output Process([[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        bool v0;
        if (input.m_sends.m_value[0])
        {
            v0 = true;
        }
        else
        {
            v0 = input.m_sends.m_value[1];
        }

        bool v1;
        if (v0)
        {
            v1 = true;
        }
        else
        {
            v1 = input.m_sends.m_value[2];
        }

        bool v2;
        if (v1)
        {
            v2 = true;
        }
        else
        {
            v2 = input.m_sends.m_value[3];
        }

        [[maybe_unused]] float loop_v3;
        loop_v3 = 0.0f;
        for (std::size_t v4 = 0; v4 < 4; ++v4)
        {
            const bool v5 = (input.m_sends.m_value[v4] == true);
            float v8;
            if (v5)
            {
                const float v6 = (0x800000p-24f * input.m_channels.m_value[v4]);
                const float v7 = (loop_v3 + v6);
                v8 = v7;
            }
            else
            {
                v8 = loop_v3;
            }

            loop_v3 = v8;
        }

        Output output;
        output.m_enabled = v2;
        output.m_signal = loop_v3;
        return output;
    }

};
