#pragma once

// Generated from DSP.Resynthesis.FrameStorage.run32. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct ResynthesisFrame32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            unsigned m_stage;
            size_t m_count;
            size_t m_frameSize;
            size_t m_lane;
            size_t m_bin;
        } m_frame;

        std::array<float, 4> m_slewUp;
        size_t m_oscillator;
        bool m_schmitt;
        double m_fixedFloor;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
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
                const bool v13 = (0x800000p-24f <= v12);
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
                        const float v19 = static_cast<float>(v18);
                        const float v20 = (v19 / 0x800000p-11f);
                        const double v21 = static_cast<double>(v20);
                        const double v22 = static_cast<double>(v16.m_phase);
                        const double v23 = static_cast<double>(v17);
                        const double v24 = (v22 - v23);
                        const double v25 = (v21 * 0x10000000000000p-42);
                        const double v26 = (v24 - v25);
                        const double v27 = std::floor(v26);
                        const double v28 = (v26 - v27);
                        const bool v29 = (0x10000000000000p-53 < v28);
                        double v31;
                        if (v29)
                        {
                            const double v30 = (v28 - 1.0);
                            v31 = v30;
                        }
                        else
                        {
                            v31 = v28;
                        }

                        const double v32 = (v31 / 0x10000000000000p-42);
                        const double v33 = (v32 + v21);
                        state.SetCurrent(v11, v15, {v16.m_magnitude, v16.m_phase}, v33);
                        [[maybe_unused]] const auto v34 = state.SynthesisMagnitude(v11, v15);
                        const bool v35 = (v34 < v16.m_magnitude);
                        float v39;
                        if (v35)
                        {
                            const float v36 = (v16.m_magnitude - v34);
                            const float v37 = (v36 * 1.0f);
                            const float v38 = (v34 + v37);
                            v39 = v38;
                        }
                        else
                        {
                            v39 = v16.m_magnitude;
                        }

                        state.SetMagnitude(v11, v15, v39);
                    }

                }
                else
                {
                    [[maybe_unused]] const auto v40 = state.SlewCoefficient(v12);
                    struct loop_v41_Type
                    {
                    };

                    [[maybe_unused]] loop_v41_Type loop_v41;
                    for (std::size_t v42 = 0; v42 < 2047; ++v42)
                    {
                        [[maybe_unused]] const auto v43 = state.Measurement(v11, v42);
                        [[maybe_unused]] const auto v44 = state.PreviousPhase(v11, v42);
                        const size_t v45 = (static_cast<size_t>(v42) + static_cast<size_t>(1));
                        const float v46 = static_cast<float>(v45);
                        const float v47 = (v46 / 0x800000p-11f);
                        const double v48 = static_cast<double>(v47);
                        const double v49 = static_cast<double>(v43.m_phase);
                        const double v50 = static_cast<double>(v44);
                        const double v51 = (v49 - v50);
                        const double v52 = (v48 * 0x10000000000000p-42);
                        const double v53 = (v51 - v52);
                        const double v54 = std::floor(v53);
                        const double v55 = (v53 - v54);
                        const bool v56 = (0x10000000000000p-53 < v55);
                        double v58;
                        if (v56)
                        {
                            const double v57 = (v55 - 1.0);
                            v58 = v57;
                        }
                        else
                        {
                            v58 = v55;
                        }

                        const double v59 = (v58 / 0x10000000000000p-42);
                        const double v60 = (v59 + v48);
                        state.SetCurrent(v11, v42, {v43.m_magnitude, v43.m_phase}, v60);
                        [[maybe_unused]] const auto v61 = state.SynthesisMagnitude(v11, v42);
                        const bool v62 = (v61 < v43.m_magnitude);
                        float v66;
                        if (v62)
                        {
                            const float v63 = (v43.m_magnitude - v61);
                            const float v64 = (v63 * v40);
                            const float v65 = (v61 + v64);
                            v66 = v65;
                        }
                        else
                        {
                            v66 = v43.m_magnitude;
                        }

                        state.SetMagnitude(v11, v42, v66);
                    }

                }

            }

            const size_t v67 = input.m_frame.m_count;
            struct loop_v68_Type
            {
            };

            [[maybe_unused]] loop_v68_Type loop_v68;
            for (std::size_t v69 = 0; v69 < v67; ++v69)
            {
                state.ClearOrder(v69);
                [[maybe_unused]] float loop_v70;
                loop_v70 = 0.0f;
                for (std::size_t v71 = 0; v71 < 2047; ++v71)
                {
                    [[maybe_unused]] const auto v72 = state.Magnitude(v69, v71);
                    [[maybe_unused]] const auto v73 = state.PreviousMagnitude(v69, v71);
                    const bool v74 = (loop_v70 <= v72);
                    float v75;
                    if (v74)
                    {
                        v75 = v72;
                    }
                    else
                    {
                        v75 = loop_v70;
                    }

                    const bool v76 = (v75 <= v73);
                    float v79;
                    if (v76)
                    {
                        v79 = v73;
                    }
                    else
                    {
                        const bool v77 = (loop_v70 <= v72);
                        float v78;
                        if (v77)
                        {
                            v78 = v72;
                        }
                        else
                        {
                            v78 = loop_v70;
                        }

                        v79 = v78;
                    }

                    loop_v70 = v79;
                }

                const bool v80 = (input.m_schmitt == true);
                double v81;
                if (v80)
                {
                    v81 = 0x10763f01e8e5aep-64;
                }
                else
                {
                    v81 = input.m_fixedFloor;
                }

                const double v82 = static_cast<double>(loop_v70);
                const double v83 = (v82 * v81);
                const float v84 = static_cast<float>(v83);
                const double v85 = static_cast<double>(loop_v70);
                const double v86 = (v85 * 0x10624dd2f1a9fcp-62);
                const float v87 = static_cast<float>(v86);
                struct loop_v88_Type
                {
                };

                [[maybe_unused]] loop_v88_Type loop_v88;
                for (std::size_t v89 = 0; v89 < 2047; ++v89)
                {
                    [[maybe_unused]] const auto v90 = state.Magnitude(v69, v89);
                    [[maybe_unused]] const auto v91 = state.Gate(v69, v89);
                    const bool v92 = (input.m_schmitt == true);
                    unsigned v103;
                    if (v92)
                    {
                        const bool v93 = (v90 <= 0.0f);
                        unsigned v100;
                        if (v93)
                        {
                            v100 = 0u;
                        }
                        else
                        {
                            const bool v94 = (v90 < v84);
                            unsigned v99;
                            if (v94)
                            {
                                v99 = 0u;
                            }
                            else
                            {
                                unsigned v98;
                                if (v91 == 0u)
                                {
                                    const bool v95 = (v87 < v90);
                                    unsigned v96;
                                    if (v95)
                                    {
                                        v96 = 1u;
                                    }
                                    else
                                    {
                                        v96 = 0u;
                                    }

                                    v98 = v96;
                                }
                                else
                                {
                                    unsigned v97;
                                    if (v91 == 1u)
                                    {
                                        v97 = 2u;
                                    }
                                    else
                                    {
                                        v97 = 2u;
                                    }

                                    v98 = v97;
                                }

                                v99 = v98;
                            }

                            v100 = v99;
                        }

                        v103 = v100;
                    }
                    else
                    {
                        const bool v101 = (v90 < v84);
                        unsigned v102;
                        if (v101)
                        {
                            v102 = 0u;
                        }
                        else
                        {
                            v102 = 2u;
                        }

                        v103 = v102;
                    }

                    state.SetGate(v69, v89, v103);
                    if (v103 == 0u)
                    {
                        [[maybe_unused]] const auto v104 = state.NextPhase(v69);
                        const double v105 = static_cast<double>(v104);
                        state.Put(v69, v89, {v89, v105, true});
                    }
                    else
                    {
                        if (v103 == 1u)
                        {
                            [[maybe_unused]] const auto v106 = state.PreviousMagnitude(v69, v89);
                            state.Push({v89, true, v106});
                        }
                        else
                        {
                            [[maybe_unused]] const auto v107 = state.PreviousMagnitude(v69, v89);
                            state.Push({v89, true, v107});
                        }

                    }

                }

                struct loop_v108_Type
                {
                };

                [[maybe_unused]] loop_v108_Type loop_v108;
                for (std::size_t v109 = 0; v109 < 4094; ++v109)
                {
                    [[maybe_unused]] const auto v110 = state.Pop();
                    bool v149;
                    if (v110.m_present)
                    {
                        const bool v111 = (v110.m_value.m_previous == true);
                        if (v111)
                        {
                            [[maybe_unused]] const auto v112 = state.Computed(v69, v110.m_value.m_bin);
                            const bool v113 = (v112 == true);
                            if (v113)
                            {
                            }
                            else
                            {
                                [[maybe_unused]] const auto v114 = state.Omega(v69, v110.m_value.m_bin);
                                const double v115 = (v114 * 0x10000000000000p-42);
                                state.Put(v69, v110.m_value.m_bin, {v110.m_value.m_bin, v115, false});
                                [[maybe_unused]] const auto v116 = state.Magnitude(v69, v110.m_value.m_bin);
                                state.Push({v110.m_value.m_bin, false, v116});
                            }

                        }
                        else
                        {
                            const size_t v117 = (static_cast<size_t>(v110.m_value.m_bin) + static_cast<size_t>(1));
                            const bool v118 = (v117 < 2047);
                            bool v119;
                            size_t v120;
                            if (v118)
                            {
                                v119 = true;
                                v120 = v117;
                            }
                            else
                            {
                                v119 = false;
                                v120 = size_t{};
                            }

                            if (v119)
                            {
                                [[maybe_unused]] const auto v121 = state.Computed(v69, v120);
                                const bool v122 = (v121 == true);
                                if (v122)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v123 = state.Link(v69, v110.m_value.m_bin);
                                    [[maybe_unused]] const auto v124 = state.AnalysisPhase(v69, v120);
                                    [[maybe_unused]] const auto v125 = state.AnalysisPhase(v69, v110.m_value.m_bin);
                                    const float v126 = (v124 - v125);
                                    const double v127 = static_cast<double>(v126);
                                    const bool v128 = (v123.m_root == v110.m_value.m_bin);
                                    const bool v129 = (v128 == true);
                                    double v131;
                                    if (v129)
                                    {
                                        v131 = v127;
                                    }
                                    else
                                    {
                                        const double v130 = (v127 + v123.m_delta);
                                        v131 = v130;
                                    }

                                    state.Put(v69, v120, {v123.m_root, v131, false});
                                    [[maybe_unused]] const auto v132 = state.Magnitude(v69, v120);
                                    state.Push({v120, false, v132});
                                }

                            }
                            else
                            {
                            }

                            const bool v133 = (0 < v110.m_value.m_bin);
                            bool v135;
                            size_t v136;
                            if (v133)
                            {
                                const size_t v134 = (static_cast<size_t>(v110.m_value.m_bin) - static_cast<size_t>(1));
                                v135 = true;
                                v136 = v134;
                            }
                            else
                            {
                                v135 = false;
                                v136 = size_t{};
                            }

                            if (v135)
                            {
                                [[maybe_unused]] const auto v137 = state.Computed(v69, v136);
                                const bool v138 = (v137 == true);
                                if (v138)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v139 = state.Link(v69, v110.m_value.m_bin);
                                    [[maybe_unused]] const auto v140 = state.AnalysisPhase(v69, v136);
                                    [[maybe_unused]] const auto v141 = state.AnalysisPhase(v69, v110.m_value.m_bin);
                                    const float v142 = (v140 - v141);
                                    const double v143 = static_cast<double>(v142);
                                    const bool v144 = (v139.m_root == v110.m_value.m_bin);
                                    const bool v145 = (v144 == true);
                                    double v147;
                                    if (v145)
                                    {
                                        v147 = v143;
                                    }
                                    else
                                    {
                                        const double v146 = (v143 + v139.m_delta);
                                        v147 = v146;
                                    }

                                    state.Put(v69, v136, {v139.m_root, v147, false});
                                    [[maybe_unused]] const auto v148 = state.Magnitude(v69, v136);
                                    state.Push({v136, false, v148});
                                }

                            }
                            else
                            {
                            }

                        }

                        v149 = false;
                    }
                    else
                    {
                        v149 = true;
                    }

                    if (v149)
                    {
                        break;
                    }
                }

            }

            state.ClearOutput();
            const size_t v150 = input.m_frame.m_count;
            struct loop_v151_Type
            {
            };

            [[maybe_unused]] loop_v151_Type loop_v151;
            for (std::size_t v152 = 0; v152 < v150; ++v152)
            {
                [[maybe_unused]] const auto v153 = state.Controls(v152);
                struct loop_v154_Type
                {
                };

                [[maybe_unused]] loop_v154_Type loop_v154;
                for (std::size_t v155 = 0; v155 < 3; ++v155)
                {
                    [[maybe_unused]] const auto v156 = state.GraphSize(v152);
                    struct loop_v157_Type
                    {
                    };

                    [[maybe_unused]] loop_v157_Type loop_v157;
                    for (std::size_t v158 = 0; v158 < v156; ++v158)
                    {
                        [[maybe_unused]] const auto v159 = state.VisitAt(v152, v158);
                        const bool v160 = (v159.m_link.m_root == v159.m_bin);
                        const bool v161 = (v160 == true);
                        if (v161)
                        {
                            [[maybe_unused]] const auto v162 = state.Phase(v152, v155, v159.m_bin);
                            [[maybe_unused]] const auto v163 = state.AnalysisPhase(v152, v159.m_bin);
                            [[maybe_unused]] const auto v164 = state.Gate(v152, v159.m_bin);
                            bool v166;
                            if (v164 == 0u)
                            {
                                v166 = false;
                            }
                            else
                            {
                                bool v165;
                                if (v164 == 1u)
                                {
                                    v165 = true;
                                }
                                else
                                {
                                    v165 = false;
                                }

                                v166 = v165;
                            }

                            const bool v167 = (v166 == true);
                            double v177;
                            if (v167)
                            {
                                const double v168 = static_cast<double>(v163);
                                v177 = v168;
                            }
                            else
                            {
                                const bool v169 = (v155 == 0);
                                float v173;
                                if (v169)
                                {
                                    v173 = 1.0f;
                                }
                                else
                                {
                                    const bool v170 = (v155 == 1);
                                    float v172;
                                    if (v170)
                                    {
                                        v172 = v153.m_unisonDetune;
                                    }
                                    else
                                    {
                                        const float v171 = (1.0f / v153.m_unisonDetune);
                                        v172 = v171;
                                    }

                                    v173 = v172;
                                }

                                const double v174 = static_cast<double>(v173);
                                const double v175 = (v159.m_link.m_delta * v174);
                                const double v176 = (v162 + v175);
                                v177 = v176;
                            }

                            state.SetPhase(v152, v155, v159.m_bin, v177);
                        }
                        else
                        {
                            [[maybe_unused]] const auto v178 = state.Phase(v152, v155, v159.m_link.m_root);
                            [[maybe_unused]] const auto v179 = state.Omega(v152, v159.m_link.m_root);
                            state.SetOmega(v152, v159.m_bin, v179);
                            const double v180 = (v178 + v159.m_link.m_delta);
                            state.SetPhase(v152, v155, v159.m_bin, v180);
                        }

                    }

                }

                const float v181 = (v153.m_fade * v153.m_fade);
                const float v182 = (v181 * v153.m_fade);
                const float v183 = (v182 * v153.m_fade);
                struct loop_v184_Type
                {
                };

                [[maybe_unused]] loop_v184_Type loop_v184;
                for (std::size_t v185 = 0; v185 < 3; ++v185)
                {
                    const bool v186 = (v185 == 0);
                    float v194;
                    if (v186)
                    {
                        const float v187 = (0x800000p-22f * v153.m_unisonGain);
                        const float v188 = (v187 * v153.m_unisonGain);
                        const float v189 = (v188 / 0xc00000p-22f);
                        const float v190 = (1.0f - v189);
                        const float v191 = std::sqrt(v190);
                        v194 = v191;
                    }
                    else
                    {
                        const float v192 = std::sqrt(0xc00000p-22f);
                        const float v193 = (v153.m_unisonGain / v192);
                        v194 = v193;
                    }

                    struct loop_v195_Type
                    {
                    };

                    [[maybe_unused]] loop_v195_Type loop_v195;
                    for (std::size_t v196 = 0; v196 < 2047; ++v196)
                    {
                        [[maybe_unused]] const auto v197 = state.SynthesisMagnitude(v152, v196);
                        [[maybe_unused]] const auto v198 = state.Phase(v152, v185, v196);
                        [[maybe_unused]] const auto v199 = state.Coefficient(v152, v196);
                        const float v200 = (1.0f - v183);
                        const bool v201 = (0.0f <= v200);
                        float v203;
                        if (v201)
                        {
                            const float v202 = (1.0f - v183);
                            v203 = v202;
                        }
                        else
                        {
                            v203 = 0.0f;
                        }

                        const float v204 = (v203 * v194);
                        const float v205 = (v204 * v197);
                        [[maybe_unused]] const auto v206 = state.Polar(v205, v198);
                        const float v207 = (v199.m_real + v206.m_real);
                        const float v208 = (v199.m_imag + v206.m_imag);
                        state.SetCoefficient(v152, v196, {v207, v208});
                    }

                    const bool v209 = (v153.m_shift.m_numerator == static_cast<std::int64_t>(1LL));
                    if (v209)
                    {
                        const bool v210 = (v153.m_shift.m_denominator == static_cast<std::int64_t>(1LL));
                        if (v210)
                        {
                            struct loop_v211_Type
                            {
                            };

                            [[maybe_unused]] loop_v211_Type loop_v211;
                            for (std::size_t v212 = 0; v212 < 2047; ++v212)
                            {
                                [[maybe_unused]] const auto v213 = state.SynthesisMagnitude(v152, v212);
                                [[maybe_unused]] const auto v214 = state.Phase(v152, v185, v212);
                                [[maybe_unused]] const auto v215 = state.Coefficient(v152, v212);
                                const bool v216 = (0.0f <= v183);
                                float v217;
                                if (v216)
                                {
                                    v217 = v183;
                                }
                                else
                                {
                                    v217 = 0.0f;
                                }

                                const float v218 = (v217 * v194);
                                const float v219 = (v218 * v213);
                                [[maybe_unused]] const auto v220 = state.Polar(v219, v214);
                                const float v221 = (v215.m_real + v220.m_real);
                                const float v222 = (v215.m_imag + v220.m_imag);
                                state.SetCoefficient(v152, v212, {v221, v222});
                            }

                        }
                        else
                        {
                            [[maybe_unused]] const auto v223 = state.Ratio({v153.m_shift.m_numerator, v153.m_shift.m_denominator});
                            [[maybe_unused]] const auto v224 = state.GraphSize(v152);
                            struct loop_v225_Type
                            {
                            };

                            [[maybe_unused]] loop_v225_Type loop_v225;
                            for (std::size_t v226 = 0; v226 < v224; ++v226)
                            {
                                [[maybe_unused]] const auto v227 = state.VisitAt(v152, v226);
                                const bool v228 = (v227.m_link.m_small == true);
                                if (v228)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v229 = state.Omega(v152, v227.m_link.m_root);
                                    const double v230 = (v229 * v223);
                                    const double v231 = (v230 * 0x10000000000000p-40);
                                    [[maybe_unused]] const auto v232 = state.Round(v231);
                                    const bool v233 = (static_cast<std::int64_t>(1LL) <= v232);
                                    std::int64_t v234;
                                    if (v233)
                                    {
                                        v234 = v232;
                                    }
                                    else
                                    {
                                        v234 = static_cast<std::int64_t>(1LL);
                                    }

                                    const bool v235 = (v234 <= static_cast<std::int64_t>(4095LL));
                                    std::int64_t v238;
                                    if (v235)
                                    {
                                        const bool v236 = (static_cast<std::int64_t>(1LL) <= v232);
                                        std::int64_t v237;
                                        if (v236)
                                        {
                                            v237 = v232;
                                        }
                                        else
                                        {
                                            v237 = static_cast<std::int64_t>(1LL);
                                        }

                                        v238 = v237;
                                    }
                                    else
                                    {
                                        v238 = static_cast<std::int64_t>(4095LL);
                                    }

                                    [[maybe_unused]] const auto v239 = state.Phase(v152, v185, v227.m_link.m_root);
                                    const double v240 = (v239 * v223);
                                    const bool v241 = (v227.m_link.m_root == v227.m_bin);
                                    const bool v242 = (v241 == true);
                                    std::int64_t v249;
                                    if (v242)
                                    {
                                        v249 = v238;
                                    }
                                    else
                                    {
                                        const size_t v243 = (static_cast<size_t>(v227.m_link.m_root) + static_cast<size_t>(1));
                                        const std::int64_t v244 = static_cast<std::int64_t>(v243);
                                        const size_t v245 = (static_cast<size_t>(v227.m_bin) + static_cast<size_t>(1));
                                        const std::int64_t v246 = static_cast<std::int64_t>(v245);
                                        const std::int64_t v247 = (static_cast<std::int64_t>(v238) - static_cast<std::int64_t>(v244));
                                        const std::int64_t v248 = (static_cast<std::int64_t>(v247) + static_cast<std::int64_t>(v246));
                                        v249 = v248;
                                    }

                                    const bool v250 = (v227.m_link.m_root == v227.m_bin);
                                    const bool v251 = (v250 == true);
                                    double v253;
                                    if (v251)
                                    {
                                        v253 = v240;
                                    }
                                    else
                                    {
                                        const double v252 = (v240 + v227.m_link.m_delta);
                                        v253 = v252;
                                    }

                                    const bool v254 = (static_cast<std::int64_t>(0LL) < v249);
                                    bool v255;
                                    if (v254)
                                    {
                                        v255 = true;
                                    }
                                    else
                                    {
                                        v255 = false;
                                    }

                                    bool v275;
                                    size_t v276;
                                    if (v255)
                                    {
                                        const bool v256 = (v249 < static_cast<std::int64_t>(2048LL));
                                        bool v257;
                                        if (v256)
                                        {
                                            v257 = true;
                                        }
                                        else
                                        {
                                            v257 = false;
                                        }

                                        bool v273;
                                        size_t v274;
                                        if (v257)
                                        {
                                            const size_t v258 = static_cast<size_t>(v249);
                                            const size_t v259 = (static_cast<size_t>(v258) - static_cast<size_t>(1));
                                            const size_t v260 = (static_cast<size_t>(v259) + static_cast<size_t>(1));
                                            const float v261 = static_cast<float>(v260);
                                            const float v262 = (v261 / 0x800000p-11f);
                                            const double v263 = static_cast<double>(v262);
                                            const double v264 = (v230 - v263);
                                            const double v265 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                            const bool v266 = (v265 < v264);
                                            bool v271;
                                            size_t v272;
                                            if (v266)
                                            {
                                                v271 = false;
                                                v272 = size_t{};
                                            }
                                            else
                                            {
                                                const double v267 = (-v264);
                                                const bool v268 = (v265 < v267);
                                                bool v269;
                                                size_t v270;
                                                if (v268)
                                                {
                                                    v269 = false;
                                                    v270 = size_t{};
                                                }
                                                else
                                                {
                                                    v269 = true;
                                                    v270 = v259;
                                                }

                                                v271 = v269;
                                                v272 = v270;
                                            }

                                            v273 = v271;
                                            v274 = v272;
                                        }
                                        else
                                        {
                                            v273 = false;
                                            v274 = size_t{};
                                        }

                                        v275 = v273;
                                        v276 = v274;
                                    }
                                    else
                                    {
                                        v275 = false;
                                        v276 = size_t{};
                                    }

                                    if (v275)
                                    {
                                        [[maybe_unused]] const auto v277 = state.SynthesisMagnitude(v152, v227.m_bin);
                                        [[maybe_unused]] const auto v278 = state.Coefficient(v152, v276);
                                        const bool v279 = (0.0f <= v183);
                                        float v280;
                                        if (v279)
                                        {
                                            v280 = v183;
                                        }
                                        else
                                        {
                                            v280 = 0.0f;
                                        }

                                        const float v281 = (v280 * v194);
                                        const float v282 = (v281 * v277);
                                        [[maybe_unused]] const auto v283 = state.Polar(v282, v253);
                                        const float v284 = (v278.m_real + v283.m_real);
                                        const float v285 = (v278.m_imag + v283.m_imag);
                                        state.SetCoefficient(v152, v276, {v284, v285});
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
                        [[maybe_unused]] const auto v286 = state.Ratio({v153.m_shift.m_numerator, v153.m_shift.m_denominator});
                        [[maybe_unused]] const auto v287 = state.GraphSize(v152);
                        struct loop_v288_Type
                        {
                        };

                        [[maybe_unused]] loop_v288_Type loop_v288;
                        for (std::size_t v289 = 0; v289 < v287; ++v289)
                        {
                            [[maybe_unused]] const auto v290 = state.VisitAt(v152, v289);
                            const bool v291 = (v290.m_link.m_small == true);
                            if (v291)
                            {
                            }
                            else
                            {
                                [[maybe_unused]] const auto v292 = state.Omega(v152, v290.m_link.m_root);
                                const double v293 = (v292 * v286);
                                const double v294 = (v293 * 0x10000000000000p-40);
                                [[maybe_unused]] const auto v295 = state.Round(v294);
                                const bool v296 = (static_cast<std::int64_t>(1LL) <= v295);
                                std::int64_t v297;
                                if (v296)
                                {
                                    v297 = v295;
                                }
                                else
                                {
                                    v297 = static_cast<std::int64_t>(1LL);
                                }

                                const bool v298 = (v297 <= static_cast<std::int64_t>(4095LL));
                                std::int64_t v301;
                                if (v298)
                                {
                                    const bool v299 = (static_cast<std::int64_t>(1LL) <= v295);
                                    std::int64_t v300;
                                    if (v299)
                                    {
                                        v300 = v295;
                                    }
                                    else
                                    {
                                        v300 = static_cast<std::int64_t>(1LL);
                                    }

                                    v301 = v300;
                                }
                                else
                                {
                                    v301 = static_cast<std::int64_t>(4095LL);
                                }

                                [[maybe_unused]] const auto v302 = state.Phase(v152, v185, v290.m_link.m_root);
                                const double v303 = (v302 * v286);
                                const bool v304 = (v290.m_link.m_root == v290.m_bin);
                                const bool v305 = (v304 == true);
                                std::int64_t v312;
                                if (v305)
                                {
                                    v312 = v301;
                                }
                                else
                                {
                                    const size_t v306 = (static_cast<size_t>(v290.m_link.m_root) + static_cast<size_t>(1));
                                    const std::int64_t v307 = static_cast<std::int64_t>(v306);
                                    const size_t v308 = (static_cast<size_t>(v290.m_bin) + static_cast<size_t>(1));
                                    const std::int64_t v309 = static_cast<std::int64_t>(v308);
                                    const std::int64_t v310 = (static_cast<std::int64_t>(v301) - static_cast<std::int64_t>(v307));
                                    const std::int64_t v311 = (static_cast<std::int64_t>(v310) + static_cast<std::int64_t>(v309));
                                    v312 = v311;
                                }

                                const bool v313 = (v290.m_link.m_root == v290.m_bin);
                                const bool v314 = (v313 == true);
                                double v316;
                                if (v314)
                                {
                                    v316 = v303;
                                }
                                else
                                {
                                    const double v315 = (v303 + v290.m_link.m_delta);
                                    v316 = v315;
                                }

                                const bool v317 = (static_cast<std::int64_t>(0LL) < v312);
                                bool v318;
                                if (v317)
                                {
                                    v318 = true;
                                }
                                else
                                {
                                    v318 = false;
                                }

                                bool v338;
                                size_t v339;
                                if (v318)
                                {
                                    const bool v319 = (v312 < static_cast<std::int64_t>(2048LL));
                                    bool v320;
                                    if (v319)
                                    {
                                        v320 = true;
                                    }
                                    else
                                    {
                                        v320 = false;
                                    }

                                    bool v336;
                                    size_t v337;
                                    if (v320)
                                    {
                                        const size_t v321 = static_cast<size_t>(v312);
                                        const size_t v322 = (static_cast<size_t>(v321) - static_cast<size_t>(1));
                                        const size_t v323 = (static_cast<size_t>(v322) + static_cast<size_t>(1));
                                        const float v324 = static_cast<float>(v323);
                                        const float v325 = (v324 / 0x800000p-11f);
                                        const double v326 = static_cast<double>(v325);
                                        const double v327 = (v293 - v326);
                                        const double v328 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                        const bool v329 = (v328 < v327);
                                        bool v334;
                                        size_t v335;
                                        if (v329)
                                        {
                                            v334 = false;
                                            v335 = size_t{};
                                        }
                                        else
                                        {
                                            const double v330 = (-v327);
                                            const bool v331 = (v328 < v330);
                                            bool v332;
                                            size_t v333;
                                            if (v331)
                                            {
                                                v332 = false;
                                                v333 = size_t{};
                                            }
                                            else
                                            {
                                                v332 = true;
                                                v333 = v322;
                                            }

                                            v334 = v332;
                                            v335 = v333;
                                        }

                                        v336 = v334;
                                        v337 = v335;
                                    }
                                    else
                                    {
                                        v336 = false;
                                        v337 = size_t{};
                                    }

                                    v338 = v336;
                                    v339 = v337;
                                }
                                else
                                {
                                    v338 = false;
                                    v339 = size_t{};
                                }

                                if (v338)
                                {
                                    [[maybe_unused]] const auto v340 = state.SynthesisMagnitude(v152, v290.m_bin);
                                    [[maybe_unused]] const auto v341 = state.Coefficient(v152, v339);
                                    const bool v342 = (0.0f <= v183);
                                    float v343;
                                    if (v342)
                                    {
                                        v343 = v183;
                                    }
                                    else
                                    {
                                        v343 = 0.0f;
                                    }

                                    const float v344 = (v343 * v194);
                                    const float v345 = (v344 * v340);
                                    [[maybe_unused]] const auto v346 = state.Polar(v345, v316);
                                    const float v347 = (v341.m_real + v346.m_real);
                                    const float v348 = (v341.m_imag + v346.m_imag);
                                    state.SetCoefficient(v152, v339, {v347, v348});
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
            const size_t v349 = input.m_frame.m_frameSize;
            struct loop_v350_Type
            {
            };

            [[maybe_unused]] loop_v350_Type loop_v350;
            for (std::size_t v351 = 0; v351 < v349; ++v351)
            {
                [[maybe_unused]] const auto v352 = state.Window(v351);
                const size_t v353 = input.m_frame.m_count;
                struct loop_v354_Type
                {
                };

                [[maybe_unused]] loop_v354_Type loop_v354;
                for (std::size_t v355 = 0; v355 < v353; ++v355)
                {
                    [[maybe_unused]] const auto v356 = state.GetSample(v355, v351);
                    const float v357 = (v356 * v352);
                    state.PutSample(v355, v351, v357);
                }

            }

        }
        else
        {
            if (input.m_frame.m_stage == 1u)
            {
                state.FFT(false);
                const size_t v358 = input.m_frame.m_count;
                struct loop_v359_Type
                {
                };

                [[maybe_unused]] loop_v359_Type loop_v359;
                for (std::size_t v360 = 0; v360 < v358; ++v360)
                {
                    [[maybe_unused]] const auto v361 = state.SlewCutoff(v360);
                    const bool v362 = (0x800000p-24f <= v361);
                    if (v362)
                    {
                        struct loop_v363_Type
                        {
                        };

                        [[maybe_unused]] loop_v363_Type loop_v363;
                        for (std::size_t v364 = 0; v364 < 2047; ++v364)
                        {
                            [[maybe_unused]] const auto v365 = state.Measurement(v360, v364);
                            [[maybe_unused]] const auto v366 = state.PreviousPhase(v360, v364);
                            const size_t v367 = (static_cast<size_t>(v364) + static_cast<size_t>(1));
                            const float v368 = static_cast<float>(v367);
                            const float v369 = (v368 / 0x800000p-11f);
                            const double v370 = static_cast<double>(v369);
                            const double v371 = static_cast<double>(v365.m_phase);
                            const double v372 = static_cast<double>(v366);
                            const double v373 = (v371 - v372);
                            const double v374 = (v370 * 0x10000000000000p-42);
                            const double v375 = (v373 - v374);
                            const double v376 = std::floor(v375);
                            const double v377 = (v375 - v376);
                            const bool v378 = (0x10000000000000p-53 < v377);
                            double v380;
                            if (v378)
                            {
                                const double v379 = (v377 - 1.0);
                                v380 = v379;
                            }
                            else
                            {
                                v380 = v377;
                            }

                            const double v381 = (v380 / 0x10000000000000p-42);
                            const double v382 = (v381 + v370);
                            state.SetCurrent(v360, v364, {v365.m_magnitude, v365.m_phase}, v382);
                            [[maybe_unused]] const auto v383 = state.SynthesisMagnitude(v360, v364);
                            const bool v384 = (v383 < v365.m_magnitude);
                            float v388;
                            if (v384)
                            {
                                const float v385 = (v365.m_magnitude - v383);
                                const float v386 = (v385 * 1.0f);
                                const float v387 = (v383 + v386);
                                v388 = v387;
                            }
                            else
                            {
                                v388 = v365.m_magnitude;
                            }

                            state.SetMagnitude(v360, v364, v388);
                        }

                    }
                    else
                    {
                        [[maybe_unused]] const auto v389 = state.SlewCoefficient(v361);
                        struct loop_v390_Type
                        {
                        };

                        [[maybe_unused]] loop_v390_Type loop_v390;
                        for (std::size_t v391 = 0; v391 < 2047; ++v391)
                        {
                            [[maybe_unused]] const auto v392 = state.Measurement(v360, v391);
                            [[maybe_unused]] const auto v393 = state.PreviousPhase(v360, v391);
                            const size_t v394 = (static_cast<size_t>(v391) + static_cast<size_t>(1));
                            const float v395 = static_cast<float>(v394);
                            const float v396 = (v395 / 0x800000p-11f);
                            const double v397 = static_cast<double>(v396);
                            const double v398 = static_cast<double>(v392.m_phase);
                            const double v399 = static_cast<double>(v393);
                            const double v400 = (v398 - v399);
                            const double v401 = (v397 * 0x10000000000000p-42);
                            const double v402 = (v400 - v401);
                            const double v403 = std::floor(v402);
                            const double v404 = (v402 - v403);
                            const bool v405 = (0x10000000000000p-53 < v404);
                            double v407;
                            if (v405)
                            {
                                const double v406 = (v404 - 1.0);
                                v407 = v406;
                            }
                            else
                            {
                                v407 = v404;
                            }

                            const double v408 = (v407 / 0x10000000000000p-42);
                            const double v409 = (v408 + v397);
                            state.SetCurrent(v360, v391, {v392.m_magnitude, v392.m_phase}, v409);
                            [[maybe_unused]] const auto v410 = state.SynthesisMagnitude(v360, v391);
                            const bool v411 = (v410 < v392.m_magnitude);
                            float v415;
                            if (v411)
                            {
                                const float v412 = (v392.m_magnitude - v410);
                                const float v413 = (v412 * v389);
                                const float v414 = (v410 + v413);
                                v415 = v414;
                            }
                            else
                            {
                                v415 = v392.m_magnitude;
                            }

                            state.SetMagnitude(v360, v391, v415);
                        }

                    }

                }

                const size_t v416 = input.m_frame.m_count;
                struct loop_v417_Type
                {
                };

                [[maybe_unused]] loop_v417_Type loop_v417;
                for (std::size_t v418 = 0; v418 < v416; ++v418)
                {
                    state.ClearOrder(v418);
                    [[maybe_unused]] float loop_v419;
                    loop_v419 = 0.0f;
                    for (std::size_t v420 = 0; v420 < 2047; ++v420)
                    {
                        [[maybe_unused]] const auto v421 = state.Magnitude(v418, v420);
                        [[maybe_unused]] const auto v422 = state.PreviousMagnitude(v418, v420);
                        const bool v423 = (loop_v419 <= v421);
                        float v424;
                        if (v423)
                        {
                            v424 = v421;
                        }
                        else
                        {
                            v424 = loop_v419;
                        }

                        const bool v425 = (v424 <= v422);
                        float v428;
                        if (v425)
                        {
                            v428 = v422;
                        }
                        else
                        {
                            const bool v426 = (loop_v419 <= v421);
                            float v427;
                            if (v426)
                            {
                                v427 = v421;
                            }
                            else
                            {
                                v427 = loop_v419;
                            }

                            v428 = v427;
                        }

                        loop_v419 = v428;
                    }

                    const bool v429 = (input.m_schmitt == true);
                    double v430;
                    if (v429)
                    {
                        v430 = 0x10763f01e8e5aep-64;
                    }
                    else
                    {
                        v430 = input.m_fixedFloor;
                    }

                    const double v431 = static_cast<double>(loop_v419);
                    const double v432 = (v431 * v430);
                    const float v433 = static_cast<float>(v432);
                    const double v434 = static_cast<double>(loop_v419);
                    const double v435 = (v434 * 0x10624dd2f1a9fcp-62);
                    const float v436 = static_cast<float>(v435);
                    struct loop_v437_Type
                    {
                    };

                    [[maybe_unused]] loop_v437_Type loop_v437;
                    for (std::size_t v438 = 0; v438 < 2047; ++v438)
                    {
                        [[maybe_unused]] const auto v439 = state.Magnitude(v418, v438);
                        [[maybe_unused]] const auto v440 = state.Gate(v418, v438);
                        const bool v441 = (input.m_schmitt == true);
                        unsigned v452;
                        if (v441)
                        {
                            const bool v442 = (v439 <= 0.0f);
                            unsigned v449;
                            if (v442)
                            {
                                v449 = 0u;
                            }
                            else
                            {
                                const bool v443 = (v439 < v433);
                                unsigned v448;
                                if (v443)
                                {
                                    v448 = 0u;
                                }
                                else
                                {
                                    unsigned v447;
                                    if (v440 == 0u)
                                    {
                                        const bool v444 = (v436 < v439);
                                        unsigned v445;
                                        if (v444)
                                        {
                                            v445 = 1u;
                                        }
                                        else
                                        {
                                            v445 = 0u;
                                        }

                                        v447 = v445;
                                    }
                                    else
                                    {
                                        unsigned v446;
                                        if (v440 == 1u)
                                        {
                                            v446 = 2u;
                                        }
                                        else
                                        {
                                            v446 = 2u;
                                        }

                                        v447 = v446;
                                    }

                                    v448 = v447;
                                }

                                v449 = v448;
                            }

                            v452 = v449;
                        }
                        else
                        {
                            const bool v450 = (v439 < v433);
                            unsigned v451;
                            if (v450)
                            {
                                v451 = 0u;
                            }
                            else
                            {
                                v451 = 2u;
                            }

                            v452 = v451;
                        }

                        state.SetGate(v418, v438, v452);
                        if (v452 == 0u)
                        {
                            [[maybe_unused]] const auto v453 = state.NextPhase(v418);
                            const double v454 = static_cast<double>(v453);
                            state.Put(v418, v438, {v438, v454, true});
                        }
                        else
                        {
                            if (v452 == 1u)
                            {
                                [[maybe_unused]] const auto v455 = state.PreviousMagnitude(v418, v438);
                                state.Push({v438, true, v455});
                            }
                            else
                            {
                                [[maybe_unused]] const auto v456 = state.PreviousMagnitude(v418, v438);
                                state.Push({v438, true, v456});
                            }

                        }

                    }

                    struct loop_v457_Type
                    {
                    };

                    [[maybe_unused]] loop_v457_Type loop_v457;
                    for (std::size_t v458 = 0; v458 < 4094; ++v458)
                    {
                        [[maybe_unused]] const auto v459 = state.Pop();
                        bool v498;
                        if (v459.m_present)
                        {
                            const bool v460 = (v459.m_value.m_previous == true);
                            if (v460)
                            {
                                [[maybe_unused]] const auto v461 = state.Computed(v418, v459.m_value.m_bin);
                                const bool v462 = (v461 == true);
                                if (v462)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v463 = state.Omega(v418, v459.m_value.m_bin);
                                    const double v464 = (v463 * 0x10000000000000p-42);
                                    state.Put(v418, v459.m_value.m_bin, {v459.m_value.m_bin, v464, false});
                                    [[maybe_unused]] const auto v465 = state.Magnitude(v418, v459.m_value.m_bin);
                                    state.Push({v459.m_value.m_bin, false, v465});
                                }

                            }
                            else
                            {
                                const size_t v466 = (static_cast<size_t>(v459.m_value.m_bin) + static_cast<size_t>(1));
                                const bool v467 = (v466 < 2047);
                                bool v468;
                                size_t v469;
                                if (v467)
                                {
                                    v468 = true;
                                    v469 = v466;
                                }
                                else
                                {
                                    v468 = false;
                                    v469 = size_t{};
                                }

                                if (v468)
                                {
                                    [[maybe_unused]] const auto v470 = state.Computed(v418, v469);
                                    const bool v471 = (v470 == true);
                                    if (v471)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v472 = state.Link(v418, v459.m_value.m_bin);
                                        [[maybe_unused]] const auto v473 = state.AnalysisPhase(v418, v469);
                                        [[maybe_unused]] const auto v474 = state.AnalysisPhase(v418, v459.m_value.m_bin);
                                        const float v475 = (v473 - v474);
                                        const double v476 = static_cast<double>(v475);
                                        const bool v477 = (v472.m_root == v459.m_value.m_bin);
                                        const bool v478 = (v477 == true);
                                        double v480;
                                        if (v478)
                                        {
                                            v480 = v476;
                                        }
                                        else
                                        {
                                            const double v479 = (v476 + v472.m_delta);
                                            v480 = v479;
                                        }

                                        state.Put(v418, v469, {v472.m_root, v480, false});
                                        [[maybe_unused]] const auto v481 = state.Magnitude(v418, v469);
                                        state.Push({v469, false, v481});
                                    }

                                }
                                else
                                {
                                }

                                const bool v482 = (0 < v459.m_value.m_bin);
                                bool v484;
                                size_t v485;
                                if (v482)
                                {
                                    const size_t v483 = (static_cast<size_t>(v459.m_value.m_bin) - static_cast<size_t>(1));
                                    v484 = true;
                                    v485 = v483;
                                }
                                else
                                {
                                    v484 = false;
                                    v485 = size_t{};
                                }

                                if (v484)
                                {
                                    [[maybe_unused]] const auto v486 = state.Computed(v418, v485);
                                    const bool v487 = (v486 == true);
                                    if (v487)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v488 = state.Link(v418, v459.m_value.m_bin);
                                        [[maybe_unused]] const auto v489 = state.AnalysisPhase(v418, v485);
                                        [[maybe_unused]] const auto v490 = state.AnalysisPhase(v418, v459.m_value.m_bin);
                                        const float v491 = (v489 - v490);
                                        const double v492 = static_cast<double>(v491);
                                        const bool v493 = (v488.m_root == v459.m_value.m_bin);
                                        const bool v494 = (v493 == true);
                                        double v496;
                                        if (v494)
                                        {
                                            v496 = v492;
                                        }
                                        else
                                        {
                                            const double v495 = (v492 + v488.m_delta);
                                            v496 = v495;
                                        }

                                        state.Put(v418, v485, {v488.m_root, v496, false});
                                        [[maybe_unused]] const auto v497 = state.Magnitude(v418, v485);
                                        state.Push({v485, false, v497});
                                    }

                                }
                                else
                                {
                                }

                            }

                            v498 = false;
                        }
                        else
                        {
                            v498 = true;
                        }

                        if (v498)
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
                    const size_t v499 = input.m_frame.m_count;
                    struct loop_v500_Type
                    {
                    };

                    [[maybe_unused]] loop_v500_Type loop_v500;
                    for (std::size_t v501 = 0; v501 < v499; ++v501)
                    {
                        struct loop_v502_Type
                        {
                        };

                        [[maybe_unused]] loop_v502_Type loop_v502;
                        for (std::size_t v503 = 0; v503 < 2047; ++v503)
                        {
                            [[maybe_unused]] const auto v504 = state.Measurement(v501, v503);
                            state.SetPrevious(v501, v503, {v504.m_magnitude, v504.m_phase});
                        }

                    }

                }
                else
                {
                    if (input.m_frame.m_stage == 3u)
                    {
                        const size_t v505 = input.m_frame.m_count;
                        struct loop_v506_Type
                        {
                        };

                        [[maybe_unused]] loop_v506_Type loop_v506;
                        for (std::size_t v507 = 0; v507 < v505; ++v507)
                        {
                            struct loop_v508_Type
                            {
                            };

                            [[maybe_unused]] loop_v508_Type loop_v508;
                            for (std::size_t v509 = 0; v509 < 2047; ++v509)
                            {
                                [[maybe_unused]] const auto v510 = state.Measurement(v507, v509);
                                state.SetPrevious(v507, v509, {v510.m_magnitude, v510.m_phase});
                            }

                        }

                    }
                    else
                    {
                        if (input.m_frame.m_stage == 4u)
                        {
                            const size_t v511 = input.m_frame.m_count;
                            struct loop_v512_Type
                            {
                            };

                            [[maybe_unused]] loop_v512_Type loop_v512;
                            for (std::size_t v513 = 0; v513 < v511; ++v513)
                            {
                                [[maybe_unused]] const auto v514 = state.SlewCutoff(v513);
                                const bool v515 = (0x800000p-24f <= v514);
                                if (v515)
                                {
                                    struct loop_v516_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v516_Type loop_v516;
                                    for (std::size_t v517 = 0; v517 < 2047; ++v517)
                                    {
                                        [[maybe_unused]] const auto v518 = state.Measurement(v513, v517);
                                        [[maybe_unused]] const auto v519 = state.PreviousPhase(v513, v517);
                                        const size_t v520 = (static_cast<size_t>(v517) + static_cast<size_t>(1));
                                        const float v521 = static_cast<float>(v520);
                                        const float v522 = (v521 / 0x800000p-11f);
                                        const double v523 = static_cast<double>(v522);
                                        const double v524 = static_cast<double>(v518.m_phase);
                                        const double v525 = static_cast<double>(v519);
                                        const double v526 = (v524 - v525);
                                        const double v527 = (v523 * 0x10000000000000p-42);
                                        const double v528 = (v526 - v527);
                                        const double v529 = std::floor(v528);
                                        const double v530 = (v528 - v529);
                                        const bool v531 = (0x10000000000000p-53 < v530);
                                        double v533;
                                        if (v531)
                                        {
                                            const double v532 = (v530 - 1.0);
                                            v533 = v532;
                                        }
                                        else
                                        {
                                            v533 = v530;
                                        }

                                        const double v534 = (v533 / 0x10000000000000p-42);
                                        const double v535 = (v534 + v523);
                                        state.SetCurrent(v513, v517, {v518.m_magnitude, v518.m_phase}, v535);
                                        [[maybe_unused]] const auto v536 = state.SynthesisMagnitude(v513, v517);
                                        const bool v537 = (v536 < v518.m_magnitude);
                                        float v541;
                                        if (v537)
                                        {
                                            const float v538 = (v518.m_magnitude - v536);
                                            const float v539 = (v538 * 1.0f);
                                            const float v540 = (v536 + v539);
                                            v541 = v540;
                                        }
                                        else
                                        {
                                            v541 = v518.m_magnitude;
                                        }

                                        state.SetMagnitude(v513, v517, v541);
                                    }

                                }
                                else
                                {
                                    [[maybe_unused]] const auto v542 = state.SlewCoefficient(v514);
                                    struct loop_v543_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v543_Type loop_v543;
                                    for (std::size_t v544 = 0; v544 < 2047; ++v544)
                                    {
                                        [[maybe_unused]] const auto v545 = state.Measurement(v513, v544);
                                        [[maybe_unused]] const auto v546 = state.PreviousPhase(v513, v544);
                                        const size_t v547 = (static_cast<size_t>(v544) + static_cast<size_t>(1));
                                        const float v548 = static_cast<float>(v547);
                                        const float v549 = (v548 / 0x800000p-11f);
                                        const double v550 = static_cast<double>(v549);
                                        const double v551 = static_cast<double>(v545.m_phase);
                                        const double v552 = static_cast<double>(v546);
                                        const double v553 = (v551 - v552);
                                        const double v554 = (v550 * 0x10000000000000p-42);
                                        const double v555 = (v553 - v554);
                                        const double v556 = std::floor(v555);
                                        const double v557 = (v555 - v556);
                                        const bool v558 = (0x10000000000000p-53 < v557);
                                        double v560;
                                        if (v558)
                                        {
                                            const double v559 = (v557 - 1.0);
                                            v560 = v559;
                                        }
                                        else
                                        {
                                            v560 = v557;
                                        }

                                        const double v561 = (v560 / 0x10000000000000p-42);
                                        const double v562 = (v561 + v550);
                                        state.SetCurrent(v513, v544, {v545.m_magnitude, v545.m_phase}, v562);
                                        [[maybe_unused]] const auto v563 = state.SynthesisMagnitude(v513, v544);
                                        const bool v564 = (v563 < v545.m_magnitude);
                                        float v568;
                                        if (v564)
                                        {
                                            const float v565 = (v545.m_magnitude - v563);
                                            const float v566 = (v565 * v542);
                                            const float v567 = (v563 + v566);
                                            v568 = v567;
                                        }
                                        else
                                        {
                                            v568 = v545.m_magnitude;
                                        }

                                        state.SetMagnitude(v513, v544, v568);
                                    }

                                }

                            }

                        }
                        else
                        {
                            if (input.m_frame.m_stage == 5u)
                            {
                                const size_t v569 = input.m_frame.m_count;
                                struct loop_v570_Type
                                {
                                };

                                [[maybe_unused]] loop_v570_Type loop_v570;
                                for (std::size_t v571 = 0; v571 < v569; ++v571)
                                {
                                    struct loop_v572_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v572_Type loop_v572;
                                    for (std::size_t v573 = 0; v573 < 2047; ++v573)
                                    {
                                        [[maybe_unused]] const auto v574 = state.Current(v571, v573);
                                        state.SetPrevious(v571, v573, {v574.m_magnitude, v574.m_phase});
                                    }

                                }

                            }
                            else
                            {
                                if (input.m_frame.m_stage == 6u)
                                {
                                    const size_t v575 = input.m_frame.m_count;
                                    struct loop_v576_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v576_Type loop_v576;
                                    for (std::size_t v577 = 0; v577 < v575; ++v577)
                                    {
                                        [[maybe_unused]] const auto v578 = state.Current(v577, input.m_frame.m_bin);
                                        [[maybe_unused]] const auto v579 = state.PreviousPhase(v577, input.m_frame.m_bin);
                                        const size_t v580 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const float v581 = static_cast<float>(v580);
                                        const float v582 = (v581 / 0x800000p-11f);
                                        const double v583 = static_cast<double>(v582);
                                        const double v584 = static_cast<double>(v578.m_phase);
                                        const double v585 = static_cast<double>(v579);
                                        const double v586 = (v584 - v585);
                                        const double v587 = (v583 * 0x10000000000000p-42);
                                        const double v588 = (v586 - v587);
                                        const double v589 = std::floor(v588);
                                        const double v590 = (v588 - v589);
                                        const bool v591 = (0x10000000000000p-53 < v590);
                                        double v593;
                                        if (v591)
                                        {
                                            const double v592 = (v590 - 1.0);
                                            v593 = v592;
                                        }
                                        else
                                        {
                                            v593 = v590;
                                        }

                                        const double v594 = (v593 / 0x10000000000000p-42);
                                        const double v595 = (v594 + v583);
                                        state.SetCurrent(v577, input.m_frame.m_bin, {v578.m_magnitude, v578.m_phase}, v595);
                                    }

                                }
                                else
                                {
                                    if (input.m_frame.m_stage == 7u)
                                    {
                                        const size_t v596 = input.m_frame.m_count;
                                        struct loop_v597_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v597_Type loop_v597;
                                        for (std::size_t v598 = 0; v598 < v596; ++v598)
                                        {
                                            state.ClearAnalysisMagnitude(v598);
                                            state.ClearPreviousMagnitude(v598);
                                            state.ClearAnalysisPhase(v598);
                                            state.ClearPreviousPhase(v598);
                                            state.ClearOmega(v598);
                                            struct loop_v599_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v599_Type loop_v599;
                                            for (std::size_t v600 = 0; v600 < 3; ++v600)
                                            {
                                                state.ClearOscillatorPhase(v598, v600);
                                            }

                                            state.ClearGates(v598);
                                            state.ClearOrder(v598);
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
                                            struct loop_v601_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v601_Type loop_v601;
                                            for (std::size_t v602 = 0; v602 < 3; ++v602)
                                            {
                                                state.ClearOscillatorPhase(input.m_frame.m_lane, v602);
                                            }

                                            state.ClearGates(input.m_frame.m_lane);
                                            state.ClearOrder(input.m_frame.m_lane);
                                            state.ClearMagnitude(input.m_frame.m_lane);
                                            state.SetSlewCutoff(input.m_frame.m_lane, 0.0f);
                                        }
                                        else
                                        {
                                            if (input.m_frame.m_stage == 9u)
                                            {
                                                const size_t v603 = input.m_frame.m_count;
                                                struct loop_v604_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v604_Type loop_v604;
                                                for (std::size_t v605 = 0; v605 < v603; ++v605)
                                                {
                                                    state.SetSlewCutoff(v605, input.m_slewUp[v605]);
                                                }

                                                state.FFT(false);
                                                const size_t v606 = input.m_frame.m_count;
                                                struct loop_v607_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v607_Type loop_v607;
                                                for (std::size_t v608 = 0; v608 < v606; ++v608)
                                                {
                                                    [[maybe_unused]] const auto v609 = state.SlewCutoff(v608);
                                                    const bool v610 = (0x800000p-24f <= v609);
                                                    if (v610)
                                                    {
                                                        struct loop_v611_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v611_Type loop_v611;
                                                        for (std::size_t v612 = 0; v612 < 2047; ++v612)
                                                        {
                                                            [[maybe_unused]] const auto v613 = state.Measurement(v608, v612);
                                                            [[maybe_unused]] const auto v614 = state.PreviousPhase(v608, v612);
                                                            const size_t v615 = (static_cast<size_t>(v612) + static_cast<size_t>(1));
                                                            const float v616 = static_cast<float>(v615);
                                                            const float v617 = (v616 / 0x800000p-11f);
                                                            const double v618 = static_cast<double>(v617);
                                                            const double v619 = static_cast<double>(v613.m_phase);
                                                            const double v620 = static_cast<double>(v614);
                                                            const double v621 = (v619 - v620);
                                                            const double v622 = (v618 * 0x10000000000000p-42);
                                                            const double v623 = (v621 - v622);
                                                            const double v624 = std::floor(v623);
                                                            const double v625 = (v623 - v624);
                                                            const bool v626 = (0x10000000000000p-53 < v625);
                                                            double v628;
                                                            if (v626)
                                                            {
                                                                const double v627 = (v625 - 1.0);
                                                                v628 = v627;
                                                            }
                                                            else
                                                            {
                                                                v628 = v625;
                                                            }

                                                            const double v629 = (v628 / 0x10000000000000p-42);
                                                            const double v630 = (v629 + v618);
                                                            state.SetCurrent(v608, v612, {v613.m_magnitude, v613.m_phase}, v630);
                                                            [[maybe_unused]] const auto v631 = state.SynthesisMagnitude(v608, v612);
                                                            const bool v632 = (v631 < v613.m_magnitude);
                                                            float v636;
                                                            if (v632)
                                                            {
                                                                const float v633 = (v613.m_magnitude - v631);
                                                                const float v634 = (v633 * 1.0f);
                                                                const float v635 = (v631 + v634);
                                                                v636 = v635;
                                                            }
                                                            else
                                                            {
                                                                v636 = v613.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v608, v612, v636);
                                                        }

                                                    }
                                                    else
                                                    {
                                                        [[maybe_unused]] const auto v637 = state.SlewCoefficient(v609);
                                                        struct loop_v638_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v638_Type loop_v638;
                                                        for (std::size_t v639 = 0; v639 < 2047; ++v639)
                                                        {
                                                            [[maybe_unused]] const auto v640 = state.Measurement(v608, v639);
                                                            [[maybe_unused]] const auto v641 = state.PreviousPhase(v608, v639);
                                                            const size_t v642 = (static_cast<size_t>(v639) + static_cast<size_t>(1));
                                                            const float v643 = static_cast<float>(v642);
                                                            const float v644 = (v643 / 0x800000p-11f);
                                                            const double v645 = static_cast<double>(v644);
                                                            const double v646 = static_cast<double>(v640.m_phase);
                                                            const double v647 = static_cast<double>(v641);
                                                            const double v648 = (v646 - v647);
                                                            const double v649 = (v645 * 0x10000000000000p-42);
                                                            const double v650 = (v648 - v649);
                                                            const double v651 = std::floor(v650);
                                                            const double v652 = (v650 - v651);
                                                            const bool v653 = (0x10000000000000p-53 < v652);
                                                            double v655;
                                                            if (v653)
                                                            {
                                                                const double v654 = (v652 - 1.0);
                                                                v655 = v654;
                                                            }
                                                            else
                                                            {
                                                                v655 = v652;
                                                            }

                                                            const double v656 = (v655 / 0x10000000000000p-42);
                                                            const double v657 = (v656 + v645);
                                                            state.SetCurrent(v608, v639, {v640.m_magnitude, v640.m_phase}, v657);
                                                            [[maybe_unused]] const auto v658 = state.SynthesisMagnitude(v608, v639);
                                                            const bool v659 = (v658 < v640.m_magnitude);
                                                            float v663;
                                                            if (v659)
                                                            {
                                                                const float v660 = (v640.m_magnitude - v658);
                                                                const float v661 = (v660 * v637);
                                                                const float v662 = (v658 + v661);
                                                                v663 = v662;
                                                            }
                                                            else
                                                            {
                                                                v663 = v640.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v608, v639, v663);
                                                        }

                                                    }

                                                }

                                                const size_t v664 = input.m_frame.m_count;
                                                struct loop_v665_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v665_Type loop_v665;
                                                for (std::size_t v666 = 0; v666 < v664; ++v666)
                                                {
                                                    state.ClearOrder(v666);
                                                    [[maybe_unused]] float loop_v667;
                                                    loop_v667 = 0.0f;
                                                    for (std::size_t v668 = 0; v668 < 2047; ++v668)
                                                    {
                                                        [[maybe_unused]] const auto v669 = state.Magnitude(v666, v668);
                                                        [[maybe_unused]] const auto v670 = state.PreviousMagnitude(v666, v668);
                                                        const bool v671 = (loop_v667 <= v669);
                                                        float v672;
                                                        if (v671)
                                                        {
                                                            v672 = v669;
                                                        }
                                                        else
                                                        {
                                                            v672 = loop_v667;
                                                        }

                                                        const bool v673 = (v672 <= v670);
                                                        float v676;
                                                        if (v673)
                                                        {
                                                            v676 = v670;
                                                        }
                                                        else
                                                        {
                                                            const bool v674 = (loop_v667 <= v669);
                                                            float v675;
                                                            if (v674)
                                                            {
                                                                v675 = v669;
                                                            }
                                                            else
                                                            {
                                                                v675 = loop_v667;
                                                            }

                                                            v676 = v675;
                                                        }

                                                        loop_v667 = v676;
                                                    }

                                                    const bool v677 = (input.m_schmitt == true);
                                                    double v678;
                                                    if (v677)
                                                    {
                                                        v678 = 0x10763f01e8e5aep-64;
                                                    }
                                                    else
                                                    {
                                                        v678 = input.m_fixedFloor;
                                                    }

                                                    const double v679 = static_cast<double>(loop_v667);
                                                    const double v680 = (v679 * v678);
                                                    const float v681 = static_cast<float>(v680);
                                                    const double v682 = static_cast<double>(loop_v667);
                                                    const double v683 = (v682 * 0x10624dd2f1a9fcp-62);
                                                    const float v684 = static_cast<float>(v683);
                                                    struct loop_v685_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v685_Type loop_v685;
                                                    for (std::size_t v686 = 0; v686 < 2047; ++v686)
                                                    {
                                                        [[maybe_unused]] const auto v687 = state.Magnitude(v666, v686);
                                                        [[maybe_unused]] const auto v688 = state.Gate(v666, v686);
                                                        const bool v689 = (input.m_schmitt == true);
                                                        unsigned v700;
                                                        if (v689)
                                                        {
                                                            const bool v690 = (v687 <= 0.0f);
                                                            unsigned v697;
                                                            if (v690)
                                                            {
                                                                v697 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v691 = (v687 < v681);
                                                                unsigned v696;
                                                                if (v691)
                                                                {
                                                                    v696 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v695;
                                                                    if (v688 == 0u)
                                                                    {
                                                                        const bool v692 = (v684 < v687);
                                                                        unsigned v693;
                                                                        if (v692)
                                                                        {
                                                                            v693 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v693 = 0u;
                                                                        }

                                                                        v695 = v693;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v694;
                                                                        if (v688 == 1u)
                                                                        {
                                                                            v694 = 2u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v694 = 2u;
                                                                        }

                                                                        v695 = v694;
                                                                    }

                                                                    v696 = v695;
                                                                }

                                                                v697 = v696;
                                                            }

                                                            v700 = v697;
                                                        }
                                                        else
                                                        {
                                                            const bool v698 = (v687 < v681);
                                                            unsigned v699;
                                                            if (v698)
                                                            {
                                                                v699 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v699 = 2u;
                                                            }

                                                            v700 = v699;
                                                        }

                                                        state.SetGate(v666, v686, v700);
                                                        if (v700 == 0u)
                                                        {
                                                            [[maybe_unused]] const auto v701 = state.NextPhase(v666);
                                                            const double v702 = static_cast<double>(v701);
                                                            state.Put(v666, v686, {v686, v702, true});
                                                        }
                                                        else
                                                        {
                                                            if (v700 == 1u)
                                                            {
                                                                [[maybe_unused]] const auto v703 = state.PreviousMagnitude(v666, v686);
                                                                state.Push({v686, true, v703});
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v704 = state.PreviousMagnitude(v666, v686);
                                                                state.Push({v686, true, v704});
                                                            }

                                                        }

                                                    }

                                                    struct loop_v705_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v705_Type loop_v705;
                                                    for (std::size_t v706 = 0; v706 < 4094; ++v706)
                                                    {
                                                        [[maybe_unused]] const auto v707 = state.Pop();
                                                        bool v746;
                                                        if (v707.m_present)
                                                        {
                                                            const bool v708 = (v707.m_value.m_previous == true);
                                                            if (v708)
                                                            {
                                                                [[maybe_unused]] const auto v709 = state.Computed(v666, v707.m_value.m_bin);
                                                                const bool v710 = (v709 == true);
                                                                if (v710)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v711 = state.Omega(v666, v707.m_value.m_bin);
                                                                    const double v712 = (v711 * 0x10000000000000p-42);
                                                                    state.Put(v666, v707.m_value.m_bin, {v707.m_value.m_bin, v712, false});
                                                                    [[maybe_unused]] const auto v713 = state.Magnitude(v666, v707.m_value.m_bin);
                                                                    state.Push({v707.m_value.m_bin, false, v713});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v714 = (static_cast<size_t>(v707.m_value.m_bin) + static_cast<size_t>(1));
                                                                const bool v715 = (v714 < 2047);
                                                                bool v716;
                                                                size_t v717;
                                                                if (v715)
                                                                {
                                                                    v716 = true;
                                                                    v717 = v714;
                                                                }
                                                                else
                                                                {
                                                                    v716 = false;
                                                                    v717 = size_t{};
                                                                }

                                                                if (v716)
                                                                {
                                                                    [[maybe_unused]] const auto v718 = state.Computed(v666, v717);
                                                                    const bool v719 = (v718 == true);
                                                                    if (v719)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v720 = state.Link(v666, v707.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v721 = state.AnalysisPhase(v666, v717);
                                                                        [[maybe_unused]] const auto v722 = state.AnalysisPhase(v666, v707.m_value.m_bin);
                                                                        const float v723 = (v721 - v722);
                                                                        const double v724 = static_cast<double>(v723);
                                                                        const bool v725 = (v720.m_root == v707.m_value.m_bin);
                                                                        const bool v726 = (v725 == true);
                                                                        double v728;
                                                                        if (v726)
                                                                        {
                                                                            v728 = v724;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v727 = (v724 + v720.m_delta);
                                                                            v728 = v727;
                                                                        }

                                                                        state.Put(v666, v717, {v720.m_root, v728, false});
                                                                        [[maybe_unused]] const auto v729 = state.Magnitude(v666, v717);
                                                                        state.Push({v717, false, v729});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                                const bool v730 = (0 < v707.m_value.m_bin);
                                                                bool v732;
                                                                size_t v733;
                                                                if (v730)
                                                                {
                                                                    const size_t v731 = (static_cast<size_t>(v707.m_value.m_bin) - static_cast<size_t>(1));
                                                                    v732 = true;
                                                                    v733 = v731;
                                                                }
                                                                else
                                                                {
                                                                    v732 = false;
                                                                    v733 = size_t{};
                                                                }

                                                                if (v732)
                                                                {
                                                                    [[maybe_unused]] const auto v734 = state.Computed(v666, v733);
                                                                    const bool v735 = (v734 == true);
                                                                    if (v735)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v736 = state.Link(v666, v707.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v737 = state.AnalysisPhase(v666, v733);
                                                                        [[maybe_unused]] const auto v738 = state.AnalysisPhase(v666, v707.m_value.m_bin);
                                                                        const float v739 = (v737 - v738);
                                                                        const double v740 = static_cast<double>(v739);
                                                                        const bool v741 = (v736.m_root == v707.m_value.m_bin);
                                                                        const bool v742 = (v741 == true);
                                                                        double v744;
                                                                        if (v742)
                                                                        {
                                                                            v744 = v740;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v743 = (v740 + v736.m_delta);
                                                                            v744 = v743;
                                                                        }

                                                                        state.Put(v666, v733, {v736.m_root, v744, false});
                                                                        [[maybe_unused]] const auto v745 = state.Magnitude(v666, v733);
                                                                        state.Push({v733, false, v745});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                            v746 = false;
                                                        }
                                                        else
                                                        {
                                                            v746 = true;
                                                        }

                                                        if (v746)
                                                        {
                                                            break;
                                                        }
                                                    }

                                                }

                                                state.ClearOutput();
                                                const size_t v747 = input.m_frame.m_count;
                                                struct loop_v748_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v748_Type loop_v748;
                                                for (std::size_t v749 = 0; v749 < v747; ++v749)
                                                {
                                                    [[maybe_unused]] const auto v750 = state.Controls(v749);
                                                    struct loop_v751_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v751_Type loop_v751;
                                                    for (std::size_t v752 = 0; v752 < 3; ++v752)
                                                    {
                                                        [[maybe_unused]] const auto v753 = state.GraphSize(v749);
                                                        struct loop_v754_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v754_Type loop_v754;
                                                        for (std::size_t v755 = 0; v755 < v753; ++v755)
                                                        {
                                                            [[maybe_unused]] const auto v756 = state.VisitAt(v749, v755);
                                                            const bool v757 = (v756.m_link.m_root == v756.m_bin);
                                                            const bool v758 = (v757 == true);
                                                            if (v758)
                                                            {
                                                                [[maybe_unused]] const auto v759 = state.Phase(v749, v752, v756.m_bin);
                                                                [[maybe_unused]] const auto v760 = state.AnalysisPhase(v749, v756.m_bin);
                                                                [[maybe_unused]] const auto v761 = state.Gate(v749, v756.m_bin);
                                                                bool v763;
                                                                if (v761 == 0u)
                                                                {
                                                                    v763 = false;
                                                                }
                                                                else
                                                                {
                                                                    bool v762;
                                                                    if (v761 == 1u)
                                                                    {
                                                                        v762 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v762 = false;
                                                                    }

                                                                    v763 = v762;
                                                                }

                                                                const bool v764 = (v763 == true);
                                                                double v774;
                                                                if (v764)
                                                                {
                                                                    const double v765 = static_cast<double>(v760);
                                                                    v774 = v765;
                                                                }
                                                                else
                                                                {
                                                                    const bool v766 = (v752 == 0);
                                                                    float v770;
                                                                    if (v766)
                                                                    {
                                                                        v770 = 1.0f;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v767 = (v752 == 1);
                                                                        float v769;
                                                                        if (v767)
                                                                        {
                                                                            v769 = v750.m_unisonDetune;
                                                                        }
                                                                        else
                                                                        {
                                                                            const float v768 = (1.0f / v750.m_unisonDetune);
                                                                            v769 = v768;
                                                                        }

                                                                        v770 = v769;
                                                                    }

                                                                    const double v771 = static_cast<double>(v770);
                                                                    const double v772 = (v756.m_link.m_delta * v771);
                                                                    const double v773 = (v759 + v772);
                                                                    v774 = v773;
                                                                }

                                                                state.SetPhase(v749, v752, v756.m_bin, v774);
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v775 = state.Phase(v749, v752, v756.m_link.m_root);
                                                                [[maybe_unused]] const auto v776 = state.Omega(v749, v756.m_link.m_root);
                                                                state.SetOmega(v749, v756.m_bin, v776);
                                                                const double v777 = (v775 + v756.m_link.m_delta);
                                                                state.SetPhase(v749, v752, v756.m_bin, v777);
                                                            }

                                                        }

                                                    }

                                                    const float v778 = (v750.m_fade * v750.m_fade);
                                                    const float v779 = (v778 * v750.m_fade);
                                                    const float v780 = (v779 * v750.m_fade);
                                                    struct loop_v781_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v781_Type loop_v781;
                                                    for (std::size_t v782 = 0; v782 < 3; ++v782)
                                                    {
                                                        const bool v783 = (v782 == 0);
                                                        float v791;
                                                        if (v783)
                                                        {
                                                            const float v784 = (0x800000p-22f * v750.m_unisonGain);
                                                            const float v785 = (v784 * v750.m_unisonGain);
                                                            const float v786 = (v785 / 0xc00000p-22f);
                                                            const float v787 = (1.0f - v786);
                                                            const float v788 = std::sqrt(v787);
                                                            v791 = v788;
                                                        }
                                                        else
                                                        {
                                                            const float v789 = std::sqrt(0xc00000p-22f);
                                                            const float v790 = (v750.m_unisonGain / v789);
                                                            v791 = v790;
                                                        }

                                                        struct loop_v792_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v792_Type loop_v792;
                                                        for (std::size_t v793 = 0; v793 < 2047; ++v793)
                                                        {
                                                            [[maybe_unused]] const auto v794 = state.SynthesisMagnitude(v749, v793);
                                                            [[maybe_unused]] const auto v795 = state.Phase(v749, v782, v793);
                                                            [[maybe_unused]] const auto v796 = state.Coefficient(v749, v793);
                                                            const float v797 = (1.0f - v780);
                                                            const bool v798 = (0.0f <= v797);
                                                            float v800;
                                                            if (v798)
                                                            {
                                                                const float v799 = (1.0f - v780);
                                                                v800 = v799;
                                                            }
                                                            else
                                                            {
                                                                v800 = 0.0f;
                                                            }

                                                            const float v801 = (v800 * v791);
                                                            const float v802 = (v801 * v794);
                                                            [[maybe_unused]] const auto v803 = state.Polar(v802, v795);
                                                            const float v804 = (v796.m_real + v803.m_real);
                                                            const float v805 = (v796.m_imag + v803.m_imag);
                                                            state.SetCoefficient(v749, v793, {v804, v805});
                                                        }

                                                        const bool v806 = (v750.m_shift.m_numerator == static_cast<std::int64_t>(1LL));
                                                        if (v806)
                                                        {
                                                            const bool v807 = (v750.m_shift.m_denominator == static_cast<std::int64_t>(1LL));
                                                            if (v807)
                                                            {
                                                                struct loop_v808_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v808_Type loop_v808;
                                                                for (std::size_t v809 = 0; v809 < 2047; ++v809)
                                                                {
                                                                    [[maybe_unused]] const auto v810 = state.SynthesisMagnitude(v749, v809);
                                                                    [[maybe_unused]] const auto v811 = state.Phase(v749, v782, v809);
                                                                    [[maybe_unused]] const auto v812 = state.Coefficient(v749, v809);
                                                                    const bool v813 = (0.0f <= v780);
                                                                    float v814;
                                                                    if (v813)
                                                                    {
                                                                        v814 = v780;
                                                                    }
                                                                    else
                                                                    {
                                                                        v814 = 0.0f;
                                                                    }

                                                                    const float v815 = (v814 * v791);
                                                                    const float v816 = (v815 * v810);
                                                                    [[maybe_unused]] const auto v817 = state.Polar(v816, v811);
                                                                    const float v818 = (v812.m_real + v817.m_real);
                                                                    const float v819 = (v812.m_imag + v817.m_imag);
                                                                    state.SetCoefficient(v749, v809, {v818, v819});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v820 = state.Ratio({v750.m_shift.m_numerator, v750.m_shift.m_denominator});
                                                                [[maybe_unused]] const auto v821 = state.GraphSize(v749);
                                                                struct loop_v822_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v822_Type loop_v822;
                                                                for (std::size_t v823 = 0; v823 < v821; ++v823)
                                                                {
                                                                    [[maybe_unused]] const auto v824 = state.VisitAt(v749, v823);
                                                                    const bool v825 = (v824.m_link.m_small == true);
                                                                    if (v825)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v826 = state.Omega(v749, v824.m_link.m_root);
                                                                        const double v827 = (v826 * v820);
                                                                        const double v828 = (v827 * 0x10000000000000p-40);
                                                                        [[maybe_unused]] const auto v829 = state.Round(v828);
                                                                        const bool v830 = (static_cast<std::int64_t>(1LL) <= v829);
                                                                        std::int64_t v831;
                                                                        if (v830)
                                                                        {
                                                                            v831 = v829;
                                                                        }
                                                                        else
                                                                        {
                                                                            v831 = static_cast<std::int64_t>(1LL);
                                                                        }

                                                                        const bool v832 = (v831 <= static_cast<std::int64_t>(4095LL));
                                                                        std::int64_t v835;
                                                                        if (v832)
                                                                        {
                                                                            const bool v833 = (static_cast<std::int64_t>(1LL) <= v829);
                                                                            std::int64_t v834;
                                                                            if (v833)
                                                                            {
                                                                                v834 = v829;
                                                                            }
                                                                            else
                                                                            {
                                                                                v834 = static_cast<std::int64_t>(1LL);
                                                                            }

                                                                            v835 = v834;
                                                                        }
                                                                        else
                                                                        {
                                                                            v835 = static_cast<std::int64_t>(4095LL);
                                                                        }

                                                                        [[maybe_unused]] const auto v836 = state.Phase(v749, v782, v824.m_link.m_root);
                                                                        const double v837 = (v836 * v820);
                                                                        const bool v838 = (v824.m_link.m_root == v824.m_bin);
                                                                        const bool v839 = (v838 == true);
                                                                        std::int64_t v846;
                                                                        if (v839)
                                                                        {
                                                                            v846 = v835;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v840 = (static_cast<size_t>(v824.m_link.m_root) + static_cast<size_t>(1));
                                                                            const std::int64_t v841 = static_cast<std::int64_t>(v840);
                                                                            const size_t v842 = (static_cast<size_t>(v824.m_bin) + static_cast<size_t>(1));
                                                                            const std::int64_t v843 = static_cast<std::int64_t>(v842);
                                                                            const std::int64_t v844 = (static_cast<std::int64_t>(v835) - static_cast<std::int64_t>(v841));
                                                                            const std::int64_t v845 = (static_cast<std::int64_t>(v844) + static_cast<std::int64_t>(v843));
                                                                            v846 = v845;
                                                                        }

                                                                        const bool v847 = (v824.m_link.m_root == v824.m_bin);
                                                                        const bool v848 = (v847 == true);
                                                                        double v850;
                                                                        if (v848)
                                                                        {
                                                                            v850 = v837;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v849 = (v837 + v824.m_link.m_delta);
                                                                            v850 = v849;
                                                                        }

                                                                        const bool v851 = (static_cast<std::int64_t>(0LL) < v846);
                                                                        bool v852;
                                                                        if (v851)
                                                                        {
                                                                            v852 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v852 = false;
                                                                        }

                                                                        bool v872;
                                                                        size_t v873;
                                                                        if (v852)
                                                                        {
                                                                            const bool v853 = (v846 < static_cast<std::int64_t>(2048LL));
                                                                            bool v854;
                                                                            if (v853)
                                                                            {
                                                                                v854 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v854 = false;
                                                                            }

                                                                            bool v870;
                                                                            size_t v871;
                                                                            if (v854)
                                                                            {
                                                                                const size_t v855 = static_cast<size_t>(v846);
                                                                                const size_t v856 = (static_cast<size_t>(v855) - static_cast<size_t>(1));
                                                                                const size_t v857 = (static_cast<size_t>(v856) + static_cast<size_t>(1));
                                                                                const float v858 = static_cast<float>(v857);
                                                                                const float v859 = (v858 / 0x800000p-11f);
                                                                                const double v860 = static_cast<double>(v859);
                                                                                const double v861 = (v827 - v860);
                                                                                const double v862 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                const bool v863 = (v862 < v861);
                                                                                bool v868;
                                                                                size_t v869;
                                                                                if (v863)
                                                                                {
                                                                                    v868 = false;
                                                                                    v869 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v864 = (-v861);
                                                                                    const bool v865 = (v862 < v864);
                                                                                    bool v866;
                                                                                    size_t v867;
                                                                                    if (v865)
                                                                                    {
                                                                                        v866 = false;
                                                                                        v867 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v866 = true;
                                                                                        v867 = v856;
                                                                                    }

                                                                                    v868 = v866;
                                                                                    v869 = v867;
                                                                                }

                                                                                v870 = v868;
                                                                                v871 = v869;
                                                                            }
                                                                            else
                                                                            {
                                                                                v870 = false;
                                                                                v871 = size_t{};
                                                                            }

                                                                            v872 = v870;
                                                                            v873 = v871;
                                                                        }
                                                                        else
                                                                        {
                                                                            v872 = false;
                                                                            v873 = size_t{};
                                                                        }

                                                                        if (v872)
                                                                        {
                                                                            [[maybe_unused]] const auto v874 = state.SynthesisMagnitude(v749, v824.m_bin);
                                                                            [[maybe_unused]] const auto v875 = state.Coefficient(v749, v873);
                                                                            const bool v876 = (0.0f <= v780);
                                                                            float v877;
                                                                            if (v876)
                                                                            {
                                                                                v877 = v780;
                                                                            }
                                                                            else
                                                                            {
                                                                                v877 = 0.0f;
                                                                            }

                                                                            const float v878 = (v877 * v791);
                                                                            const float v879 = (v878 * v874);
                                                                            [[maybe_unused]] const auto v880 = state.Polar(v879, v850);
                                                                            const float v881 = (v875.m_real + v880.m_real);
                                                                            const float v882 = (v875.m_imag + v880.m_imag);
                                                                            state.SetCoefficient(v749, v873, {v881, v882});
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
                                                            [[maybe_unused]] const auto v883 = state.Ratio({v750.m_shift.m_numerator, v750.m_shift.m_denominator});
                                                            [[maybe_unused]] const auto v884 = state.GraphSize(v749);
                                                            struct loop_v885_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v885_Type loop_v885;
                                                            for (std::size_t v886 = 0; v886 < v884; ++v886)
                                                            {
                                                                [[maybe_unused]] const auto v887 = state.VisitAt(v749, v886);
                                                                const bool v888 = (v887.m_link.m_small == true);
                                                                if (v888)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v889 = state.Omega(v749, v887.m_link.m_root);
                                                                    const double v890 = (v889 * v883);
                                                                    const double v891 = (v890 * 0x10000000000000p-40);
                                                                    [[maybe_unused]] const auto v892 = state.Round(v891);
                                                                    const bool v893 = (static_cast<std::int64_t>(1LL) <= v892);
                                                                    std::int64_t v894;
                                                                    if (v893)
                                                                    {
                                                                        v894 = v892;
                                                                    }
                                                                    else
                                                                    {
                                                                        v894 = static_cast<std::int64_t>(1LL);
                                                                    }

                                                                    const bool v895 = (v894 <= static_cast<std::int64_t>(4095LL));
                                                                    std::int64_t v898;
                                                                    if (v895)
                                                                    {
                                                                        const bool v896 = (static_cast<std::int64_t>(1LL) <= v892);
                                                                        std::int64_t v897;
                                                                        if (v896)
                                                                        {
                                                                            v897 = v892;
                                                                        }
                                                                        else
                                                                        {
                                                                            v897 = static_cast<std::int64_t>(1LL);
                                                                        }

                                                                        v898 = v897;
                                                                    }
                                                                    else
                                                                    {
                                                                        v898 = static_cast<std::int64_t>(4095LL);
                                                                    }

                                                                    [[maybe_unused]] const auto v899 = state.Phase(v749, v782, v887.m_link.m_root);
                                                                    const double v900 = (v899 * v883);
                                                                    const bool v901 = (v887.m_link.m_root == v887.m_bin);
                                                                    const bool v902 = (v901 == true);
                                                                    std::int64_t v909;
                                                                    if (v902)
                                                                    {
                                                                        v909 = v898;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v903 = (static_cast<size_t>(v887.m_link.m_root) + static_cast<size_t>(1));
                                                                        const std::int64_t v904 = static_cast<std::int64_t>(v903);
                                                                        const size_t v905 = (static_cast<size_t>(v887.m_bin) + static_cast<size_t>(1));
                                                                        const std::int64_t v906 = static_cast<std::int64_t>(v905);
                                                                        const std::int64_t v907 = (static_cast<std::int64_t>(v898) - static_cast<std::int64_t>(v904));
                                                                        const std::int64_t v908 = (static_cast<std::int64_t>(v907) + static_cast<std::int64_t>(v906));
                                                                        v909 = v908;
                                                                    }

                                                                    const bool v910 = (v887.m_link.m_root == v887.m_bin);
                                                                    const bool v911 = (v910 == true);
                                                                    double v913;
                                                                    if (v911)
                                                                    {
                                                                        v913 = v900;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v912 = (v900 + v887.m_link.m_delta);
                                                                        v913 = v912;
                                                                    }

                                                                    const bool v914 = (static_cast<std::int64_t>(0LL) < v909);
                                                                    bool v915;
                                                                    if (v914)
                                                                    {
                                                                        v915 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v915 = false;
                                                                    }

                                                                    bool v935;
                                                                    size_t v936;
                                                                    if (v915)
                                                                    {
                                                                        const bool v916 = (v909 < static_cast<std::int64_t>(2048LL));
                                                                        bool v917;
                                                                        if (v916)
                                                                        {
                                                                            v917 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v917 = false;
                                                                        }

                                                                        bool v933;
                                                                        size_t v934;
                                                                        if (v917)
                                                                        {
                                                                            const size_t v918 = static_cast<size_t>(v909);
                                                                            const size_t v919 = (static_cast<size_t>(v918) - static_cast<size_t>(1));
                                                                            const size_t v920 = (static_cast<size_t>(v919) + static_cast<size_t>(1));
                                                                            const float v921 = static_cast<float>(v920);
                                                                            const float v922 = (v921 / 0x800000p-11f);
                                                                            const double v923 = static_cast<double>(v922);
                                                                            const double v924 = (v890 - v923);
                                                                            const double v925 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                            const bool v926 = (v925 < v924);
                                                                            bool v931;
                                                                            size_t v932;
                                                                            if (v926)
                                                                            {
                                                                                v931 = false;
                                                                                v932 = size_t{};
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v927 = (-v924);
                                                                                const bool v928 = (v925 < v927);
                                                                                bool v929;
                                                                                size_t v930;
                                                                                if (v928)
                                                                                {
                                                                                    v929 = false;
                                                                                    v930 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    v929 = true;
                                                                                    v930 = v919;
                                                                                }

                                                                                v931 = v929;
                                                                                v932 = v930;
                                                                            }

                                                                            v933 = v931;
                                                                            v934 = v932;
                                                                        }
                                                                        else
                                                                        {
                                                                            v933 = false;
                                                                            v934 = size_t{};
                                                                        }

                                                                        v935 = v933;
                                                                        v936 = v934;
                                                                    }
                                                                    else
                                                                    {
                                                                        v935 = false;
                                                                        v936 = size_t{};
                                                                    }

                                                                    if (v935)
                                                                    {
                                                                        [[maybe_unused]] const auto v937 = state.SynthesisMagnitude(v749, v887.m_bin);
                                                                        [[maybe_unused]] const auto v938 = state.Coefficient(v749, v936);
                                                                        const bool v939 = (0.0f <= v780);
                                                                        float v940;
                                                                        if (v939)
                                                                        {
                                                                            v940 = v780;
                                                                        }
                                                                        else
                                                                        {
                                                                            v940 = 0.0f;
                                                                        }

                                                                        const float v941 = (v940 * v791);
                                                                        const float v942 = (v941 * v937);
                                                                        [[maybe_unused]] const auto v943 = state.Polar(v942, v913);
                                                                        const float v944 = (v938.m_real + v943.m_real);
                                                                        const float v945 = (v938.m_imag + v943.m_imag);
                                                                        state.SetCoefficient(v749, v936, {v944, v945});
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
                                                const size_t v946 = input.m_frame.m_frameSize;
                                                struct loop_v947_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v947_Type loop_v947;
                                                for (std::size_t v948 = 0; v948 < v946; ++v948)
                                                {
                                                    [[maybe_unused]] const auto v949 = state.Window(v948);
                                                    const size_t v950 = input.m_frame.m_count;
                                                    struct loop_v951_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v951_Type loop_v951;
                                                    for (std::size_t v952 = 0; v952 < v950; ++v952)
                                                    {
                                                        [[maybe_unused]] const auto v953 = state.GetSample(v952, v948);
                                                        const float v954 = (v953 * v949);
                                                        state.PutSample(v952, v948, v954);
                                                    }

                                                }

                                            }
                                            else
                                            {
                                                if (input.m_frame.m_stage == 10u)
                                                {
                                                    const size_t v955 = input.m_frame.m_count;
                                                    struct loop_v956_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v956_Type loop_v956;
                                                    for (std::size_t v957 = 0; v957 < v955; ++v957)
                                                    {
                                                        state.ClearOrder(v957);
                                                        [[maybe_unused]] float loop_v958;
                                                        loop_v958 = 0.0f;
                                                        for (std::size_t v959 = 0; v959 < 2047; ++v959)
                                                        {
                                                            [[maybe_unused]] const auto v960 = state.Magnitude(v957, v959);
                                                            [[maybe_unused]] const auto v961 = state.PreviousMagnitude(v957, v959);
                                                            const bool v962 = (loop_v958 <= v960);
                                                            float v963;
                                                            if (v962)
                                                            {
                                                                v963 = v960;
                                                            }
                                                            else
                                                            {
                                                                v963 = loop_v958;
                                                            }

                                                            const bool v964 = (v963 <= v961);
                                                            float v967;
                                                            if (v964)
                                                            {
                                                                v967 = v961;
                                                            }
                                                            else
                                                            {
                                                                const bool v965 = (loop_v958 <= v960);
                                                                float v966;
                                                                if (v965)
                                                                {
                                                                    v966 = v960;
                                                                }
                                                                else
                                                                {
                                                                    v966 = loop_v958;
                                                                }

                                                                v967 = v966;
                                                            }

                                                            loop_v958 = v967;
                                                        }

                                                        const bool v968 = (input.m_schmitt == true);
                                                        double v969;
                                                        if (v968)
                                                        {
                                                            v969 = 0x10763f01e8e5aep-64;
                                                        }
                                                        else
                                                        {
                                                            v969 = input.m_fixedFloor;
                                                        }

                                                        const double v970 = static_cast<double>(loop_v958);
                                                        const double v971 = (v970 * v969);
                                                        const float v972 = static_cast<float>(v971);
                                                        const double v973 = static_cast<double>(loop_v958);
                                                        const double v974 = (v973 * 0x10624dd2f1a9fcp-62);
                                                        const float v975 = static_cast<float>(v974);
                                                        struct loop_v976_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v976_Type loop_v976;
                                                        for (std::size_t v977 = 0; v977 < 2047; ++v977)
                                                        {
                                                            [[maybe_unused]] const auto v978 = state.Magnitude(v957, v977);
                                                            [[maybe_unused]] const auto v979 = state.Gate(v957, v977);
                                                            const bool v980 = (input.m_schmitt == true);
                                                            unsigned v991;
                                                            if (v980)
                                                            {
                                                                const bool v981 = (v978 <= 0.0f);
                                                                unsigned v988;
                                                                if (v981)
                                                                {
                                                                    v988 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v982 = (v978 < v972);
                                                                    unsigned v987;
                                                                    if (v982)
                                                                    {
                                                                        v987 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v986;
                                                                        if (v979 == 0u)
                                                                        {
                                                                            const bool v983 = (v975 < v978);
                                                                            unsigned v984;
                                                                            if (v983)
                                                                            {
                                                                                v984 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v984 = 0u;
                                                                            }

                                                                            v986 = v984;
                                                                        }
                                                                        else
                                                                        {
                                                                            unsigned v985;
                                                                            if (v979 == 1u)
                                                                            {
                                                                                v985 = 2u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v985 = 2u;
                                                                            }

                                                                            v986 = v985;
                                                                        }

                                                                        v987 = v986;
                                                                    }

                                                                    v988 = v987;
                                                                }

                                                                v991 = v988;
                                                            }
                                                            else
                                                            {
                                                                const bool v989 = (v978 < v972);
                                                                unsigned v990;
                                                                if (v989)
                                                                {
                                                                    v990 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v990 = 2u;
                                                                }

                                                                v991 = v990;
                                                            }

                                                            state.SetGate(v957, v977, v991);
                                                            if (v991 == 0u)
                                                            {
                                                                [[maybe_unused]] const auto v992 = state.NextPhase(v957);
                                                                const double v993 = static_cast<double>(v992);
                                                                state.Put(v957, v977, {v977, v993, true});
                                                            }
                                                            else
                                                            {
                                                                if (v991 == 1u)
                                                                {
                                                                    [[maybe_unused]] const auto v994 = state.PreviousMagnitude(v957, v977);
                                                                    state.Push({v977, true, v994});
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v995 = state.PreviousMagnitude(v957, v977);
                                                                    state.Push({v977, true, v995});
                                                                }

                                                            }

                                                        }

                                                        struct loop_v996_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v996_Type loop_v996;
                                                        for (std::size_t v997 = 0; v997 < 4094; ++v997)
                                                        {
                                                            [[maybe_unused]] const auto v998 = state.Pop();
                                                            bool v1037;
                                                            if (v998.m_present)
                                                            {
                                                                const bool v999 = (v998.m_value.m_previous == true);
                                                                if (v999)
                                                                {
                                                                    [[maybe_unused]] const auto v1000 = state.Computed(v957, v998.m_value.m_bin);
                                                                    const bool v1001 = (v1000 == true);
                                                                    if (v1001)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v1002 = state.Omega(v957, v998.m_value.m_bin);
                                                                        const double v1003 = (v1002 * 0x10000000000000p-42);
                                                                        state.Put(v957, v998.m_value.m_bin, {v998.m_value.m_bin, v1003, false});
                                                                        [[maybe_unused]] const auto v1004 = state.Magnitude(v957, v998.m_value.m_bin);
                                                                        state.Push({v998.m_value.m_bin, false, v1004});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v1005 = (static_cast<size_t>(v998.m_value.m_bin) + static_cast<size_t>(1));
                                                                    const bool v1006 = (v1005 < 2047);
                                                                    bool v1007;
                                                                    size_t v1008;
                                                                    if (v1006)
                                                                    {
                                                                        v1007 = true;
                                                                        v1008 = v1005;
                                                                    }
                                                                    else
                                                                    {
                                                                        v1007 = false;
                                                                        v1008 = size_t{};
                                                                    }

                                                                    if (v1007)
                                                                    {
                                                                        [[maybe_unused]] const auto v1009 = state.Computed(v957, v1008);
                                                                        const bool v1010 = (v1009 == true);
                                                                        if (v1010)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v1011 = state.Link(v957, v998.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v1012 = state.AnalysisPhase(v957, v1008);
                                                                            [[maybe_unused]] const auto v1013 = state.AnalysisPhase(v957, v998.m_value.m_bin);
                                                                            const float v1014 = (v1012 - v1013);
                                                                            const double v1015 = static_cast<double>(v1014);
                                                                            const bool v1016 = (v1011.m_root == v998.m_value.m_bin);
                                                                            const bool v1017 = (v1016 == true);
                                                                            double v1019;
                                                                            if (v1017)
                                                                            {
                                                                                v1019 = v1015;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v1018 = (v1015 + v1011.m_delta);
                                                                                v1019 = v1018;
                                                                            }

                                                                            state.Put(v957, v1008, {v1011.m_root, v1019, false});
                                                                            [[maybe_unused]] const auto v1020 = state.Magnitude(v957, v1008);
                                                                            state.Push({v1008, false, v1020});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const bool v1021 = (0 < v998.m_value.m_bin);
                                                                    bool v1023;
                                                                    size_t v1024;
                                                                    if (v1021)
                                                                    {
                                                                        const size_t v1022 = (static_cast<size_t>(v998.m_value.m_bin) - static_cast<size_t>(1));
                                                                        v1023 = true;
                                                                        v1024 = v1022;
                                                                    }
                                                                    else
                                                                    {
                                                                        v1023 = false;
                                                                        v1024 = size_t{};
                                                                    }

                                                                    if (v1023)
                                                                    {
                                                                        [[maybe_unused]] const auto v1025 = state.Computed(v957, v1024);
                                                                        const bool v1026 = (v1025 == true);
                                                                        if (v1026)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v1027 = state.Link(v957, v998.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v1028 = state.AnalysisPhase(v957, v1024);
                                                                            [[maybe_unused]] const auto v1029 = state.AnalysisPhase(v957, v998.m_value.m_bin);
                                                                            const float v1030 = (v1028 - v1029);
                                                                            const double v1031 = static_cast<double>(v1030);
                                                                            const bool v1032 = (v1027.m_root == v998.m_value.m_bin);
                                                                            const bool v1033 = (v1032 == true);
                                                                            double v1035;
                                                                            if (v1033)
                                                                            {
                                                                                v1035 = v1031;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v1034 = (v1031 + v1027.m_delta);
                                                                                v1035 = v1034;
                                                                            }

                                                                            state.Put(v957, v1024, {v1027.m_root, v1035, false});
                                                                            [[maybe_unused]] const auto v1036 = state.Magnitude(v957, v1024);
                                                                            state.Push({v1024, false, v1036});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                                v1037 = false;
                                                            }
                                                            else
                                                            {
                                                                v1037 = true;
                                                            }

                                                            if (v1037)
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
                                                        const size_t v1038 = input.m_frame.m_count;
                                                        struct loop_v1039_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1039_Type loop_v1039;
                                                        for (std::size_t v1040 = 0; v1040 < v1038; ++v1040)
                                                        {
                                                            [[maybe_unused]] const auto v1041 = state.Drive(v1040);
                                                            [[maybe_unused]] const auto v1042 = state.GraphSize(v1040);
                                                            struct loop_v1043_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1043_Type loop_v1043;
                                                            for (std::size_t v1044 = 0; v1044 < v1042; ++v1044)
                                                            {
                                                                [[maybe_unused]] const auto v1045 = state.VisitAt(v1040, v1044);
                                                                const bool v1046 = (v1045.m_link.m_root == v1045.m_bin);
                                                                const bool v1047 = (v1046 == true);
                                                                if (v1047)
                                                                {
                                                                    [[maybe_unused]] const auto v1048 = state.Phase(v1040, input.m_oscillator, v1045.m_bin);
                                                                    [[maybe_unused]] const auto v1049 = state.AnalysisPhase(v1040, v1045.m_bin);
                                                                    [[maybe_unused]] const auto v1050 = state.Gate(v1040, v1045.m_bin);
                                                                    bool v1052;
                                                                    if (v1050 == 0u)
                                                                    {
                                                                        v1052 = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        bool v1051;
                                                                        if (v1050 == 1u)
                                                                        {
                                                                            v1051 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v1051 = false;
                                                                        }

                                                                        v1052 = v1051;
                                                                    }

                                                                    const bool v1053 = (v1052 == true);
                                                                    double v1058;
                                                                    if (v1053)
                                                                    {
                                                                        const double v1054 = static_cast<double>(v1049);
                                                                        v1058 = v1054;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v1055 = static_cast<double>(v1041);
                                                                        const double v1056 = (v1045.m_link.m_delta * v1055);
                                                                        const double v1057 = (v1048 + v1056);
                                                                        v1058 = v1057;
                                                                    }

                                                                    state.SetPhase(v1040, input.m_oscillator, v1045.m_bin, v1058);
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v1059 = state.Phase(v1040, input.m_oscillator, v1045.m_link.m_root);
                                                                    [[maybe_unused]] const auto v1060 = state.Omega(v1040, v1045.m_link.m_root);
                                                                    state.SetOmega(v1040, v1045.m_bin, v1060);
                                                                    const double v1061 = (v1059 + v1045.m_link.m_delta);
                                                                    state.SetPhase(v1040, input.m_oscillator, v1045.m_bin, v1061);
                                                                }

                                                            }

                                                        }

                                                    }
                                                    else
                                                    {
                                                        const size_t v1062 = input.m_frame.m_count;
                                                        struct loop_v1063_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1063_Type loop_v1063;
                                                        for (std::size_t v1064 = 0; v1064 < v1062; ++v1064)
                                                        {
                                                            [[maybe_unused]] const auto v1065 = state.Drive(v1064);
                                                            struct loop_v1066_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1066_Type loop_v1066;
                                                            for (std::size_t v1067 = 0; v1067 < 2047; ++v1067)
                                                            {
                                                                [[maybe_unused]] const auto v1068 = state.SynthesisMagnitude(v1064, v1067);
                                                                [[maybe_unused]] const auto v1069 = state.Phase(v1064, input.m_oscillator, v1067);
                                                                [[maybe_unused]] const auto v1070 = state.Coefficient(v1064, v1067);
                                                                const float v1071 = (v1065 * v1068);
                                                                [[maybe_unused]] const auto v1072 = state.Polar(v1071, v1069);
                                                                const float v1073 = (v1070.m_real + v1072.m_real);
                                                                const float v1074 = (v1070.m_imag + v1072.m_imag);
                                                                state.SetCoefficient(v1064, v1067, {v1073, v1074});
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
