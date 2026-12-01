#pragma once

// Generated from PhaseTime.TopologyRuntime.lattice. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeLattice
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Output
    {
        bool m_present;
        struct
        {
            std::array<size_t, 6> m_ratios;
            std::array<size_t, 6> m_periods;
        } m_value;

    };

    template<typename Input>
    static Output Evaluate([[maybe_unused]] const Input& input)
    {
        std::array<size_t, 6> v0;
        for (std::size_t v1 = 0; v1 < 6; ++v1)
        {
            v0[v1] = 1;
        }

        struct loop_v2_Type
        {
            bool m_present;
            struct
            {
                std::array<size_t, 6> m_ratios;
                size_t m_common;
            } m_value;

        };

        [[maybe_unused]] loop_v2_Type loop_v2;
        loop_v2.m_present = true;
        loop_v2.m_value.m_ratios = v0;
        loop_v2.m_value.m_common = 1;
        for (std::size_t v3 = 0; v3 < 5; ++v3)
        {
            bool v24;
            std::array<size_t, 6> v25;
            size_t v26;
            if (loop_v2.m_present)
            {
                const size_t v4 = (static_cast<size_t>(4) - static_cast<size_t>(v3));
                const size_t v5 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(loop_v2.m_value.m_ratios[std::get<0>(input.m_edges[v4])]));
                const bool v6 = (std::get<1>(input.m_edges[v4]) <= v5);
                bool v8;
                size_t v9;
                if (v6)
                {
                    const size_t v7 = (static_cast<size_t>(loop_v2.m_value.m_ratios[std::get<0>(input.m_edges[v4])]) * static_cast<size_t>(std::get<1>(input.m_edges[v4])));
                    v8 = true;
                    v9 = v7;
                }
                else
                {
                    v8 = false;
                    v9 = size_t{};
                }

                bool v21;
                std::array<size_t, 6> v22;
                size_t v23;
                if (v8)
                {
                    const size_t v10 = std::gcd<size_t, size_t>(loop_v2.m_value.m_common, v9);
                    const size_t v11 = (static_cast<size_t>(loop_v2.m_value.m_common) / static_cast<size_t>(v10));
                    const size_t v12 = (static_cast<size_t>(9223372036854775807) / static_cast<size_t>(v11));
                    const bool v13 = (v9 <= v12);
                    bool v15;
                    size_t v16;
                    if (v13)
                    {
                        const size_t v14 = (static_cast<size_t>(v11) * static_cast<size_t>(v9));
                        v15 = true;
                        v16 = v14;
                    }
                    else
                    {
                        v15 = false;
                        v16 = size_t{};
                    }

                    bool v17;
                    std::array<size_t, 6> v18;
                    size_t v20;
                    if (v15)
                    {
                        v17 = true;
                        std::array<size_t, 6> v19 = loop_v2.m_value.m_ratios;
                        v19[v4] = v9;
                        v18 = v19;
                        v20 = v16;
                    }
                    else
                    {
                        v17 = false;
                        v18 = std::array<size_t, 6>{};
                        v20 = size_t{};
                    }

                    v21 = v17;
                    v22 = v18;
                    v23 = v20;
                }
                else
                {
                    v21 = false;
                    v22 = std::array<size_t, 6>{};
                    v23 = size_t{};
                }

                v24 = v21;
                v25 = v22;
                v26 = v23;
            }
            else
            {
                v24 = false;
                v25 = std::array<size_t, 6>{};
                v26 = size_t{};
            }

            loop_v2.m_present = v24;
            loop_v2.m_value.m_ratios = v25;
            loop_v2.m_value.m_common = v26;
        }

        bool v30;
        std::array<size_t, 6> v31;
        std::array<size_t, 6> v32;
        if (loop_v2.m_present)
        {
            std::array<size_t, 6> v27;
            for (std::size_t v28 = 0; v28 < 6; ++v28)
            {
                const size_t v29 = (static_cast<size_t>(loop_v2.m_value.m_common) / static_cast<size_t>(loop_v2.m_value.m_ratios[v28]));
                v27[v28] = v29;
            }

            v30 = true;
            v31 = loop_v2.m_value.m_ratios;
            v32 = v27;
        }
        else
        {
            v30 = false;
            v31 = std::array<size_t, 6>{};
            v32 = std::array<size_t, 6>{};
        }

        Output output;
        output.m_present = v30;
        output.m_value.m_ratios = v31;
        output.m_value.m_periods = v32;
        return output;
    }

};
