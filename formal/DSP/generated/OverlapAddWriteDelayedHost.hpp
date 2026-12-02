#pragma once

// Generated from DSP.OverlapAdd.writeDelayedHost. Do not edit.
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
struct OverlapAddWriteDelayedHost
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        std::array<Vector, 4096> m_table;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v1 = state.m_index;
        const size_t v2 = (static_cast<size_t>(6144) - static_cast<size_t>(v1));
        const bool v3 = (v2 < 4096);
        size_t v4;
        if (v3)
        {
            v4 = v2;
        }
        else
        {
            v4 = 4096;
        }

        struct loop_v5_Type
        {
        };

        [[maybe_unused]] loop_v5_Type loop_v5;
        for (std::size_t v6 = 0; v6 < v4; ++v6)
        {
            const size_t v7 = (static_cast<size_t>(v1) + static_cast<size_t>(v6));
            const Vector v10 = (state.m_buffer[v7] + input.m_table[v6]);
            state.m_buffer[v7] = v10;
        }

        const size_t v11 = (static_cast<size_t>(4096) - static_cast<size_t>(v4));
        struct loop_v12_Type
        {
        };

        [[maybe_unused]] loop_v12_Type loop_v12;
        for (std::size_t v13 = 0; v13 < v11; ++v13)
        {
            const size_t v14 = (static_cast<size_t>(v4) + static_cast<size_t>(v13));
            const Vector v17 = (state.m_buffer[v13] + input.m_table[v14]);
            state.m_buffer[v13] = v17;
        }

    }

};
