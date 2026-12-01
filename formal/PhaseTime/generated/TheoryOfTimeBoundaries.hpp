#pragma once

// Generated from PhaseTime.TopologyRuntime.boundaries. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeBoundaries
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        unsigned char m_unmodulated;
        unsigned char m_modulated;
        bool m_anyChange;
    };

    template<typename Input>
    [[gnu::always_inline]] static Output Evaluate([[maybe_unused]] const Input& input)
    {
        bool v3;
        if (input.m_started)
        {
            v3 = true;
        }
        else
        {
            const bool v0 = (input.m_modulated == input.m_previousModulated);
            bool v1;
            if (v0)
            {
                v1 = true;
            }
            else
            {
                v1 = false;
            }

            const bool v2 = !v1;
            v3 = v2;
        }

        struct loop_v4_Type
        {
            unsigned char m_unmodulated;
            unsigned char m_modulated;
            bool m_anyChange;
        };

        [[maybe_unused]] loop_v4_Type loop_v4;
        loop_v4.m_unmodulated = static_cast<unsigned char>(0ULL);
        loop_v4.m_modulated = static_cast<unsigned char>(0ULL);
        loop_v4.m_anyChange = v3;
        for (std::size_t v5 = 0; v5 < 6; ++v5)
        {
            const unsigned char v6 = static_cast<unsigned char>((v5 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v5 : 0ULL) & 63ULL);
            bool v14;
            if (input.m_started)
            {
                v14 = true;
            }
            else
            {
                const std::int64_t v7 = static_cast<std::int64_t>(input.m_loops[v5].m_periodTicks);
                const std::int64_t v8 = CodegenInteger::FloorDiv(input.m_unmodulated, v7);
                const std::int64_t v9 = static_cast<std::int64_t>(input.m_loops[v5].m_periodTicks);
                const std::int64_t v10 = CodegenInteger::FloorDiv(input.m_previousUnmodulated, v9);
                const bool v11 = (v8 == v10);
                bool v12;
                if (v11)
                {
                    v12 = true;
                }
                else
                {
                    v12 = false;
                }

                const bool v13 = !v12;
                v14 = v13;
            }

            const bool v15 = (v14 == true);
            unsigned char v17;
            if (v15)
            {
                const unsigned char v16 = (loop_v4.m_unmodulated | v6);
                v17 = v16;
            }
            else
            {
                v17 = loop_v4.m_unmodulated;
            }

            bool v25;
            if (input.m_started)
            {
                v25 = true;
            }
            else
            {
                const std::int64_t v18 = static_cast<std::int64_t>(input.m_loops[v5].m_periodTicks);
                const std::int64_t v19 = CodegenInteger::FloorDiv(input.m_modulated, v18);
                const std::int64_t v20 = static_cast<std::int64_t>(input.m_loops[v5].m_periodTicks);
                const std::int64_t v21 = CodegenInteger::FloorDiv(input.m_previousModulated, v20);
                const bool v22 = (v19 == v21);
                bool v23;
                if (v22)
                {
                    v23 = true;
                }
                else
                {
                    v23 = false;
                }

                const bool v24 = !v23;
                v25 = v24;
            }

            const bool v26 = (v25 == true);
            unsigned char v28;
            if (v26)
            {
                const unsigned char v27 = (loop_v4.m_modulated | v6);
                v28 = v27;
            }
            else
            {
                v28 = loop_v4.m_modulated;
            }

            loop_v4.m_unmodulated = v17;
            loop_v4.m_modulated = v28;
        }

        Output output;
        output.m_unmodulated = loop_v4.m_unmodulated;
        output.m_modulated = loop_v4.m_modulated;
        output.m_anyChange = loop_v4.m_anyChange;
        return output;
    }

};
