#pragma once

// Generated from PhaseTime.TopologyRuntime.select. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeTopologyEdits
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename Input>
    static unsigned char Evaluate([[maybe_unused]] const Input& input)
    {
        [[maybe_unused]] unsigned char loop_v0;
        loop_v0 = static_cast<unsigned char>(0ULL);
        for (std::size_t v1 = 0; v1 < 5; ++v1)
        {
            const bool v2 = (input.m_previous[v1].m_input.m_parentIndex == input.m_requested[v1].m_parentIndex);
            bool v3;
            if (v2)
            {
                v3 = true;
            }
            else
            {
                v3 = false;
            }

            const bool v4 = !v3;
            bool v8;
            if (v4)
            {
                v8 = true;
            }
            else
            {
                const bool v5 = (input.m_previous[v1].m_input.m_parentMult == input.m_requested[v1].m_parentMult);
                bool v6;
                if (v5)
                {
                    v6 = true;
                }
                else
                {
                    v6 = false;
                }

                const bool v7 = !v6;
                v8 = v7;
            }

            bool v12;
            if (v8)
            {
                const bool v9 = !input.m_requireBoundaries;
                bool v11;
                if (v9)
                {
                    v11 = true;
                }
                else
                {
                    bool v10;
                    if (input.m_crossing[input.m_previous[v1].m_input.m_parentIndex].m_modulatedCycleCrossed)
                    {
                        v10 = input.m_crossing[input.m_requested[v1].m_parentIndex].m_modulatedCycleCrossed;
                    }
                    else
                    {
                        v10 = false;
                    }

                    v11 = v10;
                }

                v12 = v11;
            }
            else
            {
                v12 = false;
            }

            const bool v13 = (v12 == true);
            unsigned char v16;
            if (v13)
            {
                const unsigned char v14 = static_cast<unsigned char>((v1 < 5 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1 : 0ULL) & 31ULL);
                const unsigned char v15 = (loop_v0 | v14);
                v16 = v15;
            }
            else
            {
                v16 = loop_v0;
            }

            loop_v0 = v16;
        }

        return loop_v0;
    }

};
