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
                const float v21 = state.m_hann[v16];
                Vector v22{};
                for (std::size_t v23 = 0; v23 < Size; ++v23)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v22[v23] = v21;
                }

                Vector v28{};
                Vector v29{};
                Vector v30{};
                Vector v31{};
                for (std::size_t v32 = 0; v32 < Size; ++v32)
                {
                    const bool v33 = (std::get<2>(v1[v32]) == true);
                    Vector v53;
                    Vector v54;
                    Vector v55;
                    Vector v56;
                    if (v33)
                    {
                        const size_t v34 = (static_cast<size_t>(std::get<0>(v1[v32])) + static_cast<size_t>(16776192));
                        const size_t v35 = (static_cast<size_t>(v34) % static_cast<size_t>(16777216));
                        const size_t v36 = (static_cast<size_t>(v35) + static_cast<size_t>(v16));
                        const size_t v37 = (static_cast<size_t>(v36) % static_cast<size_t>(16777216));
                        const Vector v38 = state.m_audio[v37];
                        const bool v39 = (std::get<1>(v1[v32]) == 0.0f);
                        const bool v40 = (v39 == true);
                        Vector v50;
                        Vector v51;
                        Vector v52;
                        if (v40)
                        {
                            v50 = v38;
                            v51 = v38;
                            v52 = v38;
                        }
                        else
                        {
                            const size_t v41 = (static_cast<size_t>(v37) + static_cast<size_t>(16777215));
                            const size_t v42 = (static_cast<size_t>(v41) % static_cast<size_t>(16777216));
                            const Vector v43 = state.m_audio[v42];
                            const size_t v44 = (static_cast<size_t>(v37) + static_cast<size_t>(1));
                            const size_t v45 = (static_cast<size_t>(v44) % static_cast<size_t>(16777216));
                            const Vector v46 = state.m_audio[v45];
                            const size_t v47 = (static_cast<size_t>(v37) + static_cast<size_t>(2));
                            const size_t v48 = (static_cast<size_t>(v47) % static_cast<size_t>(16777216));
                            const Vector v49 = state.m_audio[v48];
                            v50 = v43;
                            v51 = v46;
                            v52 = v49;
                        }

                        v53 = v50;
                        v54 = v38;
                        v55 = v51;
                        v56 = v52;
                    }
                    else
                    {
                        v53 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v54 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v55 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v56 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                    }

                    v28[v32] = v53[v32];
                    v29[v32] = v54[v32];
                    v30[v32] = v55[v32];
                    v31[v32] = v56[v32];
                }

                const Vector v57 = (v30 - v28);
                const Vector v58 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v59 = (v29 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                const Vector v60 = (v58 - v59);
                const Vector v61 = (v30 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v62 = (v60 + v61);
                const Vector v63 = (v62 - v31);
                const Vector v64 = (-v28);
                const Vector v65 = (v29 - v30);
                const Vector v66 = (v65 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
                const Vector v67 = (v64 + v66);
                const Vector v68 = (v67 + v31);
                const Vector v69 = (v68 * v13);
                const Vector v70 = (v63 + v69);
                const Vector v71 = (v70 * v13);
                const Vector v72 = (v57 + v71);
                const Vector v73 = (v72 * v13);
                const Vector v74 = (v73 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v75 = (v29 + v74);
                const Vector v76 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v13, v75, v29);
                const Vector v77 = (v22 * v76);
                Vector v82{};
                Vector v83{};
                Vector v84{};
                Vector v85{};
                for (std::size_t v86 = 0; v86 < Size; ++v86)
                {
                    const bool v87 = (std::get<2>(v1[v86]) == true);
                    Vector v105;
                    Vector v106;
                    Vector v107;
                    Vector v108;
                    if (v87)
                    {
                        const size_t v88 = (static_cast<size_t>(std::get<0>(v1[v86])) + static_cast<size_t>(v16));
                        const size_t v89 = (static_cast<size_t>(v88) % static_cast<size_t>(16777216));
                        const Vector v90 = state.m_audio[v89];
                        const bool v91 = (std::get<1>(v1[v86]) == 0.0f);
                        const bool v92 = (v91 == true);
                        Vector v102;
                        Vector v103;
                        Vector v104;
                        if (v92)
                        {
                            v102 = v90;
                            v103 = v90;
                            v104 = v90;
                        }
                        else
                        {
                            const size_t v93 = (static_cast<size_t>(v89) + static_cast<size_t>(16777215));
                            const size_t v94 = (static_cast<size_t>(v93) % static_cast<size_t>(16777216));
                            const Vector v95 = state.m_audio[v94];
                            const size_t v96 = (static_cast<size_t>(v89) + static_cast<size_t>(1));
                            const size_t v97 = (static_cast<size_t>(v96) % static_cast<size_t>(16777216));
                            const Vector v98 = state.m_audio[v97];
                            const size_t v99 = (static_cast<size_t>(v89) + static_cast<size_t>(2));
                            const size_t v100 = (static_cast<size_t>(v99) % static_cast<size_t>(16777216));
                            const Vector v101 = state.m_audio[v100];
                            v102 = v95;
                            v103 = v98;
                            v104 = v101;
                        }

                        v105 = v102;
                        v106 = v90;
                        v107 = v103;
                        v108 = v104;
                    }
                    else
                    {
                        v105 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v106 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v107 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                        v108 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
                    }

                    v82[v86] = v105[v86];
                    v83[v86] = v106[v86];
                    v84[v86] = v107[v86];
                    v85[v86] = v108[v86];
                }

                const Vector v109 = (v84 - v82);
                const Vector v110 = (v82 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v111 = (v83 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
                const Vector v112 = (v110 - v111);
                const Vector v113 = (v84 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
                const Vector v114 = (v112 + v113);
                const Vector v115 = (v114 - v85);
                const Vector v116 = (-v82);
                const Vector v117 = (v83 - v84);
                const Vector v118 = (v117 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)));
                const Vector v119 = (v116 + v118);
                const Vector v120 = (v119 + v85);
                const Vector v121 = (v120 * v13);
                const Vector v122 = (v115 + v121);
                const Vector v123 = (v122 * v13);
                const Vector v124 = (v109 + v123);
                const Vector v125 = (v124 * v13);
                const Vector v126 = (v125 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
                const Vector v127 = (v83 + v126);
                const Vector v128 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v13, v127, v83);
                const Vector v129 = (v22 * v128);
                state.m_previous.m_table[v16] = v77;
                state.m_current.m_table[v16] = v129;
            }

        }
        else
        {
        }

    }

};
