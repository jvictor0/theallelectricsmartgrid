#pragma once

// Generated from SmartGridOne.Mastering.directBus. Do not edit.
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

#include "MultibandSaturatorCutoffs.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct MasteringModuleDirect
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            Number m_low;
            Number m_lowMid;
            Number m_highMid;
            Number m_high;
            Number m_bass;
            Number m_midFactor;
            Number m_highFactor;
            Number m_gain;
        } m_controls;

        struct
        {
            Vector m_x;
            bool m_monoBass;
        } m_sample;

    };

    struct Output
    {
        struct m_bands_Element
        {
            Vector m_before;
            Vector m_after;
        };

        std::array<m_bands_Element, 4> m_bands;
        struct
        {
            Vector m_before;
            Vector m_after;
        } m_master;

        Vector m_sub;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (Size == 4);
        if (v0)
        {
            const bool v1 = (Size == 4);
            if (v1)
            {
                Vector v2{};
                for (std::size_t v3 = 0; v3 < Size; ++v3)
                {
                    const bool v4 = (v3 == 0);
                    bool v5;
                    if (v4)
                    {
                        v5 = true;
                    }
                    else
                    {
                        v5 = false;
                    }

                    const bool v6 = (v5 == true);
                    Number v15;
                    if (v6)
                    {
                        v15 = input.m_controls.m_low;
                    }
                    else
                    {
                        const bool v7 = (v3 == 1);
                        bool v8;
                        if (v7)
                        {
                            v8 = true;
                        }
                        else
                        {
                            v8 = false;
                        }

                        const bool v9 = (v8 == true);
                        Number v14;
                        if (v9)
                        {
                            v14 = input.m_controls.m_lowMid;
                        }
                        else
                        {
                            const bool v10 = (v3 == 2);
                            bool v11;
                            if (v10)
                            {
                                v11 = true;
                            }
                            else
                            {
                                v11 = false;
                            }

                            const bool v12 = (v11 == true);
                            Number v13;
                            if (v12)
                            {
                                v13 = input.m_controls.m_highMid;
                            }
                            else
                            {
                                v13 = input.m_controls.m_high;
                            }

                            v14 = v13;
                        }

                        v15 = v14;
                    }

                    v2[v3] = v15;
                }

                Vector v16{};
                for (std::size_t v17 = 0; v17 < Size; ++v17)
                {
                    v16[v17] = input.m_controls.m_gain;
                }

                const Number v18 = (input.m_controls.m_bass * input.m_controls.m_midFactor);
                const Number v19 = (v18 * input.m_controls.m_highFactor);
                Vector v20{};
                for (std::size_t v21 = 0; v21 < Size; ++v21)
                {
                    const bool v22 = (v21 == 0);
                    bool v23;
                    if (v22)
                    {
                        v23 = true;
                    }
                    else
                    {
                        v23 = false;
                    }

                    const bool v24 = (v23 == true);
                    Number v29;
                    if (v24)
                    {
                        v29 = input.m_controls.m_bass;
                    }
                    else
                    {
                        const bool v25 = (v21 == 1);
                        bool v26;
                        if (v25)
                        {
                            v26 = true;
                        }
                        else
                        {
                            v26 = false;
                        }

                        const bool v27 = (v26 == true);
                        Number v28;
                        if (v27)
                        {
                            v28 = v18;
                        }
                        else
                        {
                            v28 = v19;
                        }

                        v29 = v28;
                    }

                    v20[v21] = v29;
                }

                const Vector v30 = Vector::IfLess(v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
                const Vector v31 = Vector::IfLess(v30, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2eb1c432dp-66)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2eb1c432dp-66)), v30);
                const Vector v33 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(1)));
                const Vector v34 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v31);
                const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v31);
                const Vector v36 = Vector::IfLess(v34, v31, v35, v31);
                const Vector v37 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-22f : 0x1921fb54442d18p-51)));
                const Vector v38 = (v37 * v37);
                const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbd0000p-15f : 0x17a00000000000p-44)) - v38);
                const Vector v41 = Vector::FusedMultiplyAdd(v38, v39, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x875a00p-9f : -0x10eb4000000000p-38)));
                const Vector v42 = Vector::FusedMultiplyAdd(v38, v41, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83f7c0p-6f : 0x107ef800000000p-35)));
                const Vector v44 = Vector::FusedMultiplyAdd(v38, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xe00000p-19f : -0x1c000000000000p-48)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc4e000p-12f : 0x189c0000000000p-41)));
                const Vector v46 = Vector::FusedMultiplyAdd(v38, v44, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xf3a200p-8f : -0x1e744000000000p-37)));
                const Vector v47 = Vector::FusedMultiplyAdd(v38, v46, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x83f7c0p-6f : 0x107ef800000000p-35)));
                const Vector v48 = (v37 * v42);
                const Vector v49 = Vector::IfLess(v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), v48, v47);
                const Vector v50 = Vector::IfLess(v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)), v47, v48);
                const Vector v51 = (v49 / v50);
                const Vector v52 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v33);
                const Vector v53 = (v51 + v52);
                const Vector v54 = Vector::FusedMultiplyAdd(v51, v53, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
                const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v54);
                const Vector v56 = (v51 * v55);
                const Vector v57 = (v51 * v56);
                const Vector v59 = Vector::Splat(v52[0]);
                const Vector v60 = Vector::Splat(v55[0]);
                const Vector v61 = Vector::Splat(v56[0]);
                const Vector v62 = Vector::Splat(v57[0]);
                const Vector v64 = Vector::Splat(v52[1]);
                const Vector v65 = Vector::Splat(v55[1]);
                const Vector v66 = Vector::Splat(v56[1]);
                const Vector v67 = Vector::Splat(v57[1]);
                const Vector v69 = Vector::Splat(v52[2]);
                const Vector v70 = Vector::Splat(v55[2]);
                const Vector v71 = Vector::Splat(v56[2]);
                const Vector v72 = Vector::Splat(v57[2]);
                const Vector v73 = Vector::Splat(v2[0]);
                const Vector v74 = Vector::Splat(v2[1]);
                const Vector v75 = Vector::Splat(v2[2]);
                const Vector v76 = Vector::Splat(v2[3]);
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_k = v64;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a1 = v65;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a2 = v66;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a3 = v67;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_k = v64;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a1 = v65;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a2 = v66;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a3 = v67;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v69;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v70;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v71;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v72;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v59;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v60;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v61;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v62;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_k = v59;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v60;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v61;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v62;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_k = v59;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v60;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v61;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v62;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_k = v69;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v70;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v71;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v72;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_k = v69;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v70;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v71;
                state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v72;
                state.m_processor.m_core.m_state.m_bandGain[0] = v73;
                state.m_processor.m_core.m_state.m_bandGain[1] = v74;
                state.m_processor.m_core.m_state.m_bandGain[2] = v75;
                state.m_processor.m_core.m_state.m_bandGain[3] = v76;
                state.m_processor.m_core.m_state.m_masterGain = v16;
            }
            else
            {
            }

        }
        else
        {
            struct loop_v77_Type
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

            [[maybe_unused]] loop_v77_Type loop_v77;
            loop_v77.m_low.m_snapshot.m_g = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_low.m_snapshot.m_k = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_low.m_a1 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_low.m_a2 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_low.m_a3 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_middle.m_snapshot.m_g = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_middle.m_snapshot.m_k = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_middle.m_a1 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_middle.m_a2 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_middle.m_a3 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_high.m_snapshot.m_g = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_high.m_snapshot.m_k = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_high.m_a1 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_high.m_a2 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            loop_v77.m_high.m_a3 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
            typename MultibandSaturatorCutoffs<Number, 4>::Input v78;
            v78.m_base = input.m_controls.m_bass;
            v78.m_middleFactor = input.m_controls.m_midFactor;
            v78.m_highFactor = input.m_controls.m_highFactor;
            MultibandSaturatorCutoffs<Number, 4>::Process(loop_v77, v78);
            const bool v79 = (Size == 2);
            [[maybe_unused]] Vector v89;
            if (v79)
            {
                Vector v80{};
                for (std::size_t v81 = 0; v81 < Size; ++v81)
                {
                    const bool v82 = (v81 == 0);
                    bool v83;
                    if (v82)
                    {
                        v83 = true;
                    }
                    else
                    {
                        v83 = false;
                    }

                    const bool v84 = (v83 == true);
                    Number v85;
                    if (v84)
                    {
                        v85 = loop_v77.m_low.m_snapshot.m_g;
                    }
                    else
                    {
                        v85 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v80[v81] = v85;
                }

                const Vector v86 = Vector::Splat(v80[0]);
                v89 = v86;
            }
            else
            {
                Vector v87{};
                for (std::size_t v88 = 0; v88 < Size; ++v88)
                {
                    v87[v88] = loop_v77.m_low.m_snapshot.m_g;
                }

                v89 = v87;
            }

            const bool v90 = (Size == 2);
            Vector v100;
            if (v90)
            {
                Vector v91{};
                for (std::size_t v92 = 0; v92 < Size; ++v92)
                {
                    const bool v93 = (v92 == 0);
                    bool v94;
                    if (v93)
                    {
                        v94 = true;
                    }
                    else
                    {
                        v94 = false;
                    }

                    const bool v95 = (v94 == true);
                    Number v96;
                    if (v95)
                    {
                        v96 = loop_v77.m_low.m_snapshot.m_k;
                    }
                    else
                    {
                        v96 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v91[v92] = v96;
                }

                const Vector v97 = Vector::Splat(v91[0]);
                v100 = v97;
            }
            else
            {
                Vector v98{};
                for (std::size_t v99 = 0; v99 < Size; ++v99)
                {
                    v98[v99] = loop_v77.m_low.m_snapshot.m_k;
                }

                v100 = v98;
            }

            const bool v101 = (Size == 2);
            Vector v111;
            if (v101)
            {
                Vector v102{};
                for (std::size_t v103 = 0; v103 < Size; ++v103)
                {
                    const bool v104 = (v103 == 0);
                    bool v105;
                    if (v104)
                    {
                        v105 = true;
                    }
                    else
                    {
                        v105 = false;
                    }

                    const bool v106 = (v105 == true);
                    Number v107;
                    if (v106)
                    {
                        v107 = loop_v77.m_low.m_a1;
                    }
                    else
                    {
                        v107 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v102[v103] = v107;
                }

                const Vector v108 = Vector::Splat(v102[0]);
                v111 = v108;
            }
            else
            {
                Vector v109{};
                for (std::size_t v110 = 0; v110 < Size; ++v110)
                {
                    v109[v110] = loop_v77.m_low.m_a1;
                }

                v111 = v109;
            }

            const bool v112 = (Size == 2);
            Vector v122;
            if (v112)
            {
                Vector v113{};
                for (std::size_t v114 = 0; v114 < Size; ++v114)
                {
                    const bool v115 = (v114 == 0);
                    bool v116;
                    if (v115)
                    {
                        v116 = true;
                    }
                    else
                    {
                        v116 = false;
                    }

                    const bool v117 = (v116 == true);
                    Number v118;
                    if (v117)
                    {
                        v118 = loop_v77.m_low.m_a2;
                    }
                    else
                    {
                        v118 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v113[v114] = v118;
                }

                const Vector v119 = Vector::Splat(v113[0]);
                v122 = v119;
            }
            else
            {
                Vector v120{};
                for (std::size_t v121 = 0; v121 < Size; ++v121)
                {
                    v120[v121] = loop_v77.m_low.m_a2;
                }

                v122 = v120;
            }

            const bool v123 = (Size == 2);
            Vector v133;
            if (v123)
            {
                Vector v124{};
                for (std::size_t v125 = 0; v125 < Size; ++v125)
                {
                    const bool v126 = (v125 == 0);
                    bool v127;
                    if (v126)
                    {
                        v127 = true;
                    }
                    else
                    {
                        v127 = false;
                    }

                    const bool v128 = (v127 == true);
                    Number v129;
                    if (v128)
                    {
                        v129 = loop_v77.m_low.m_a3;
                    }
                    else
                    {
                        v129 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v124[v125] = v129;
                }

                const Vector v130 = Vector::Splat(v124[0]);
                v133 = v130;
            }
            else
            {
                Vector v131{};
                for (std::size_t v132 = 0; v132 < Size; ++v132)
                {
                    v131[v132] = loop_v77.m_low.m_a3;
                }

                v133 = v131;
            }

            const bool v134 = (Size == 2);
            [[maybe_unused]] Vector v144;
            if (v134)
            {
                Vector v135{};
                for (std::size_t v136 = 0; v136 < Size; ++v136)
                {
                    const bool v137 = (v136 == 0);
                    bool v138;
                    if (v137)
                    {
                        v138 = true;
                    }
                    else
                    {
                        v138 = false;
                    }

                    const bool v139 = (v138 == true);
                    Number v140;
                    if (v139)
                    {
                        v140 = loop_v77.m_middle.m_snapshot.m_g;
                    }
                    else
                    {
                        v140 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v135[v136] = v140;
                }

                const Vector v141 = Vector::Splat(v135[0]);
                v144 = v141;
            }
            else
            {
                Vector v142{};
                for (std::size_t v143 = 0; v143 < Size; ++v143)
                {
                    v142[v143] = loop_v77.m_middle.m_snapshot.m_g;
                }

                v144 = v142;
            }

            const bool v145 = (Size == 2);
            Vector v155;
            if (v145)
            {
                Vector v146{};
                for (std::size_t v147 = 0; v147 < Size; ++v147)
                {
                    const bool v148 = (v147 == 0);
                    bool v149;
                    if (v148)
                    {
                        v149 = true;
                    }
                    else
                    {
                        v149 = false;
                    }

                    const bool v150 = (v149 == true);
                    Number v151;
                    if (v150)
                    {
                        v151 = loop_v77.m_middle.m_snapshot.m_k;
                    }
                    else
                    {
                        v151 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v146[v147] = v151;
                }

                const Vector v152 = Vector::Splat(v146[0]);
                v155 = v152;
            }
            else
            {
                Vector v153{};
                for (std::size_t v154 = 0; v154 < Size; ++v154)
                {
                    v153[v154] = loop_v77.m_middle.m_snapshot.m_k;
                }

                v155 = v153;
            }

            const bool v156 = (Size == 2);
            Vector v166;
            if (v156)
            {
                Vector v157{};
                for (std::size_t v158 = 0; v158 < Size; ++v158)
                {
                    const bool v159 = (v158 == 0);
                    bool v160;
                    if (v159)
                    {
                        v160 = true;
                    }
                    else
                    {
                        v160 = false;
                    }

                    const bool v161 = (v160 == true);
                    Number v162;
                    if (v161)
                    {
                        v162 = loop_v77.m_middle.m_a1;
                    }
                    else
                    {
                        v162 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v157[v158] = v162;
                }

                const Vector v163 = Vector::Splat(v157[0]);
                v166 = v163;
            }
            else
            {
                Vector v164{};
                for (std::size_t v165 = 0; v165 < Size; ++v165)
                {
                    v164[v165] = loop_v77.m_middle.m_a1;
                }

                v166 = v164;
            }

            const bool v167 = (Size == 2);
            Vector v177;
            if (v167)
            {
                Vector v168{};
                for (std::size_t v169 = 0; v169 < Size; ++v169)
                {
                    const bool v170 = (v169 == 0);
                    bool v171;
                    if (v170)
                    {
                        v171 = true;
                    }
                    else
                    {
                        v171 = false;
                    }

                    const bool v172 = (v171 == true);
                    Number v173;
                    if (v172)
                    {
                        v173 = loop_v77.m_middle.m_a2;
                    }
                    else
                    {
                        v173 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v168[v169] = v173;
                }

                const Vector v174 = Vector::Splat(v168[0]);
                v177 = v174;
            }
            else
            {
                Vector v175{};
                for (std::size_t v176 = 0; v176 < Size; ++v176)
                {
                    v175[v176] = loop_v77.m_middle.m_a2;
                }

                v177 = v175;
            }

            const bool v178 = (Size == 2);
            Vector v188;
            if (v178)
            {
                Vector v179{};
                for (std::size_t v180 = 0; v180 < Size; ++v180)
                {
                    const bool v181 = (v180 == 0);
                    bool v182;
                    if (v181)
                    {
                        v182 = true;
                    }
                    else
                    {
                        v182 = false;
                    }

                    const bool v183 = (v182 == true);
                    Number v184;
                    if (v183)
                    {
                        v184 = loop_v77.m_middle.m_a3;
                    }
                    else
                    {
                        v184 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v179[v180] = v184;
                }

                const Vector v185 = Vector::Splat(v179[0]);
                v188 = v185;
            }
            else
            {
                Vector v186{};
                for (std::size_t v187 = 0; v187 < Size; ++v187)
                {
                    v186[v187] = loop_v77.m_middle.m_a3;
                }

                v188 = v186;
            }

            const bool v189 = (Size == 2);
            [[maybe_unused]] Vector v199;
            if (v189)
            {
                Vector v190{};
                for (std::size_t v191 = 0; v191 < Size; ++v191)
                {
                    const bool v192 = (v191 == 0);
                    bool v193;
                    if (v192)
                    {
                        v193 = true;
                    }
                    else
                    {
                        v193 = false;
                    }

                    const bool v194 = (v193 == true);
                    Number v195;
                    if (v194)
                    {
                        v195 = loop_v77.m_high.m_snapshot.m_g;
                    }
                    else
                    {
                        v195 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v190[v191] = v195;
                }

                const Vector v196 = Vector::Splat(v190[0]);
                v199 = v196;
            }
            else
            {
                Vector v197{};
                for (std::size_t v198 = 0; v198 < Size; ++v198)
                {
                    v197[v198] = loop_v77.m_high.m_snapshot.m_g;
                }

                v199 = v197;
            }

            const bool v200 = (Size == 2);
            Vector v210;
            if (v200)
            {
                Vector v201{};
                for (std::size_t v202 = 0; v202 < Size; ++v202)
                {
                    const bool v203 = (v202 == 0);
                    bool v204;
                    if (v203)
                    {
                        v204 = true;
                    }
                    else
                    {
                        v204 = false;
                    }

                    const bool v205 = (v204 == true);
                    Number v206;
                    if (v205)
                    {
                        v206 = loop_v77.m_high.m_snapshot.m_k;
                    }
                    else
                    {
                        v206 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v201[v202] = v206;
                }

                const Vector v207 = Vector::Splat(v201[0]);
                v210 = v207;
            }
            else
            {
                Vector v208{};
                for (std::size_t v209 = 0; v209 < Size; ++v209)
                {
                    v208[v209] = loop_v77.m_high.m_snapshot.m_k;
                }

                v210 = v208;
            }

            const bool v211 = (Size == 2);
            Vector v221;
            if (v211)
            {
                Vector v212{};
                for (std::size_t v213 = 0; v213 < Size; ++v213)
                {
                    const bool v214 = (v213 == 0);
                    bool v215;
                    if (v214)
                    {
                        v215 = true;
                    }
                    else
                    {
                        v215 = false;
                    }

                    const bool v216 = (v215 == true);
                    Number v217;
                    if (v216)
                    {
                        v217 = loop_v77.m_high.m_a1;
                    }
                    else
                    {
                        v217 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v212[v213] = v217;
                }

                const Vector v218 = Vector::Splat(v212[0]);
                v221 = v218;
            }
            else
            {
                Vector v219{};
                for (std::size_t v220 = 0; v220 < Size; ++v220)
                {
                    v219[v220] = loop_v77.m_high.m_a1;
                }

                v221 = v219;
            }

            const bool v222 = (Size == 2);
            Vector v232;
            if (v222)
            {
                Vector v223{};
                for (std::size_t v224 = 0; v224 < Size; ++v224)
                {
                    const bool v225 = (v224 == 0);
                    bool v226;
                    if (v225)
                    {
                        v226 = true;
                    }
                    else
                    {
                        v226 = false;
                    }

                    const bool v227 = (v226 == true);
                    Number v228;
                    if (v227)
                    {
                        v228 = loop_v77.m_high.m_a2;
                    }
                    else
                    {
                        v228 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v223[v224] = v228;
                }

                const Vector v229 = Vector::Splat(v223[0]);
                v232 = v229;
            }
            else
            {
                Vector v230{};
                for (std::size_t v231 = 0; v231 < Size; ++v231)
                {
                    v230[v231] = loop_v77.m_high.m_a2;
                }

                v232 = v230;
            }

            const bool v233 = (Size == 2);
            Vector v243;
            if (v233)
            {
                Vector v234{};
                for (std::size_t v235 = 0; v235 < Size; ++v235)
                {
                    const bool v236 = (v235 == 0);
                    bool v237;
                    if (v236)
                    {
                        v237 = true;
                    }
                    else
                    {
                        v237 = false;
                    }

                    const bool v238 = (v237 == true);
                    Number v239;
                    if (v238)
                    {
                        v239 = loop_v77.m_high.m_a3;
                    }
                    else
                    {
                        v239 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v234[v235] = v239;
                }

                const Vector v240 = Vector::Splat(v234[0]);
                v243 = v240;
            }
            else
            {
                Vector v241{};
                for (std::size_t v242 = 0; v242 < Size; ++v242)
                {
                    v241[v242] = loop_v77.m_high.m_a3;
                }

                v243 = v241;
            }

            const bool v244 = (Size == 2);
            Vector v278;
            if (v244)
            {
                Vector v245{};
                for (std::size_t v246 = 0; v246 < Size; ++v246)
                {
                    const bool v247 = (v246 == 0);
                    bool v248;
                    if (v247)
                    {
                        v248 = true;
                    }
                    else
                    {
                        v248 = false;
                    }

                    const bool v249 = (v248 == true);
                    Number v262;
                    if (v249)
                    {
                        const bool v250 = (0 == 0);
                        bool v251;
                        if (v250)
                        {
                            v251 = true;
                        }
                        else
                        {
                            v251 = false;
                        }

                        const bool v252 = (v251 == true);
                        Number v261;
                        if (v252)
                        {
                            v261 = input.m_controls.m_low;
                        }
                        else
                        {
                            const bool v253 = (0 == 1);
                            bool v254;
                            if (v253)
                            {
                                v254 = true;
                            }
                            else
                            {
                                v254 = false;
                            }

                            const bool v255 = (v254 == true);
                            Number v260;
                            if (v255)
                            {
                                v260 = input.m_controls.m_lowMid;
                            }
                            else
                            {
                                const bool v256 = (0 == 2);
                                bool v257;
                                if (v256)
                                {
                                    v257 = true;
                                }
                                else
                                {
                                    v257 = false;
                                }

                                const bool v258 = (v257 == true);
                                Number v259;
                                if (v258)
                                {
                                    v259 = input.m_controls.m_highMid;
                                }
                                else
                                {
                                    v259 = input.m_controls.m_high;
                                }

                                v260 = v259;
                            }

                            v261 = v260;
                        }

                        v262 = v261;
                    }
                    else
                    {
                        v262 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v245[v246] = v262;
                }

                const Vector v263 = Vector::Splat(v245[0]);
                v278 = v263;
            }
            else
            {
                Vector v264{};
                for (std::size_t v265 = 0; v265 < Size; ++v265)
                {
                    const bool v266 = (0 == 0);
                    bool v267;
                    if (v266)
                    {
                        v267 = true;
                    }
                    else
                    {
                        v267 = false;
                    }

                    const bool v268 = (v267 == true);
                    Number v277;
                    if (v268)
                    {
                        v277 = input.m_controls.m_low;
                    }
                    else
                    {
                        const bool v269 = (0 == 1);
                        bool v270;
                        if (v269)
                        {
                            v270 = true;
                        }
                        else
                        {
                            v270 = false;
                        }

                        const bool v271 = (v270 == true);
                        Number v276;
                        if (v271)
                        {
                            v276 = input.m_controls.m_lowMid;
                        }
                        else
                        {
                            const bool v272 = (0 == 2);
                            bool v273;
                            if (v272)
                            {
                                v273 = true;
                            }
                            else
                            {
                                v273 = false;
                            }

                            const bool v274 = (v273 == true);
                            Number v275;
                            if (v274)
                            {
                                v275 = input.m_controls.m_highMid;
                            }
                            else
                            {
                                v275 = input.m_controls.m_high;
                            }

                            v276 = v275;
                        }

                        v277 = v276;
                    }

                    v264[v265] = v277;
                }

                v278 = v264;
            }

            const bool v279 = (Size == 2);
            Vector v313;
            if (v279)
            {
                Vector v280{};
                for (std::size_t v281 = 0; v281 < Size; ++v281)
                {
                    const bool v282 = (v281 == 0);
                    bool v283;
                    if (v282)
                    {
                        v283 = true;
                    }
                    else
                    {
                        v283 = false;
                    }

                    const bool v284 = (v283 == true);
                    Number v297;
                    if (v284)
                    {
                        const bool v285 = (1 == 0);
                        bool v286;
                        if (v285)
                        {
                            v286 = true;
                        }
                        else
                        {
                            v286 = false;
                        }

                        const bool v287 = (v286 == true);
                        Number v296;
                        if (v287)
                        {
                            v296 = input.m_controls.m_low;
                        }
                        else
                        {
                            const bool v288 = (1 == 1);
                            bool v289;
                            if (v288)
                            {
                                v289 = true;
                            }
                            else
                            {
                                v289 = false;
                            }

                            const bool v290 = (v289 == true);
                            Number v295;
                            if (v290)
                            {
                                v295 = input.m_controls.m_lowMid;
                            }
                            else
                            {
                                const bool v291 = (1 == 2);
                                bool v292;
                                if (v291)
                                {
                                    v292 = true;
                                }
                                else
                                {
                                    v292 = false;
                                }

                                const bool v293 = (v292 == true);
                                Number v294;
                                if (v293)
                                {
                                    v294 = input.m_controls.m_highMid;
                                }
                                else
                                {
                                    v294 = input.m_controls.m_high;
                                }

                                v295 = v294;
                            }

                            v296 = v295;
                        }

                        v297 = v296;
                    }
                    else
                    {
                        v297 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v280[v281] = v297;
                }

                const Vector v298 = Vector::Splat(v280[0]);
                v313 = v298;
            }
            else
            {
                Vector v299{};
                for (std::size_t v300 = 0; v300 < Size; ++v300)
                {
                    const bool v301 = (1 == 0);
                    bool v302;
                    if (v301)
                    {
                        v302 = true;
                    }
                    else
                    {
                        v302 = false;
                    }

                    const bool v303 = (v302 == true);
                    Number v312;
                    if (v303)
                    {
                        v312 = input.m_controls.m_low;
                    }
                    else
                    {
                        const bool v304 = (1 == 1);
                        bool v305;
                        if (v304)
                        {
                            v305 = true;
                        }
                        else
                        {
                            v305 = false;
                        }

                        const bool v306 = (v305 == true);
                        Number v311;
                        if (v306)
                        {
                            v311 = input.m_controls.m_lowMid;
                        }
                        else
                        {
                            const bool v307 = (1 == 2);
                            bool v308;
                            if (v307)
                            {
                                v308 = true;
                            }
                            else
                            {
                                v308 = false;
                            }

                            const bool v309 = (v308 == true);
                            Number v310;
                            if (v309)
                            {
                                v310 = input.m_controls.m_highMid;
                            }
                            else
                            {
                                v310 = input.m_controls.m_high;
                            }

                            v311 = v310;
                        }

                        v312 = v311;
                    }

                    v299[v300] = v312;
                }

                v313 = v299;
            }

            const bool v314 = (Size == 2);
            Vector v348;
            if (v314)
            {
                Vector v315{};
                for (std::size_t v316 = 0; v316 < Size; ++v316)
                {
                    const bool v317 = (v316 == 0);
                    bool v318;
                    if (v317)
                    {
                        v318 = true;
                    }
                    else
                    {
                        v318 = false;
                    }

                    const bool v319 = (v318 == true);
                    Number v332;
                    if (v319)
                    {
                        const bool v320 = (2 == 0);
                        bool v321;
                        if (v320)
                        {
                            v321 = true;
                        }
                        else
                        {
                            v321 = false;
                        }

                        const bool v322 = (v321 == true);
                        Number v331;
                        if (v322)
                        {
                            v331 = input.m_controls.m_low;
                        }
                        else
                        {
                            const bool v323 = (2 == 1);
                            bool v324;
                            if (v323)
                            {
                                v324 = true;
                            }
                            else
                            {
                                v324 = false;
                            }

                            const bool v325 = (v324 == true);
                            Number v330;
                            if (v325)
                            {
                                v330 = input.m_controls.m_lowMid;
                            }
                            else
                            {
                                const bool v326 = (2 == 2);
                                bool v327;
                                if (v326)
                                {
                                    v327 = true;
                                }
                                else
                                {
                                    v327 = false;
                                }

                                const bool v328 = (v327 == true);
                                Number v329;
                                if (v328)
                                {
                                    v329 = input.m_controls.m_highMid;
                                }
                                else
                                {
                                    v329 = input.m_controls.m_high;
                                }

                                v330 = v329;
                            }

                            v331 = v330;
                        }

                        v332 = v331;
                    }
                    else
                    {
                        v332 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v315[v316] = v332;
                }

                const Vector v333 = Vector::Splat(v315[0]);
                v348 = v333;
            }
            else
            {
                Vector v334{};
                for (std::size_t v335 = 0; v335 < Size; ++v335)
                {
                    const bool v336 = (2 == 0);
                    bool v337;
                    if (v336)
                    {
                        v337 = true;
                    }
                    else
                    {
                        v337 = false;
                    }

                    const bool v338 = (v337 == true);
                    Number v347;
                    if (v338)
                    {
                        v347 = input.m_controls.m_low;
                    }
                    else
                    {
                        const bool v339 = (2 == 1);
                        bool v340;
                        if (v339)
                        {
                            v340 = true;
                        }
                        else
                        {
                            v340 = false;
                        }

                        const bool v341 = (v340 == true);
                        Number v346;
                        if (v341)
                        {
                            v346 = input.m_controls.m_lowMid;
                        }
                        else
                        {
                            const bool v342 = (2 == 2);
                            bool v343;
                            if (v342)
                            {
                                v343 = true;
                            }
                            else
                            {
                                v343 = false;
                            }

                            const bool v344 = (v343 == true);
                            Number v345;
                            if (v344)
                            {
                                v345 = input.m_controls.m_highMid;
                            }
                            else
                            {
                                v345 = input.m_controls.m_high;
                            }

                            v346 = v345;
                        }

                        v347 = v346;
                    }

                    v334[v335] = v347;
                }

                v348 = v334;
            }

            const bool v349 = (Size == 2);
            Vector v383;
            if (v349)
            {
                Vector v350{};
                for (std::size_t v351 = 0; v351 < Size; ++v351)
                {
                    const bool v352 = (v351 == 0);
                    bool v353;
                    if (v352)
                    {
                        v353 = true;
                    }
                    else
                    {
                        v353 = false;
                    }

                    const bool v354 = (v353 == true);
                    Number v367;
                    if (v354)
                    {
                        const bool v355 = (3 == 0);
                        bool v356;
                        if (v355)
                        {
                            v356 = true;
                        }
                        else
                        {
                            v356 = false;
                        }

                        const bool v357 = (v356 == true);
                        Number v366;
                        if (v357)
                        {
                            v366 = input.m_controls.m_low;
                        }
                        else
                        {
                            const bool v358 = (3 == 1);
                            bool v359;
                            if (v358)
                            {
                                v359 = true;
                            }
                            else
                            {
                                v359 = false;
                            }

                            const bool v360 = (v359 == true);
                            Number v365;
                            if (v360)
                            {
                                v365 = input.m_controls.m_lowMid;
                            }
                            else
                            {
                                const bool v361 = (3 == 2);
                                bool v362;
                                if (v361)
                                {
                                    v362 = true;
                                }
                                else
                                {
                                    v362 = false;
                                }

                                const bool v363 = (v362 == true);
                                Number v364;
                                if (v363)
                                {
                                    v364 = input.m_controls.m_highMid;
                                }
                                else
                                {
                                    v364 = input.m_controls.m_high;
                                }

                                v365 = v364;
                            }

                            v366 = v365;
                        }

                        v367 = v366;
                    }
                    else
                    {
                        v367 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v350[v351] = v367;
                }

                const Vector v368 = Vector::Splat(v350[0]);
                v383 = v368;
            }
            else
            {
                Vector v369{};
                for (std::size_t v370 = 0; v370 < Size; ++v370)
                {
                    const bool v371 = (3 == 0);
                    bool v372;
                    if (v371)
                    {
                        v372 = true;
                    }
                    else
                    {
                        v372 = false;
                    }

                    const bool v373 = (v372 == true);
                    Number v382;
                    if (v373)
                    {
                        v382 = input.m_controls.m_low;
                    }
                    else
                    {
                        const bool v374 = (3 == 1);
                        bool v375;
                        if (v374)
                        {
                            v375 = true;
                        }
                        else
                        {
                            v375 = false;
                        }

                        const bool v376 = (v375 == true);
                        Number v381;
                        if (v376)
                        {
                            v381 = input.m_controls.m_lowMid;
                        }
                        else
                        {
                            const bool v377 = (3 == 2);
                            bool v378;
                            if (v377)
                            {
                                v378 = true;
                            }
                            else
                            {
                                v378 = false;
                            }

                            const bool v379 = (v378 == true);
                            Number v380;
                            if (v379)
                            {
                                v380 = input.m_controls.m_highMid;
                            }
                            else
                            {
                                v380 = input.m_controls.m_high;
                            }

                            v381 = v380;
                        }

                        v382 = v381;
                    }

                    v369[v370] = v382;
                }

                v383 = v369;
            }

            const bool v384 = (Size == 2);
            Vector v394;
            if (v384)
            {
                Vector v385{};
                for (std::size_t v386 = 0; v386 < Size; ++v386)
                {
                    const bool v387 = (v386 == 0);
                    bool v388;
                    if (v387)
                    {
                        v388 = true;
                    }
                    else
                    {
                        v388 = false;
                    }

                    const bool v389 = (v388 == true);
                    Number v390;
                    if (v389)
                    {
                        v390 = input.m_controls.m_gain;
                    }
                    else
                    {
                        v390 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
                    }

                    v385[v386] = v390;
                }

                const Vector v391 = Vector::Splat(v385[0]);
                v394 = v391;
            }
            else
            {
                Vector v392{};
                for (std::size_t v393 = 0; v393 < Size; ++v393)
                {
                    v392[v393] = input.m_controls.m_gain;
                }

                v394 = v392;
            }

            state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_k = v155;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a1 = v166;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a2 = v177;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a3 = v188;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_k = v155;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a1 = v166;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a2 = v177;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a3 = v188;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k = v210;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 = v221;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2 = v232;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3 = v243;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k = v100;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 = v111;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2 = v122;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3 = v133;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_k = v100;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a1 = v111;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a2 = v122;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a3 = v133;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_k = v100;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a1 = v111;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a2 = v122;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a3 = v133;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_k = v210;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a1 = v221;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a2 = v232;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a3 = v243;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_k = v210;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a1 = v221;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a2 = v232;
            state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a3 = v243;
            state.m_processor.m_core.m_state.m_bandGain[0] = v278;
            state.m_processor.m_core.m_state.m_bandGain[1] = v313;
            state.m_processor.m_core.m_state.m_bandGain[2] = v348;
            state.m_processor.m_core.m_state.m_bandGain[3] = v383;
            state.m_processor.m_core.m_state.m_masterGain = v394;
        }

        const Vector v395 = (input.m_sample.m_x - state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v396 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1);
        const Vector v397 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a2, v395, v396);
        const Vector v398 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v399 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_a3, v395, v398);
        const Vector v403 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1);
        const Vector v404 = Vector::FusedMultiplyAdd(v397, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v403);
        const Vector v405 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2);
        const Vector v406 = Vector::FusedMultiplyAdd(v399, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v405);
        const Vector v408 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_k);
        const Vector v409 = (v408 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v410 = Vector::FusedMultiplyAdd(v409, v397, input.m_sample.m_x);
        const Vector v411 = (v399 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v412 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1);
        const Vector v413 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a2, v411, v412);
        const Vector v414 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v415 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_a3, v411, v414);
        const Vector v419 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1);
        const Vector v420 = Vector::FusedMultiplyAdd(v413, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v419);
        const Vector v421 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2);
        const Vector v422 = Vector::FusedMultiplyAdd(v415, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v421);
        const Vector v427 = (v415 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v428 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1);
        const Vector v429 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2, v427, v428);
        const Vector v430 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v431 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_a3, v427, v430);
        const Vector v435 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1);
        const Vector v436 = Vector::FusedMultiplyAdd(v429, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v435);
        const Vector v437 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2);
        const Vector v438 = Vector::FusedMultiplyAdd(v431, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v437);
        const Vector v440 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_k);
        const Vector v441 = (v440 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v442 = Vector::FusedMultiplyAdd(v441, v429, v415);
        const Vector v443 = (v410 - v415);
        const Vector v444 = (v443 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v445 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1);
        const Vector v446 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2, v444, v445);
        const Vector v447 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v448 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_a3, v444, v447);
        const Vector v453 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1);
        const Vector v454 = Vector::FusedMultiplyAdd(v446, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v453);
        const Vector v455 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2);
        const Vector v456 = Vector::FusedMultiplyAdd(v448, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v455);
        const Vector v458 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_k);
        const Vector v459 = (v458 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v460 = (v410 - v415);
        const Vector v461 = Vector::FusedMultiplyAdd(v459, v446, v460);
        const Vector v462 = (v442 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v463 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1);
        const Vector v464 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a2, v462, v463);
        const Vector v465 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v466 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_a3, v462, v465);
        const Vector v470 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1);
        const Vector v471 = Vector::FusedMultiplyAdd(v464, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v470);
        const Vector v472 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2);
        const Vector v473 = Vector::FusedMultiplyAdd(v466, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v472);
        const Vector v475 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_k);
        const Vector v476 = (v475 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v477 = Vector::FusedMultiplyAdd(v476, v464, v442);
        const Vector v478 = (v466 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v479 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1);
        const Vector v480 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a2, v478, v479);
        const Vector v481 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v482 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_a3, v478, v481);
        const Vector v486 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1);
        const Vector v487 = Vector::FusedMultiplyAdd(v480, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v486);
        const Vector v488 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2);
        const Vector v489 = Vector::FusedMultiplyAdd(v482, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v488);
        const Vector v494 = (v477 - v482);
        const Vector v495 = (v461 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v496 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1);
        const Vector v497 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a2, v495, v496);
        const Vector v498 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v499 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_a3, v495, v498);
        const Vector v503 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1);
        const Vector v504 = Vector::FusedMultiplyAdd(v497, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v503);
        const Vector v505 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2);
        const Vector v506 = Vector::FusedMultiplyAdd(v499, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v505);
        const Vector v508 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_k);
        const Vector v509 = (v508 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v510 = Vector::FusedMultiplyAdd(v509, v497, v461);
        const Vector v511 = (v499 - state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v512 = (state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a1 * state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1);
        const Vector v513 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a2, v511, v512);
        const Vector v514 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a2, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1, state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v515 = Vector::FusedMultiplyAdd(state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_a3, v511, v514);
        const Vector v519 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1);
        const Vector v520 = Vector::FusedMultiplyAdd(v513, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v519);
        const Vector v521 = (-state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2);
        const Vector v522 = Vector::FusedMultiplyAdd(v515, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v521);
        const Vector v527 = (v510 - v515);
        const bool v528 = (0 == 0);
        bool v529;
        if (v528)
        {
            v529 = true;
        }
        else
        {
            v529 = false;
        }

        bool v530;
        if (v529)
        {
            v530 = input.m_sample.m_monoBass;
        }
        else
        {
            v530 = false;
        }

        const bool v531 = (v530 == true);
        Vector v533;
        if (v531)
        {
            const Vector v532 = v482.MeanBroadcast();
            v533 = v532;
        }
        else
        {
            v533 = v482;
        }

        const Vector v534 = (v533 * state.m_processor.m_core.m_state.m_bandGain[0]);
        const Vector v535 = (v534 * v534);
        const Vector v536 = (v534 * (v535 + Vector::Splat(27)));
        const Vector v537 = Vector::FusedMultiplyAdd(v534 * Vector::Splat(9), v534, Vector::Splat(27));
        const Vector v538 = (v536 / v537);
        const Vector v539 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v538));
        const bool v540 = (1 == 0);
        bool v541;
        if (v540)
        {
            v541 = true;
        }
        else
        {
            v541 = false;
        }

        bool v542;
        if (v541)
        {
            v542 = input.m_sample.m_monoBass;
        }
        else
        {
            v542 = false;
        }

        const bool v543 = (v542 == true);
        Vector v545;
        if (v543)
        {
            const Vector v544 = v494.MeanBroadcast();
            v545 = v544;
        }
        else
        {
            v545 = v494;
        }

        const Vector v546 = (v545 * state.m_processor.m_core.m_state.m_bandGain[1]);
        const Vector v547 = (v546 * v546);
        const Vector v548 = (v546 * (v547 + Vector::Splat(27)));
        const Vector v549 = Vector::FusedMultiplyAdd(v546 * Vector::Splat(9), v546, Vector::Splat(27));
        const Vector v550 = (v548 / v549);
        const Vector v551 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v550));
        const bool v552 = (2 == 0);
        bool v553;
        if (v552)
        {
            v553 = true;
        }
        else
        {
            v553 = false;
        }

        bool v554;
        if (v553)
        {
            v554 = input.m_sample.m_monoBass;
        }
        else
        {
            v554 = false;
        }

        const bool v555 = (v554 == true);
        Vector v557;
        if (v555)
        {
            const Vector v556 = v515.MeanBroadcast();
            v557 = v556;
        }
        else
        {
            v557 = v515;
        }

        const Vector v558 = (v557 * state.m_processor.m_core.m_state.m_bandGain[2]);
        const Vector v559 = (v558 * v558);
        const Vector v560 = (v558 * (v559 + Vector::Splat(27)));
        const Vector v561 = Vector::FusedMultiplyAdd(v558 * Vector::Splat(9), v558, Vector::Splat(27));
        const Vector v562 = (v560 / v561);
        const Vector v563 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v562));
        const bool v564 = (3 == 0);
        bool v565;
        if (v564)
        {
            v565 = true;
        }
        else
        {
            v565 = false;
        }

        bool v566;
        if (v565)
        {
            v566 = input.m_sample.m_monoBass;
        }
        else
        {
            v566 = false;
        }

        const bool v567 = (v566 == true);
        Vector v569;
        if (v567)
        {
            const Vector v568 = v527.MeanBroadcast();
            v569 = v568;
        }
        else
        {
            v569 = v527;
        }

        const Vector v570 = (v569 * state.m_processor.m_core.m_state.m_bandGain[3]);
        const Vector v571 = (v570 * v570);
        const Vector v572 = (v570 * (v571 + Vector::Splat(27)));
        const Vector v573 = Vector::FusedMultiplyAdd(v570 * Vector::Splat(9), v570, Vector::Splat(27));
        const Vector v574 = (v572 / v573);
        const Vector v575 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v574));
        const bool v576 = (0 == 0);
        bool v577;
        if (v576)
        {
            v577 = true;
        }
        else
        {
            v577 = false;
        }

        bool v578;
        if (v577)
        {
            v578 = input.m_sample.m_monoBass;
        }
        else
        {
            v578 = false;
        }

        const bool v579 = (v578 == true);
        Vector v580;
        if (v579)
        {
            v580 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v580 = v539;
        }

        const Vector v581 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)) + v580);
        const bool v582 = (1 == 0);
        bool v583;
        if (v582)
        {
            v583 = true;
        }
        else
        {
            v583 = false;
        }

        bool v584;
        if (v583)
        {
            v584 = input.m_sample.m_monoBass;
        }
        else
        {
            v584 = false;
        }

        const bool v585 = (v584 == true);
        Vector v586;
        if (v585)
        {
            v586 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v586 = v551;
        }

        const Vector v587 = (v581 + v586);
        const bool v588 = (2 == 0);
        bool v589;
        if (v588)
        {
            v589 = true;
        }
        else
        {
            v589 = false;
        }

        bool v590;
        if (v589)
        {
            v590 = input.m_sample.m_monoBass;
        }
        else
        {
            v590 = false;
        }

        const bool v591 = (v590 == true);
        Vector v592;
        if (v591)
        {
            v592 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v592 = v563;
        }

        const Vector v593 = (v587 + v592);
        const bool v594 = (3 == 0);
        bool v595;
        if (v594)
        {
            v595 = true;
        }
        else
        {
            v595 = false;
        }

        bool v596;
        if (v595)
        {
            v596 = input.m_sample.m_monoBass;
        }
        else
        {
            v596 = false;
        }

        const bool v597 = (v596 == true);
        Vector v598;
        if (v597)
        {
            v598 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }
        else
        {
            v598 = v575;
        }

        const Vector v599 = (v593 + v598);
        const bool v600 = (input.m_sample.m_monoBass == true);
        Vector v601;
        if (v600)
        {
            v601 = v539;
        }
        else
        {
            v601 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        }

        const Vector v602 = (v599 + v601);
        const Vector v603 = (v602 * state.m_processor.m_core.m_state.m_masterGain);
        const Vector v604 = (v603 * v603);
        const Vector v605 = (v603 * (v604 + Vector::Splat(27)));
        const Vector v606 = Vector::FusedMultiplyAdd(v603 * Vector::Splat(9), v603, Vector::Splat(27));
        const Vector v607 = (v605 / v606);
        const Vector v608 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v607));
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic1 = v404;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_first.m_ic2 = v406;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic1 = v420;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_second.m_ic2 = v422;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic1 = v436;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_lowPhase.m_svf.m_ic2 = v438;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic1 = v454;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_highPhase.m_svf.m_ic2 = v456;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic1 = v471;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_first.m_ic2 = v473;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic1 = v487;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_low.m_second.m_ic2 = v489;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic1 = v504;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_first.m_ic2 = v506;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic1 = v520;
        state.m_processor.m_core.m_state.m_splitter.m_tree.m_high.m_second.m_ic2 = v522;
        Output output;
        output.m_bands[0].m_before = v534;
        output.m_bands[0].m_after = v539;
        output.m_bands[1].m_before = v546;
        output.m_bands[1].m_after = v551;
        output.m_bands[2].m_before = v558;
        output.m_bands[2].m_after = v563;
        output.m_bands[3].m_before = v570;
        output.m_bands[3].m_after = v575;
        output.m_master.m_before = v603;
        output.m_master.m_after = v608;
        output.m_sub = v601;
        return output;
    }

};
