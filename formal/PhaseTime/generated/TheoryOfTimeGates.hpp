#pragma once

// Generated from PhaseTime.TopologyRuntime.gates. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
struct TheoryOfTimeGates
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
    {
        unsigned char m_accepted;
        unsigned char m_active;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        struct loop_v0_Type
        {
            unsigned char m_accepted;
            unsigned char m_active;
        };

        [[maybe_unused]] loop_v0_Type loop_v0;
        loop_v0.m_accepted = static_cast<unsigned char>(0ULL);
        loop_v0.m_active = static_cast<unsigned char>(0ULL);
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            const bool v2 = !input.m_running;
            bool v3;
            if (v2)
            {
                v3 = true;
            }
            else
            {
                v3 = input.m_loops[v1].m_modulatedCycleCrossed;
            }

            const bool v4 = (v3 == true);
            unsigned char v29;
            unsigned char v30;
            if (v4)
            {
                const unsigned char v5 = static_cast<unsigned char>((v1 < 6 ? static_cast<unsigned long long>(static_cast<unsigned char>(1ULL)) << v1 : 0ULL) & 63ULL);
                const unsigned char v6 = (loop_v0.m_accepted | v5);
                bool v25;
                if (input.m_running)
                {
                    const bool v7 = (static_cast<std::int64_t>(0LL) <= input.m_rhythm[v1].m_resetLoopIndex);
                    bool v9;
                    size_t v10;
                    if (v7)
                    {
                        const size_t v8 = static_cast<size_t>(input.m_rhythm[v1].m_resetLoopIndex);
                        v9 = true;
                        v10 = input.m_loops[v8].m_periodTicks;
                    }
                    else
                    {
                        v9 = false;
                        v10 = size_t{};
                    }

                    const std::int64_t v11 = static_cast<std::int64_t>(input.m_loops[v1].m_periodTicks);
                    const std::int64_t v12 = CodegenInteger::FloorDiv(input.m_tick, v11);
                    bool v18;
                    size_t v19;
                    if (v9)
                    {
                        const size_t v13 = (static_cast<size_t>(v10) % static_cast<size_t>(input.m_loops[v1].m_periodTicks));
                        const bool v14 = (v13 == 0);
                        bool v16;
                        size_t v17;
                        if (v14)
                        {
                            const size_t v15 = (static_cast<size_t>(v10) / static_cast<size_t>(input.m_loops[v1].m_periodTicks));
                            v16 = true;
                            v17 = v15;
                        }
                        else
                        {
                            v16 = false;
                            v17 = size_t{};
                        }

                        v18 = v16;
                        v19 = v17;
                    }
                    else
                    {
                        v18 = false;
                        v19 = size_t{};
                    }

                    std::int64_t v22;
                    if (v18)
                    {
                        const std::int64_t v20 = static_cast<std::int64_t>(v19);
                        const std::int64_t v21 = CodegenInteger::FloorMod(v12, v20);
                        v22 = v21;
                    }
                    else
                    {
                        v22 = v12;
                    }

                    const std::int64_t v23 = CodegenInteger::FloorMod(v22, input.m_rhythm[v1].m_size);
                    const size_t v24 = static_cast<size_t>(v23);
                    v25 = input.m_rhythm[v1].m_gate[v24];
                }
                else
                {
                    v25 = false;
                }

                const bool v26 = (v25 == true);
                unsigned char v28;
                if (v26)
                {
                    const unsigned char v27 = (loop_v0.m_active | v5);
                    v28 = v27;
                }
                else
                {
                    v28 = loop_v0.m_active;
                }

                v29 = v6;
                v30 = v28;
            }
            else
            {
                v29 = loop_v0.m_accepted;
                v30 = loop_v0.m_active;
            }

            loop_v0.m_accepted = v29;
            loop_v0.m_active = v30;
        }

        Output output;
        output.m_accepted = loop_v0.m_accepted;
        output.m_active = loop_v0.m_active;
        return output;
    }

};
