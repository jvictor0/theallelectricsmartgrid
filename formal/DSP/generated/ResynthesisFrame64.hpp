#pragma once

// Generated from DSP.Resynthesis.FrameStorage.run64. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct ResynthesisFrame64
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename State, typename Input>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        if (input.m_frame.m_stage == 0u)
        {
            const size_t v0 = input.m_frame.m_count;
            struct loop_v1_Type
            {
            };

            [[maybe_unused]] loop_v1_Type loop_v1;
            for (std::size_t v2 = 0; v2 < v0; ++v2)
            {
                state.SetSlewCutoff(v2, input.m_slewUp[v2]);
            }

            state.FFT(true);
            const size_t v3 = input.m_frame.m_count;
            struct loop_v4_Type
            {
            };

            [[maybe_unused]] loop_v4_Type loop_v4;
            for (std::size_t v5 = 0; v5 < v3; ++v5)
            {
                struct loop_v6_Type
                {
                };

                [[maybe_unused]] loop_v6_Type loop_v6;
                for (std::size_t v7 = 0; v7 < 2047; ++v7)
                {
                    [[maybe_unused]] const auto v8 = state.Measurement(v5, v7);
                    state.SetPrevious(v5, v7, {v8.m_magnitude, v8.m_phase});
                }

            }

            state.FFT(false);
            const size_t v9 = input.m_frame.m_count;
            struct loop_v10_Type
            {
            };

            [[maybe_unused]] loop_v10_Type loop_v10;
            for (std::size_t v11 = 0; v11 < v9; ++v11)
            {
                [[maybe_unused]] const auto v12 = state.SlewCutoff(v11);
                const bool v13 = (0x10000000000000p-53 <= v12);
                if (v13)
                {
                    struct loop_v14_Type
                    {
                    };

                    [[maybe_unused]] loop_v14_Type loop_v14;
                    for (std::size_t v15 = 0; v15 < 2047; ++v15)
                    {
                        [[maybe_unused]] const auto v16 = state.Measurement(v11, v15);
                        [[maybe_unused]] const auto v17 = state.PreviousPhase(v11, v15);
                        const size_t v18 = (static_cast<size_t>(v15) + static_cast<size_t>(1));
                        const double v19 = static_cast<double>(v18);
                        const double v20 = (v19 / 0x10000000000000p-40);
                        const double v21 = (v16.m_phase - v17);
                        const double v22 = (v20 * 0x10000000000000p-42);
                        const double v23 = (v21 - v22);
                        const double v24 = std::floor(v23);
                        const double v25 = (v23 - v24);
                        const bool v26 = (0x10000000000000p-53 < v25);
                        double v28;
                        if (v26)
                        {
                            const double v27 = (v25 - 1.0);
                            v28 = v27;
                        }
                        else
                        {
                            v28 = v25;
                        }

                        const double v29 = (v28 / 0x10000000000000p-42);
                        const double v30 = (v29 + v20);
                        state.SetCurrent(v11, v15, {v16.m_magnitude, v16.m_phase}, v30);
                        [[maybe_unused]] const auto v31 = state.SynthesisMagnitude(v11, v15);
                        const bool v32 = (v31 < v16.m_magnitude);
                        double v36;
                        if (v32)
                        {
                            const double v33 = (v16.m_magnitude - v31);
                            const double v34 = (v33 * 1.0);
                            const double v35 = (v31 + v34);
                            v36 = v35;
                        }
                        else
                        {
                            v36 = v16.m_magnitude;
                        }

                        state.SetMagnitude(v11, v15, v36);
                    }

                }
                else
                {
                    [[maybe_unused]] const auto v37 = state.SlewCoefficient(v12);
                    struct loop_v38_Type
                    {
                    };

                    [[maybe_unused]] loop_v38_Type loop_v38;
                    for (std::size_t v39 = 0; v39 < 2047; ++v39)
                    {
                        [[maybe_unused]] const auto v40 = state.Measurement(v11, v39);
                        [[maybe_unused]] const auto v41 = state.PreviousPhase(v11, v39);
                        const size_t v42 = (static_cast<size_t>(v39) + static_cast<size_t>(1));
                        const double v43 = static_cast<double>(v42);
                        const double v44 = (v43 / 0x10000000000000p-40);
                        const double v45 = (v40.m_phase - v41);
                        const double v46 = (v44 * 0x10000000000000p-42);
                        const double v47 = (v45 - v46);
                        const double v48 = std::floor(v47);
                        const double v49 = (v47 - v48);
                        const bool v50 = (0x10000000000000p-53 < v49);
                        double v52;
                        if (v50)
                        {
                            const double v51 = (v49 - 1.0);
                            v52 = v51;
                        }
                        else
                        {
                            v52 = v49;
                        }

                        const double v53 = (v52 / 0x10000000000000p-42);
                        const double v54 = (v53 + v44);
                        state.SetCurrent(v11, v39, {v40.m_magnitude, v40.m_phase}, v54);
                        [[maybe_unused]] const auto v55 = state.SynthesisMagnitude(v11, v39);
                        const bool v56 = (v55 < v40.m_magnitude);
                        double v60;
                        if (v56)
                        {
                            const double v57 = (v40.m_magnitude - v55);
                            const double v58 = (v57 * v37);
                            const double v59 = (v55 + v58);
                            v60 = v59;
                        }
                        else
                        {
                            v60 = v40.m_magnitude;
                        }

                        state.SetMagnitude(v11, v39, v60);
                    }

                }

            }

            const size_t v61 = input.m_frame.m_count;
            struct loop_v62_Type
            {
            };

            [[maybe_unused]] loop_v62_Type loop_v62;
            for (std::size_t v63 = 0; v63 < v61; ++v63)
            {
                state.ClearOrder(v63);
                [[maybe_unused]] double loop_v64;
                loop_v64 = 0.0;
                for (std::size_t v65 = 0; v65 < 2047; ++v65)
                {
                    [[maybe_unused]] const auto v66 = state.Magnitude(v63, v65);
                    [[maybe_unused]] const auto v67 = state.PreviousMagnitude(v63, v65);
                    const bool v68 = (loop_v64 <= v66);
                    double v69;
                    if (v68)
                    {
                        v69 = v66;
                    }
                    else
                    {
                        v69 = loop_v64;
                    }

                    const bool v70 = (v69 <= v67);
                    double v73;
                    if (v70)
                    {
                        v73 = v67;
                    }
                    else
                    {
                        const bool v71 = (loop_v64 <= v66);
                        double v72;
                        if (v71)
                        {
                            v72 = v66;
                        }
                        else
                        {
                            v72 = loop_v64;
                        }

                        v73 = v72;
                    }

                    loop_v64 = v73;
                }

                const bool v74 = (input.m_schmitt == true);
                double v75;
                if (v74)
                {
                    v75 = 0x10763f01e8e5aep-64;
                }
                else
                {
                    v75 = input.m_fixedFloor;
                }

                const double v76 = (loop_v64 * v75);
                const double v77 = (loop_v64 * 0x10624dd2f1a9fcp-62);
                struct loop_v78_Type
                {
                };

                [[maybe_unused]] loop_v78_Type loop_v78;
                for (std::size_t v79 = 0; v79 < 2047; ++v79)
                {
                    [[maybe_unused]] const auto v80 = state.Magnitude(v63, v79);
                    [[maybe_unused]] const auto v81 = state.Gate(v63, v79);
                    const bool v82 = (input.m_schmitt == true);
                    unsigned v93;
                    if (v82)
                    {
                        const bool v83 = (v80 <= 0.0);
                        unsigned v90;
                        if (v83)
                        {
                            v90 = 0u;
                        }
                        else
                        {
                            const bool v84 = (v80 < v76);
                            unsigned v89;
                            if (v84)
                            {
                                v89 = 0u;
                            }
                            else
                            {
                                unsigned v88;
                                if (v81 == 0u)
                                {
                                    const bool v85 = (v77 < v80);
                                    unsigned v86;
                                    if (v85)
                                    {
                                        v86 = 1u;
                                    }
                                    else
                                    {
                                        v86 = 0u;
                                    }

                                    v88 = v86;
                                }
                                else
                                {
                                    unsigned v87;
                                    if (v81 == 1u)
                                    {
                                        v87 = 2u;
                                    }
                                    else
                                    {
                                        v87 = 2u;
                                    }

                                    v88 = v87;
                                }

                                v89 = v88;
                            }

                            v90 = v89;
                        }

                        v93 = v90;
                    }
                    else
                    {
                        const bool v91 = (v80 < v76);
                        unsigned v92;
                        if (v91)
                        {
                            v92 = 0u;
                        }
                        else
                        {
                            v92 = 2u;
                        }

                        v93 = v92;
                    }

                    state.SetGate(v63, v79, v93);
                    if (v93 == 0u)
                    {
                        [[maybe_unused]] const auto v94 = state.NextPhase(v63);
                        state.Put(v63, v79, {v79, v94, true});
                    }
                    else
                    {
                        if (v93 == 1u)
                        {
                            [[maybe_unused]] const auto v95 = state.PreviousMagnitude(v63, v79);
                            state.Push({v79, true, v95});
                        }
                        else
                        {
                            [[maybe_unused]] const auto v96 = state.PreviousMagnitude(v63, v79);
                            state.Push({v79, true, v96});
                        }

                    }

                }

                struct loop_v97_Type
                {
                };

                [[maybe_unused]] loop_v97_Type loop_v97;
                for (std::size_t v98 = 0; v98 < 4094; ++v98)
                {
                    [[maybe_unused]] const auto v99 = state.Pop();
                    bool v136;
                    if (v99.m_present)
                    {
                        const bool v100 = (v99.m_value.m_previous == true);
                        if (v100)
                        {
                            [[maybe_unused]] const auto v101 = state.Computed(v63, v99.m_value.m_bin);
                            const bool v102 = (v101 == true);
                            if (v102)
                            {
                            }
                            else
                            {
                                [[maybe_unused]] const auto v103 = state.Omega(v63, v99.m_value.m_bin);
                                const double v104 = (v103 * 0x10000000000000p-42);
                                state.Put(v63, v99.m_value.m_bin, {v99.m_value.m_bin, v104, false});
                                [[maybe_unused]] const auto v105 = state.Magnitude(v63, v99.m_value.m_bin);
                                state.Push({v99.m_value.m_bin, false, v105});
                            }

                        }
                        else
                        {
                            const size_t v106 = (static_cast<size_t>(v99.m_value.m_bin) + static_cast<size_t>(1));
                            const bool v107 = (v106 < 2047);
                            bool v108;
                            size_t v109;
                            if (v107)
                            {
                                v108 = true;
                                v109 = v106;
                            }
                            else
                            {
                                v108 = false;
                                v109 = size_t{};
                            }

                            if (v108)
                            {
                                [[maybe_unused]] const auto v110 = state.Computed(v63, v109);
                                const bool v111 = (v110 == true);
                                if (v111)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v112 = state.Link(v63, v99.m_value.m_bin);
                                    [[maybe_unused]] const auto v113 = state.AnalysisPhase(v63, v109);
                                    [[maybe_unused]] const auto v114 = state.AnalysisPhase(v63, v99.m_value.m_bin);
                                    const double v115 = (v113 - v114);
                                    const bool v116 = (v112.m_root == v99.m_value.m_bin);
                                    const bool v117 = (v116 == true);
                                    double v119;
                                    if (v117)
                                    {
                                        v119 = v115;
                                    }
                                    else
                                    {
                                        const double v118 = (v115 + v112.m_delta);
                                        v119 = v118;
                                    }

                                    state.Put(v63, v109, {v112.m_root, v119, false});
                                    [[maybe_unused]] const auto v120 = state.Magnitude(v63, v109);
                                    state.Push({v109, false, v120});
                                }

                            }
                            else
                            {
                            }

                            const bool v121 = (0 < v99.m_value.m_bin);
                            bool v123;
                            size_t v124;
                            if (v121)
                            {
                                const size_t v122 = (static_cast<size_t>(v99.m_value.m_bin) - static_cast<size_t>(1));
                                v123 = true;
                                v124 = v122;
                            }
                            else
                            {
                                v123 = false;
                                v124 = size_t{};
                            }

                            if (v123)
                            {
                                [[maybe_unused]] const auto v125 = state.Computed(v63, v124);
                                const bool v126 = (v125 == true);
                                if (v126)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v127 = state.Link(v63, v99.m_value.m_bin);
                                    [[maybe_unused]] const auto v128 = state.AnalysisPhase(v63, v124);
                                    [[maybe_unused]] const auto v129 = state.AnalysisPhase(v63, v99.m_value.m_bin);
                                    const double v130 = (v128 - v129);
                                    const bool v131 = (v127.m_root == v99.m_value.m_bin);
                                    const bool v132 = (v131 == true);
                                    double v134;
                                    if (v132)
                                    {
                                        v134 = v130;
                                    }
                                    else
                                    {
                                        const double v133 = (v130 + v127.m_delta);
                                        v134 = v133;
                                    }

                                    state.Put(v63, v124, {v127.m_root, v134, false});
                                    [[maybe_unused]] const auto v135 = state.Magnitude(v63, v124);
                                    state.Push({v124, false, v135});
                                }

                            }
                            else
                            {
                            }

                        }

                        v136 = false;
                    }
                    else
                    {
                        v136 = true;
                    }

                    if (v136)
                    {
                        break;
                    }
                }

            }

            state.ClearOutput();
            const size_t v137 = input.m_frame.m_count;
            struct loop_v138_Type
            {
            };

            [[maybe_unused]] loop_v138_Type loop_v138;
            for (std::size_t v139 = 0; v139 < v137; ++v139)
            {
                [[maybe_unused]] const auto v140 = state.Controls(v139);
                struct loop_v141_Type
                {
                };

                [[maybe_unused]] loop_v141_Type loop_v141;
                for (std::size_t v142 = 0; v142 < 3; ++v142)
                {
                    [[maybe_unused]] const auto v143 = state.GraphSize(v139);
                    struct loop_v144_Type
                    {
                    };

                    [[maybe_unused]] loop_v144_Type loop_v144;
                    for (std::size_t v145 = 0; v145 < v143; ++v145)
                    {
                        [[maybe_unused]] const auto v146 = state.VisitAt(v139, v145);
                        const bool v147 = (v146.m_link.m_root == v146.m_bin);
                        const bool v148 = (v147 == true);
                        if (v148)
                        {
                            [[maybe_unused]] const auto v149 = state.Phase(v139, v142, v146.m_bin);
                            [[maybe_unused]] const auto v150 = state.AnalysisPhase(v139, v146.m_bin);
                            [[maybe_unused]] const auto v151 = state.Gate(v139, v146.m_bin);
                            bool v153;
                            if (v151 == 0u)
                            {
                                v153 = false;
                            }
                            else
                            {
                                bool v152;
                                if (v151 == 1u)
                                {
                                    v152 = true;
                                }
                                else
                                {
                                    v152 = false;
                                }

                                v153 = v152;
                            }

                            const bool v154 = (v153 == true);
                            double v162;
                            if (v154)
                            {
                                v162 = v150;
                            }
                            else
                            {
                                const bool v155 = (v142 == 0);
                                double v159;
                                if (v155)
                                {
                                    v159 = 1.0;
                                }
                                else
                                {
                                    const bool v156 = (v142 == 1);
                                    double v158;
                                    if (v156)
                                    {
                                        v158 = v140.m_unisonDetune;
                                    }
                                    else
                                    {
                                        const double v157 = (1.0 / v140.m_unisonDetune);
                                        v158 = v157;
                                    }

                                    v159 = v158;
                                }

                                const double v160 = (v146.m_link.m_delta * v159);
                                const double v161 = (v149 + v160);
                                v162 = v161;
                            }

                            state.SetPhase(v139, v142, v146.m_bin, v162);
                        }
                        else
                        {
                            [[maybe_unused]] const auto v163 = state.Phase(v139, v142, v146.m_link.m_root);
                            [[maybe_unused]] const auto v164 = state.Omega(v139, v146.m_link.m_root);
                            state.SetOmega(v139, v146.m_bin, v164);
                            const double v165 = (v163 + v146.m_link.m_delta);
                            state.SetPhase(v139, v142, v146.m_bin, v165);
                        }

                    }

                }

                const double v166 = (v140.m_fade * v140.m_fade);
                const double v167 = (v166 * v140.m_fade);
                const double v168 = (v167 * v140.m_fade);
                struct loop_v169_Type
                {
                };

                [[maybe_unused]] loop_v169_Type loop_v169;
                for (std::size_t v170 = 0; v170 < 3; ++v170)
                {
                    const bool v171 = (v170 == 0);
                    double v179;
                    if (v171)
                    {
                        const double v172 = (0x10000000000000p-51 * v140.m_unisonGain);
                        const double v173 = (v172 * v140.m_unisonGain);
                        const double v174 = (v173 / 0x18000000000000p-51);
                        const double v175 = (1.0 - v174);
                        const double v176 = std::sqrt(v175);
                        v179 = v176;
                    }
                    else
                    {
                        const double v177 = std::sqrt(0x18000000000000p-51);
                        const double v178 = (v140.m_unisonGain / v177);
                        v179 = v178;
                    }

                    struct loop_v180_Type
                    {
                    };

                    [[maybe_unused]] loop_v180_Type loop_v180;
                    for (std::size_t v181 = 0; v181 < 2047; ++v181)
                    {
                        [[maybe_unused]] const auto v182 = state.SynthesisMagnitude(v139, v181);
                        [[maybe_unused]] const auto v183 = state.Phase(v139, v170, v181);
                        [[maybe_unused]] const auto v184 = state.Coefficient(v139, v181);
                        const double v185 = (1.0 - v168);
                        const bool v186 = (0.0 <= v185);
                        double v188;
                        if (v186)
                        {
                            const double v187 = (1.0 - v168);
                            v188 = v187;
                        }
                        else
                        {
                            v188 = 0.0;
                        }

                        const double v189 = (v188 * v179);
                        const double v190 = (v189 * v182);
                        [[maybe_unused]] const auto v191 = state.Polar(v190, v183);
                        const double v192 = (v184.m_real + v191.m_real);
                        const double v193 = (v184.m_imag + v191.m_imag);
                        state.SetCoefficient(v139, v181, {v192, v193});
                    }

                    const bool v194 = (v140.m_shift.m_numerator == static_cast<std::int64_t>(1LL));
                    if (v194)
                    {
                        const bool v195 = (v140.m_shift.m_denominator == static_cast<std::int64_t>(1LL));
                        if (v195)
                        {
                            struct loop_v196_Type
                            {
                            };

                            [[maybe_unused]] loop_v196_Type loop_v196;
                            for (std::size_t v197 = 0; v197 < 2047; ++v197)
                            {
                                [[maybe_unused]] const auto v198 = state.SynthesisMagnitude(v139, v197);
                                [[maybe_unused]] const auto v199 = state.Phase(v139, v170, v197);
                                [[maybe_unused]] const auto v200 = state.Coefficient(v139, v197);
                                const bool v201 = (0.0 <= v168);
                                double v202;
                                if (v201)
                                {
                                    v202 = v168;
                                }
                                else
                                {
                                    v202 = 0.0;
                                }

                                const double v203 = (v202 * v179);
                                const double v204 = (v203 * v198);
                                [[maybe_unused]] const auto v205 = state.Polar(v204, v199);
                                const double v206 = (v200.m_real + v205.m_real);
                                const double v207 = (v200.m_imag + v205.m_imag);
                                state.SetCoefficient(v139, v197, {v206, v207});
                            }

                        }
                        else
                        {
                            [[maybe_unused]] const auto v208 = state.Ratio({v140.m_shift.m_numerator, v140.m_shift.m_denominator});
                            [[maybe_unused]] const auto v209 = state.GraphSize(v139);
                            struct loop_v210_Type
                            {
                            };

                            [[maybe_unused]] loop_v210_Type loop_v210;
                            for (std::size_t v211 = 0; v211 < v209; ++v211)
                            {
                                [[maybe_unused]] const auto v212 = state.VisitAt(v139, v211);
                                const bool v213 = (v212.m_link.m_small == true);
                                if (v213)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v214 = state.Omega(v139, v212.m_link.m_root);
                                    const double v215 = (v214 * v208);
                                    const double v216 = (v215 * 0x10000000000000p-40);
                                    [[maybe_unused]] const auto v217 = state.Round(v216);
                                    const bool v218 = (static_cast<std::int64_t>(1LL) <= v217);
                                    std::int64_t v219;
                                    if (v218)
                                    {
                                        v219 = v217;
                                    }
                                    else
                                    {
                                        v219 = static_cast<std::int64_t>(1LL);
                                    }

                                    const bool v220 = (v219 <= static_cast<std::int64_t>(4095LL));
                                    std::int64_t v223;
                                    if (v220)
                                    {
                                        const bool v221 = (static_cast<std::int64_t>(1LL) <= v217);
                                        std::int64_t v222;
                                        if (v221)
                                        {
                                            v222 = v217;
                                        }
                                        else
                                        {
                                            v222 = static_cast<std::int64_t>(1LL);
                                        }

                                        v223 = v222;
                                    }
                                    else
                                    {
                                        v223 = static_cast<std::int64_t>(4095LL);
                                    }

                                    [[maybe_unused]] const auto v224 = state.Phase(v139, v170, v212.m_link.m_root);
                                    const double v225 = (v224 * v208);
                                    const bool v226 = (v212.m_link.m_root == v212.m_bin);
                                    const bool v227 = (v226 == true);
                                    std::int64_t v234;
                                    if (v227)
                                    {
                                        v234 = v223;
                                    }
                                    else
                                    {
                                        const size_t v228 = (static_cast<size_t>(v212.m_link.m_root) + static_cast<size_t>(1));
                                        const std::int64_t v229 = static_cast<std::int64_t>(v228);
                                        const size_t v230 = (static_cast<size_t>(v212.m_bin) + static_cast<size_t>(1));
                                        const std::int64_t v231 = static_cast<std::int64_t>(v230);
                                        const std::int64_t v232 = (static_cast<std::int64_t>(v223) - static_cast<std::int64_t>(v229));
                                        const std::int64_t v233 = (static_cast<std::int64_t>(v232) + static_cast<std::int64_t>(v231));
                                        v234 = v233;
                                    }

                                    const bool v235 = (v212.m_link.m_root == v212.m_bin);
                                    const bool v236 = (v235 == true);
                                    double v238;
                                    if (v236)
                                    {
                                        v238 = v225;
                                    }
                                    else
                                    {
                                        const double v237 = (v225 + v212.m_link.m_delta);
                                        v238 = v237;
                                    }

                                    const bool v239 = (static_cast<std::int64_t>(0LL) < v234);
                                    bool v240;
                                    if (v239)
                                    {
                                        v240 = true;
                                    }
                                    else
                                    {
                                        v240 = false;
                                    }

                                    bool v259;
                                    size_t v260;
                                    if (v240)
                                    {
                                        const bool v241 = (v234 < static_cast<std::int64_t>(2048LL));
                                        bool v242;
                                        if (v241)
                                        {
                                            v242 = true;
                                        }
                                        else
                                        {
                                            v242 = false;
                                        }

                                        bool v257;
                                        size_t v258;
                                        if (v242)
                                        {
                                            const size_t v243 = static_cast<size_t>(v234);
                                            const size_t v244 = (static_cast<size_t>(v243) - static_cast<size_t>(1));
                                            const size_t v245 = (static_cast<size_t>(v244) + static_cast<size_t>(1));
                                            const double v246 = static_cast<double>(v245);
                                            const double v247 = (v246 / 0x10000000000000p-40);
                                            const double v248 = (v215 - v247);
                                            const double v249 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                            const bool v250 = (v249 < v248);
                                            bool v255;
                                            size_t v256;
                                            if (v250)
                                            {
                                                v255 = false;
                                                v256 = size_t{};
                                            }
                                            else
                                            {
                                                const double v251 = (-v248);
                                                const bool v252 = (v249 < v251);
                                                bool v253;
                                                size_t v254;
                                                if (v252)
                                                {
                                                    v253 = false;
                                                    v254 = size_t{};
                                                }
                                                else
                                                {
                                                    v253 = true;
                                                    v254 = v244;
                                                }

                                                v255 = v253;
                                                v256 = v254;
                                            }

                                            v257 = v255;
                                            v258 = v256;
                                        }
                                        else
                                        {
                                            v257 = false;
                                            v258 = size_t{};
                                        }

                                        v259 = v257;
                                        v260 = v258;
                                    }
                                    else
                                    {
                                        v259 = false;
                                        v260 = size_t{};
                                    }

                                    if (v259)
                                    {
                                        [[maybe_unused]] const auto v261 = state.SynthesisMagnitude(v139, v212.m_bin);
                                        [[maybe_unused]] const auto v262 = state.Coefficient(v139, v260);
                                        const bool v263 = (0.0 <= v168);
                                        double v264;
                                        if (v263)
                                        {
                                            v264 = v168;
                                        }
                                        else
                                        {
                                            v264 = 0.0;
                                        }

                                        const double v265 = (v264 * v179);
                                        const double v266 = (v265 * v261);
                                        [[maybe_unused]] const auto v267 = state.Polar(v266, v238);
                                        const double v268 = (v262.m_real + v267.m_real);
                                        const double v269 = (v262.m_imag + v267.m_imag);
                                        state.SetCoefficient(v139, v260, {v268, v269});
                                    }
                                    else
                                    {
                                    }

                                }

                            }

                        }

                    }
                    else
                    {
                        [[maybe_unused]] const auto v270 = state.Ratio({v140.m_shift.m_numerator, v140.m_shift.m_denominator});
                        [[maybe_unused]] const auto v271 = state.GraphSize(v139);
                        struct loop_v272_Type
                        {
                        };

                        [[maybe_unused]] loop_v272_Type loop_v272;
                        for (std::size_t v273 = 0; v273 < v271; ++v273)
                        {
                            [[maybe_unused]] const auto v274 = state.VisitAt(v139, v273);
                            const bool v275 = (v274.m_link.m_small == true);
                            if (v275)
                            {
                            }
                            else
                            {
                                [[maybe_unused]] const auto v276 = state.Omega(v139, v274.m_link.m_root);
                                const double v277 = (v276 * v270);
                                const double v278 = (v277 * 0x10000000000000p-40);
                                [[maybe_unused]] const auto v279 = state.Round(v278);
                                const bool v280 = (static_cast<std::int64_t>(1LL) <= v279);
                                std::int64_t v281;
                                if (v280)
                                {
                                    v281 = v279;
                                }
                                else
                                {
                                    v281 = static_cast<std::int64_t>(1LL);
                                }

                                const bool v282 = (v281 <= static_cast<std::int64_t>(4095LL));
                                std::int64_t v285;
                                if (v282)
                                {
                                    const bool v283 = (static_cast<std::int64_t>(1LL) <= v279);
                                    std::int64_t v284;
                                    if (v283)
                                    {
                                        v284 = v279;
                                    }
                                    else
                                    {
                                        v284 = static_cast<std::int64_t>(1LL);
                                    }

                                    v285 = v284;
                                }
                                else
                                {
                                    v285 = static_cast<std::int64_t>(4095LL);
                                }

                                [[maybe_unused]] const auto v286 = state.Phase(v139, v170, v274.m_link.m_root);
                                const double v287 = (v286 * v270);
                                const bool v288 = (v274.m_link.m_root == v274.m_bin);
                                const bool v289 = (v288 == true);
                                std::int64_t v296;
                                if (v289)
                                {
                                    v296 = v285;
                                }
                                else
                                {
                                    const size_t v290 = (static_cast<size_t>(v274.m_link.m_root) + static_cast<size_t>(1));
                                    const std::int64_t v291 = static_cast<std::int64_t>(v290);
                                    const size_t v292 = (static_cast<size_t>(v274.m_bin) + static_cast<size_t>(1));
                                    const std::int64_t v293 = static_cast<std::int64_t>(v292);
                                    const std::int64_t v294 = (static_cast<std::int64_t>(v285) - static_cast<std::int64_t>(v291));
                                    const std::int64_t v295 = (static_cast<std::int64_t>(v294) + static_cast<std::int64_t>(v293));
                                    v296 = v295;
                                }

                                const bool v297 = (v274.m_link.m_root == v274.m_bin);
                                const bool v298 = (v297 == true);
                                double v300;
                                if (v298)
                                {
                                    v300 = v287;
                                }
                                else
                                {
                                    const double v299 = (v287 + v274.m_link.m_delta);
                                    v300 = v299;
                                }

                                const bool v301 = (static_cast<std::int64_t>(0LL) < v296);
                                bool v302;
                                if (v301)
                                {
                                    v302 = true;
                                }
                                else
                                {
                                    v302 = false;
                                }

                                bool v321;
                                size_t v322;
                                if (v302)
                                {
                                    const bool v303 = (v296 < static_cast<std::int64_t>(2048LL));
                                    bool v304;
                                    if (v303)
                                    {
                                        v304 = true;
                                    }
                                    else
                                    {
                                        v304 = false;
                                    }

                                    bool v319;
                                    size_t v320;
                                    if (v304)
                                    {
                                        const size_t v305 = static_cast<size_t>(v296);
                                        const size_t v306 = (static_cast<size_t>(v305) - static_cast<size_t>(1));
                                        const size_t v307 = (static_cast<size_t>(v306) + static_cast<size_t>(1));
                                        const double v308 = static_cast<double>(v307);
                                        const double v309 = (v308 / 0x10000000000000p-40);
                                        const double v310 = (v277 - v309);
                                        const double v311 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                        const bool v312 = (v311 < v310);
                                        bool v317;
                                        size_t v318;
                                        if (v312)
                                        {
                                            v317 = false;
                                            v318 = size_t{};
                                        }
                                        else
                                        {
                                            const double v313 = (-v310);
                                            const bool v314 = (v311 < v313);
                                            bool v315;
                                            size_t v316;
                                            if (v314)
                                            {
                                                v315 = false;
                                                v316 = size_t{};
                                            }
                                            else
                                            {
                                                v315 = true;
                                                v316 = v306;
                                            }

                                            v317 = v315;
                                            v318 = v316;
                                        }

                                        v319 = v317;
                                        v320 = v318;
                                    }
                                    else
                                    {
                                        v319 = false;
                                        v320 = size_t{};
                                    }

                                    v321 = v319;
                                    v322 = v320;
                                }
                                else
                                {
                                    v321 = false;
                                    v322 = size_t{};
                                }

                                if (v321)
                                {
                                    [[maybe_unused]] const auto v323 = state.SynthesisMagnitude(v139, v274.m_bin);
                                    [[maybe_unused]] const auto v324 = state.Coefficient(v139, v322);
                                    const bool v325 = (0.0 <= v168);
                                    double v326;
                                    if (v325)
                                    {
                                        v326 = v168;
                                    }
                                    else
                                    {
                                        v326 = 0.0;
                                    }

                                    const double v327 = (v326 * v179);
                                    const double v328 = (v327 * v323);
                                    [[maybe_unused]] const auto v329 = state.Polar(v328, v300);
                                    const double v330 = (v324.m_real + v329.m_real);
                                    const double v331 = (v324.m_imag + v329.m_imag);
                                    state.SetCoefficient(v139, v322, {v330, v331});
                                }
                                else
                                {
                                }

                            }

                        }

                    }

                }

            }

            state.IFFT();
            const size_t v332 = input.m_frame.m_frameSize;
            struct loop_v333_Type
            {
            };

            [[maybe_unused]] loop_v333_Type loop_v333;
            for (std::size_t v334 = 0; v334 < v332; ++v334)
            {
                [[maybe_unused]] const auto v335 = state.Window(v334);
                const size_t v336 = input.m_frame.m_count;
                struct loop_v337_Type
                {
                };

                [[maybe_unused]] loop_v337_Type loop_v337;
                for (std::size_t v338 = 0; v338 < v336; ++v338)
                {
                    [[maybe_unused]] const auto v339 = state.GetSample(v338, v334);
                    const double v340 = (v339 * v335);
                    state.PutSample(v338, v334, v340);
                }

            }

        }
        else
        {
            if (input.m_frame.m_stage == 1u)
            {
                state.FFT(false);
                const size_t v341 = input.m_frame.m_count;
                struct loop_v342_Type
                {
                };

                [[maybe_unused]] loop_v342_Type loop_v342;
                for (std::size_t v343 = 0; v343 < v341; ++v343)
                {
                    [[maybe_unused]] const auto v344 = state.SlewCutoff(v343);
                    const bool v345 = (0x10000000000000p-53 <= v344);
                    if (v345)
                    {
                        struct loop_v346_Type
                        {
                        };

                        [[maybe_unused]] loop_v346_Type loop_v346;
                        for (std::size_t v347 = 0; v347 < 2047; ++v347)
                        {
                            [[maybe_unused]] const auto v348 = state.Measurement(v343, v347);
                            [[maybe_unused]] const auto v349 = state.PreviousPhase(v343, v347);
                            const size_t v350 = (static_cast<size_t>(v347) + static_cast<size_t>(1));
                            const double v351 = static_cast<double>(v350);
                            const double v352 = (v351 / 0x10000000000000p-40);
                            const double v353 = (v348.m_phase - v349);
                            const double v354 = (v352 * 0x10000000000000p-42);
                            const double v355 = (v353 - v354);
                            const double v356 = std::floor(v355);
                            const double v357 = (v355 - v356);
                            const bool v358 = (0x10000000000000p-53 < v357);
                            double v360;
                            if (v358)
                            {
                                const double v359 = (v357 - 1.0);
                                v360 = v359;
                            }
                            else
                            {
                                v360 = v357;
                            }

                            const double v361 = (v360 / 0x10000000000000p-42);
                            const double v362 = (v361 + v352);
                            state.SetCurrent(v343, v347, {v348.m_magnitude, v348.m_phase}, v362);
                            [[maybe_unused]] const auto v363 = state.SynthesisMagnitude(v343, v347);
                            const bool v364 = (v363 < v348.m_magnitude);
                            double v368;
                            if (v364)
                            {
                                const double v365 = (v348.m_magnitude - v363);
                                const double v366 = (v365 * 1.0);
                                const double v367 = (v363 + v366);
                                v368 = v367;
                            }
                            else
                            {
                                v368 = v348.m_magnitude;
                            }

                            state.SetMagnitude(v343, v347, v368);
                        }

                    }
                    else
                    {
                        [[maybe_unused]] const auto v369 = state.SlewCoefficient(v344);
                        struct loop_v370_Type
                        {
                        };

                        [[maybe_unused]] loop_v370_Type loop_v370;
                        for (std::size_t v371 = 0; v371 < 2047; ++v371)
                        {
                            [[maybe_unused]] const auto v372 = state.Measurement(v343, v371);
                            [[maybe_unused]] const auto v373 = state.PreviousPhase(v343, v371);
                            const size_t v374 = (static_cast<size_t>(v371) + static_cast<size_t>(1));
                            const double v375 = static_cast<double>(v374);
                            const double v376 = (v375 / 0x10000000000000p-40);
                            const double v377 = (v372.m_phase - v373);
                            const double v378 = (v376 * 0x10000000000000p-42);
                            const double v379 = (v377 - v378);
                            const double v380 = std::floor(v379);
                            const double v381 = (v379 - v380);
                            const bool v382 = (0x10000000000000p-53 < v381);
                            double v384;
                            if (v382)
                            {
                                const double v383 = (v381 - 1.0);
                                v384 = v383;
                            }
                            else
                            {
                                v384 = v381;
                            }

                            const double v385 = (v384 / 0x10000000000000p-42);
                            const double v386 = (v385 + v376);
                            state.SetCurrent(v343, v371, {v372.m_magnitude, v372.m_phase}, v386);
                            [[maybe_unused]] const auto v387 = state.SynthesisMagnitude(v343, v371);
                            const bool v388 = (v387 < v372.m_magnitude);
                            double v392;
                            if (v388)
                            {
                                const double v389 = (v372.m_magnitude - v387);
                                const double v390 = (v389 * v369);
                                const double v391 = (v387 + v390);
                                v392 = v391;
                            }
                            else
                            {
                                v392 = v372.m_magnitude;
                            }

                            state.SetMagnitude(v343, v371, v392);
                        }

                    }

                }

                const size_t v393 = input.m_frame.m_count;
                struct loop_v394_Type
                {
                };

                [[maybe_unused]] loop_v394_Type loop_v394;
                for (std::size_t v395 = 0; v395 < v393; ++v395)
                {
                    state.ClearOrder(v395);
                    [[maybe_unused]] double loop_v396;
                    loop_v396 = 0.0;
                    for (std::size_t v397 = 0; v397 < 2047; ++v397)
                    {
                        [[maybe_unused]] const auto v398 = state.Magnitude(v395, v397);
                        [[maybe_unused]] const auto v399 = state.PreviousMagnitude(v395, v397);
                        const bool v400 = (loop_v396 <= v398);
                        double v401;
                        if (v400)
                        {
                            v401 = v398;
                        }
                        else
                        {
                            v401 = loop_v396;
                        }

                        const bool v402 = (v401 <= v399);
                        double v405;
                        if (v402)
                        {
                            v405 = v399;
                        }
                        else
                        {
                            const bool v403 = (loop_v396 <= v398);
                            double v404;
                            if (v403)
                            {
                                v404 = v398;
                            }
                            else
                            {
                                v404 = loop_v396;
                            }

                            v405 = v404;
                        }

                        loop_v396 = v405;
                    }

                    const bool v406 = (input.m_schmitt == true);
                    double v407;
                    if (v406)
                    {
                        v407 = 0x10763f01e8e5aep-64;
                    }
                    else
                    {
                        v407 = input.m_fixedFloor;
                    }

                    const double v408 = (loop_v396 * v407);
                    const double v409 = (loop_v396 * 0x10624dd2f1a9fcp-62);
                    struct loop_v410_Type
                    {
                    };

                    [[maybe_unused]] loop_v410_Type loop_v410;
                    for (std::size_t v411 = 0; v411 < 2047; ++v411)
                    {
                        [[maybe_unused]] const auto v412 = state.Magnitude(v395, v411);
                        [[maybe_unused]] const auto v413 = state.Gate(v395, v411);
                        const bool v414 = (input.m_schmitt == true);
                        unsigned v425;
                        if (v414)
                        {
                            const bool v415 = (v412 <= 0.0);
                            unsigned v422;
                            if (v415)
                            {
                                v422 = 0u;
                            }
                            else
                            {
                                const bool v416 = (v412 < v408);
                                unsigned v421;
                                if (v416)
                                {
                                    v421 = 0u;
                                }
                                else
                                {
                                    unsigned v420;
                                    if (v413 == 0u)
                                    {
                                        const bool v417 = (v409 < v412);
                                        unsigned v418;
                                        if (v417)
                                        {
                                            v418 = 1u;
                                        }
                                        else
                                        {
                                            v418 = 0u;
                                        }

                                        v420 = v418;
                                    }
                                    else
                                    {
                                        unsigned v419;
                                        if (v413 == 1u)
                                        {
                                            v419 = 2u;
                                        }
                                        else
                                        {
                                            v419 = 2u;
                                        }

                                        v420 = v419;
                                    }

                                    v421 = v420;
                                }

                                v422 = v421;
                            }

                            v425 = v422;
                        }
                        else
                        {
                            const bool v423 = (v412 < v408);
                            unsigned v424;
                            if (v423)
                            {
                                v424 = 0u;
                            }
                            else
                            {
                                v424 = 2u;
                            }

                            v425 = v424;
                        }

                        state.SetGate(v395, v411, v425);
                        if (v425 == 0u)
                        {
                            [[maybe_unused]] const auto v426 = state.NextPhase(v395);
                            state.Put(v395, v411, {v411, v426, true});
                        }
                        else
                        {
                            if (v425 == 1u)
                            {
                                [[maybe_unused]] const auto v427 = state.PreviousMagnitude(v395, v411);
                                state.Push({v411, true, v427});
                            }
                            else
                            {
                                [[maybe_unused]] const auto v428 = state.PreviousMagnitude(v395, v411);
                                state.Push({v411, true, v428});
                            }

                        }

                    }

                    struct loop_v429_Type
                    {
                    };

                    [[maybe_unused]] loop_v429_Type loop_v429;
                    for (std::size_t v430 = 0; v430 < 4094; ++v430)
                    {
                        [[maybe_unused]] const auto v431 = state.Pop();
                        bool v468;
                        if (v431.m_present)
                        {
                            const bool v432 = (v431.m_value.m_previous == true);
                            if (v432)
                            {
                                [[maybe_unused]] const auto v433 = state.Computed(v395, v431.m_value.m_bin);
                                const bool v434 = (v433 == true);
                                if (v434)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v435 = state.Omega(v395, v431.m_value.m_bin);
                                    const double v436 = (v435 * 0x10000000000000p-42);
                                    state.Put(v395, v431.m_value.m_bin, {v431.m_value.m_bin, v436, false});
                                    [[maybe_unused]] const auto v437 = state.Magnitude(v395, v431.m_value.m_bin);
                                    state.Push({v431.m_value.m_bin, false, v437});
                                }

                            }
                            else
                            {
                                const size_t v438 = (static_cast<size_t>(v431.m_value.m_bin) + static_cast<size_t>(1));
                                const bool v439 = (v438 < 2047);
                                bool v440;
                                size_t v441;
                                if (v439)
                                {
                                    v440 = true;
                                    v441 = v438;
                                }
                                else
                                {
                                    v440 = false;
                                    v441 = size_t{};
                                }

                                if (v440)
                                {
                                    [[maybe_unused]] const auto v442 = state.Computed(v395, v441);
                                    const bool v443 = (v442 == true);
                                    if (v443)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v444 = state.Link(v395, v431.m_value.m_bin);
                                        [[maybe_unused]] const auto v445 = state.AnalysisPhase(v395, v441);
                                        [[maybe_unused]] const auto v446 = state.AnalysisPhase(v395, v431.m_value.m_bin);
                                        const double v447 = (v445 - v446);
                                        const bool v448 = (v444.m_root == v431.m_value.m_bin);
                                        const bool v449 = (v448 == true);
                                        double v451;
                                        if (v449)
                                        {
                                            v451 = v447;
                                        }
                                        else
                                        {
                                            const double v450 = (v447 + v444.m_delta);
                                            v451 = v450;
                                        }

                                        state.Put(v395, v441, {v444.m_root, v451, false});
                                        [[maybe_unused]] const auto v452 = state.Magnitude(v395, v441);
                                        state.Push({v441, false, v452});
                                    }

                                }
                                else
                                {
                                }

                                const bool v453 = (0 < v431.m_value.m_bin);
                                bool v455;
                                size_t v456;
                                if (v453)
                                {
                                    const size_t v454 = (static_cast<size_t>(v431.m_value.m_bin) - static_cast<size_t>(1));
                                    v455 = true;
                                    v456 = v454;
                                }
                                else
                                {
                                    v455 = false;
                                    v456 = size_t{};
                                }

                                if (v455)
                                {
                                    [[maybe_unused]] const auto v457 = state.Computed(v395, v456);
                                    const bool v458 = (v457 == true);
                                    if (v458)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v459 = state.Link(v395, v431.m_value.m_bin);
                                        [[maybe_unused]] const auto v460 = state.AnalysisPhase(v395, v456);
                                        [[maybe_unused]] const auto v461 = state.AnalysisPhase(v395, v431.m_value.m_bin);
                                        const double v462 = (v460 - v461);
                                        const bool v463 = (v459.m_root == v431.m_value.m_bin);
                                        const bool v464 = (v463 == true);
                                        double v466;
                                        if (v464)
                                        {
                                            v466 = v462;
                                        }
                                        else
                                        {
                                            const double v465 = (v462 + v459.m_delta);
                                            v466 = v465;
                                        }

                                        state.Put(v395, v456, {v459.m_root, v466, false});
                                        [[maybe_unused]] const auto v467 = state.Magnitude(v395, v456);
                                        state.Push({v456, false, v467});
                                    }

                                }
                                else
                                {
                                }

                            }

                            v468 = false;
                        }
                        else
                        {
                            v468 = true;
                        }

                        if (v468)
                        {
                            break;
                        }
                    }

                }

            }
            else
            {
                if (input.m_frame.m_stage == 2u)
                {
                    state.FFT(true);
                    const size_t v469 = input.m_frame.m_count;
                    struct loop_v470_Type
                    {
                    };

                    [[maybe_unused]] loop_v470_Type loop_v470;
                    for (std::size_t v471 = 0; v471 < v469; ++v471)
                    {
                        struct loop_v472_Type
                        {
                        };

                        [[maybe_unused]] loop_v472_Type loop_v472;
                        for (std::size_t v473 = 0; v473 < 2047; ++v473)
                        {
                            [[maybe_unused]] const auto v474 = state.Measurement(v471, v473);
                            state.SetPrevious(v471, v473, {v474.m_magnitude, v474.m_phase});
                        }

                    }

                }
                else
                {
                    if (input.m_frame.m_stage == 3u)
                    {
                        const size_t v475 = input.m_frame.m_count;
                        struct loop_v476_Type
                        {
                        };

                        [[maybe_unused]] loop_v476_Type loop_v476;
                        for (std::size_t v477 = 0; v477 < v475; ++v477)
                        {
                            struct loop_v478_Type
                            {
                            };

                            [[maybe_unused]] loop_v478_Type loop_v478;
                            for (std::size_t v479 = 0; v479 < 2047; ++v479)
                            {
                                [[maybe_unused]] const auto v480 = state.Measurement(v477, v479);
                                state.SetPrevious(v477, v479, {v480.m_magnitude, v480.m_phase});
                            }

                        }

                    }
                    else
                    {
                        if (input.m_frame.m_stage == 4u)
                        {
                            const size_t v481 = input.m_frame.m_count;
                            struct loop_v482_Type
                            {
                            };

                            [[maybe_unused]] loop_v482_Type loop_v482;
                            for (std::size_t v483 = 0; v483 < v481; ++v483)
                            {
                                [[maybe_unused]] const auto v484 = state.SlewCutoff(v483);
                                const bool v485 = (0x10000000000000p-53 <= v484);
                                if (v485)
                                {
                                    struct loop_v486_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v486_Type loop_v486;
                                    for (std::size_t v487 = 0; v487 < 2047; ++v487)
                                    {
                                        [[maybe_unused]] const auto v488 = state.Measurement(v483, v487);
                                        [[maybe_unused]] const auto v489 = state.PreviousPhase(v483, v487);
                                        const size_t v490 = (static_cast<size_t>(v487) + static_cast<size_t>(1));
                                        const double v491 = static_cast<double>(v490);
                                        const double v492 = (v491 / 0x10000000000000p-40);
                                        const double v493 = (v488.m_phase - v489);
                                        const double v494 = (v492 * 0x10000000000000p-42);
                                        const double v495 = (v493 - v494);
                                        const double v496 = std::floor(v495);
                                        const double v497 = (v495 - v496);
                                        const bool v498 = (0x10000000000000p-53 < v497);
                                        double v500;
                                        if (v498)
                                        {
                                            const double v499 = (v497 - 1.0);
                                            v500 = v499;
                                        }
                                        else
                                        {
                                            v500 = v497;
                                        }

                                        const double v501 = (v500 / 0x10000000000000p-42);
                                        const double v502 = (v501 + v492);
                                        state.SetCurrent(v483, v487, {v488.m_magnitude, v488.m_phase}, v502);
                                        [[maybe_unused]] const auto v503 = state.SynthesisMagnitude(v483, v487);
                                        const bool v504 = (v503 < v488.m_magnitude);
                                        double v508;
                                        if (v504)
                                        {
                                            const double v505 = (v488.m_magnitude - v503);
                                            const double v506 = (v505 * 1.0);
                                            const double v507 = (v503 + v506);
                                            v508 = v507;
                                        }
                                        else
                                        {
                                            v508 = v488.m_magnitude;
                                        }

                                        state.SetMagnitude(v483, v487, v508);
                                    }

                                }
                                else
                                {
                                    [[maybe_unused]] const auto v509 = state.SlewCoefficient(v484);
                                    struct loop_v510_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v510_Type loop_v510;
                                    for (std::size_t v511 = 0; v511 < 2047; ++v511)
                                    {
                                        [[maybe_unused]] const auto v512 = state.Measurement(v483, v511);
                                        [[maybe_unused]] const auto v513 = state.PreviousPhase(v483, v511);
                                        const size_t v514 = (static_cast<size_t>(v511) + static_cast<size_t>(1));
                                        const double v515 = static_cast<double>(v514);
                                        const double v516 = (v515 / 0x10000000000000p-40);
                                        const double v517 = (v512.m_phase - v513);
                                        const double v518 = (v516 * 0x10000000000000p-42);
                                        const double v519 = (v517 - v518);
                                        const double v520 = std::floor(v519);
                                        const double v521 = (v519 - v520);
                                        const bool v522 = (0x10000000000000p-53 < v521);
                                        double v524;
                                        if (v522)
                                        {
                                            const double v523 = (v521 - 1.0);
                                            v524 = v523;
                                        }
                                        else
                                        {
                                            v524 = v521;
                                        }

                                        const double v525 = (v524 / 0x10000000000000p-42);
                                        const double v526 = (v525 + v516);
                                        state.SetCurrent(v483, v511, {v512.m_magnitude, v512.m_phase}, v526);
                                        [[maybe_unused]] const auto v527 = state.SynthesisMagnitude(v483, v511);
                                        const bool v528 = (v527 < v512.m_magnitude);
                                        double v532;
                                        if (v528)
                                        {
                                            const double v529 = (v512.m_magnitude - v527);
                                            const double v530 = (v529 * v509);
                                            const double v531 = (v527 + v530);
                                            v532 = v531;
                                        }
                                        else
                                        {
                                            v532 = v512.m_magnitude;
                                        }

                                        state.SetMagnitude(v483, v511, v532);
                                    }

                                }

                            }

                        }
                        else
                        {
                            if (input.m_frame.m_stage == 5u)
                            {
                                const size_t v533 = input.m_frame.m_count;
                                struct loop_v534_Type
                                {
                                };

                                [[maybe_unused]] loop_v534_Type loop_v534;
                                for (std::size_t v535 = 0; v535 < v533; ++v535)
                                {
                                    struct loop_v536_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v536_Type loop_v536;
                                    for (std::size_t v537 = 0; v537 < 2047; ++v537)
                                    {
                                        [[maybe_unused]] const auto v538 = state.Current(v535, v537);
                                        state.SetPrevious(v535, v537, {v538.m_magnitude, v538.m_phase});
                                    }

                                }

                            }
                            else
                            {
                                if (input.m_frame.m_stage == 6u)
                                {
                                    const size_t v539 = input.m_frame.m_count;
                                    struct loop_v540_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v540_Type loop_v540;
                                    for (std::size_t v541 = 0; v541 < v539; ++v541)
                                    {
                                        [[maybe_unused]] const auto v542 = state.Current(v541, input.m_frame.m_bin);
                                        [[maybe_unused]] const auto v543 = state.PreviousPhase(v541, input.m_frame.m_bin);
                                        const size_t v544 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const double v545 = static_cast<double>(v544);
                                        const double v546 = (v545 / 0x10000000000000p-40);
                                        const double v547 = (v542.m_phase - v543);
                                        const double v548 = (v546 * 0x10000000000000p-42);
                                        const double v549 = (v547 - v548);
                                        const double v550 = std::floor(v549);
                                        const double v551 = (v549 - v550);
                                        const bool v552 = (0x10000000000000p-53 < v551);
                                        double v554;
                                        if (v552)
                                        {
                                            const double v553 = (v551 - 1.0);
                                            v554 = v553;
                                        }
                                        else
                                        {
                                            v554 = v551;
                                        }

                                        const double v555 = (v554 / 0x10000000000000p-42);
                                        const double v556 = (v555 + v546);
                                        state.SetCurrent(v541, input.m_frame.m_bin, {v542.m_magnitude, v542.m_phase}, v556);
                                    }

                                }
                                else
                                {
                                    if (input.m_frame.m_stage == 7u)
                                    {
                                        const size_t v557 = input.m_frame.m_count;
                                        struct loop_v558_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v558_Type loop_v558;
                                        for (std::size_t v559 = 0; v559 < v557; ++v559)
                                        {
                                            state.ClearAnalysisMagnitude(v559);
                                            state.ClearPreviousMagnitude(v559);
                                            state.ClearAnalysisPhase(v559);
                                            state.ClearPreviousPhase(v559);
                                            state.ClearOmega(v559);
                                            struct loop_v560_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v560_Type loop_v560;
                                            for (std::size_t v561 = 0; v561 < 3; ++v561)
                                            {
                                                state.ClearOscillatorPhase(v559, v561);
                                            }

                                            state.ClearGates(v559);
                                            state.ClearOrder(v559);
                                        }

                                    }
                                    else
                                    {
                                        if (input.m_frame.m_stage == 8u)
                                        {
                                            state.ClearAnalysisMagnitude(input.m_frame.m_lane);
                                            state.ClearPreviousMagnitude(input.m_frame.m_lane);
                                            state.ClearAnalysisPhase(input.m_frame.m_lane);
                                            state.ClearPreviousPhase(input.m_frame.m_lane);
                                            state.ClearOmega(input.m_frame.m_lane);
                                            struct loop_v562_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v562_Type loop_v562;
                                            for (std::size_t v563 = 0; v563 < 3; ++v563)
                                            {
                                                state.ClearOscillatorPhase(input.m_frame.m_lane, v563);
                                            }

                                            state.ClearGates(input.m_frame.m_lane);
                                            state.ClearOrder(input.m_frame.m_lane);
                                            state.ClearMagnitude(input.m_frame.m_lane);
                                            state.SetSlewCutoff(input.m_frame.m_lane, 0.0);
                                        }
                                        else
                                        {
                                            if (input.m_frame.m_stage == 9u)
                                            {
                                                const size_t v564 = input.m_frame.m_count;
                                                struct loop_v565_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v565_Type loop_v565;
                                                for (std::size_t v566 = 0; v566 < v564; ++v566)
                                                {
                                                    state.SetSlewCutoff(v566, input.m_slewUp[v566]);
                                                }

                                                state.FFT(false);
                                                const size_t v567 = input.m_frame.m_count;
                                                struct loop_v568_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v568_Type loop_v568;
                                                for (std::size_t v569 = 0; v569 < v567; ++v569)
                                                {
                                                    [[maybe_unused]] const auto v570 = state.SlewCutoff(v569);
                                                    const bool v571 = (0x10000000000000p-53 <= v570);
                                                    if (v571)
                                                    {
                                                        struct loop_v572_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v572_Type loop_v572;
                                                        for (std::size_t v573 = 0; v573 < 2047; ++v573)
                                                        {
                                                            [[maybe_unused]] const auto v574 = state.Measurement(v569, v573);
                                                            [[maybe_unused]] const auto v575 = state.PreviousPhase(v569, v573);
                                                            const size_t v576 = (static_cast<size_t>(v573) + static_cast<size_t>(1));
                                                            const double v577 = static_cast<double>(v576);
                                                            const double v578 = (v577 / 0x10000000000000p-40);
                                                            const double v579 = (v574.m_phase - v575);
                                                            const double v580 = (v578 * 0x10000000000000p-42);
                                                            const double v581 = (v579 - v580);
                                                            const double v582 = std::floor(v581);
                                                            const double v583 = (v581 - v582);
                                                            const bool v584 = (0x10000000000000p-53 < v583);
                                                            double v586;
                                                            if (v584)
                                                            {
                                                                const double v585 = (v583 - 1.0);
                                                                v586 = v585;
                                                            }
                                                            else
                                                            {
                                                                v586 = v583;
                                                            }

                                                            const double v587 = (v586 / 0x10000000000000p-42);
                                                            const double v588 = (v587 + v578);
                                                            state.SetCurrent(v569, v573, {v574.m_magnitude, v574.m_phase}, v588);
                                                            [[maybe_unused]] const auto v589 = state.SynthesisMagnitude(v569, v573);
                                                            const bool v590 = (v589 < v574.m_magnitude);
                                                            double v594;
                                                            if (v590)
                                                            {
                                                                const double v591 = (v574.m_magnitude - v589);
                                                                const double v592 = (v591 * 1.0);
                                                                const double v593 = (v589 + v592);
                                                                v594 = v593;
                                                            }
                                                            else
                                                            {
                                                                v594 = v574.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v569, v573, v594);
                                                        }

                                                    }
                                                    else
                                                    {
                                                        [[maybe_unused]] const auto v595 = state.SlewCoefficient(v570);
                                                        struct loop_v596_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v596_Type loop_v596;
                                                        for (std::size_t v597 = 0; v597 < 2047; ++v597)
                                                        {
                                                            [[maybe_unused]] const auto v598 = state.Measurement(v569, v597);
                                                            [[maybe_unused]] const auto v599 = state.PreviousPhase(v569, v597);
                                                            const size_t v600 = (static_cast<size_t>(v597) + static_cast<size_t>(1));
                                                            const double v601 = static_cast<double>(v600);
                                                            const double v602 = (v601 / 0x10000000000000p-40);
                                                            const double v603 = (v598.m_phase - v599);
                                                            const double v604 = (v602 * 0x10000000000000p-42);
                                                            const double v605 = (v603 - v604);
                                                            const double v606 = std::floor(v605);
                                                            const double v607 = (v605 - v606);
                                                            const bool v608 = (0x10000000000000p-53 < v607);
                                                            double v610;
                                                            if (v608)
                                                            {
                                                                const double v609 = (v607 - 1.0);
                                                                v610 = v609;
                                                            }
                                                            else
                                                            {
                                                                v610 = v607;
                                                            }

                                                            const double v611 = (v610 / 0x10000000000000p-42);
                                                            const double v612 = (v611 + v602);
                                                            state.SetCurrent(v569, v597, {v598.m_magnitude, v598.m_phase}, v612);
                                                            [[maybe_unused]] const auto v613 = state.SynthesisMagnitude(v569, v597);
                                                            const bool v614 = (v613 < v598.m_magnitude);
                                                            double v618;
                                                            if (v614)
                                                            {
                                                                const double v615 = (v598.m_magnitude - v613);
                                                                const double v616 = (v615 * v595);
                                                                const double v617 = (v613 + v616);
                                                                v618 = v617;
                                                            }
                                                            else
                                                            {
                                                                v618 = v598.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v569, v597, v618);
                                                        }

                                                    }

                                                }

                                                const size_t v619 = input.m_frame.m_count;
                                                struct loop_v620_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v620_Type loop_v620;
                                                for (std::size_t v621 = 0; v621 < v619; ++v621)
                                                {
                                                    state.ClearOrder(v621);
                                                    [[maybe_unused]] double loop_v622;
                                                    loop_v622 = 0.0;
                                                    for (std::size_t v623 = 0; v623 < 2047; ++v623)
                                                    {
                                                        [[maybe_unused]] const auto v624 = state.Magnitude(v621, v623);
                                                        [[maybe_unused]] const auto v625 = state.PreviousMagnitude(v621, v623);
                                                        const bool v626 = (loop_v622 <= v624);
                                                        double v627;
                                                        if (v626)
                                                        {
                                                            v627 = v624;
                                                        }
                                                        else
                                                        {
                                                            v627 = loop_v622;
                                                        }

                                                        const bool v628 = (v627 <= v625);
                                                        double v631;
                                                        if (v628)
                                                        {
                                                            v631 = v625;
                                                        }
                                                        else
                                                        {
                                                            const bool v629 = (loop_v622 <= v624);
                                                            double v630;
                                                            if (v629)
                                                            {
                                                                v630 = v624;
                                                            }
                                                            else
                                                            {
                                                                v630 = loop_v622;
                                                            }

                                                            v631 = v630;
                                                        }

                                                        loop_v622 = v631;
                                                    }

                                                    const bool v632 = (input.m_schmitt == true);
                                                    double v633;
                                                    if (v632)
                                                    {
                                                        v633 = 0x10763f01e8e5aep-64;
                                                    }
                                                    else
                                                    {
                                                        v633 = input.m_fixedFloor;
                                                    }

                                                    const double v634 = (loop_v622 * v633);
                                                    const double v635 = (loop_v622 * 0x10624dd2f1a9fcp-62);
                                                    struct loop_v636_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v636_Type loop_v636;
                                                    for (std::size_t v637 = 0; v637 < 2047; ++v637)
                                                    {
                                                        [[maybe_unused]] const auto v638 = state.Magnitude(v621, v637);
                                                        [[maybe_unused]] const auto v639 = state.Gate(v621, v637);
                                                        const bool v640 = (input.m_schmitt == true);
                                                        unsigned v651;
                                                        if (v640)
                                                        {
                                                            const bool v641 = (v638 <= 0.0);
                                                            unsigned v648;
                                                            if (v641)
                                                            {
                                                                v648 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v642 = (v638 < v634);
                                                                unsigned v647;
                                                                if (v642)
                                                                {
                                                                    v647 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v646;
                                                                    if (v639 == 0u)
                                                                    {
                                                                        const bool v643 = (v635 < v638);
                                                                        unsigned v644;
                                                                        if (v643)
                                                                        {
                                                                            v644 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v644 = 0u;
                                                                        }

                                                                        v646 = v644;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v645;
                                                                        if (v639 == 1u)
                                                                        {
                                                                            v645 = 2u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v645 = 2u;
                                                                        }

                                                                        v646 = v645;
                                                                    }

                                                                    v647 = v646;
                                                                }

                                                                v648 = v647;
                                                            }

                                                            v651 = v648;
                                                        }
                                                        else
                                                        {
                                                            const bool v649 = (v638 < v634);
                                                            unsigned v650;
                                                            if (v649)
                                                            {
                                                                v650 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v650 = 2u;
                                                            }

                                                            v651 = v650;
                                                        }

                                                        state.SetGate(v621, v637, v651);
                                                        if (v651 == 0u)
                                                        {
                                                            [[maybe_unused]] const auto v652 = state.NextPhase(v621);
                                                            state.Put(v621, v637, {v637, v652, true});
                                                        }
                                                        else
                                                        {
                                                            if (v651 == 1u)
                                                            {
                                                                [[maybe_unused]] const auto v653 = state.PreviousMagnitude(v621, v637);
                                                                state.Push({v637, true, v653});
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v654 = state.PreviousMagnitude(v621, v637);
                                                                state.Push({v637, true, v654});
                                                            }

                                                        }

                                                    }

                                                    struct loop_v655_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v655_Type loop_v655;
                                                    for (std::size_t v656 = 0; v656 < 4094; ++v656)
                                                    {
                                                        [[maybe_unused]] const auto v657 = state.Pop();
                                                        bool v694;
                                                        if (v657.m_present)
                                                        {
                                                            const bool v658 = (v657.m_value.m_previous == true);
                                                            if (v658)
                                                            {
                                                                [[maybe_unused]] const auto v659 = state.Computed(v621, v657.m_value.m_bin);
                                                                const bool v660 = (v659 == true);
                                                                if (v660)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v661 = state.Omega(v621, v657.m_value.m_bin);
                                                                    const double v662 = (v661 * 0x10000000000000p-42);
                                                                    state.Put(v621, v657.m_value.m_bin, {v657.m_value.m_bin, v662, false});
                                                                    [[maybe_unused]] const auto v663 = state.Magnitude(v621, v657.m_value.m_bin);
                                                                    state.Push({v657.m_value.m_bin, false, v663});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v664 = (static_cast<size_t>(v657.m_value.m_bin) + static_cast<size_t>(1));
                                                                const bool v665 = (v664 < 2047);
                                                                bool v666;
                                                                size_t v667;
                                                                if (v665)
                                                                {
                                                                    v666 = true;
                                                                    v667 = v664;
                                                                }
                                                                else
                                                                {
                                                                    v666 = false;
                                                                    v667 = size_t{};
                                                                }

                                                                if (v666)
                                                                {
                                                                    [[maybe_unused]] const auto v668 = state.Computed(v621, v667);
                                                                    const bool v669 = (v668 == true);
                                                                    if (v669)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v670 = state.Link(v621, v657.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v671 = state.AnalysisPhase(v621, v667);
                                                                        [[maybe_unused]] const auto v672 = state.AnalysisPhase(v621, v657.m_value.m_bin);
                                                                        const double v673 = (v671 - v672);
                                                                        const bool v674 = (v670.m_root == v657.m_value.m_bin);
                                                                        const bool v675 = (v674 == true);
                                                                        double v677;
                                                                        if (v675)
                                                                        {
                                                                            v677 = v673;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v676 = (v673 + v670.m_delta);
                                                                            v677 = v676;
                                                                        }

                                                                        state.Put(v621, v667, {v670.m_root, v677, false});
                                                                        [[maybe_unused]] const auto v678 = state.Magnitude(v621, v667);
                                                                        state.Push({v667, false, v678});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                                const bool v679 = (0 < v657.m_value.m_bin);
                                                                bool v681;
                                                                size_t v682;
                                                                if (v679)
                                                                {
                                                                    const size_t v680 = (static_cast<size_t>(v657.m_value.m_bin) - static_cast<size_t>(1));
                                                                    v681 = true;
                                                                    v682 = v680;
                                                                }
                                                                else
                                                                {
                                                                    v681 = false;
                                                                    v682 = size_t{};
                                                                }

                                                                if (v681)
                                                                {
                                                                    [[maybe_unused]] const auto v683 = state.Computed(v621, v682);
                                                                    const bool v684 = (v683 == true);
                                                                    if (v684)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v685 = state.Link(v621, v657.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v686 = state.AnalysisPhase(v621, v682);
                                                                        [[maybe_unused]] const auto v687 = state.AnalysisPhase(v621, v657.m_value.m_bin);
                                                                        const double v688 = (v686 - v687);
                                                                        const bool v689 = (v685.m_root == v657.m_value.m_bin);
                                                                        const bool v690 = (v689 == true);
                                                                        double v692;
                                                                        if (v690)
                                                                        {
                                                                            v692 = v688;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v691 = (v688 + v685.m_delta);
                                                                            v692 = v691;
                                                                        }

                                                                        state.Put(v621, v682, {v685.m_root, v692, false});
                                                                        [[maybe_unused]] const auto v693 = state.Magnitude(v621, v682);
                                                                        state.Push({v682, false, v693});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                            v694 = false;
                                                        }
                                                        else
                                                        {
                                                            v694 = true;
                                                        }

                                                        if (v694)
                                                        {
                                                            break;
                                                        }
                                                    }

                                                }

                                                state.ClearOutput();
                                                const size_t v695 = input.m_frame.m_count;
                                                struct loop_v696_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v696_Type loop_v696;
                                                for (std::size_t v697 = 0; v697 < v695; ++v697)
                                                {
                                                    [[maybe_unused]] const auto v698 = state.Controls(v697);
                                                    struct loop_v699_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v699_Type loop_v699;
                                                    for (std::size_t v700 = 0; v700 < 3; ++v700)
                                                    {
                                                        [[maybe_unused]] const auto v701 = state.GraphSize(v697);
                                                        struct loop_v702_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v702_Type loop_v702;
                                                        for (std::size_t v703 = 0; v703 < v701; ++v703)
                                                        {
                                                            [[maybe_unused]] const auto v704 = state.VisitAt(v697, v703);
                                                            const bool v705 = (v704.m_link.m_root == v704.m_bin);
                                                            const bool v706 = (v705 == true);
                                                            if (v706)
                                                            {
                                                                [[maybe_unused]] const auto v707 = state.Phase(v697, v700, v704.m_bin);
                                                                [[maybe_unused]] const auto v708 = state.AnalysisPhase(v697, v704.m_bin);
                                                                [[maybe_unused]] const auto v709 = state.Gate(v697, v704.m_bin);
                                                                bool v711;
                                                                if (v709 == 0u)
                                                                {
                                                                    v711 = false;
                                                                }
                                                                else
                                                                {
                                                                    bool v710;
                                                                    if (v709 == 1u)
                                                                    {
                                                                        v710 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v710 = false;
                                                                    }

                                                                    v711 = v710;
                                                                }

                                                                const bool v712 = (v711 == true);
                                                                double v720;
                                                                if (v712)
                                                                {
                                                                    v720 = v708;
                                                                }
                                                                else
                                                                {
                                                                    const bool v713 = (v700 == 0);
                                                                    double v717;
                                                                    if (v713)
                                                                    {
                                                                        v717 = 1.0;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v714 = (v700 == 1);
                                                                        double v716;
                                                                        if (v714)
                                                                        {
                                                                            v716 = v698.m_unisonDetune;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v715 = (1.0 / v698.m_unisonDetune);
                                                                            v716 = v715;
                                                                        }

                                                                        v717 = v716;
                                                                    }

                                                                    const double v718 = (v704.m_link.m_delta * v717);
                                                                    const double v719 = (v707 + v718);
                                                                    v720 = v719;
                                                                }

                                                                state.SetPhase(v697, v700, v704.m_bin, v720);
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v721 = state.Phase(v697, v700, v704.m_link.m_root);
                                                                [[maybe_unused]] const auto v722 = state.Omega(v697, v704.m_link.m_root);
                                                                state.SetOmega(v697, v704.m_bin, v722);
                                                                const double v723 = (v721 + v704.m_link.m_delta);
                                                                state.SetPhase(v697, v700, v704.m_bin, v723);
                                                            }

                                                        }

                                                    }

                                                    const double v724 = (v698.m_fade * v698.m_fade);
                                                    const double v725 = (v724 * v698.m_fade);
                                                    const double v726 = (v725 * v698.m_fade);
                                                    struct loop_v727_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v727_Type loop_v727;
                                                    for (std::size_t v728 = 0; v728 < 3; ++v728)
                                                    {
                                                        const bool v729 = (v728 == 0);
                                                        double v737;
                                                        if (v729)
                                                        {
                                                            const double v730 = (0x10000000000000p-51 * v698.m_unisonGain);
                                                            const double v731 = (v730 * v698.m_unisonGain);
                                                            const double v732 = (v731 / 0x18000000000000p-51);
                                                            const double v733 = (1.0 - v732);
                                                            const double v734 = std::sqrt(v733);
                                                            v737 = v734;
                                                        }
                                                        else
                                                        {
                                                            const double v735 = std::sqrt(0x18000000000000p-51);
                                                            const double v736 = (v698.m_unisonGain / v735);
                                                            v737 = v736;
                                                        }

                                                        struct loop_v738_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v738_Type loop_v738;
                                                        for (std::size_t v739 = 0; v739 < 2047; ++v739)
                                                        {
                                                            [[maybe_unused]] const auto v740 = state.SynthesisMagnitude(v697, v739);
                                                            [[maybe_unused]] const auto v741 = state.Phase(v697, v728, v739);
                                                            [[maybe_unused]] const auto v742 = state.Coefficient(v697, v739);
                                                            const double v743 = (1.0 - v726);
                                                            const bool v744 = (0.0 <= v743);
                                                            double v746;
                                                            if (v744)
                                                            {
                                                                const double v745 = (1.0 - v726);
                                                                v746 = v745;
                                                            }
                                                            else
                                                            {
                                                                v746 = 0.0;
                                                            }

                                                            const double v747 = (v746 * v737);
                                                            const double v748 = (v747 * v740);
                                                            [[maybe_unused]] const auto v749 = state.Polar(v748, v741);
                                                            const double v750 = (v742.m_real + v749.m_real);
                                                            const double v751 = (v742.m_imag + v749.m_imag);
                                                            state.SetCoefficient(v697, v739, {v750, v751});
                                                        }

                                                        const bool v752 = (v698.m_shift.m_numerator == static_cast<std::int64_t>(1LL));
                                                        if (v752)
                                                        {
                                                            const bool v753 = (v698.m_shift.m_denominator == static_cast<std::int64_t>(1LL));
                                                            if (v753)
                                                            {
                                                                struct loop_v754_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v754_Type loop_v754;
                                                                for (std::size_t v755 = 0; v755 < 2047; ++v755)
                                                                {
                                                                    [[maybe_unused]] const auto v756 = state.SynthesisMagnitude(v697, v755);
                                                                    [[maybe_unused]] const auto v757 = state.Phase(v697, v728, v755);
                                                                    [[maybe_unused]] const auto v758 = state.Coefficient(v697, v755);
                                                                    const bool v759 = (0.0 <= v726);
                                                                    double v760;
                                                                    if (v759)
                                                                    {
                                                                        v760 = v726;
                                                                    }
                                                                    else
                                                                    {
                                                                        v760 = 0.0;
                                                                    }

                                                                    const double v761 = (v760 * v737);
                                                                    const double v762 = (v761 * v756);
                                                                    [[maybe_unused]] const auto v763 = state.Polar(v762, v757);
                                                                    const double v764 = (v758.m_real + v763.m_real);
                                                                    const double v765 = (v758.m_imag + v763.m_imag);
                                                                    state.SetCoefficient(v697, v755, {v764, v765});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v766 = state.Ratio({v698.m_shift.m_numerator, v698.m_shift.m_denominator});
                                                                [[maybe_unused]] const auto v767 = state.GraphSize(v697);
                                                                struct loop_v768_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v768_Type loop_v768;
                                                                for (std::size_t v769 = 0; v769 < v767; ++v769)
                                                                {
                                                                    [[maybe_unused]] const auto v770 = state.VisitAt(v697, v769);
                                                                    const bool v771 = (v770.m_link.m_small == true);
                                                                    if (v771)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v772 = state.Omega(v697, v770.m_link.m_root);
                                                                        const double v773 = (v772 * v766);
                                                                        const double v774 = (v773 * 0x10000000000000p-40);
                                                                        [[maybe_unused]] const auto v775 = state.Round(v774);
                                                                        const bool v776 = (static_cast<std::int64_t>(1LL) <= v775);
                                                                        std::int64_t v777;
                                                                        if (v776)
                                                                        {
                                                                            v777 = v775;
                                                                        }
                                                                        else
                                                                        {
                                                                            v777 = static_cast<std::int64_t>(1LL);
                                                                        }

                                                                        const bool v778 = (v777 <= static_cast<std::int64_t>(4095LL));
                                                                        std::int64_t v781;
                                                                        if (v778)
                                                                        {
                                                                            const bool v779 = (static_cast<std::int64_t>(1LL) <= v775);
                                                                            std::int64_t v780;
                                                                            if (v779)
                                                                            {
                                                                                v780 = v775;
                                                                            }
                                                                            else
                                                                            {
                                                                                v780 = static_cast<std::int64_t>(1LL);
                                                                            }

                                                                            v781 = v780;
                                                                        }
                                                                        else
                                                                        {
                                                                            v781 = static_cast<std::int64_t>(4095LL);
                                                                        }

                                                                        [[maybe_unused]] const auto v782 = state.Phase(v697, v728, v770.m_link.m_root);
                                                                        const double v783 = (v782 * v766);
                                                                        const bool v784 = (v770.m_link.m_root == v770.m_bin);
                                                                        const bool v785 = (v784 == true);
                                                                        std::int64_t v792;
                                                                        if (v785)
                                                                        {
                                                                            v792 = v781;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v786 = (static_cast<size_t>(v770.m_link.m_root) + static_cast<size_t>(1));
                                                                            const std::int64_t v787 = static_cast<std::int64_t>(v786);
                                                                            const size_t v788 = (static_cast<size_t>(v770.m_bin) + static_cast<size_t>(1));
                                                                            const std::int64_t v789 = static_cast<std::int64_t>(v788);
                                                                            const std::int64_t v790 = (static_cast<std::int64_t>(v781) - static_cast<std::int64_t>(v787));
                                                                            const std::int64_t v791 = (static_cast<std::int64_t>(v790) + static_cast<std::int64_t>(v789));
                                                                            v792 = v791;
                                                                        }

                                                                        const bool v793 = (v770.m_link.m_root == v770.m_bin);
                                                                        const bool v794 = (v793 == true);
                                                                        double v796;
                                                                        if (v794)
                                                                        {
                                                                            v796 = v783;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v795 = (v783 + v770.m_link.m_delta);
                                                                            v796 = v795;
                                                                        }

                                                                        const bool v797 = (static_cast<std::int64_t>(0LL) < v792);
                                                                        bool v798;
                                                                        if (v797)
                                                                        {
                                                                            v798 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v798 = false;
                                                                        }

                                                                        bool v817;
                                                                        size_t v818;
                                                                        if (v798)
                                                                        {
                                                                            const bool v799 = (v792 < static_cast<std::int64_t>(2048LL));
                                                                            bool v800;
                                                                            if (v799)
                                                                            {
                                                                                v800 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v800 = false;
                                                                            }

                                                                            bool v815;
                                                                            size_t v816;
                                                                            if (v800)
                                                                            {
                                                                                const size_t v801 = static_cast<size_t>(v792);
                                                                                const size_t v802 = (static_cast<size_t>(v801) - static_cast<size_t>(1));
                                                                                const size_t v803 = (static_cast<size_t>(v802) + static_cast<size_t>(1));
                                                                                const double v804 = static_cast<double>(v803);
                                                                                const double v805 = (v804 / 0x10000000000000p-40);
                                                                                const double v806 = (v773 - v805);
                                                                                const double v807 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                const bool v808 = (v807 < v806);
                                                                                bool v813;
                                                                                size_t v814;
                                                                                if (v808)
                                                                                {
                                                                                    v813 = false;
                                                                                    v814 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v809 = (-v806);
                                                                                    const bool v810 = (v807 < v809);
                                                                                    bool v811;
                                                                                    size_t v812;
                                                                                    if (v810)
                                                                                    {
                                                                                        v811 = false;
                                                                                        v812 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v811 = true;
                                                                                        v812 = v802;
                                                                                    }

                                                                                    v813 = v811;
                                                                                    v814 = v812;
                                                                                }

                                                                                v815 = v813;
                                                                                v816 = v814;
                                                                            }
                                                                            else
                                                                            {
                                                                                v815 = false;
                                                                                v816 = size_t{};
                                                                            }

                                                                            v817 = v815;
                                                                            v818 = v816;
                                                                        }
                                                                        else
                                                                        {
                                                                            v817 = false;
                                                                            v818 = size_t{};
                                                                        }

                                                                        if (v817)
                                                                        {
                                                                            [[maybe_unused]] const auto v819 = state.SynthesisMagnitude(v697, v770.m_bin);
                                                                            [[maybe_unused]] const auto v820 = state.Coefficient(v697, v818);
                                                                            const bool v821 = (0.0 <= v726);
                                                                            double v822;
                                                                            if (v821)
                                                                            {
                                                                                v822 = v726;
                                                                            }
                                                                            else
                                                                            {
                                                                                v822 = 0.0;
                                                                            }

                                                                            const double v823 = (v822 * v737);
                                                                            const double v824 = (v823 * v819);
                                                                            [[maybe_unused]] const auto v825 = state.Polar(v824, v796);
                                                                            const double v826 = (v820.m_real + v825.m_real);
                                                                            const double v827 = (v820.m_imag + v825.m_imag);
                                                                            state.SetCoefficient(v697, v818, {v826, v827});
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                    }

                                                                }

                                                            }

                                                        }
                                                        else
                                                        {
                                                            [[maybe_unused]] const auto v828 = state.Ratio({v698.m_shift.m_numerator, v698.m_shift.m_denominator});
                                                            [[maybe_unused]] const auto v829 = state.GraphSize(v697);
                                                            struct loop_v830_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v830_Type loop_v830;
                                                            for (std::size_t v831 = 0; v831 < v829; ++v831)
                                                            {
                                                                [[maybe_unused]] const auto v832 = state.VisitAt(v697, v831);
                                                                const bool v833 = (v832.m_link.m_small == true);
                                                                if (v833)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v834 = state.Omega(v697, v832.m_link.m_root);
                                                                    const double v835 = (v834 * v828);
                                                                    const double v836 = (v835 * 0x10000000000000p-40);
                                                                    [[maybe_unused]] const auto v837 = state.Round(v836);
                                                                    const bool v838 = (static_cast<std::int64_t>(1LL) <= v837);
                                                                    std::int64_t v839;
                                                                    if (v838)
                                                                    {
                                                                        v839 = v837;
                                                                    }
                                                                    else
                                                                    {
                                                                        v839 = static_cast<std::int64_t>(1LL);
                                                                    }

                                                                    const bool v840 = (v839 <= static_cast<std::int64_t>(4095LL));
                                                                    std::int64_t v843;
                                                                    if (v840)
                                                                    {
                                                                        const bool v841 = (static_cast<std::int64_t>(1LL) <= v837);
                                                                        std::int64_t v842;
                                                                        if (v841)
                                                                        {
                                                                            v842 = v837;
                                                                        }
                                                                        else
                                                                        {
                                                                            v842 = static_cast<std::int64_t>(1LL);
                                                                        }

                                                                        v843 = v842;
                                                                    }
                                                                    else
                                                                    {
                                                                        v843 = static_cast<std::int64_t>(4095LL);
                                                                    }

                                                                    [[maybe_unused]] const auto v844 = state.Phase(v697, v728, v832.m_link.m_root);
                                                                    const double v845 = (v844 * v828);
                                                                    const bool v846 = (v832.m_link.m_root == v832.m_bin);
                                                                    const bool v847 = (v846 == true);
                                                                    std::int64_t v854;
                                                                    if (v847)
                                                                    {
                                                                        v854 = v843;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v848 = (static_cast<size_t>(v832.m_link.m_root) + static_cast<size_t>(1));
                                                                        const std::int64_t v849 = static_cast<std::int64_t>(v848);
                                                                        const size_t v850 = (static_cast<size_t>(v832.m_bin) + static_cast<size_t>(1));
                                                                        const std::int64_t v851 = static_cast<std::int64_t>(v850);
                                                                        const std::int64_t v852 = (static_cast<std::int64_t>(v843) - static_cast<std::int64_t>(v849));
                                                                        const std::int64_t v853 = (static_cast<std::int64_t>(v852) + static_cast<std::int64_t>(v851));
                                                                        v854 = v853;
                                                                    }

                                                                    const bool v855 = (v832.m_link.m_root == v832.m_bin);
                                                                    const bool v856 = (v855 == true);
                                                                    double v858;
                                                                    if (v856)
                                                                    {
                                                                        v858 = v845;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v857 = (v845 + v832.m_link.m_delta);
                                                                        v858 = v857;
                                                                    }

                                                                    const bool v859 = (static_cast<std::int64_t>(0LL) < v854);
                                                                    bool v860;
                                                                    if (v859)
                                                                    {
                                                                        v860 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v860 = false;
                                                                    }

                                                                    bool v879;
                                                                    size_t v880;
                                                                    if (v860)
                                                                    {
                                                                        const bool v861 = (v854 < static_cast<std::int64_t>(2048LL));
                                                                        bool v862;
                                                                        if (v861)
                                                                        {
                                                                            v862 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v862 = false;
                                                                        }

                                                                        bool v877;
                                                                        size_t v878;
                                                                        if (v862)
                                                                        {
                                                                            const size_t v863 = static_cast<size_t>(v854);
                                                                            const size_t v864 = (static_cast<size_t>(v863) - static_cast<size_t>(1));
                                                                            const size_t v865 = (static_cast<size_t>(v864) + static_cast<size_t>(1));
                                                                            const double v866 = static_cast<double>(v865);
                                                                            const double v867 = (v866 / 0x10000000000000p-40);
                                                                            const double v868 = (v835 - v867);
                                                                            const double v869 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                            const bool v870 = (v869 < v868);
                                                                            bool v875;
                                                                            size_t v876;
                                                                            if (v870)
                                                                            {
                                                                                v875 = false;
                                                                                v876 = size_t{};
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v871 = (-v868);
                                                                                const bool v872 = (v869 < v871);
                                                                                bool v873;
                                                                                size_t v874;
                                                                                if (v872)
                                                                                {
                                                                                    v873 = false;
                                                                                    v874 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    v873 = true;
                                                                                    v874 = v864;
                                                                                }

                                                                                v875 = v873;
                                                                                v876 = v874;
                                                                            }

                                                                            v877 = v875;
                                                                            v878 = v876;
                                                                        }
                                                                        else
                                                                        {
                                                                            v877 = false;
                                                                            v878 = size_t{};
                                                                        }

                                                                        v879 = v877;
                                                                        v880 = v878;
                                                                    }
                                                                    else
                                                                    {
                                                                        v879 = false;
                                                                        v880 = size_t{};
                                                                    }

                                                                    if (v879)
                                                                    {
                                                                        [[maybe_unused]] const auto v881 = state.SynthesisMagnitude(v697, v832.m_bin);
                                                                        [[maybe_unused]] const auto v882 = state.Coefficient(v697, v880);
                                                                        const bool v883 = (0.0 <= v726);
                                                                        double v884;
                                                                        if (v883)
                                                                        {
                                                                            v884 = v726;
                                                                        }
                                                                        else
                                                                        {
                                                                            v884 = 0.0;
                                                                        }

                                                                        const double v885 = (v884 * v737);
                                                                        const double v886 = (v885 * v881);
                                                                        [[maybe_unused]] const auto v887 = state.Polar(v886, v858);
                                                                        const double v888 = (v882.m_real + v887.m_real);
                                                                        const double v889 = (v882.m_imag + v887.m_imag);
                                                                        state.SetCoefficient(v697, v880, {v888, v889});
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                            }

                                                        }

                                                    }

                                                }

                                                state.IFFT();
                                                const size_t v890 = input.m_frame.m_frameSize;
                                                struct loop_v891_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v891_Type loop_v891;
                                                for (std::size_t v892 = 0; v892 < v890; ++v892)
                                                {
                                                    [[maybe_unused]] const auto v893 = state.Window(v892);
                                                    const size_t v894 = input.m_frame.m_count;
                                                    struct loop_v895_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v895_Type loop_v895;
                                                    for (std::size_t v896 = 0; v896 < v894; ++v896)
                                                    {
                                                        [[maybe_unused]] const auto v897 = state.GetSample(v896, v892);
                                                        const double v898 = (v897 * v893);
                                                        state.PutSample(v896, v892, v898);
                                                    }

                                                }

                                            }
                                            else
                                            {
                                                if (input.m_frame.m_stage == 10u)
                                                {
                                                    const size_t v899 = input.m_frame.m_count;
                                                    struct loop_v900_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v900_Type loop_v900;
                                                    for (std::size_t v901 = 0; v901 < v899; ++v901)
                                                    {
                                                        state.ClearOrder(v901);
                                                        [[maybe_unused]] double loop_v902;
                                                        loop_v902 = 0.0;
                                                        for (std::size_t v903 = 0; v903 < 2047; ++v903)
                                                        {
                                                            [[maybe_unused]] const auto v904 = state.Magnitude(v901, v903);
                                                            [[maybe_unused]] const auto v905 = state.PreviousMagnitude(v901, v903);
                                                            const bool v906 = (loop_v902 <= v904);
                                                            double v907;
                                                            if (v906)
                                                            {
                                                                v907 = v904;
                                                            }
                                                            else
                                                            {
                                                                v907 = loop_v902;
                                                            }

                                                            const bool v908 = (v907 <= v905);
                                                            double v911;
                                                            if (v908)
                                                            {
                                                                v911 = v905;
                                                            }
                                                            else
                                                            {
                                                                const bool v909 = (loop_v902 <= v904);
                                                                double v910;
                                                                if (v909)
                                                                {
                                                                    v910 = v904;
                                                                }
                                                                else
                                                                {
                                                                    v910 = loop_v902;
                                                                }

                                                                v911 = v910;
                                                            }

                                                            loop_v902 = v911;
                                                        }

                                                        const bool v912 = (input.m_schmitt == true);
                                                        double v913;
                                                        if (v912)
                                                        {
                                                            v913 = 0x10763f01e8e5aep-64;
                                                        }
                                                        else
                                                        {
                                                            v913 = input.m_fixedFloor;
                                                        }

                                                        const double v914 = (loop_v902 * v913);
                                                        const double v915 = (loop_v902 * 0x10624dd2f1a9fcp-62);
                                                        struct loop_v916_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v916_Type loop_v916;
                                                        for (std::size_t v917 = 0; v917 < 2047; ++v917)
                                                        {
                                                            [[maybe_unused]] const auto v918 = state.Magnitude(v901, v917);
                                                            [[maybe_unused]] const auto v919 = state.Gate(v901, v917);
                                                            const bool v920 = (input.m_schmitt == true);
                                                            unsigned v931;
                                                            if (v920)
                                                            {
                                                                const bool v921 = (v918 <= 0.0);
                                                                unsigned v928;
                                                                if (v921)
                                                                {
                                                                    v928 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v922 = (v918 < v914);
                                                                    unsigned v927;
                                                                    if (v922)
                                                                    {
                                                                        v927 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v926;
                                                                        if (v919 == 0u)
                                                                        {
                                                                            const bool v923 = (v915 < v918);
                                                                            unsigned v924;
                                                                            if (v923)
                                                                            {
                                                                                v924 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v924 = 0u;
                                                                            }

                                                                            v926 = v924;
                                                                        }
                                                                        else
                                                                        {
                                                                            unsigned v925;
                                                                            if (v919 == 1u)
                                                                            {
                                                                                v925 = 2u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v925 = 2u;
                                                                            }

                                                                            v926 = v925;
                                                                        }

                                                                        v927 = v926;
                                                                    }

                                                                    v928 = v927;
                                                                }

                                                                v931 = v928;
                                                            }
                                                            else
                                                            {
                                                                const bool v929 = (v918 < v914);
                                                                unsigned v930;
                                                                if (v929)
                                                                {
                                                                    v930 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v930 = 2u;
                                                                }

                                                                v931 = v930;
                                                            }

                                                            state.SetGate(v901, v917, v931);
                                                            if (v931 == 0u)
                                                            {
                                                                [[maybe_unused]] const auto v932 = state.NextPhase(v901);
                                                                state.Put(v901, v917, {v917, v932, true});
                                                            }
                                                            else
                                                            {
                                                                if (v931 == 1u)
                                                                {
                                                                    [[maybe_unused]] const auto v933 = state.PreviousMagnitude(v901, v917);
                                                                    state.Push({v917, true, v933});
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v934 = state.PreviousMagnitude(v901, v917);
                                                                    state.Push({v917, true, v934});
                                                                }

                                                            }

                                                        }

                                                        struct loop_v935_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v935_Type loop_v935;
                                                        for (std::size_t v936 = 0; v936 < 4094; ++v936)
                                                        {
                                                            [[maybe_unused]] const auto v937 = state.Pop();
                                                            bool v974;
                                                            if (v937.m_present)
                                                            {
                                                                const bool v938 = (v937.m_value.m_previous == true);
                                                                if (v938)
                                                                {
                                                                    [[maybe_unused]] const auto v939 = state.Computed(v901, v937.m_value.m_bin);
                                                                    const bool v940 = (v939 == true);
                                                                    if (v940)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v941 = state.Omega(v901, v937.m_value.m_bin);
                                                                        const double v942 = (v941 * 0x10000000000000p-42);
                                                                        state.Put(v901, v937.m_value.m_bin, {v937.m_value.m_bin, v942, false});
                                                                        [[maybe_unused]] const auto v943 = state.Magnitude(v901, v937.m_value.m_bin);
                                                                        state.Push({v937.m_value.m_bin, false, v943});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v944 = (static_cast<size_t>(v937.m_value.m_bin) + static_cast<size_t>(1));
                                                                    const bool v945 = (v944 < 2047);
                                                                    bool v946;
                                                                    size_t v947;
                                                                    if (v945)
                                                                    {
                                                                        v946 = true;
                                                                        v947 = v944;
                                                                    }
                                                                    else
                                                                    {
                                                                        v946 = false;
                                                                        v947 = size_t{};
                                                                    }

                                                                    if (v946)
                                                                    {
                                                                        [[maybe_unused]] const auto v948 = state.Computed(v901, v947);
                                                                        const bool v949 = (v948 == true);
                                                                        if (v949)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v950 = state.Link(v901, v937.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v951 = state.AnalysisPhase(v901, v947);
                                                                            [[maybe_unused]] const auto v952 = state.AnalysisPhase(v901, v937.m_value.m_bin);
                                                                            const double v953 = (v951 - v952);
                                                                            const bool v954 = (v950.m_root == v937.m_value.m_bin);
                                                                            const bool v955 = (v954 == true);
                                                                            double v957;
                                                                            if (v955)
                                                                            {
                                                                                v957 = v953;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v956 = (v953 + v950.m_delta);
                                                                                v957 = v956;
                                                                            }

                                                                            state.Put(v901, v947, {v950.m_root, v957, false});
                                                                            [[maybe_unused]] const auto v958 = state.Magnitude(v901, v947);
                                                                            state.Push({v947, false, v958});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const bool v959 = (0 < v937.m_value.m_bin);
                                                                    bool v961;
                                                                    size_t v962;
                                                                    if (v959)
                                                                    {
                                                                        const size_t v960 = (static_cast<size_t>(v937.m_value.m_bin) - static_cast<size_t>(1));
                                                                        v961 = true;
                                                                        v962 = v960;
                                                                    }
                                                                    else
                                                                    {
                                                                        v961 = false;
                                                                        v962 = size_t{};
                                                                    }

                                                                    if (v961)
                                                                    {
                                                                        [[maybe_unused]] const auto v963 = state.Computed(v901, v962);
                                                                        const bool v964 = (v963 == true);
                                                                        if (v964)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v965 = state.Link(v901, v937.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v966 = state.AnalysisPhase(v901, v962);
                                                                            [[maybe_unused]] const auto v967 = state.AnalysisPhase(v901, v937.m_value.m_bin);
                                                                            const double v968 = (v966 - v967);
                                                                            const bool v969 = (v965.m_root == v937.m_value.m_bin);
                                                                            const bool v970 = (v969 == true);
                                                                            double v972;
                                                                            if (v970)
                                                                            {
                                                                                v972 = v968;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v971 = (v968 + v965.m_delta);
                                                                                v972 = v971;
                                                                            }

                                                                            state.Put(v901, v962, {v965.m_root, v972, false});
                                                                            [[maybe_unused]] const auto v973 = state.Magnitude(v901, v962);
                                                                            state.Push({v962, false, v973});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                                v974 = false;
                                                            }
                                                            else
                                                            {
                                                                v974 = true;
                                                            }

                                                            if (v974)
                                                            {
                                                                break;
                                                            }
                                                        }

                                                    }

                                                }
                                                else
                                                {
                                                    if (input.m_frame.m_stage == 11u)
                                                    {
                                                        const size_t v975 = input.m_frame.m_count;
                                                        struct loop_v976_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v976_Type loop_v976;
                                                        for (std::size_t v977 = 0; v977 < v975; ++v977)
                                                        {
                                                            [[maybe_unused]] const auto v978 = state.Drive(v977);
                                                            [[maybe_unused]] const auto v979 = state.GraphSize(v977);
                                                            struct loop_v980_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v980_Type loop_v980;
                                                            for (std::size_t v981 = 0; v981 < v979; ++v981)
                                                            {
                                                                [[maybe_unused]] const auto v982 = state.VisitAt(v977, v981);
                                                                const bool v983 = (v982.m_link.m_root == v982.m_bin);
                                                                const bool v984 = (v983 == true);
                                                                if (v984)
                                                                {
                                                                    [[maybe_unused]] const auto v985 = state.Phase(v977, input.m_oscillator, v982.m_bin);
                                                                    [[maybe_unused]] const auto v986 = state.AnalysisPhase(v977, v982.m_bin);
                                                                    [[maybe_unused]] const auto v987 = state.Gate(v977, v982.m_bin);
                                                                    bool v989;
                                                                    if (v987 == 0u)
                                                                    {
                                                                        v989 = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        bool v988;
                                                                        if (v987 == 1u)
                                                                        {
                                                                            v988 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v988 = false;
                                                                        }

                                                                        v989 = v988;
                                                                    }

                                                                    const bool v990 = (v989 == true);
                                                                    double v993;
                                                                    if (v990)
                                                                    {
                                                                        v993 = v986;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v991 = (v982.m_link.m_delta * v978);
                                                                        const double v992 = (v985 + v991);
                                                                        v993 = v992;
                                                                    }

                                                                    state.SetPhase(v977, input.m_oscillator, v982.m_bin, v993);
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v994 = state.Phase(v977, input.m_oscillator, v982.m_link.m_root);
                                                                    [[maybe_unused]] const auto v995 = state.Omega(v977, v982.m_link.m_root);
                                                                    state.SetOmega(v977, v982.m_bin, v995);
                                                                    const double v996 = (v994 + v982.m_link.m_delta);
                                                                    state.SetPhase(v977, input.m_oscillator, v982.m_bin, v996);
                                                                }

                                                            }

                                                        }

                                                    }
                                                    else
                                                    {
                                                        const size_t v997 = input.m_frame.m_count;
                                                        struct loop_v998_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v998_Type loop_v998;
                                                        for (std::size_t v999 = 0; v999 < v997; ++v999)
                                                        {
                                                            [[maybe_unused]] const auto v1000 = state.Drive(v999);
                                                            struct loop_v1001_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1001_Type loop_v1001;
                                                            for (std::size_t v1002 = 0; v1002 < 2047; ++v1002)
                                                            {
                                                                [[maybe_unused]] const auto v1003 = state.SynthesisMagnitude(v999, v1002);
                                                                [[maybe_unused]] const auto v1004 = state.Phase(v999, input.m_oscillator, v1002);
                                                                [[maybe_unused]] const auto v1005 = state.Coefficient(v999, v1002);
                                                                const double v1006 = (v1000 * v1003);
                                                                [[maybe_unused]] const auto v1007 = state.Polar(v1006, v1004);
                                                                const double v1008 = (v1005.m_real + v1007.m_real);
                                                                const double v1009 = (v1005.m_imag + v1007.m_imag);
                                                                state.SetCoefficient(v999, v1002, {v1008, v1009});
                                                            }

                                                        }

                                                    }

                                                }

                                            }

                                        }

                                    }

                                }

                            }

                        }

                    }

                }

            }

        }

    }

};
