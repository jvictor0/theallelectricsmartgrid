#pragma once

// Generated from SmartGridOne.Thru.sample. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct ThruModule
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0>
    struct Input
    {
        struct
        {
            struct
            {
                const Borrowed0& m_value;
            } m_channels;

            bool m_available;
            std::int64_t m_channel;
        } m_signal;

    };

    template<typename Borrowed0>
    static float Process([[maybe_unused]] const Input<Borrowed0>& input)
    {
        const bool v0 = (input.m_signal.m_available == true);
        float v8;
        if (v0)
        {
            const bool v1 = (static_cast<std::int64_t>(0LL) <= input.m_signal.m_channel);
            bool v2;
            if (v1)
            {
                v2 = true;
            }
            else
            {
                v2 = false;
            }

            float v7;
            if (v2)
            {
                const bool v3 = (input.m_signal.m_channel < static_cast<std::int64_t>(4LL));
                bool v4;
                if (v3)
                {
                    v4 = true;
                }
                else
                {
                    v4 = false;
                }

                float v6;
                if (v4)
                {
                    const size_t v5 = static_cast<size_t>(input.m_signal.m_channel);
                    v6 = input.m_signal.m_channels.m_value[v5];
                }
                else
                {
                    v6 = 0.0f;
                }

                v7 = v6;
            }
            else
            {
                v7 = 0.0f;
            }

            v8 = v7;
        }
        else
        {
            v8 = 0.0f;
        }

        return v8;
    }

};
