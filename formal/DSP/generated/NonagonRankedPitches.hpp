#pragma once

// Generated from Nonagon.Runtime.rankedPitches. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct NonagonRankedPitches
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        std::array<float, 64> m_pitches;
        size_t m_numPitches;
    };

    struct Input
    {
        struct
        {
            std::array<std::tuple<std::tuple<std::array<std::uint8_t, 3>, std::array<std::uint8_t, 3>>, std::tuple<std::tuple<size_t, size_t>, size_t, double>>, 64> m_entries;
            struct m_chooser_Element
            {
                unsigned char m_lens;
                unsigned m_baseStrategy;
                unsigned m_strategy;
            };

            std::array<m_chooser_Element, 9> m_chooser;
            std::array<size_t, 64> m_pitchOrder;
        } m_harmonic;

        unsigned char m_lens;
        unsigned char m_slice;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const unsigned char v0 = (input.m_lens & input.m_slice);
        const size_t v1 = 0;
        for (std::size_t v2 = 0; v2 < 64; ++v2)
        {
            state.m_pitches[v2] = 0.0f;
        }

        state.m_numPitches = v1;
        struct loop_v3_Type
        {
        };

        [[maybe_unused]] loop_v3_Type loop_v3;
        for (std::size_t v4 = 0; v4 < 64; ++v4)
        {
            const unsigned char v5 = static_cast<unsigned char>(input.m_harmonic.m_pitchOrder[v4]);
            const unsigned char v6 = (input.m_lens & v5);
            const size_t v7 = static_cast<size_t>(v6);
            const size_t v8 = static_cast<size_t>(v0);
            const bool v9 = (v7 == v8);
            bool v10;
            if (v9)
            {
                v10 = true;
            }
            else
            {
                v10 = false;
            }

            const bool v11 = (v10 == true);
            if (v11)
            {
                const size_t v12 = state.m_numPitches;
                const bool v13 = (v12 < 64);
                if (v13)
                {
                    const std::int64_t v14 = static_cast<std::int64_t>(std::get<1>(std::get<1>(input.m_harmonic.m_entries[input.m_harmonic.m_pitchOrder[v4]])));
                    const double v15 = static_cast<double>(v14);
                    const double v16 = (v15 + std::get<2>(std::get<1>(input.m_harmonic.m_entries[input.m_harmonic.m_pitchOrder[v4]])));
                    const float v17 = static_cast<float>(v16);
                    state.m_pitches[v12] = v17;
                    const size_t v18 = (static_cast<size_t>(v12) + static_cast<size_t>(1));
                    state.m_numPitches = v18;
                }
                else
                {
                }

            }
            else
            {
            }

        }

    }

};
