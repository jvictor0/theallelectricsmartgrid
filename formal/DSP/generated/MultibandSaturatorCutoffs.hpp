#pragma once

// Generated from DSP.MultibandSaturator.Runtime.prepareSharedCutoffs. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MultibandSaturatorCutoffs
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                Number m_g;
                Number m_k;
            } m_snapshot;

            Number m_a1;
            Number m_a2;
            Number m_a3;
        } m_low;

        struct
        {
            struct
            {
                Number m_g;
                Number m_k;
            } m_snapshot;

            Number m_a1;
            Number m_a2;
            Number m_a3;
        } m_middle;

        struct
        {
            struct
            {
                Number m_g;
                Number m_k;
            } m_snapshot;

            Number m_a1;
            Number m_a2;
            Number m_a3;
        } m_high;

    };

    struct Input
    {
        float m_base;
        float m_middleFactor;
        float m_highFactor;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (3 <= Size);
        if (v0)
        {
            const float v1 = (input.m_base * input.m_middleFactor);
            const float v2 = (v1 * input.m_highFactor);
            Vector v3{};
            for (std::size_t v4 = 0; v4 < Size; ++v4)
            {
                const bool v5 = (v4 == 0);
                bool v6;
                if (v5)
                {
                    v6 = true;
                }
                else
                {
                    v6 = false;
                }

                const bool v7 = (v6 == true);
                float v12;
                if (v7)
                {
                    v12 = input.m_base;
                }
                else
                {
                    const bool v8 = (v4 == 1);
                    bool v9;
                    if (v8)
                    {
                        v9 = true;
                    }
                    else
                    {
                        v9 = false;
                    }

                    const bool v10 = (v9 == true);
                    float v11;
                    if (v10)
                    {
                        v11 = v1;
                    }
                    else
                    {
                        v11 = v2;
                    }

                    v12 = v11;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v3[v4] = v12;
            }

            const Vector v13 = Vector::IfLess(v3, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v3, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v14 = Vector::IfLess(v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2eb1c432dp-66)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2eb1c432dp-66)), v13);
            const Vector v16 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
            const Vector v17 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v14);
            const Vector v18 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v14);
            const Vector v19 = Vector::IfLess(v17, v14, v18, v14);
            const Vector v20 = (v19 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-22f : 0x1921fb54442d18p-51)));
            const Vector v21 = (v20 * v20);
            const Vector v22 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbd0000p-15f : 0x17a00000000000p-44)) - v21);
            const Vector v24 = Vector::FusedMultiplyAdd(v21, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x875a00p-9f : -0x10eb4000000000p-38)));
            const Vector v25 = Vector::FusedMultiplyAdd(v21, v24, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83f7c0p-6f : 0x107ef800000000p-35)));
            const Vector v27 = Vector::FusedMultiplyAdd(v21, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xe00000p-19f : -0x1c000000000000p-48)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc4e000p-12f : 0x189c0000000000p-41)));
            const Vector v29 = Vector::FusedMultiplyAdd(v21, v27, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xf3a200p-8f : -0x1e744000000000p-37)));
            const Vector v30 = Vector::FusedMultiplyAdd(v21, v29, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83f7c0p-6f : 0x107ef800000000p-35)));
            const Vector v31 = (v20 * v25);
            const Vector v32 = Vector::IfLess(v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), v31, v30);
            const Vector v33 = Vector::IfLess(v14, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), v30, v31);
            const Vector v34 = (v32 / v33);
            const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v16);
            const Vector v36 = (v34 + v35);
            const Vector v37 = Vector::FusedMultiplyAdd(v34, v36, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v38 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v37);
            const Vector v39 = (v34 * v38);
            const Vector v40 = (v34 * v39);
            const Number v41 = v34[0];
            const Number v42 = v35[0];
            const Number v43 = v38[0];
            const Number v44 = v39[0];
            const Number v45 = v40[0];
            const Number v46 = v34[1];
            const Number v47 = v35[1];
            const Number v48 = v38[1];
            const Number v49 = v39[1];
            const Number v50 = v40[1];
            const Number v51 = v34[2];
            const Number v52 = v35[2];
            const Number v53 = v38[2];
            const Number v54 = v39[2];
            const Number v55 = v40[2];
            state.m_low.m_snapshot.m_g = v41;
            state.m_low.m_snapshot.m_k = v42;
            state.m_low.m_a1 = v43;
            state.m_low.m_a2 = v44;
            state.m_low.m_a3 = v45;
            state.m_middle.m_snapshot.m_g = v46;
            state.m_middle.m_snapshot.m_k = v47;
            state.m_middle.m_a1 = v48;
            state.m_middle.m_a2 = v49;
            state.m_middle.m_a3 = v50;
            state.m_high.m_snapshot.m_g = v51;
            state.m_high.m_snapshot.m_k = v52;
            state.m_high.m_a1 = v53;
            state.m_high.m_a2 = v54;
            state.m_high.m_a3 = v55;
        }
        else
        {
        }

    }

};
