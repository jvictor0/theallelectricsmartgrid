#pragma once

// Generated from DSP.GrainManager.plan. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct GrainPlan
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Output
    {
        std::array<std::tuple<double, bool>, 4> m_starts;
        std::array<bool, 4> m_present;
        bool m_hasGrain;
    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        std::array<std::tuple<double, bool>, 4> v0;
        for (std::size_t v1 = 0; v1 < 4; ++v1)
        {
            const bool v2 = (v1 < input.m_count);
            double v22;
            bool v23;
            if (v2)
            {
                const double v3 = static_cast<double>(input.m_offsets[v1]);
                const double v4 = (input.m_mapped[v1] + v3);
                const bool v5 = std::isfinite(v4);
                const bool v6 = (v5 == true);
                double v20;
                bool v21;
                if (v6)
                {
                    const bool v7 = (input.m_latest < v4);
                    double v8;
                    if (v7)
                    {
                        v8 = input.m_latest;
                    }
                    else
                    {
                        v8 = v4;
                    }

                    const double v9 = (v8 - input.m_beforeAnchor);
                    const bool v10 = std::isfinite(v9);
                    const bool v11 = !v10;
                    bool v16;
                    if (v11)
                    {
                        v16 = true;
                    }
                    else
                    {
                        const double v12 = (input.m_oldest + 0x10000000000000p-42);
                        const double v13 = (v12 + 1.0);
                        const bool v14 = (v9 < v13);
                        bool v15;
                        if (v14)
                        {
                            v15 = true;
                        }
                        else
                        {
                            v15 = false;
                        }

                        v16 = v15;
                    }

                    const bool v17 = (v16 == true);
                    double v18;
                    bool v19;
                    if (v17)
                    {
                        v18 = 0.0;
                        v19 = false;
                    }
                    else
                    {
                        v18 = v9;
                        v19 = true;
                    }

                    v20 = v18;
                    v21 = v19;
                }
                else
                {
                    v20 = 0.0;
                    v21 = false;
                }

                v22 = v20;
                v23 = v21;
            }
            else
            {
                v22 = 0.0;
                v23 = false;
            }

            std::get<0>(v0[v1]) = v22;
            std::get<1>(v0[v1]) = v23;
        }

        std::array<bool, 4> v24;
        for (std::size_t v25 = 0; v25 < 4; ++v25)
        {
            v24[v25] = std::get<1>(v0[v25]);
        }

        [[maybe_unused]] bool loop_v26;
        loop_v26 = false;
        for (std::size_t v27 = 0; v27 < 4; ++v27)
        {
            bool v28;
            if (loop_v26)
            {
                v28 = true;
            }
            else
            {
                v28 = v24[v27];
            }

            loop_v26 = v28;
        }

        Output output;
        output.m_starts = v0;
        output.m_present = v24;
        output.m_hasGrain = loop_v26;
        return output;
    }

};
