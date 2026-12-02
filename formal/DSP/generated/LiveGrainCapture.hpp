#pragma once

// Generated from DSP.GrainManager.captureLive. Do not edit.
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
struct LiveGrainCapture
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        std::array<std::tuple<double, bool>, 4> m_starts;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (Size == 4);
        if (v0)
        {
            std::array<std::tuple<size_t, float, bool>, 4> v1;
            for (std::size_t v2 = 0; v2 < 4; ++v2)
            {
                const bool v3 = (std::get<1>(input.m_starts[v2]) == true);
                size_t v10;
                float v11;
                bool v12;
                if (v3)
                {
                    const double v4 = std::floor(std::get<0>(input.m_starts[v2]));
                    const std::int64_t v5 = static_cast<std::int64_t>(v4);
                    const std::int64_t v6 = CodegenInteger::FloorMod(v5, static_cast<std::int64_t>(16777216LL));
                    const size_t v7 = static_cast<size_t>(v6);
                    const double v8 = (std::get<0>(input.m_starts[v2]) - v4);
                    const float v9 = static_cast<float>(v8);
                    v10 = v7;
                    v11 = v9;
                    v12 = true;
                }
                else
                {
                    v10 = 0;
                    v11 = 0.0f;
                    v12 = false;
                }

                std::get<0>(v1[v2]) = v10;
                std::get<1>(v1[v2]) = v11;
                std::get<2>(v1[v2]) = v12;
            }

            Vector v13{};
            for (std::size_t v14 = 0; v14 < Size; ++v14)
            {
                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                v13[v14] = std::get<1>(v1[v14]);
            }

            struct loop_v15_Type
            {
            };

            [[maybe_unused]] loop_v15_Type loop_v15;
            for (std::size_t v16 = 0; v16 < 4096; ++v16)
            {
                Vector v21{};
                for (std::size_t v22 = 0; v22 < Size; ++v22)
                {
                    const float v23 = state.m_hann[v16];
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v21[v22] = v23;
                }

                Vector v24{};
                Vector v25{};
                Vector v26{};
                Vector v27{};
                for (std::size_t v28 = 0; v28 < Size; ++v28)
                {
                    const bool v29 = (std::get<2>(v1[v28]) == true);
                    Vector v49;
                    Vector v50;
                    Vector v51;
                    Vector v52;
                    if (v29)
                    {
                        const size_t v30 = (static_cast<size_t>(std::get<0>(v1[v28])) + static_cast<size_t>(16776192));
                        const size_t v31 = (static_cast<size_t>(v30) % static_cast<size_t>(16777216));
                        const size_t v32 = (static_cast<size_t>(v31) + static_cast<size_t>(v16));
                        const size_t v33 = (static_cast<size_t>(v32) % static_cast<size_t>(16777216));
                        const Vector v34 = state.m_audio[v33];
                        const bool v35 = (std::get<1>(v1[v28]) == 0.0f);
                        const bool v36 = (v35 == true);
                        Vector v46;
                        Vector v47;
                        Vector v48;
                        if (v36)
                        {
                            v46 = v34;
                            v47 = v34;
                            v48 = v34;
                        }
                        else
                        {
                            const size_t v37 = (static_cast<size_t>(v33) + static_cast<size_t>(16777215));
                            const size_t v38 = (static_cast<size_t>(v37) % static_cast<size_t>(16777216));
                            const Vector v39 = state.m_audio[v38];
                            const size_t v40 = (static_cast<size_t>(v33) + static_cast<size_t>(1));
                            const size_t v41 = (static_cast<size_t>(v40) % static_cast<size_t>(16777216));
                            const Vector v42 = state.m_audio[v41];
                            const size_t v43 = (static_cast<size_t>(v33) + static_cast<size_t>(2));
                            const size_t v44 = (static_cast<size_t>(v43) % static_cast<size_t>(16777216));
                            const Vector v45 = state.m_audio[v44];
                            v46 = v39;
                            v47 = v42;
                            v48 = v45;
                        }

                        v49 = v46;
                        v50 = v34;
                        v51 = v47;
                        v52 = v48;
                    }
                    else
                    {
                        v49 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v50 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v51 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v52 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                    }

                    v24[v28] = v49[v28];
                    v25[v28] = v50[v28];
                    v26[v28] = v51[v28];
                    v27[v28] = v52[v28];
                }

                const Vector v53 = (v26 - v24);
                const Vector v54 = (v24 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v55 = (v25 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                const Vector v56 = (v54 - v55);
                const Vector v57 = (v26 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v58 = (v56 + v57);
                const Vector v59 = (v58 - v27);
                const Vector v60 = (-v24);
                const Vector v61 = (v25 - v26);
                const Vector v62 = (v61 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
                const Vector v63 = (v60 + v62);
                const Vector v64 = (v63 + v27);
                const Vector v65 = (v64 * v13);
                const Vector v66 = (v59 + v65);
                const Vector v67 = (v66 * v13);
                const Vector v68 = (v53 + v67);
                const Vector v69 = (v68 * v13);
                const Vector v70 = (v69 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v71 = (v25 + v70);
                const Vector v72 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v13, v71, v25);
                const Vector v73 = (v21 * v72);
                Vector v74{};
                Vector v75{};
                Vector v76{};
                Vector v77{};
                for (std::size_t v78 = 0; v78 < Size; ++v78)
                {
                    const bool v79 = (std::get<2>(v1[v78]) == true);
                    Vector v97;
                    Vector v98;
                    Vector v99;
                    Vector v100;
                    if (v79)
                    {
                        const size_t v80 = (static_cast<size_t>(std::get<0>(v1[v78])) + static_cast<size_t>(v16));
                        const size_t v81 = (static_cast<size_t>(v80) % static_cast<size_t>(16777216));
                        const Vector v82 = state.m_audio[v81];
                        const bool v83 = (std::get<1>(v1[v78]) == 0.0f);
                        const bool v84 = (v83 == true);
                        Vector v94;
                        Vector v95;
                        Vector v96;
                        if (v84)
                        {
                            v94 = v82;
                            v95 = v82;
                            v96 = v82;
                        }
                        else
                        {
                            const size_t v85 = (static_cast<size_t>(v81) + static_cast<size_t>(16777215));
                            const size_t v86 = (static_cast<size_t>(v85) % static_cast<size_t>(16777216));
                            const Vector v87 = state.m_audio[v86];
                            const size_t v88 = (static_cast<size_t>(v81) + static_cast<size_t>(1));
                            const size_t v89 = (static_cast<size_t>(v88) % static_cast<size_t>(16777216));
                            const Vector v90 = state.m_audio[v89];
                            const size_t v91 = (static_cast<size_t>(v81) + static_cast<size_t>(2));
                            const size_t v92 = (static_cast<size_t>(v91) % static_cast<size_t>(16777216));
                            const Vector v93 = state.m_audio[v92];
                            v94 = v87;
                            v95 = v90;
                            v96 = v93;
                        }

                        v97 = v94;
                        v98 = v82;
                        v99 = v95;
                        v100 = v96;
                    }
                    else
                    {
                        v97 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v98 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v99 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v100 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                    }

                    v74[v78] = v97[v78];
                    v75[v78] = v98[v78];
                    v76[v78] = v99[v78];
                    v77[v78] = v100[v78];
                }

                const Vector v101 = (v76 - v74);
                const Vector v102 = (v74 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v103 = (v75 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                const Vector v104 = (v102 - v103);
                const Vector v105 = (v76 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v106 = (v104 + v105);
                const Vector v107 = (v106 - v77);
                const Vector v108 = (-v74);
                const Vector v109 = (v75 - v76);
                const Vector v110 = (v109 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
                const Vector v111 = (v108 + v110);
                const Vector v112 = (v111 + v77);
                const Vector v113 = (v112 * v13);
                const Vector v114 = (v107 + v113);
                const Vector v115 = (v114 * v13);
                const Vector v116 = (v101 + v115);
                const Vector v117 = (v116 * v13);
                const Vector v118 = (v117 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v119 = (v75 + v118);
                const Vector v120 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v13, v119, v75);
                const Vector v121 = (v21 * v120);
                state.m_previous.m_table[v16] = v73;
                state.m_current.m_table[v16] = v121;
            }

        }
        else
        {
        }

    }

};
