#pragma once

// Generated from DSP.MultibandSaturator.Runtime.tunePacked. Do not edit.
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
struct MultibandSaturatorPackedTuning
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static void Process(State& state, float input_m_base, float input_m_middleFactor, float input_m_highFactor, float input_m_lowGain, float input_m_lowMidGain, float input_m_highMidGain, float input_m_highGain, float input_m_masterGain)
    {
        const bool v0 = (Size == 4);
        if (v0)
        {
            Vector v1{};
            for (std::size_t v2 = 0; v2 < Size; ++v2)
            {
                const bool v3 = (v2 == 0);
                bool v4;
                if (v3)
                {
                    v4 = true;
                }
                else
                {
                    v4 = false;
                }

                const bool v5 = (v4 == true);
                float v14;
                if (v5)
                {
                    v14 = input_m_lowGain;
                }
                else
                {
                    const bool v6 = (v2 == 1);
                    bool v7;
                    if (v6)
                    {
                        v7 = true;
                    }
                    else
                    {
                        v7 = false;
                    }

                    const bool v8 = (v7 == true);
                    float v13;
                    if (v8)
                    {
                        v13 = input_m_lowMidGain;
                    }
                    else
                    {
                        const bool v9 = (v2 == 2);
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
                        float v12;
                        if (v11)
                        {
                            v12 = input_m_highMidGain;
                        }
                        else
                        {
                            v12 = input_m_highGain;
                        }

                        v13 = v12;
                    }

                    v14 = v13;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v1[v2] = v14;
            }

            Vector v15{};
            for (std::size_t v16 = 0; v16 < Size; ++v16)
            {
                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v15[v16] = input_m_masterGain;
            }

            const float v17 = (input_m_base * input_m_middleFactor);
            const float v18 = (v17 * input_m_highFactor);
            Vector v19{};
            for (std::size_t v20 = 0; v20 < Size; ++v20)
            {
                const bool v21 = (v20 == 0);
                bool v22;
                if (v21)
                {
                    v22 = true;
                }
                else
                {
                    v22 = false;
                }

                const bool v23 = (v22 == true);
                float v28;
                if (v23)
                {
                    v28 = input_m_base;
                }
                else
                {
                    const bool v24 = (v20 == 1);
                    bool v25;
                    if (v24)
                    {
                        v25 = true;
                    }
                    else
                    {
                        v25 = false;
                    }

                    const bool v26 = (v25 == true);
                    float v27;
                    if (v26)
                    {
                        v27 = v17;
                    }
                    else
                    {
                        v27 = v18;
                    }

                    v28 = v27;
                }

                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v19[v20] = v28;
            }

            const Vector v29 = Vector::IfLess(v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
            const Vector v30 = Vector::IfLess(v29, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2eb1c432dp-66)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2eb1c432dp-66)), v29);
            const Vector v32 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
            const Vector v33 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v30);
            const Vector v34 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v30);
            const Vector v35 = Vector::IfLess(v33, v30, v34, v30);
            const Vector v36 = (v35 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-22f : 0x1921fb54442d18p-51)));
            const Vector v37 = (v36 * v36);
            const Vector v38 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbd0000p-15f : 0x17a00000000000p-44)) - v37);
            const Vector v40 = Vector::FusedMultiplyAdd(v37, v38, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x875a00p-9f : -0x10eb4000000000p-38)));
            const Vector v41 = Vector::FusedMultiplyAdd(v37, v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83f7c0p-6f : 0x107ef800000000p-35)));
            const Vector v43 = Vector::FusedMultiplyAdd(v37, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xe00000p-19f : -0x1c000000000000p-48)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc4e000p-12f : 0x189c0000000000p-41)));
            const Vector v45 = Vector::FusedMultiplyAdd(v37, v43, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xf3a200p-8f : -0x1e744000000000p-37)));
            const Vector v46 = Vector::FusedMultiplyAdd(v37, v45, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83f7c0p-6f : 0x107ef800000000p-35)));
            const Vector v47 = (v36 * v41);
            const Vector v48 = Vector::IfLess(v30, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), v47, v46);
            const Vector v49 = Vector::IfLess(v30, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), v46, v47);
            const Vector v50 = (v48 / v49);
            const Vector v51 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v32);
            const Vector v52 = (v50 + v51);
            const Vector v53 = Vector::FusedMultiplyAdd(v50, v52, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v54 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v53);
            const Vector v55 = (v50 * v54);
            const Vector v56 = (v50 * v55);
            const Vector v57 = Vector::Splat(v50[0]);
            const Vector v58 = Vector::Splat(v51[0]);
            const Vector v59 = Vector::Splat(v54[0]);
            const Vector v60 = Vector::Splat(v55[0]);
            const Vector v61 = Vector::Splat(v56[0]);
            const Vector v62 = Vector::Splat(v50[1]);
            const Vector v63 = Vector::Splat(v51[1]);
            const Vector v64 = Vector::Splat(v54[1]);
            const Vector v65 = Vector::Splat(v55[1]);
            const Vector v66 = Vector::Splat(v56[1]);
            const Vector v67 = Vector::Splat(v50[2]);
            const Vector v68 = Vector::Splat(v51[2]);
            const Vector v69 = Vector::Splat(v54[2]);
            const Vector v70 = Vector::Splat(v55[2]);
            const Vector v71 = Vector::Splat(v56[2]);
            const Vector v136 = Vector::Splat(v1[0]);
            const Vector v137 = Vector::Splat(v1[1]);
            const Vector v138 = Vector::Splat(v1[2]);
            const Vector v139 = Vector::Splat(v1[3]);
            const Vector v140 = Vector::Splat(v1[0]);
            const Vector v141 = Vector::Splat(v1[1]);
            const Vector v142 = Vector::Splat(v1[2]);
            const Vector v143 = Vector::Splat(v1[3]);
            state.m_state.m_splitter.m_tree.m_first.m_k = v63;
            state.m_state.m_splitter.m_tree.m_first.m_a1 = v64;
            state.m_state.m_splitter.m_tree.m_first.m_a2 = v65;
            state.m_state.m_splitter.m_tree.m_first.m_a3 = v66;
            state.m_state.m_splitter.m_tree.m_second.m_k = v63;
            state.m_state.m_splitter.m_tree.m_second.m_a1 = v64;
            state.m_state.m_splitter.m_tree.m_second.m_a2 = v65;
            state.m_state.m_splitter.m_tree.m_second.m_a3 = v66;
            state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v68;
            state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v69;
            state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v70;
            state.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v71;
            state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v58;
            state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v59;
            state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v60;
            state.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v61;
            state.m_state.m_splitter.m_tree.m_low.m_first.m_k = v58;
            state.m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v59;
            state.m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v60;
            state.m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v61;
            state.m_state.m_splitter.m_tree.m_low.m_second.m_k = v58;
            state.m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v59;
            state.m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v60;
            state.m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v61;
            state.m_state.m_splitter.m_tree.m_high.m_first.m_k = v68;
            state.m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v69;
            state.m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v70;
            state.m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v71;
            state.m_state.m_splitter.m_tree.m_high.m_second.m_k = v68;
            state.m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v69;
            state.m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v70;
            state.m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v71;
            state.m_state.m_bandGain[0] = v136;
            state.m_state.m_bandGain[1] = v137;
            state.m_state.m_bandGain[2] = v138;
            state.m_state.m_bandGain[3] = v139;
            state.m_state.m_masterGain = v15;
            state.m_responseSnapshot.m_splitter.m_tree.m_value.m_g = v62;
            state.m_responseSnapshot.m_splitter.m_tree.m_value.m_k = v63;
            state.m_responseSnapshot.m_splitter.m_tree.m_low.m_value.m_g = v57;
            state.m_responseSnapshot.m_splitter.m_tree.m_low.m_value.m_k = v58;
            state.m_responseSnapshot.m_splitter.m_tree.m_high.m_value.m_g = v67;
            state.m_responseSnapshot.m_splitter.m_tree.m_high.m_value.m_k = v68;
            state.m_responseSnapshot.m_bandGain[0] = v140;
            state.m_responseSnapshot.m_bandGain[1] = v141;
            state.m_responseSnapshot.m_bandGain[2] = v142;
            state.m_responseSnapshot.m_bandGain[3] = v143;
            state.m_responseSnapshot.m_masterGain = v15;
        }
        else
        {
        }

    }

};
