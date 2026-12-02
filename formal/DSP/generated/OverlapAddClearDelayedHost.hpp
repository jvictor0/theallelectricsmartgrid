#pragma once

// Generated from DSP.OverlapAdd.clearDelayedHost. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct OverlapAddClearDelayedHost
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        size_t m_channel;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        struct loop_v0_Type
        {
        };

        [[maybe_unused]] loop_v0_Type loop_v0;
        for (std::size_t v1 = 0; v1 < 6144; ++v1)
        {
            const Vector v4 = state.m_buffer[v1];
            Vector v5{};
            for (std::size_t v6 = 0; v6 < Size; ++v6)
            {
                const bool v7 = (v6 == input.m_channel);
                bool v8;
                if (v7)
                {
                    v8 = true;
                }
                else
                {
                    v8 = false;
                }

                const bool v9 = (v8 == true);
                Vector v10;
                if (v9)
                {
                    v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                }
                else
                {
                    v10 = v4;
                }

                v5[v6] = v10[v6];
            }

            state.m_buffer[v1] = v5;
        }

    }

};
