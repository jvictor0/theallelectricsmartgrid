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
                        const size_t v18 = CodegenInteger::Add<size_t>(v15, 1);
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
                        const size_t v45 = CodegenInteger::Add<size_t>(v42, 1);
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
                        [[maybe_unused]] const auto v104 = state.NextPhase();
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
                    bool v150;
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
                            const size_t v117 = CodegenInteger::Add<size_t>(v110.m_value.m_bin, 1);
                            const bool v118 = (v117 < 2047);
                            bool v120;
                            size_t v121;
                            if (v118)
                            {
                                const size_t v119 = CodegenInteger::Add<size_t>(v110.m_value.m_bin, 1);
                                v120 = true;
                                v121 = v119;
                            }
                            else
                            {
                                v120 = false;
                                v121 = size_t{};
                            }

                            if (v120)
                            {
                                [[maybe_unused]] const auto v122 = state.Computed(v69, v121);
                                const bool v123 = (v122 == true);
                                if (v123)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v124 = state.Link(v69, v110.m_value.m_bin);
                                    [[maybe_unused]] const auto v125 = state.AnalysisPhase(v69, v121);
                                    [[maybe_unused]] const auto v126 = state.AnalysisPhase(v69, v110.m_value.m_bin);
                                    const float v127 = (v125 - v126);
                                    const double v128 = static_cast<double>(v127);
                                    const bool v129 = (v124.m_root == v110.m_value.m_bin);
                                    const bool v130 = (v129 == true);
                                    double v132;
                                    if (v130)
                                    {
                                        v132 = v128;
                                    }
                                    else
                                    {
                                        const double v131 = (v128 + v124.m_delta);
                                        v132 = v131;
                                    }

                                    state.Put(v69, v121, {v124.m_root, v132, false});
                                    [[maybe_unused]] const auto v133 = state.Magnitude(v69, v121);
                                    state.Push({v121, false, v133});
                                }

                            }
                            else
                            {
                            }

                            const bool v134 = (0 < v110.m_value.m_bin);
                            bool v136;
                            size_t v137;
                            if (v134)
                            {
                                const size_t v135 = (v110.m_value.m_bin < 1 ? 0 : v110.m_value.m_bin - 1);
                                v136 = true;
                                v137 = v135;
                            }
                            else
                            {
                                v136 = false;
                                v137 = size_t{};
                            }

                            if (v136)
                            {
                                [[maybe_unused]] const auto v138 = state.Computed(v69, v137);
                                const bool v139 = (v138 == true);
                                if (v139)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v140 = state.Link(v69, v110.m_value.m_bin);
                                    [[maybe_unused]] const auto v141 = state.AnalysisPhase(v69, v137);
                                    [[maybe_unused]] const auto v142 = state.AnalysisPhase(v69, v110.m_value.m_bin);
                                    const float v143 = (v141 - v142);
                                    const double v144 = static_cast<double>(v143);
                                    const bool v145 = (v140.m_root == v110.m_value.m_bin);
                                    const bool v146 = (v145 == true);
                                    double v148;
                                    if (v146)
                                    {
                                        v148 = v144;
                                    }
                                    else
                                    {
                                        const double v147 = (v144 + v140.m_delta);
                                        v148 = v147;
                                    }

                                    state.Put(v69, v137, {v140.m_root, v148, false});
                                    [[maybe_unused]] const auto v149 = state.Magnitude(v69, v137);
                                    state.Push({v137, false, v149});
                                }

                            }
                            else
                            {
                            }

                        }

                        v150 = false;
                    }
                    else
                    {
                        v150 = true;
                    }

                    if (v150)
                    {
                        break;
                    }
                }

            }

            state.ClearOutput();
            const size_t v151 = input.m_frame.m_count;
            struct loop_v152_Type
            {
            };

            [[maybe_unused]] loop_v152_Type loop_v152;
            for (std::size_t v153 = 0; v153 < v151; ++v153)
            {
                [[maybe_unused]] const auto v154 = state.Controls(v153);
                struct loop_v155_Type
                {
                };

                [[maybe_unused]] loop_v155_Type loop_v155;
                for (std::size_t v156 = 0; v156 < 3; ++v156)
                {
                    [[maybe_unused]] const auto v157 = state.GraphSize(v153);
                    struct loop_v158_Type
                    {
                    };

                    [[maybe_unused]] loop_v158_Type loop_v158;
                    for (std::size_t v159 = 0; v159 < v157; ++v159)
                    {
                        [[maybe_unused]] const auto v160 = state.VisitAt(v153, v159);
                        const bool v161 = (v160.m_link.m_root == v160.m_bin);
                        const bool v162 = (v161 == true);
                        if (v162)
                        {
                            [[maybe_unused]] const auto v163 = state.Phase(v153, v156, v160.m_bin);
                            [[maybe_unused]] const auto v164 = state.AnalysisPhase(v153, v160.m_bin);
                            [[maybe_unused]] const auto v165 = state.Gate(v153, v160.m_bin);
                            bool v167;
                            if (v165 == 0u)
                            {
                                v167 = false;
                            }
                            else
                            {
                                bool v166;
                                if (v165 == 1u)
                                {
                                    v166 = true;
                                }
                                else
                                {
                                    v166 = false;
                                }

                                v167 = v166;
                            }

                            const bool v168 = (v167 == true);
                            double v178;
                            if (v168)
                            {
                                const double v169 = static_cast<double>(v164);
                                v178 = v169;
                            }
                            else
                            {
                                const bool v170 = (v156 == 0);
                                float v174;
                                if (v170)
                                {
                                    v174 = 1.0f;
                                }
                                else
                                {
                                    const bool v171 = (v156 == 1);
                                    float v173;
                                    if (v171)
                                    {
                                        v173 = v154.m_unisonDetune;
                                    }
                                    else
                                    {
                                        const float v172 = (1.0f / v154.m_unisonDetune);
                                        v173 = v172;
                                    }

                                    v174 = v173;
                                }

                                const double v175 = static_cast<double>(v174);
                                const double v176 = (v160.m_link.m_delta * v175);
                                const double v177 = (v163 + v176);
                                v178 = v177;
                            }

                            state.SetPhase(v153, v156, v160.m_bin, v178);
                        }
                        else
                        {
                            [[maybe_unused]] const auto v179 = state.Phase(v153, v156, v160.m_link.m_root);
                            [[maybe_unused]] const auto v180 = state.Omega(v153, v160.m_link.m_root);
                            state.SetOmega(v153, v160.m_bin, v180);
                            const double v181 = (v179 + v160.m_link.m_delta);
                            state.SetPhase(v153, v156, v160.m_bin, v181);
                        }

                    }

                }

                const float v182 = (v154.m_fade * v154.m_fade);
                const float v183 = (v182 * v154.m_fade);
                const float v184 = (v183 * v154.m_fade);
                struct loop_v185_Type
                {
                };

                [[maybe_unused]] loop_v185_Type loop_v185;
                for (std::size_t v186 = 0; v186 < 3; ++v186)
                {
                    const bool v187 = (v186 == 0);
                    float v195;
                    if (v187)
                    {
                        const float v188 = (0x800000p-22f * v154.m_unisonGain);
                        const float v189 = (v188 * v154.m_unisonGain);
                        const float v190 = (v189 / 0xc00000p-22f);
                        const float v191 = (1.0f - v190);
                        const float v192 = std::sqrt(v191);
                        v195 = v192;
                    }
                    else
                    {
                        const float v193 = std::sqrt(0xc00000p-22f);
                        const float v194 = (v154.m_unisonGain / v193);
                        v195 = v194;
                    }

                    struct loop_v196_Type
                    {
                    };

                    [[maybe_unused]] loop_v196_Type loop_v196;
                    for (std::size_t v197 = 0; v197 < 2047; ++v197)
                    {
                        [[maybe_unused]] const auto v198 = state.SynthesisMagnitude(v153, v197);
                        [[maybe_unused]] const auto v199 = state.Phase(v153, v186, v197);
                        [[maybe_unused]] const auto v200 = state.Coefficient(v153, v197);
                        const float v201 = (1.0f - v184);
                        const bool v202 = (0.0f <= v201);
                        float v204;
                        if (v202)
                        {
                            const float v203 = (1.0f - v184);
                            v204 = v203;
                        }
                        else
                        {
                            v204 = 0.0f;
                        }

                        const float v205 = (v204 * v195);
                        const float v206 = (v205 * v198);
                        [[maybe_unused]] const auto v207 = state.Polar(v206, v199);
                        const float v208 = (v200.m_real + v207.m_real);
                        const float v209 = (v200.m_imag + v207.m_imag);
                        state.SetCoefficient(v153, v197, {v208, v209});
                    }

                    const std::int64_t v210 = CodegenInteger::FromIndex(1);
                    const bool v211 = (v154.m_shift.m_numerator == v210);
                    if (v211)
                    {
                        const std::int64_t v212 = CodegenInteger::FromIndex(1);
                        const bool v213 = (v154.m_shift.m_denominator == v212);
                        if (v213)
                        {
                            struct loop_v214_Type
                            {
                            };

                            [[maybe_unused]] loop_v214_Type loop_v214;
                            for (std::size_t v215 = 0; v215 < 2047; ++v215)
                            {
                                [[maybe_unused]] const auto v216 = state.SynthesisMagnitude(v153, v215);
                                [[maybe_unused]] const auto v217 = state.Phase(v153, v186, v215);
                                [[maybe_unused]] const auto v218 = state.Coefficient(v153, v215);
                                const bool v219 = (0.0f <= v184);
                                float v220;
                                if (v219)
                                {
                                    v220 = v184;
                                }
                                else
                                {
                                    v220 = 0.0f;
                                }

                                const float v221 = (v220 * v195);
                                const float v222 = (v221 * v216);
                                [[maybe_unused]] const auto v223 = state.Polar(v222, v217);
                                const float v224 = (v218.m_real + v223.m_real);
                                const float v225 = (v218.m_imag + v223.m_imag);
                                state.SetCoefficient(v153, v215, {v224, v225});
                            }

                        }
                        else
                        {
                            [[maybe_unused]] const auto v226 = state.Ratio({v154.m_shift.m_numerator, v154.m_shift.m_denominator});
                            [[maybe_unused]] const auto v227 = state.GraphSize(v153);
                            struct loop_v228_Type
                            {
                            };

                            [[maybe_unused]] loop_v228_Type loop_v228;
                            for (std::size_t v229 = 0; v229 < v227; ++v229)
                            {
                                [[maybe_unused]] const auto v230 = state.VisitAt(v153, v229);
                                const bool v231 = (v230.m_link.m_small == true);
                                if (v231)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v232 = state.Omega(v153, v230.m_link.m_root);
                                    const double v233 = (v232 * v226);
                                    const double v234 = (v233 * 0x10000000000000p-40);
                                    [[maybe_unused]] const auto v235 = state.Round(v234);
                                    const std::int64_t v236 = CodegenInteger::FromIndex(1);
                                    const bool v237 = (v236 <= v235);
                                    std::int64_t v239;
                                    if (v237)
                                    {
                                        v239 = v235;
                                    }
                                    else
                                    {
                                        const std::int64_t v238 = CodegenInteger::FromIndex(1);
                                        v239 = v238;
                                    }

                                    const std::int64_t v240 = CodegenInteger::FromIndex(4096);
                                    const std::int64_t v241 = CodegenInteger::FromIndex(1);
                                    const std::int64_t v242 = CodegenInteger::Subtract(v240, v241);
                                    const bool v243 = (v239 <= v242);
                                    std::int64_t v251;
                                    if (v243)
                                    {
                                        const std::int64_t v244 = CodegenInteger::FromIndex(1);
                                        const bool v245 = (v244 <= v235);
                                        std::int64_t v247;
                                        if (v245)
                                        {
                                            v247 = v235;
                                        }
                                        else
                                        {
                                            const std::int64_t v246 = CodegenInteger::FromIndex(1);
                                            v247 = v246;
                                        }

                                        v251 = v247;
                                    }
                                    else
                                    {
                                        const std::int64_t v248 = CodegenInteger::FromIndex(4096);
                                        const std::int64_t v249 = CodegenInteger::FromIndex(1);
                                        const std::int64_t v250 = CodegenInteger::Subtract(v248, v249);
                                        v251 = v250;
                                    }

                                    [[maybe_unused]] const auto v252 = state.Phase(v153, v186, v230.m_link.m_root);
                                    const double v253 = (v252 * v226);
                                    const bool v254 = (v230.m_link.m_root == v230.m_bin);
                                    const bool v255 = (v254 == true);
                                    std::int64_t v262;
                                    if (v255)
                                    {
                                        v262 = v251;
                                    }
                                    else
                                    {
                                        const size_t v256 = CodegenInteger::Add<size_t>(v230.m_link.m_root, 1);
                                        const std::int64_t v257 = CodegenInteger::FromIndex(v256);
                                        const std::int64_t v258 = CodegenInteger::Subtract(v251, v257);
                                        const size_t v259 = CodegenInteger::Add<size_t>(v230.m_bin, 1);
                                        const std::int64_t v260 = CodegenInteger::FromIndex(v259);
                                        const std::int64_t v261 = CodegenInteger::Add<std::int64_t>(v258, v260);
                                        v262 = v261;
                                    }

                                    const bool v263 = (v230.m_link.m_root == v230.m_bin);
                                    const bool v264 = (v263 == true);
                                    double v266;
                                    if (v264)
                                    {
                                        v266 = v253;
                                    }
                                    else
                                    {
                                        const double v265 = (v253 + v230.m_link.m_delta);
                                        v266 = v265;
                                    }

                                    const std::int64_t v267 = CodegenInteger::FromIndex(0);
                                    const bool v268 = (v267 < v262);
                                    bool v269;
                                    if (v268)
                                    {
                                        v269 = true;
                                    }
                                    else
                                    {
                                        v269 = false;
                                    }

                                    bool v290;
                                    size_t v291;
                                    if (v269)
                                    {
                                        const std::int64_t v270 = CodegenInteger::FromIndex(2048);
                                        const bool v271 = (v262 < v270);
                                        bool v272;
                                        if (v271)
                                        {
                                            v272 = true;
                                        }
                                        else
                                        {
                                            v272 = false;
                                        }

                                        bool v288;
                                        size_t v289;
                                        if (v272)
                                        {
                                            const size_t v273 = CodegenInteger::ToIndex(v262);
                                            const size_t v274 = (v273 < 1 ? 0 : v273 - 1);
                                            const size_t v275 = CodegenInteger::Add<size_t>(v274, 1);
                                            const float v276 = static_cast<float>(v275);
                                            const float v277 = (v276 / 0x800000p-11f);
                                            const double v278 = static_cast<double>(v277);
                                            const double v279 = (v233 - v278);
                                            const double v280 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                            const bool v281 = (v280 < v279);
                                            bool v286;
                                            size_t v287;
                                            if (v281)
                                            {
                                                v286 = false;
                                                v287 = size_t{};
                                            }
                                            else
                                            {
                                                const double v282 = (-v279);
                                                const bool v283 = (v280 < v282);
                                                bool v284;
                                                size_t v285;
                                                if (v283)
                                                {
                                                    v284 = false;
                                                    v285 = size_t{};
                                                }
                                                else
                                                {
                                                    v284 = true;
                                                    v285 = v274;
                                                }

                                                v286 = v284;
                                                v287 = v285;
                                            }

                                            v288 = v286;
                                            v289 = v287;
                                        }
                                        else
                                        {
                                            v288 = false;
                                            v289 = size_t{};
                                        }

                                        v290 = v288;
                                        v291 = v289;
                                    }
                                    else
                                    {
                                        v290 = false;
                                        v291 = size_t{};
                                    }

                                    if (v290)
                                    {
                                        [[maybe_unused]] const auto v292 = state.SynthesisMagnitude(v153, v230.m_bin);
                                        [[maybe_unused]] const auto v293 = state.Coefficient(v153, v291);
                                        const bool v294 = (0.0f <= v184);
                                        float v295;
                                        if (v294)
                                        {
                                            v295 = v184;
                                        }
                                        else
                                        {
                                            v295 = 0.0f;
                                        }

                                        const float v296 = (v295 * v195);
                                        const float v297 = (v296 * v292);
                                        [[maybe_unused]] const auto v298 = state.Polar(v297, v266);
                                        const float v299 = (v293.m_real + v298.m_real);
                                        const float v300 = (v293.m_imag + v298.m_imag);
                                        state.SetCoefficient(v153, v291, {v299, v300});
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
                        [[maybe_unused]] const auto v301 = state.Ratio({v154.m_shift.m_numerator, v154.m_shift.m_denominator});
                        [[maybe_unused]] const auto v302 = state.GraphSize(v153);
                        struct loop_v303_Type
                        {
                        };

                        [[maybe_unused]] loop_v303_Type loop_v303;
                        for (std::size_t v304 = 0; v304 < v302; ++v304)
                        {
                            [[maybe_unused]] const auto v305 = state.VisitAt(v153, v304);
                            const bool v306 = (v305.m_link.m_small == true);
                            if (v306)
                            {
                            }
                            else
                            {
                                [[maybe_unused]] const auto v307 = state.Omega(v153, v305.m_link.m_root);
                                const double v308 = (v307 * v301);
                                const double v309 = (v308 * 0x10000000000000p-40);
                                [[maybe_unused]] const auto v310 = state.Round(v309);
                                const std::int64_t v311 = CodegenInteger::FromIndex(1);
                                const bool v312 = (v311 <= v310);
                                std::int64_t v314;
                                if (v312)
                                {
                                    v314 = v310;
                                }
                                else
                                {
                                    const std::int64_t v313 = CodegenInteger::FromIndex(1);
                                    v314 = v313;
                                }

                                const std::int64_t v315 = CodegenInteger::FromIndex(4096);
                                const std::int64_t v316 = CodegenInteger::FromIndex(1);
                                const std::int64_t v317 = CodegenInteger::Subtract(v315, v316);
                                const bool v318 = (v314 <= v317);
                                std::int64_t v326;
                                if (v318)
                                {
                                    const std::int64_t v319 = CodegenInteger::FromIndex(1);
                                    const bool v320 = (v319 <= v310);
                                    std::int64_t v322;
                                    if (v320)
                                    {
                                        v322 = v310;
                                    }
                                    else
                                    {
                                        const std::int64_t v321 = CodegenInteger::FromIndex(1);
                                        v322 = v321;
                                    }

                                    v326 = v322;
                                }
                                else
                                {
                                    const std::int64_t v323 = CodegenInteger::FromIndex(4096);
                                    const std::int64_t v324 = CodegenInteger::FromIndex(1);
                                    const std::int64_t v325 = CodegenInteger::Subtract(v323, v324);
                                    v326 = v325;
                                }

                                [[maybe_unused]] const auto v327 = state.Phase(v153, v186, v305.m_link.m_root);
                                const double v328 = (v327 * v301);
                                const bool v329 = (v305.m_link.m_root == v305.m_bin);
                                const bool v330 = (v329 == true);
                                std::int64_t v337;
                                if (v330)
                                {
                                    v337 = v326;
                                }
                                else
                                {
                                    const size_t v331 = CodegenInteger::Add<size_t>(v305.m_link.m_root, 1);
                                    const std::int64_t v332 = CodegenInteger::FromIndex(v331);
                                    const std::int64_t v333 = CodegenInteger::Subtract(v326, v332);
                                    const size_t v334 = CodegenInteger::Add<size_t>(v305.m_bin, 1);
                                    const std::int64_t v335 = CodegenInteger::FromIndex(v334);
                                    const std::int64_t v336 = CodegenInteger::Add<std::int64_t>(v333, v335);
                                    v337 = v336;
                                }

                                const bool v338 = (v305.m_link.m_root == v305.m_bin);
                                const bool v339 = (v338 == true);
                                double v341;
                                if (v339)
                                {
                                    v341 = v328;
                                }
                                else
                                {
                                    const double v340 = (v328 + v305.m_link.m_delta);
                                    v341 = v340;
                                }

                                const std::int64_t v342 = CodegenInteger::FromIndex(0);
                                const bool v343 = (v342 < v337);
                                bool v344;
                                if (v343)
                                {
                                    v344 = true;
                                }
                                else
                                {
                                    v344 = false;
                                }

                                bool v365;
                                size_t v366;
                                if (v344)
                                {
                                    const std::int64_t v345 = CodegenInteger::FromIndex(2048);
                                    const bool v346 = (v337 < v345);
                                    bool v347;
                                    if (v346)
                                    {
                                        v347 = true;
                                    }
                                    else
                                    {
                                        v347 = false;
                                    }

                                    bool v363;
                                    size_t v364;
                                    if (v347)
                                    {
                                        const size_t v348 = CodegenInteger::ToIndex(v337);
                                        const size_t v349 = (v348 < 1 ? 0 : v348 - 1);
                                        const size_t v350 = CodegenInteger::Add<size_t>(v349, 1);
                                        const float v351 = static_cast<float>(v350);
                                        const float v352 = (v351 / 0x800000p-11f);
                                        const double v353 = static_cast<double>(v352);
                                        const double v354 = (v308 - v353);
                                        const double v355 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                        const bool v356 = (v355 < v354);
                                        bool v361;
                                        size_t v362;
                                        if (v356)
                                        {
                                            v361 = false;
                                            v362 = size_t{};
                                        }
                                        else
                                        {
                                            const double v357 = (-v354);
                                            const bool v358 = (v355 < v357);
                                            bool v359;
                                            size_t v360;
                                            if (v358)
                                            {
                                                v359 = false;
                                                v360 = size_t{};
                                            }
                                            else
                                            {
                                                v359 = true;
                                                v360 = v349;
                                            }

                                            v361 = v359;
                                            v362 = v360;
                                        }

                                        v363 = v361;
                                        v364 = v362;
                                    }
                                    else
                                    {
                                        v363 = false;
                                        v364 = size_t{};
                                    }

                                    v365 = v363;
                                    v366 = v364;
                                }
                                else
                                {
                                    v365 = false;
                                    v366 = size_t{};
                                }

                                if (v365)
                                {
                                    [[maybe_unused]] const auto v367 = state.SynthesisMagnitude(v153, v305.m_bin);
                                    [[maybe_unused]] const auto v368 = state.Coefficient(v153, v366);
                                    const bool v369 = (0.0f <= v184);
                                    float v370;
                                    if (v369)
                                    {
                                        v370 = v184;
                                    }
                                    else
                                    {
                                        v370 = 0.0f;
                                    }

                                    const float v371 = (v370 * v195);
                                    const float v372 = (v371 * v367);
                                    [[maybe_unused]] const auto v373 = state.Polar(v372, v341);
                                    const float v374 = (v368.m_real + v373.m_real);
                                    const float v375 = (v368.m_imag + v373.m_imag);
                                    state.SetCoefficient(v153, v366, {v374, v375});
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
            const size_t v376 = input.m_frame.m_frameSize;
            struct loop_v377_Type
            {
            };

            [[maybe_unused]] loop_v377_Type loop_v377;
            for (std::size_t v378 = 0; v378 < v376; ++v378)
            {
                [[maybe_unused]] const auto v379 = state.Window(v378);
                const size_t v380 = input.m_frame.m_count;
                struct loop_v381_Type
                {
                };

                [[maybe_unused]] loop_v381_Type loop_v381;
                for (std::size_t v382 = 0; v382 < v380; ++v382)
                {
                    [[maybe_unused]] const auto v383 = state.GetSample(v382, v378);
                    const float v384 = (v383 * v379);
                    state.PutSample(v382, v378, v384);
                }

            }

        }
        else
        {
            if (input.m_frame.m_stage == 1u)
            {
                state.FFT(false);
                const size_t v385 = input.m_frame.m_count;
                struct loop_v386_Type
                {
                };

                [[maybe_unused]] loop_v386_Type loop_v386;
                for (std::size_t v387 = 0; v387 < v385; ++v387)
                {
                    [[maybe_unused]] const auto v388 = state.SlewCutoff(v387);
                    const bool v389 = (0x800000p-24f <= v388);
                    if (v389)
                    {
                        struct loop_v390_Type
                        {
                        };

                        [[maybe_unused]] loop_v390_Type loop_v390;
                        for (std::size_t v391 = 0; v391 < 2047; ++v391)
                        {
                            [[maybe_unused]] const auto v392 = state.Measurement(v387, v391);
                            [[maybe_unused]] const auto v393 = state.PreviousPhase(v387, v391);
                            const size_t v394 = CodegenInteger::Add<size_t>(v391, 1);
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
                            state.SetCurrent(v387, v391, {v392.m_magnitude, v392.m_phase}, v409);
                            [[maybe_unused]] const auto v410 = state.SynthesisMagnitude(v387, v391);
                            const bool v411 = (v410 < v392.m_magnitude);
                            float v415;
                            if (v411)
                            {
                                const float v412 = (v392.m_magnitude - v410);
                                const float v413 = (v412 * 1.0f);
                                const float v414 = (v410 + v413);
                                v415 = v414;
                            }
                            else
                            {
                                v415 = v392.m_magnitude;
                            }

                            state.SetMagnitude(v387, v391, v415);
                        }

                    }
                    else
                    {
                        [[maybe_unused]] const auto v416 = state.SlewCoefficient(v388);
                        struct loop_v417_Type
                        {
                        };

                        [[maybe_unused]] loop_v417_Type loop_v417;
                        for (std::size_t v418 = 0; v418 < 2047; ++v418)
                        {
                            [[maybe_unused]] const auto v419 = state.Measurement(v387, v418);
                            [[maybe_unused]] const auto v420 = state.PreviousPhase(v387, v418);
                            const size_t v421 = CodegenInteger::Add<size_t>(v418, 1);
                            const float v422 = static_cast<float>(v421);
                            const float v423 = (v422 / 0x800000p-11f);
                            const double v424 = static_cast<double>(v423);
                            const double v425 = static_cast<double>(v419.m_phase);
                            const double v426 = static_cast<double>(v420);
                            const double v427 = (v425 - v426);
                            const double v428 = (v424 * 0x10000000000000p-42);
                            const double v429 = (v427 - v428);
                            const double v430 = std::floor(v429);
                            const double v431 = (v429 - v430);
                            const bool v432 = (0x10000000000000p-53 < v431);
                            double v434;
                            if (v432)
                            {
                                const double v433 = (v431 - 1.0);
                                v434 = v433;
                            }
                            else
                            {
                                v434 = v431;
                            }

                            const double v435 = (v434 / 0x10000000000000p-42);
                            const double v436 = (v435 + v424);
                            state.SetCurrent(v387, v418, {v419.m_magnitude, v419.m_phase}, v436);
                            [[maybe_unused]] const auto v437 = state.SynthesisMagnitude(v387, v418);
                            const bool v438 = (v437 < v419.m_magnitude);
                            float v442;
                            if (v438)
                            {
                                const float v439 = (v419.m_magnitude - v437);
                                const float v440 = (v439 * v416);
                                const float v441 = (v437 + v440);
                                v442 = v441;
                            }
                            else
                            {
                                v442 = v419.m_magnitude;
                            }

                            state.SetMagnitude(v387, v418, v442);
                        }

                    }

                }

                const size_t v443 = input.m_frame.m_count;
                struct loop_v444_Type
                {
                };

                [[maybe_unused]] loop_v444_Type loop_v444;
                for (std::size_t v445 = 0; v445 < v443; ++v445)
                {
                    state.ClearOrder(v445);
                    [[maybe_unused]] float loop_v446;
                    loop_v446 = 0.0f;
                    for (std::size_t v447 = 0; v447 < 2047; ++v447)
                    {
                        [[maybe_unused]] const auto v448 = state.Magnitude(v445, v447);
                        [[maybe_unused]] const auto v449 = state.PreviousMagnitude(v445, v447);
                        const bool v450 = (loop_v446 <= v448);
                        float v451;
                        if (v450)
                        {
                            v451 = v448;
                        }
                        else
                        {
                            v451 = loop_v446;
                        }

                        const bool v452 = (v451 <= v449);
                        float v455;
                        if (v452)
                        {
                            v455 = v449;
                        }
                        else
                        {
                            const bool v453 = (loop_v446 <= v448);
                            float v454;
                            if (v453)
                            {
                                v454 = v448;
                            }
                            else
                            {
                                v454 = loop_v446;
                            }

                            v455 = v454;
                        }

                        loop_v446 = v455;
                    }

                    const bool v456 = (input.m_schmitt == true);
                    double v457;
                    if (v456)
                    {
                        v457 = 0x10763f01e8e5aep-64;
                    }
                    else
                    {
                        v457 = input.m_fixedFloor;
                    }

                    const double v458 = static_cast<double>(loop_v446);
                    const double v459 = (v458 * v457);
                    const float v460 = static_cast<float>(v459);
                    const double v461 = static_cast<double>(loop_v446);
                    const double v462 = (v461 * 0x10624dd2f1a9fcp-62);
                    const float v463 = static_cast<float>(v462);
                    struct loop_v464_Type
                    {
                    };

                    [[maybe_unused]] loop_v464_Type loop_v464;
                    for (std::size_t v465 = 0; v465 < 2047; ++v465)
                    {
                        [[maybe_unused]] const auto v466 = state.Magnitude(v445, v465);
                        [[maybe_unused]] const auto v467 = state.Gate(v445, v465);
                        const bool v468 = (input.m_schmitt == true);
                        unsigned v479;
                        if (v468)
                        {
                            const bool v469 = (v466 <= 0.0f);
                            unsigned v476;
                            if (v469)
                            {
                                v476 = 0u;
                            }
                            else
                            {
                                const bool v470 = (v466 < v460);
                                unsigned v475;
                                if (v470)
                                {
                                    v475 = 0u;
                                }
                                else
                                {
                                    unsigned v474;
                                    if (v467 == 0u)
                                    {
                                        const bool v471 = (v463 < v466);
                                        unsigned v472;
                                        if (v471)
                                        {
                                            v472 = 1u;
                                        }
                                        else
                                        {
                                            v472 = 0u;
                                        }

                                        v474 = v472;
                                    }
                                    else
                                    {
                                        unsigned v473;
                                        if (v467 == 1u)
                                        {
                                            v473 = 2u;
                                        }
                                        else
                                        {
                                            v473 = 2u;
                                        }

                                        v474 = v473;
                                    }

                                    v475 = v474;
                                }

                                v476 = v475;
                            }

                            v479 = v476;
                        }
                        else
                        {
                            const bool v477 = (v466 < v460);
                            unsigned v478;
                            if (v477)
                            {
                                v478 = 0u;
                            }
                            else
                            {
                                v478 = 2u;
                            }

                            v479 = v478;
                        }

                        state.SetGate(v445, v465, v479);
                        if (v479 == 0u)
                        {
                            [[maybe_unused]] const auto v480 = state.NextPhase();
                            const double v481 = static_cast<double>(v480);
                            state.Put(v445, v465, {v465, v481, true});
                        }
                        else
                        {
                            if (v479 == 1u)
                            {
                                [[maybe_unused]] const auto v482 = state.PreviousMagnitude(v445, v465);
                                state.Push({v465, true, v482});
                            }
                            else
                            {
                                [[maybe_unused]] const auto v483 = state.PreviousMagnitude(v445, v465);
                                state.Push({v465, true, v483});
                            }

                        }

                    }

                    struct loop_v484_Type
                    {
                    };

                    [[maybe_unused]] loop_v484_Type loop_v484;
                    for (std::size_t v485 = 0; v485 < 4094; ++v485)
                    {
                        [[maybe_unused]] const auto v486 = state.Pop();
                        bool v526;
                        if (v486.m_present)
                        {
                            const bool v487 = (v486.m_value.m_previous == true);
                            if (v487)
                            {
                                [[maybe_unused]] const auto v488 = state.Computed(v445, v486.m_value.m_bin);
                                const bool v489 = (v488 == true);
                                if (v489)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v490 = state.Omega(v445, v486.m_value.m_bin);
                                    const double v491 = (v490 * 0x10000000000000p-42);
                                    state.Put(v445, v486.m_value.m_bin, {v486.m_value.m_bin, v491, false});
                                    [[maybe_unused]] const auto v492 = state.Magnitude(v445, v486.m_value.m_bin);
                                    state.Push({v486.m_value.m_bin, false, v492});
                                }

                            }
                            else
                            {
                                const size_t v493 = CodegenInteger::Add<size_t>(v486.m_value.m_bin, 1);
                                const bool v494 = (v493 < 2047);
                                bool v496;
                                size_t v497;
                                if (v494)
                                {
                                    const size_t v495 = CodegenInteger::Add<size_t>(v486.m_value.m_bin, 1);
                                    v496 = true;
                                    v497 = v495;
                                }
                                else
                                {
                                    v496 = false;
                                    v497 = size_t{};
                                }

                                if (v496)
                                {
                                    [[maybe_unused]] const auto v498 = state.Computed(v445, v497);
                                    const bool v499 = (v498 == true);
                                    if (v499)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v500 = state.Link(v445, v486.m_value.m_bin);
                                        [[maybe_unused]] const auto v501 = state.AnalysisPhase(v445, v497);
                                        [[maybe_unused]] const auto v502 = state.AnalysisPhase(v445, v486.m_value.m_bin);
                                        const float v503 = (v501 - v502);
                                        const double v504 = static_cast<double>(v503);
                                        const bool v505 = (v500.m_root == v486.m_value.m_bin);
                                        const bool v506 = (v505 == true);
                                        double v508;
                                        if (v506)
                                        {
                                            v508 = v504;
                                        }
                                        else
                                        {
                                            const double v507 = (v504 + v500.m_delta);
                                            v508 = v507;
                                        }

                                        state.Put(v445, v497, {v500.m_root, v508, false});
                                        [[maybe_unused]] const auto v509 = state.Magnitude(v445, v497);
                                        state.Push({v497, false, v509});
                                    }

                                }
                                else
                                {
                                }

                                const bool v510 = (0 < v486.m_value.m_bin);
                                bool v512;
                                size_t v513;
                                if (v510)
                                {
                                    const size_t v511 = (v486.m_value.m_bin < 1 ? 0 : v486.m_value.m_bin - 1);
                                    v512 = true;
                                    v513 = v511;
                                }
                                else
                                {
                                    v512 = false;
                                    v513 = size_t{};
                                }

                                if (v512)
                                {
                                    [[maybe_unused]] const auto v514 = state.Computed(v445, v513);
                                    const bool v515 = (v514 == true);
                                    if (v515)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v516 = state.Link(v445, v486.m_value.m_bin);
                                        [[maybe_unused]] const auto v517 = state.AnalysisPhase(v445, v513);
                                        [[maybe_unused]] const auto v518 = state.AnalysisPhase(v445, v486.m_value.m_bin);
                                        const float v519 = (v517 - v518);
                                        const double v520 = static_cast<double>(v519);
                                        const bool v521 = (v516.m_root == v486.m_value.m_bin);
                                        const bool v522 = (v521 == true);
                                        double v524;
                                        if (v522)
                                        {
                                            v524 = v520;
                                        }
                                        else
                                        {
                                            const double v523 = (v520 + v516.m_delta);
                                            v524 = v523;
                                        }

                                        state.Put(v445, v513, {v516.m_root, v524, false});
                                        [[maybe_unused]] const auto v525 = state.Magnitude(v445, v513);
                                        state.Push({v513, false, v525});
                                    }

                                }
                                else
                                {
                                }

                            }

                            v526 = false;
                        }
                        else
                        {
                            v526 = true;
                        }

                        if (v526)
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
                    const size_t v527 = input.m_frame.m_count;
                    struct loop_v528_Type
                    {
                    };

                    [[maybe_unused]] loop_v528_Type loop_v528;
                    for (std::size_t v529 = 0; v529 < v527; ++v529)
                    {
                        struct loop_v530_Type
                        {
                        };

                        [[maybe_unused]] loop_v530_Type loop_v530;
                        for (std::size_t v531 = 0; v531 < 2047; ++v531)
                        {
                            [[maybe_unused]] const auto v532 = state.Measurement(v529, v531);
                            state.SetPrevious(v529, v531, {v532.m_magnitude, v532.m_phase});
                        }

                    }

                }
                else
                {
                    if (input.m_frame.m_stage == 3u)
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
                                [[maybe_unused]] const auto v538 = state.Measurement(v535, v537);
                                state.SetPrevious(v535, v537, {v538.m_magnitude, v538.m_phase});
                            }

                        }

                    }
                    else
                    {
                        if (input.m_frame.m_stage == 4u)
                        {
                            const size_t v539 = input.m_frame.m_count;
                            struct loop_v540_Type
                            {
                            };

                            [[maybe_unused]] loop_v540_Type loop_v540;
                            for (std::size_t v541 = 0; v541 < v539; ++v541)
                            {
                                [[maybe_unused]] const auto v542 = state.SlewCutoff(v541);
                                const bool v543 = (0x800000p-24f <= v542);
                                if (v543)
                                {
                                    struct loop_v544_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v544_Type loop_v544;
                                    for (std::size_t v545 = 0; v545 < 2047; ++v545)
                                    {
                                        [[maybe_unused]] const auto v546 = state.Measurement(v541, v545);
                                        [[maybe_unused]] const auto v547 = state.PreviousPhase(v541, v545);
                                        const size_t v548 = CodegenInteger::Add<size_t>(v545, 1);
                                        const float v549 = static_cast<float>(v548);
                                        const float v550 = (v549 / 0x800000p-11f);
                                        const double v551 = static_cast<double>(v550);
                                        const double v552 = static_cast<double>(v546.m_phase);
                                        const double v553 = static_cast<double>(v547);
                                        const double v554 = (v552 - v553);
                                        const double v555 = (v551 * 0x10000000000000p-42);
                                        const double v556 = (v554 - v555);
                                        const double v557 = std::floor(v556);
                                        const double v558 = (v556 - v557);
                                        const bool v559 = (0x10000000000000p-53 < v558);
                                        double v561;
                                        if (v559)
                                        {
                                            const double v560 = (v558 - 1.0);
                                            v561 = v560;
                                        }
                                        else
                                        {
                                            v561 = v558;
                                        }

                                        const double v562 = (v561 / 0x10000000000000p-42);
                                        const double v563 = (v562 + v551);
                                        state.SetCurrent(v541, v545, {v546.m_magnitude, v546.m_phase}, v563);
                                        [[maybe_unused]] const auto v564 = state.SynthesisMagnitude(v541, v545);
                                        const bool v565 = (v564 < v546.m_magnitude);
                                        float v569;
                                        if (v565)
                                        {
                                            const float v566 = (v546.m_magnitude - v564);
                                            const float v567 = (v566 * 1.0f);
                                            const float v568 = (v564 + v567);
                                            v569 = v568;
                                        }
                                        else
                                        {
                                            v569 = v546.m_magnitude;
                                        }

                                        state.SetMagnitude(v541, v545, v569);
                                    }

                                }
                                else
                                {
                                    [[maybe_unused]] const auto v570 = state.SlewCoefficient(v542);
                                    struct loop_v571_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v571_Type loop_v571;
                                    for (std::size_t v572 = 0; v572 < 2047; ++v572)
                                    {
                                        [[maybe_unused]] const auto v573 = state.Measurement(v541, v572);
                                        [[maybe_unused]] const auto v574 = state.PreviousPhase(v541, v572);
                                        const size_t v575 = CodegenInteger::Add<size_t>(v572, 1);
                                        const float v576 = static_cast<float>(v575);
                                        const float v577 = (v576 / 0x800000p-11f);
                                        const double v578 = static_cast<double>(v577);
                                        const double v579 = static_cast<double>(v573.m_phase);
                                        const double v580 = static_cast<double>(v574);
                                        const double v581 = (v579 - v580);
                                        const double v582 = (v578 * 0x10000000000000p-42);
                                        const double v583 = (v581 - v582);
                                        const double v584 = std::floor(v583);
                                        const double v585 = (v583 - v584);
                                        const bool v586 = (0x10000000000000p-53 < v585);
                                        double v588;
                                        if (v586)
                                        {
                                            const double v587 = (v585 - 1.0);
                                            v588 = v587;
                                        }
                                        else
                                        {
                                            v588 = v585;
                                        }

                                        const double v589 = (v588 / 0x10000000000000p-42);
                                        const double v590 = (v589 + v578);
                                        state.SetCurrent(v541, v572, {v573.m_magnitude, v573.m_phase}, v590);
                                        [[maybe_unused]] const auto v591 = state.SynthesisMagnitude(v541, v572);
                                        const bool v592 = (v591 < v573.m_magnitude);
                                        float v596;
                                        if (v592)
                                        {
                                            const float v593 = (v573.m_magnitude - v591);
                                            const float v594 = (v593 * v570);
                                            const float v595 = (v591 + v594);
                                            v596 = v595;
                                        }
                                        else
                                        {
                                            v596 = v573.m_magnitude;
                                        }

                                        state.SetMagnitude(v541, v572, v596);
                                    }

                                }

                            }

                        }
                        else
                        {
                            if (input.m_frame.m_stage == 5u)
                            {
                                const size_t v597 = input.m_frame.m_count;
                                struct loop_v598_Type
                                {
                                };

                                [[maybe_unused]] loop_v598_Type loop_v598;
                                for (std::size_t v599 = 0; v599 < v597; ++v599)
                                {
                                    struct loop_v600_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v600_Type loop_v600;
                                    for (std::size_t v601 = 0; v601 < 2047; ++v601)
                                    {
                                        [[maybe_unused]] const auto v602 = state.Current(v599, v601);
                                        state.SetPrevious(v599, v601, {v602.m_magnitude, v602.m_phase});
                                    }

                                }

                            }
                            else
                            {
                                if (input.m_frame.m_stage == 6u)
                                {
                                    const size_t v603 = input.m_frame.m_count;
                                    struct loop_v604_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v604_Type loop_v604;
                                    for (std::size_t v605 = 0; v605 < v603; ++v605)
                                    {
                                        [[maybe_unused]] const auto v606 = state.Current(v605, input.m_frame.m_bin);
                                        [[maybe_unused]] const auto v607 = state.PreviousPhase(v605, input.m_frame.m_bin);
                                        const size_t v608 = CodegenInteger::Add<size_t>(input.m_frame.m_bin, 1);
                                        const float v609 = static_cast<float>(v608);
                                        const float v610 = (v609 / 0x800000p-11f);
                                        const double v611 = static_cast<double>(v610);
                                        const double v612 = static_cast<double>(v606.m_phase);
                                        const double v613 = static_cast<double>(v607);
                                        const double v614 = (v612 - v613);
                                        const double v615 = (v611 * 0x10000000000000p-42);
                                        const double v616 = (v614 - v615);
                                        const double v617 = std::floor(v616);
                                        const double v618 = (v616 - v617);
                                        const bool v619 = (0x10000000000000p-53 < v618);
                                        double v621;
                                        if (v619)
                                        {
                                            const double v620 = (v618 - 1.0);
                                            v621 = v620;
                                        }
                                        else
                                        {
                                            v621 = v618;
                                        }

                                        const double v622 = (v621 / 0x10000000000000p-42);
                                        const double v623 = (v622 + v611);
                                        state.SetCurrent(v605, input.m_frame.m_bin, {v606.m_magnitude, v606.m_phase}, v623);
                                    }

                                }
                                else
                                {
                                    if (input.m_frame.m_stage == 7u)
                                    {
                                        const size_t v624 = input.m_frame.m_count;
                                        struct loop_v625_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v625_Type loop_v625;
                                        for (std::size_t v626 = 0; v626 < v624; ++v626)
                                        {
                                            state.ClearAnalysisMagnitude(v626);
                                            state.ClearPreviousMagnitude(v626);
                                            state.ClearAnalysisPhase(v626);
                                            state.ClearPreviousPhase(v626);
                                            state.ClearOmega(v626);
                                            struct loop_v627_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v627_Type loop_v627;
                                            for (std::size_t v628 = 0; v628 < 3; ++v628)
                                            {
                                                state.ClearOscillatorPhase(v626, v628);
                                            }

                                            state.ClearGates(v626);
                                            state.ClearOrder(v626);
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
                                            struct loop_v629_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v629_Type loop_v629;
                                            for (std::size_t v630 = 0; v630 < 3; ++v630)
                                            {
                                                state.ClearOscillatorPhase(input.m_frame.m_lane, v630);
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
                                                const size_t v631 = input.m_frame.m_count;
                                                struct loop_v632_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v632_Type loop_v632;
                                                for (std::size_t v633 = 0; v633 < v631; ++v633)
                                                {
                                                    state.SetSlewCutoff(v633, input.m_slewUp[v633]);
                                                }

                                                state.FFT(false);
                                                const size_t v634 = input.m_frame.m_count;
                                                struct loop_v635_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v635_Type loop_v635;
                                                for (std::size_t v636 = 0; v636 < v634; ++v636)
                                                {
                                                    [[maybe_unused]] const auto v637 = state.SlewCutoff(v636);
                                                    const bool v638 = (0x800000p-24f <= v637);
                                                    if (v638)
                                                    {
                                                        struct loop_v639_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v639_Type loop_v639;
                                                        for (std::size_t v640 = 0; v640 < 2047; ++v640)
                                                        {
                                                            [[maybe_unused]] const auto v641 = state.Measurement(v636, v640);
                                                            [[maybe_unused]] const auto v642 = state.PreviousPhase(v636, v640);
                                                            const size_t v643 = CodegenInteger::Add<size_t>(v640, 1);
                                                            const float v644 = static_cast<float>(v643);
                                                            const float v645 = (v644 / 0x800000p-11f);
                                                            const double v646 = static_cast<double>(v645);
                                                            const double v647 = static_cast<double>(v641.m_phase);
                                                            const double v648 = static_cast<double>(v642);
                                                            const double v649 = (v647 - v648);
                                                            const double v650 = (v646 * 0x10000000000000p-42);
                                                            const double v651 = (v649 - v650);
                                                            const double v652 = std::floor(v651);
                                                            const double v653 = (v651 - v652);
                                                            const bool v654 = (0x10000000000000p-53 < v653);
                                                            double v656;
                                                            if (v654)
                                                            {
                                                                const double v655 = (v653 - 1.0);
                                                                v656 = v655;
                                                            }
                                                            else
                                                            {
                                                                v656 = v653;
                                                            }

                                                            const double v657 = (v656 / 0x10000000000000p-42);
                                                            const double v658 = (v657 + v646);
                                                            state.SetCurrent(v636, v640, {v641.m_magnitude, v641.m_phase}, v658);
                                                            [[maybe_unused]] const auto v659 = state.SynthesisMagnitude(v636, v640);
                                                            const bool v660 = (v659 < v641.m_magnitude);
                                                            float v664;
                                                            if (v660)
                                                            {
                                                                const float v661 = (v641.m_magnitude - v659);
                                                                const float v662 = (v661 * 1.0f);
                                                                const float v663 = (v659 + v662);
                                                                v664 = v663;
                                                            }
                                                            else
                                                            {
                                                                v664 = v641.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v636, v640, v664);
                                                        }

                                                    }
                                                    else
                                                    {
                                                        [[maybe_unused]] const auto v665 = state.SlewCoefficient(v637);
                                                        struct loop_v666_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v666_Type loop_v666;
                                                        for (std::size_t v667 = 0; v667 < 2047; ++v667)
                                                        {
                                                            [[maybe_unused]] const auto v668 = state.Measurement(v636, v667);
                                                            [[maybe_unused]] const auto v669 = state.PreviousPhase(v636, v667);
                                                            const size_t v670 = CodegenInteger::Add<size_t>(v667, 1);
                                                            const float v671 = static_cast<float>(v670);
                                                            const float v672 = (v671 / 0x800000p-11f);
                                                            const double v673 = static_cast<double>(v672);
                                                            const double v674 = static_cast<double>(v668.m_phase);
                                                            const double v675 = static_cast<double>(v669);
                                                            const double v676 = (v674 - v675);
                                                            const double v677 = (v673 * 0x10000000000000p-42);
                                                            const double v678 = (v676 - v677);
                                                            const double v679 = std::floor(v678);
                                                            const double v680 = (v678 - v679);
                                                            const bool v681 = (0x10000000000000p-53 < v680);
                                                            double v683;
                                                            if (v681)
                                                            {
                                                                const double v682 = (v680 - 1.0);
                                                                v683 = v682;
                                                            }
                                                            else
                                                            {
                                                                v683 = v680;
                                                            }

                                                            const double v684 = (v683 / 0x10000000000000p-42);
                                                            const double v685 = (v684 + v673);
                                                            state.SetCurrent(v636, v667, {v668.m_magnitude, v668.m_phase}, v685);
                                                            [[maybe_unused]] const auto v686 = state.SynthesisMagnitude(v636, v667);
                                                            const bool v687 = (v686 < v668.m_magnitude);
                                                            float v691;
                                                            if (v687)
                                                            {
                                                                const float v688 = (v668.m_magnitude - v686);
                                                                const float v689 = (v688 * v665);
                                                                const float v690 = (v686 + v689);
                                                                v691 = v690;
                                                            }
                                                            else
                                                            {
                                                                v691 = v668.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v636, v667, v691);
                                                        }

                                                    }

                                                }

                                                const size_t v692 = input.m_frame.m_count;
                                                struct loop_v693_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v693_Type loop_v693;
                                                for (std::size_t v694 = 0; v694 < v692; ++v694)
                                                {
                                                    state.ClearOrder(v694);
                                                    [[maybe_unused]] float loop_v695;
                                                    loop_v695 = 0.0f;
                                                    for (std::size_t v696 = 0; v696 < 2047; ++v696)
                                                    {
                                                        [[maybe_unused]] const auto v697 = state.Magnitude(v694, v696);
                                                        [[maybe_unused]] const auto v698 = state.PreviousMagnitude(v694, v696);
                                                        const bool v699 = (loop_v695 <= v697);
                                                        float v700;
                                                        if (v699)
                                                        {
                                                            v700 = v697;
                                                        }
                                                        else
                                                        {
                                                            v700 = loop_v695;
                                                        }

                                                        const bool v701 = (v700 <= v698);
                                                        float v704;
                                                        if (v701)
                                                        {
                                                            v704 = v698;
                                                        }
                                                        else
                                                        {
                                                            const bool v702 = (loop_v695 <= v697);
                                                            float v703;
                                                            if (v702)
                                                            {
                                                                v703 = v697;
                                                            }
                                                            else
                                                            {
                                                                v703 = loop_v695;
                                                            }

                                                            v704 = v703;
                                                        }

                                                        loop_v695 = v704;
                                                    }

                                                    const bool v705 = (input.m_schmitt == true);
                                                    double v706;
                                                    if (v705)
                                                    {
                                                        v706 = 0x10763f01e8e5aep-64;
                                                    }
                                                    else
                                                    {
                                                        v706 = input.m_fixedFloor;
                                                    }

                                                    const double v707 = static_cast<double>(loop_v695);
                                                    const double v708 = (v707 * v706);
                                                    const float v709 = static_cast<float>(v708);
                                                    const double v710 = static_cast<double>(loop_v695);
                                                    const double v711 = (v710 * 0x10624dd2f1a9fcp-62);
                                                    const float v712 = static_cast<float>(v711);
                                                    struct loop_v713_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v713_Type loop_v713;
                                                    for (std::size_t v714 = 0; v714 < 2047; ++v714)
                                                    {
                                                        [[maybe_unused]] const auto v715 = state.Magnitude(v694, v714);
                                                        [[maybe_unused]] const auto v716 = state.Gate(v694, v714);
                                                        const bool v717 = (input.m_schmitt == true);
                                                        unsigned v728;
                                                        if (v717)
                                                        {
                                                            const bool v718 = (v715 <= 0.0f);
                                                            unsigned v725;
                                                            if (v718)
                                                            {
                                                                v725 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v719 = (v715 < v709);
                                                                unsigned v724;
                                                                if (v719)
                                                                {
                                                                    v724 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v723;
                                                                    if (v716 == 0u)
                                                                    {
                                                                        const bool v720 = (v712 < v715);
                                                                        unsigned v721;
                                                                        if (v720)
                                                                        {
                                                                            v721 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v721 = 0u;
                                                                        }

                                                                        v723 = v721;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v722;
                                                                        if (v716 == 1u)
                                                                        {
                                                                            v722 = 2u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v722 = 2u;
                                                                        }

                                                                        v723 = v722;
                                                                    }

                                                                    v724 = v723;
                                                                }

                                                                v725 = v724;
                                                            }

                                                            v728 = v725;
                                                        }
                                                        else
                                                        {
                                                            const bool v726 = (v715 < v709);
                                                            unsigned v727;
                                                            if (v726)
                                                            {
                                                                v727 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v727 = 2u;
                                                            }

                                                            v728 = v727;
                                                        }

                                                        state.SetGate(v694, v714, v728);
                                                        if (v728 == 0u)
                                                        {
                                                            [[maybe_unused]] const auto v729 = state.NextPhase();
                                                            const double v730 = static_cast<double>(v729);
                                                            state.Put(v694, v714, {v714, v730, true});
                                                        }
                                                        else
                                                        {
                                                            if (v728 == 1u)
                                                            {
                                                                [[maybe_unused]] const auto v731 = state.PreviousMagnitude(v694, v714);
                                                                state.Push({v714, true, v731});
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v732 = state.PreviousMagnitude(v694, v714);
                                                                state.Push({v714, true, v732});
                                                            }

                                                        }

                                                    }

                                                    struct loop_v733_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v733_Type loop_v733;
                                                    for (std::size_t v734 = 0; v734 < 4094; ++v734)
                                                    {
                                                        [[maybe_unused]] const auto v735 = state.Pop();
                                                        bool v775;
                                                        if (v735.m_present)
                                                        {
                                                            const bool v736 = (v735.m_value.m_previous == true);
                                                            if (v736)
                                                            {
                                                                [[maybe_unused]] const auto v737 = state.Computed(v694, v735.m_value.m_bin);
                                                                const bool v738 = (v737 == true);
                                                                if (v738)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v739 = state.Omega(v694, v735.m_value.m_bin);
                                                                    const double v740 = (v739 * 0x10000000000000p-42);
                                                                    state.Put(v694, v735.m_value.m_bin, {v735.m_value.m_bin, v740, false});
                                                                    [[maybe_unused]] const auto v741 = state.Magnitude(v694, v735.m_value.m_bin);
                                                                    state.Push({v735.m_value.m_bin, false, v741});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v742 = CodegenInteger::Add<size_t>(v735.m_value.m_bin, 1);
                                                                const bool v743 = (v742 < 2047);
                                                                bool v745;
                                                                size_t v746;
                                                                if (v743)
                                                                {
                                                                    const size_t v744 = CodegenInteger::Add<size_t>(v735.m_value.m_bin, 1);
                                                                    v745 = true;
                                                                    v746 = v744;
                                                                }
                                                                else
                                                                {
                                                                    v745 = false;
                                                                    v746 = size_t{};
                                                                }

                                                                if (v745)
                                                                {
                                                                    [[maybe_unused]] const auto v747 = state.Computed(v694, v746);
                                                                    const bool v748 = (v747 == true);
                                                                    if (v748)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v749 = state.Link(v694, v735.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v750 = state.AnalysisPhase(v694, v746);
                                                                        [[maybe_unused]] const auto v751 = state.AnalysisPhase(v694, v735.m_value.m_bin);
                                                                        const float v752 = (v750 - v751);
                                                                        const double v753 = static_cast<double>(v752);
                                                                        const bool v754 = (v749.m_root == v735.m_value.m_bin);
                                                                        const bool v755 = (v754 == true);
                                                                        double v757;
                                                                        if (v755)
                                                                        {
                                                                            v757 = v753;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v756 = (v753 + v749.m_delta);
                                                                            v757 = v756;
                                                                        }

                                                                        state.Put(v694, v746, {v749.m_root, v757, false});
                                                                        [[maybe_unused]] const auto v758 = state.Magnitude(v694, v746);
                                                                        state.Push({v746, false, v758});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                                const bool v759 = (0 < v735.m_value.m_bin);
                                                                bool v761;
                                                                size_t v762;
                                                                if (v759)
                                                                {
                                                                    const size_t v760 = (v735.m_value.m_bin < 1 ? 0 : v735.m_value.m_bin - 1);
                                                                    v761 = true;
                                                                    v762 = v760;
                                                                }
                                                                else
                                                                {
                                                                    v761 = false;
                                                                    v762 = size_t{};
                                                                }

                                                                if (v761)
                                                                {
                                                                    [[maybe_unused]] const auto v763 = state.Computed(v694, v762);
                                                                    const bool v764 = (v763 == true);
                                                                    if (v764)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v765 = state.Link(v694, v735.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v766 = state.AnalysisPhase(v694, v762);
                                                                        [[maybe_unused]] const auto v767 = state.AnalysisPhase(v694, v735.m_value.m_bin);
                                                                        const float v768 = (v766 - v767);
                                                                        const double v769 = static_cast<double>(v768);
                                                                        const bool v770 = (v765.m_root == v735.m_value.m_bin);
                                                                        const bool v771 = (v770 == true);
                                                                        double v773;
                                                                        if (v771)
                                                                        {
                                                                            v773 = v769;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v772 = (v769 + v765.m_delta);
                                                                            v773 = v772;
                                                                        }

                                                                        state.Put(v694, v762, {v765.m_root, v773, false});
                                                                        [[maybe_unused]] const auto v774 = state.Magnitude(v694, v762);
                                                                        state.Push({v762, false, v774});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                            v775 = false;
                                                        }
                                                        else
                                                        {
                                                            v775 = true;
                                                        }

                                                        if (v775)
                                                        {
                                                            break;
                                                        }
                                                    }

                                                }

                                                state.ClearOutput();
                                                const size_t v776 = input.m_frame.m_count;
                                                struct loop_v777_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v777_Type loop_v777;
                                                for (std::size_t v778 = 0; v778 < v776; ++v778)
                                                {
                                                    [[maybe_unused]] const auto v779 = state.Controls(v778);
                                                    struct loop_v780_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v780_Type loop_v780;
                                                    for (std::size_t v781 = 0; v781 < 3; ++v781)
                                                    {
                                                        [[maybe_unused]] const auto v782 = state.GraphSize(v778);
                                                        struct loop_v783_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v783_Type loop_v783;
                                                        for (std::size_t v784 = 0; v784 < v782; ++v784)
                                                        {
                                                            [[maybe_unused]] const auto v785 = state.VisitAt(v778, v784);
                                                            const bool v786 = (v785.m_link.m_root == v785.m_bin);
                                                            const bool v787 = (v786 == true);
                                                            if (v787)
                                                            {
                                                                [[maybe_unused]] const auto v788 = state.Phase(v778, v781, v785.m_bin);
                                                                [[maybe_unused]] const auto v789 = state.AnalysisPhase(v778, v785.m_bin);
                                                                [[maybe_unused]] const auto v790 = state.Gate(v778, v785.m_bin);
                                                                bool v792;
                                                                if (v790 == 0u)
                                                                {
                                                                    v792 = false;
                                                                }
                                                                else
                                                                {
                                                                    bool v791;
                                                                    if (v790 == 1u)
                                                                    {
                                                                        v791 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v791 = false;
                                                                    }

                                                                    v792 = v791;
                                                                }

                                                                const bool v793 = (v792 == true);
                                                                double v803;
                                                                if (v793)
                                                                {
                                                                    const double v794 = static_cast<double>(v789);
                                                                    v803 = v794;
                                                                }
                                                                else
                                                                {
                                                                    const bool v795 = (v781 == 0);
                                                                    float v799;
                                                                    if (v795)
                                                                    {
                                                                        v799 = 1.0f;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v796 = (v781 == 1);
                                                                        float v798;
                                                                        if (v796)
                                                                        {
                                                                            v798 = v779.m_unisonDetune;
                                                                        }
                                                                        else
                                                                        {
                                                                            const float v797 = (1.0f / v779.m_unisonDetune);
                                                                            v798 = v797;
                                                                        }

                                                                        v799 = v798;
                                                                    }

                                                                    const double v800 = static_cast<double>(v799);
                                                                    const double v801 = (v785.m_link.m_delta * v800);
                                                                    const double v802 = (v788 + v801);
                                                                    v803 = v802;
                                                                }

                                                                state.SetPhase(v778, v781, v785.m_bin, v803);
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v804 = state.Phase(v778, v781, v785.m_link.m_root);
                                                                [[maybe_unused]] const auto v805 = state.Omega(v778, v785.m_link.m_root);
                                                                state.SetOmega(v778, v785.m_bin, v805);
                                                                const double v806 = (v804 + v785.m_link.m_delta);
                                                                state.SetPhase(v778, v781, v785.m_bin, v806);
                                                            }

                                                        }

                                                    }

                                                    const float v807 = (v779.m_fade * v779.m_fade);
                                                    const float v808 = (v807 * v779.m_fade);
                                                    const float v809 = (v808 * v779.m_fade);
                                                    struct loop_v810_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v810_Type loop_v810;
                                                    for (std::size_t v811 = 0; v811 < 3; ++v811)
                                                    {
                                                        const bool v812 = (v811 == 0);
                                                        float v820;
                                                        if (v812)
                                                        {
                                                            const float v813 = (0x800000p-22f * v779.m_unisonGain);
                                                            const float v814 = (v813 * v779.m_unisonGain);
                                                            const float v815 = (v814 / 0xc00000p-22f);
                                                            const float v816 = (1.0f - v815);
                                                            const float v817 = std::sqrt(v816);
                                                            v820 = v817;
                                                        }
                                                        else
                                                        {
                                                            const float v818 = std::sqrt(0xc00000p-22f);
                                                            const float v819 = (v779.m_unisonGain / v818);
                                                            v820 = v819;
                                                        }

                                                        struct loop_v821_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v821_Type loop_v821;
                                                        for (std::size_t v822 = 0; v822 < 2047; ++v822)
                                                        {
                                                            [[maybe_unused]] const auto v823 = state.SynthesisMagnitude(v778, v822);
                                                            [[maybe_unused]] const auto v824 = state.Phase(v778, v811, v822);
                                                            [[maybe_unused]] const auto v825 = state.Coefficient(v778, v822);
                                                            const float v826 = (1.0f - v809);
                                                            const bool v827 = (0.0f <= v826);
                                                            float v829;
                                                            if (v827)
                                                            {
                                                                const float v828 = (1.0f - v809);
                                                                v829 = v828;
                                                            }
                                                            else
                                                            {
                                                                v829 = 0.0f;
                                                            }

                                                            const float v830 = (v829 * v820);
                                                            const float v831 = (v830 * v823);
                                                            [[maybe_unused]] const auto v832 = state.Polar(v831, v824);
                                                            const float v833 = (v825.m_real + v832.m_real);
                                                            const float v834 = (v825.m_imag + v832.m_imag);
                                                            state.SetCoefficient(v778, v822, {v833, v834});
                                                        }

                                                        const std::int64_t v835 = CodegenInteger::FromIndex(1);
                                                        const bool v836 = (v779.m_shift.m_numerator == v835);
                                                        if (v836)
                                                        {
                                                            const std::int64_t v837 = CodegenInteger::FromIndex(1);
                                                            const bool v838 = (v779.m_shift.m_denominator == v837);
                                                            if (v838)
                                                            {
                                                                struct loop_v839_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v839_Type loop_v839;
                                                                for (std::size_t v840 = 0; v840 < 2047; ++v840)
                                                                {
                                                                    [[maybe_unused]] const auto v841 = state.SynthesisMagnitude(v778, v840);
                                                                    [[maybe_unused]] const auto v842 = state.Phase(v778, v811, v840);
                                                                    [[maybe_unused]] const auto v843 = state.Coefficient(v778, v840);
                                                                    const bool v844 = (0.0f <= v809);
                                                                    float v845;
                                                                    if (v844)
                                                                    {
                                                                        v845 = v809;
                                                                    }
                                                                    else
                                                                    {
                                                                        v845 = 0.0f;
                                                                    }

                                                                    const float v846 = (v845 * v820);
                                                                    const float v847 = (v846 * v841);
                                                                    [[maybe_unused]] const auto v848 = state.Polar(v847, v842);
                                                                    const float v849 = (v843.m_real + v848.m_real);
                                                                    const float v850 = (v843.m_imag + v848.m_imag);
                                                                    state.SetCoefficient(v778, v840, {v849, v850});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v851 = state.Ratio({v779.m_shift.m_numerator, v779.m_shift.m_denominator});
                                                                [[maybe_unused]] const auto v852 = state.GraphSize(v778);
                                                                struct loop_v853_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v853_Type loop_v853;
                                                                for (std::size_t v854 = 0; v854 < v852; ++v854)
                                                                {
                                                                    [[maybe_unused]] const auto v855 = state.VisitAt(v778, v854);
                                                                    const bool v856 = (v855.m_link.m_small == true);
                                                                    if (v856)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v857 = state.Omega(v778, v855.m_link.m_root);
                                                                        const double v858 = (v857 * v851);
                                                                        const double v859 = (v858 * 0x10000000000000p-40);
                                                                        [[maybe_unused]] const auto v860 = state.Round(v859);
                                                                        const std::int64_t v861 = CodegenInteger::FromIndex(1);
                                                                        const bool v862 = (v861 <= v860);
                                                                        std::int64_t v864;
                                                                        if (v862)
                                                                        {
                                                                            v864 = v860;
                                                                        }
                                                                        else
                                                                        {
                                                                            const std::int64_t v863 = CodegenInteger::FromIndex(1);
                                                                            v864 = v863;
                                                                        }

                                                                        const std::int64_t v865 = CodegenInteger::FromIndex(4096);
                                                                        const std::int64_t v866 = CodegenInteger::FromIndex(1);
                                                                        const std::int64_t v867 = CodegenInteger::Subtract(v865, v866);
                                                                        const bool v868 = (v864 <= v867);
                                                                        std::int64_t v876;
                                                                        if (v868)
                                                                        {
                                                                            const std::int64_t v869 = CodegenInteger::FromIndex(1);
                                                                            const bool v870 = (v869 <= v860);
                                                                            std::int64_t v872;
                                                                            if (v870)
                                                                            {
                                                                                v872 = v860;
                                                                            }
                                                                            else
                                                                            {
                                                                                const std::int64_t v871 = CodegenInteger::FromIndex(1);
                                                                                v872 = v871;
                                                                            }

                                                                            v876 = v872;
                                                                        }
                                                                        else
                                                                        {
                                                                            const std::int64_t v873 = CodegenInteger::FromIndex(4096);
                                                                            const std::int64_t v874 = CodegenInteger::FromIndex(1);
                                                                            const std::int64_t v875 = CodegenInteger::Subtract(v873, v874);
                                                                            v876 = v875;
                                                                        }

                                                                        [[maybe_unused]] const auto v877 = state.Phase(v778, v811, v855.m_link.m_root);
                                                                        const double v878 = (v877 * v851);
                                                                        const bool v879 = (v855.m_link.m_root == v855.m_bin);
                                                                        const bool v880 = (v879 == true);
                                                                        std::int64_t v887;
                                                                        if (v880)
                                                                        {
                                                                            v887 = v876;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v881 = CodegenInteger::Add<size_t>(v855.m_link.m_root, 1);
                                                                            const std::int64_t v882 = CodegenInteger::FromIndex(v881);
                                                                            const std::int64_t v883 = CodegenInteger::Subtract(v876, v882);
                                                                            const size_t v884 = CodegenInteger::Add<size_t>(v855.m_bin, 1);
                                                                            const std::int64_t v885 = CodegenInteger::FromIndex(v884);
                                                                            const std::int64_t v886 = CodegenInteger::Add<std::int64_t>(v883, v885);
                                                                            v887 = v886;
                                                                        }

                                                                        const bool v888 = (v855.m_link.m_root == v855.m_bin);
                                                                        const bool v889 = (v888 == true);
                                                                        double v891;
                                                                        if (v889)
                                                                        {
                                                                            v891 = v878;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v890 = (v878 + v855.m_link.m_delta);
                                                                            v891 = v890;
                                                                        }

                                                                        const std::int64_t v892 = CodegenInteger::FromIndex(0);
                                                                        const bool v893 = (v892 < v887);
                                                                        bool v894;
                                                                        if (v893)
                                                                        {
                                                                            v894 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v894 = false;
                                                                        }

                                                                        bool v915;
                                                                        size_t v916;
                                                                        if (v894)
                                                                        {
                                                                            const std::int64_t v895 = CodegenInteger::FromIndex(2048);
                                                                            const bool v896 = (v887 < v895);
                                                                            bool v897;
                                                                            if (v896)
                                                                            {
                                                                                v897 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v897 = false;
                                                                            }

                                                                            bool v913;
                                                                            size_t v914;
                                                                            if (v897)
                                                                            {
                                                                                const size_t v898 = CodegenInteger::ToIndex(v887);
                                                                                const size_t v899 = (v898 < 1 ? 0 : v898 - 1);
                                                                                const size_t v900 = CodegenInteger::Add<size_t>(v899, 1);
                                                                                const float v901 = static_cast<float>(v900);
                                                                                const float v902 = (v901 / 0x800000p-11f);
                                                                                const double v903 = static_cast<double>(v902);
                                                                                const double v904 = (v858 - v903);
                                                                                const double v905 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                const bool v906 = (v905 < v904);
                                                                                bool v911;
                                                                                size_t v912;
                                                                                if (v906)
                                                                                {
                                                                                    v911 = false;
                                                                                    v912 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v907 = (-v904);
                                                                                    const bool v908 = (v905 < v907);
                                                                                    bool v909;
                                                                                    size_t v910;
                                                                                    if (v908)
                                                                                    {
                                                                                        v909 = false;
                                                                                        v910 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v909 = true;
                                                                                        v910 = v899;
                                                                                    }

                                                                                    v911 = v909;
                                                                                    v912 = v910;
                                                                                }

                                                                                v913 = v911;
                                                                                v914 = v912;
                                                                            }
                                                                            else
                                                                            {
                                                                                v913 = false;
                                                                                v914 = size_t{};
                                                                            }

                                                                            v915 = v913;
                                                                            v916 = v914;
                                                                        }
                                                                        else
                                                                        {
                                                                            v915 = false;
                                                                            v916 = size_t{};
                                                                        }

                                                                        if (v915)
                                                                        {
                                                                            [[maybe_unused]] const auto v917 = state.SynthesisMagnitude(v778, v855.m_bin);
                                                                            [[maybe_unused]] const auto v918 = state.Coefficient(v778, v916);
                                                                            const bool v919 = (0.0f <= v809);
                                                                            float v920;
                                                                            if (v919)
                                                                            {
                                                                                v920 = v809;
                                                                            }
                                                                            else
                                                                            {
                                                                                v920 = 0.0f;
                                                                            }

                                                                            const float v921 = (v920 * v820);
                                                                            const float v922 = (v921 * v917);
                                                                            [[maybe_unused]] const auto v923 = state.Polar(v922, v891);
                                                                            const float v924 = (v918.m_real + v923.m_real);
                                                                            const float v925 = (v918.m_imag + v923.m_imag);
                                                                            state.SetCoefficient(v778, v916, {v924, v925});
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
                                                            [[maybe_unused]] const auto v926 = state.Ratio({v779.m_shift.m_numerator, v779.m_shift.m_denominator});
                                                            [[maybe_unused]] const auto v927 = state.GraphSize(v778);
                                                            struct loop_v928_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v928_Type loop_v928;
                                                            for (std::size_t v929 = 0; v929 < v927; ++v929)
                                                            {
                                                                [[maybe_unused]] const auto v930 = state.VisitAt(v778, v929);
                                                                const bool v931 = (v930.m_link.m_small == true);
                                                                if (v931)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v932 = state.Omega(v778, v930.m_link.m_root);
                                                                    const double v933 = (v932 * v926);
                                                                    const double v934 = (v933 * 0x10000000000000p-40);
                                                                    [[maybe_unused]] const auto v935 = state.Round(v934);
                                                                    const std::int64_t v936 = CodegenInteger::FromIndex(1);
                                                                    const bool v937 = (v936 <= v935);
                                                                    std::int64_t v939;
                                                                    if (v937)
                                                                    {
                                                                        v939 = v935;
                                                                    }
                                                                    else
                                                                    {
                                                                        const std::int64_t v938 = CodegenInteger::FromIndex(1);
                                                                        v939 = v938;
                                                                    }

                                                                    const std::int64_t v940 = CodegenInteger::FromIndex(4096);
                                                                    const std::int64_t v941 = CodegenInteger::FromIndex(1);
                                                                    const std::int64_t v942 = CodegenInteger::Subtract(v940, v941);
                                                                    const bool v943 = (v939 <= v942);
                                                                    std::int64_t v951;
                                                                    if (v943)
                                                                    {
                                                                        const std::int64_t v944 = CodegenInteger::FromIndex(1);
                                                                        const bool v945 = (v944 <= v935);
                                                                        std::int64_t v947;
                                                                        if (v945)
                                                                        {
                                                                            v947 = v935;
                                                                        }
                                                                        else
                                                                        {
                                                                            const std::int64_t v946 = CodegenInteger::FromIndex(1);
                                                                            v947 = v946;
                                                                        }

                                                                        v951 = v947;
                                                                    }
                                                                    else
                                                                    {
                                                                        const std::int64_t v948 = CodegenInteger::FromIndex(4096);
                                                                        const std::int64_t v949 = CodegenInteger::FromIndex(1);
                                                                        const std::int64_t v950 = CodegenInteger::Subtract(v948, v949);
                                                                        v951 = v950;
                                                                    }

                                                                    [[maybe_unused]] const auto v952 = state.Phase(v778, v811, v930.m_link.m_root);
                                                                    const double v953 = (v952 * v926);
                                                                    const bool v954 = (v930.m_link.m_root == v930.m_bin);
                                                                    const bool v955 = (v954 == true);
                                                                    std::int64_t v962;
                                                                    if (v955)
                                                                    {
                                                                        v962 = v951;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v956 = CodegenInteger::Add<size_t>(v930.m_link.m_root, 1);
                                                                        const std::int64_t v957 = CodegenInteger::FromIndex(v956);
                                                                        const std::int64_t v958 = CodegenInteger::Subtract(v951, v957);
                                                                        const size_t v959 = CodegenInteger::Add<size_t>(v930.m_bin, 1);
                                                                        const std::int64_t v960 = CodegenInteger::FromIndex(v959);
                                                                        const std::int64_t v961 = CodegenInteger::Add<std::int64_t>(v958, v960);
                                                                        v962 = v961;
                                                                    }

                                                                    const bool v963 = (v930.m_link.m_root == v930.m_bin);
                                                                    const bool v964 = (v963 == true);
                                                                    double v966;
                                                                    if (v964)
                                                                    {
                                                                        v966 = v953;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v965 = (v953 + v930.m_link.m_delta);
                                                                        v966 = v965;
                                                                    }

                                                                    const std::int64_t v967 = CodegenInteger::FromIndex(0);
                                                                    const bool v968 = (v967 < v962);
                                                                    bool v969;
                                                                    if (v968)
                                                                    {
                                                                        v969 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v969 = false;
                                                                    }

                                                                    bool v990;
                                                                    size_t v991;
                                                                    if (v969)
                                                                    {
                                                                        const std::int64_t v970 = CodegenInteger::FromIndex(2048);
                                                                        const bool v971 = (v962 < v970);
                                                                        bool v972;
                                                                        if (v971)
                                                                        {
                                                                            v972 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v972 = false;
                                                                        }

                                                                        bool v988;
                                                                        size_t v989;
                                                                        if (v972)
                                                                        {
                                                                            const size_t v973 = CodegenInteger::ToIndex(v962);
                                                                            const size_t v974 = (v973 < 1 ? 0 : v973 - 1);
                                                                            const size_t v975 = CodegenInteger::Add<size_t>(v974, 1);
                                                                            const float v976 = static_cast<float>(v975);
                                                                            const float v977 = (v976 / 0x800000p-11f);
                                                                            const double v978 = static_cast<double>(v977);
                                                                            const double v979 = (v933 - v978);
                                                                            const double v980 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                            const bool v981 = (v980 < v979);
                                                                            bool v986;
                                                                            size_t v987;
                                                                            if (v981)
                                                                            {
                                                                                v986 = false;
                                                                                v987 = size_t{};
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v982 = (-v979);
                                                                                const bool v983 = (v980 < v982);
                                                                                bool v984;
                                                                                size_t v985;
                                                                                if (v983)
                                                                                {
                                                                                    v984 = false;
                                                                                    v985 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    v984 = true;
                                                                                    v985 = v974;
                                                                                }

                                                                                v986 = v984;
                                                                                v987 = v985;
                                                                            }

                                                                            v988 = v986;
                                                                            v989 = v987;
                                                                        }
                                                                        else
                                                                        {
                                                                            v988 = false;
                                                                            v989 = size_t{};
                                                                        }

                                                                        v990 = v988;
                                                                        v991 = v989;
                                                                    }
                                                                    else
                                                                    {
                                                                        v990 = false;
                                                                        v991 = size_t{};
                                                                    }

                                                                    if (v990)
                                                                    {
                                                                        [[maybe_unused]] const auto v992 = state.SynthesisMagnitude(v778, v930.m_bin);
                                                                        [[maybe_unused]] const auto v993 = state.Coefficient(v778, v991);
                                                                        const bool v994 = (0.0f <= v809);
                                                                        float v995;
                                                                        if (v994)
                                                                        {
                                                                            v995 = v809;
                                                                        }
                                                                        else
                                                                        {
                                                                            v995 = 0.0f;
                                                                        }

                                                                        const float v996 = (v995 * v820);
                                                                        const float v997 = (v996 * v992);
                                                                        [[maybe_unused]] const auto v998 = state.Polar(v997, v966);
                                                                        const float v999 = (v993.m_real + v998.m_real);
                                                                        const float v1000 = (v993.m_imag + v998.m_imag);
                                                                        state.SetCoefficient(v778, v991, {v999, v1000});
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
                                                const size_t v1001 = input.m_frame.m_frameSize;
                                                struct loop_v1002_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v1002_Type loop_v1002;
                                                for (std::size_t v1003 = 0; v1003 < v1001; ++v1003)
                                                {
                                                    [[maybe_unused]] const auto v1004 = state.Window(v1003);
                                                    const size_t v1005 = input.m_frame.m_count;
                                                    struct loop_v1006_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v1006_Type loop_v1006;
                                                    for (std::size_t v1007 = 0; v1007 < v1005; ++v1007)
                                                    {
                                                        [[maybe_unused]] const auto v1008 = state.GetSample(v1007, v1003);
                                                        const float v1009 = (v1008 * v1004);
                                                        state.PutSample(v1007, v1003, v1009);
                                                    }

                                                }

                                            }
                                            else
                                            {
                                                if (input.m_frame.m_stage == 10u)
                                                {
                                                    const size_t v1010 = input.m_frame.m_count;
                                                    struct loop_v1011_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v1011_Type loop_v1011;
                                                    for (std::size_t v1012 = 0; v1012 < v1010; ++v1012)
                                                    {
                                                        state.ClearOrder(v1012);
                                                        [[maybe_unused]] float loop_v1013;
                                                        loop_v1013 = 0.0f;
                                                        for (std::size_t v1014 = 0; v1014 < 2047; ++v1014)
                                                        {
                                                            [[maybe_unused]] const auto v1015 = state.Magnitude(v1012, v1014);
                                                            [[maybe_unused]] const auto v1016 = state.PreviousMagnitude(v1012, v1014);
                                                            const bool v1017 = (loop_v1013 <= v1015);
                                                            float v1018;
                                                            if (v1017)
                                                            {
                                                                v1018 = v1015;
                                                            }
                                                            else
                                                            {
                                                                v1018 = loop_v1013;
                                                            }

                                                            const bool v1019 = (v1018 <= v1016);
                                                            float v1022;
                                                            if (v1019)
                                                            {
                                                                v1022 = v1016;
                                                            }
                                                            else
                                                            {
                                                                const bool v1020 = (loop_v1013 <= v1015);
                                                                float v1021;
                                                                if (v1020)
                                                                {
                                                                    v1021 = v1015;
                                                                }
                                                                else
                                                                {
                                                                    v1021 = loop_v1013;
                                                                }

                                                                v1022 = v1021;
                                                            }

                                                            loop_v1013 = v1022;
                                                        }

                                                        const bool v1023 = (input.m_schmitt == true);
                                                        double v1024;
                                                        if (v1023)
                                                        {
                                                            v1024 = 0x10763f01e8e5aep-64;
                                                        }
                                                        else
                                                        {
                                                            v1024 = input.m_fixedFloor;
                                                        }

                                                        const double v1025 = static_cast<double>(loop_v1013);
                                                        const double v1026 = (v1025 * v1024);
                                                        const float v1027 = static_cast<float>(v1026);
                                                        const double v1028 = static_cast<double>(loop_v1013);
                                                        const double v1029 = (v1028 * 0x10624dd2f1a9fcp-62);
                                                        const float v1030 = static_cast<float>(v1029);
                                                        struct loop_v1031_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1031_Type loop_v1031;
                                                        for (std::size_t v1032 = 0; v1032 < 2047; ++v1032)
                                                        {
                                                            [[maybe_unused]] const auto v1033 = state.Magnitude(v1012, v1032);
                                                            [[maybe_unused]] const auto v1034 = state.Gate(v1012, v1032);
                                                            const bool v1035 = (input.m_schmitt == true);
                                                            unsigned v1046;
                                                            if (v1035)
                                                            {
                                                                const bool v1036 = (v1033 <= 0.0f);
                                                                unsigned v1043;
                                                                if (v1036)
                                                                {
                                                                    v1043 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v1037 = (v1033 < v1027);
                                                                    unsigned v1042;
                                                                    if (v1037)
                                                                    {
                                                                        v1042 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v1041;
                                                                        if (v1034 == 0u)
                                                                        {
                                                                            const bool v1038 = (v1030 < v1033);
                                                                            unsigned v1039;
                                                                            if (v1038)
                                                                            {
                                                                                v1039 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v1039 = 0u;
                                                                            }

                                                                            v1041 = v1039;
                                                                        }
                                                                        else
                                                                        {
                                                                            unsigned v1040;
                                                                            if (v1034 == 1u)
                                                                            {
                                                                                v1040 = 2u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v1040 = 2u;
                                                                            }

                                                                            v1041 = v1040;
                                                                        }

                                                                        v1042 = v1041;
                                                                    }

                                                                    v1043 = v1042;
                                                                }

                                                                v1046 = v1043;
                                                            }
                                                            else
                                                            {
                                                                const bool v1044 = (v1033 < v1027);
                                                                unsigned v1045;
                                                                if (v1044)
                                                                {
                                                                    v1045 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v1045 = 2u;
                                                                }

                                                                v1046 = v1045;
                                                            }

                                                            state.SetGate(v1012, v1032, v1046);
                                                            if (v1046 == 0u)
                                                            {
                                                                [[maybe_unused]] const auto v1047 = state.NextPhase();
                                                                const double v1048 = static_cast<double>(v1047);
                                                                state.Put(v1012, v1032, {v1032, v1048, true});
                                                            }
                                                            else
                                                            {
                                                                if (v1046 == 1u)
                                                                {
                                                                    [[maybe_unused]] const auto v1049 = state.PreviousMagnitude(v1012, v1032);
                                                                    state.Push({v1032, true, v1049});
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v1050 = state.PreviousMagnitude(v1012, v1032);
                                                                    state.Push({v1032, true, v1050});
                                                                }

                                                            }

                                                        }

                                                        struct loop_v1051_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1051_Type loop_v1051;
                                                        for (std::size_t v1052 = 0; v1052 < 4094; ++v1052)
                                                        {
                                                            [[maybe_unused]] const auto v1053 = state.Pop();
                                                            bool v1093;
                                                            if (v1053.m_present)
                                                            {
                                                                const bool v1054 = (v1053.m_value.m_previous == true);
                                                                if (v1054)
                                                                {
                                                                    [[maybe_unused]] const auto v1055 = state.Computed(v1012, v1053.m_value.m_bin);
                                                                    const bool v1056 = (v1055 == true);
                                                                    if (v1056)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v1057 = state.Omega(v1012, v1053.m_value.m_bin);
                                                                        const double v1058 = (v1057 * 0x10000000000000p-42);
                                                                        state.Put(v1012, v1053.m_value.m_bin, {v1053.m_value.m_bin, v1058, false});
                                                                        [[maybe_unused]] const auto v1059 = state.Magnitude(v1012, v1053.m_value.m_bin);
                                                                        state.Push({v1053.m_value.m_bin, false, v1059});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v1060 = CodegenInteger::Add<size_t>(v1053.m_value.m_bin, 1);
                                                                    const bool v1061 = (v1060 < 2047);
                                                                    bool v1063;
                                                                    size_t v1064;
                                                                    if (v1061)
                                                                    {
                                                                        const size_t v1062 = CodegenInteger::Add<size_t>(v1053.m_value.m_bin, 1);
                                                                        v1063 = true;
                                                                        v1064 = v1062;
                                                                    }
                                                                    else
                                                                    {
                                                                        v1063 = false;
                                                                        v1064 = size_t{};
                                                                    }

                                                                    if (v1063)
                                                                    {
                                                                        [[maybe_unused]] const auto v1065 = state.Computed(v1012, v1064);
                                                                        const bool v1066 = (v1065 == true);
                                                                        if (v1066)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v1067 = state.Link(v1012, v1053.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v1068 = state.AnalysisPhase(v1012, v1064);
                                                                            [[maybe_unused]] const auto v1069 = state.AnalysisPhase(v1012, v1053.m_value.m_bin);
                                                                            const float v1070 = (v1068 - v1069);
                                                                            const double v1071 = static_cast<double>(v1070);
                                                                            const bool v1072 = (v1067.m_root == v1053.m_value.m_bin);
                                                                            const bool v1073 = (v1072 == true);
                                                                            double v1075;
                                                                            if (v1073)
                                                                            {
                                                                                v1075 = v1071;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v1074 = (v1071 + v1067.m_delta);
                                                                                v1075 = v1074;
                                                                            }

                                                                            state.Put(v1012, v1064, {v1067.m_root, v1075, false});
                                                                            [[maybe_unused]] const auto v1076 = state.Magnitude(v1012, v1064);
                                                                            state.Push({v1064, false, v1076});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const bool v1077 = (0 < v1053.m_value.m_bin);
                                                                    bool v1079;
                                                                    size_t v1080;
                                                                    if (v1077)
                                                                    {
                                                                        const size_t v1078 = (v1053.m_value.m_bin < 1 ? 0 : v1053.m_value.m_bin - 1);
                                                                        v1079 = true;
                                                                        v1080 = v1078;
                                                                    }
                                                                    else
                                                                    {
                                                                        v1079 = false;
                                                                        v1080 = size_t{};
                                                                    }

                                                                    if (v1079)
                                                                    {
                                                                        [[maybe_unused]] const auto v1081 = state.Computed(v1012, v1080);
                                                                        const bool v1082 = (v1081 == true);
                                                                        if (v1082)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v1083 = state.Link(v1012, v1053.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v1084 = state.AnalysisPhase(v1012, v1080);
                                                                            [[maybe_unused]] const auto v1085 = state.AnalysisPhase(v1012, v1053.m_value.m_bin);
                                                                            const float v1086 = (v1084 - v1085);
                                                                            const double v1087 = static_cast<double>(v1086);
                                                                            const bool v1088 = (v1083.m_root == v1053.m_value.m_bin);
                                                                            const bool v1089 = (v1088 == true);
                                                                            double v1091;
                                                                            if (v1089)
                                                                            {
                                                                                v1091 = v1087;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v1090 = (v1087 + v1083.m_delta);
                                                                                v1091 = v1090;
                                                                            }

                                                                            state.Put(v1012, v1080, {v1083.m_root, v1091, false});
                                                                            [[maybe_unused]] const auto v1092 = state.Magnitude(v1012, v1080);
                                                                            state.Push({v1080, false, v1092});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                                v1093 = false;
                                                            }
                                                            else
                                                            {
                                                                v1093 = true;
                                                            }

                                                            if (v1093)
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
                                                        const size_t v1094 = input.m_frame.m_count;
                                                        struct loop_v1095_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1095_Type loop_v1095;
                                                        for (std::size_t v1096 = 0; v1096 < v1094; ++v1096)
                                                        {
                                                            [[maybe_unused]] const auto v1097 = state.Drive(v1096);
                                                            [[maybe_unused]] const auto v1098 = state.GraphSize(v1096);
                                                            struct loop_v1099_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1099_Type loop_v1099;
                                                            for (std::size_t v1100 = 0; v1100 < v1098; ++v1100)
                                                            {
                                                                [[maybe_unused]] const auto v1101 = state.VisitAt(v1096, v1100);
                                                                const bool v1102 = (v1101.m_link.m_root == v1101.m_bin);
                                                                const bool v1103 = (v1102 == true);
                                                                if (v1103)
                                                                {
                                                                    [[maybe_unused]] const auto v1104 = state.Phase(v1096, input.m_oscillator, v1101.m_bin);
                                                                    [[maybe_unused]] const auto v1105 = state.AnalysisPhase(v1096, v1101.m_bin);
                                                                    [[maybe_unused]] const auto v1106 = state.Gate(v1096, v1101.m_bin);
                                                                    bool v1108;
                                                                    if (v1106 == 0u)
                                                                    {
                                                                        v1108 = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        bool v1107;
                                                                        if (v1106 == 1u)
                                                                        {
                                                                            v1107 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v1107 = false;
                                                                        }

                                                                        v1108 = v1107;
                                                                    }

                                                                    const bool v1109 = (v1108 == true);
                                                                    double v1114;
                                                                    if (v1109)
                                                                    {
                                                                        const double v1110 = static_cast<double>(v1105);
                                                                        v1114 = v1110;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v1111 = static_cast<double>(v1097);
                                                                        const double v1112 = (v1101.m_link.m_delta * v1111);
                                                                        const double v1113 = (v1104 + v1112);
                                                                        v1114 = v1113;
                                                                    }

                                                                    state.SetPhase(v1096, input.m_oscillator, v1101.m_bin, v1114);
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v1115 = state.Phase(v1096, input.m_oscillator, v1101.m_link.m_root);
                                                                    [[maybe_unused]] const auto v1116 = state.Omega(v1096, v1101.m_link.m_root);
                                                                    state.SetOmega(v1096, v1101.m_bin, v1116);
                                                                    const double v1117 = (v1115 + v1101.m_link.m_delta);
                                                                    state.SetPhase(v1096, input.m_oscillator, v1101.m_bin, v1117);
                                                                }

                                                            }

                                                        }

                                                    }
                                                    else
                                                    {
                                                        const size_t v1118 = input.m_frame.m_count;
                                                        struct loop_v1119_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1119_Type loop_v1119;
                                                        for (std::size_t v1120 = 0; v1120 < v1118; ++v1120)
                                                        {
                                                            [[maybe_unused]] const auto v1121 = state.Drive(v1120);
                                                            struct loop_v1122_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1122_Type loop_v1122;
                                                            for (std::size_t v1123 = 0; v1123 < 2047; ++v1123)
                                                            {
                                                                [[maybe_unused]] const auto v1124 = state.SynthesisMagnitude(v1120, v1123);
                                                                [[maybe_unused]] const auto v1125 = state.Phase(v1120, input.m_oscillator, v1123);
                                                                [[maybe_unused]] const auto v1126 = state.Coefficient(v1120, v1123);
                                                                const float v1127 = (v1121 * v1124);
                                                                [[maybe_unused]] const auto v1128 = state.Polar(v1127, v1125);
                                                                const float v1129 = (v1126.m_real + v1128.m_real);
                                                                const float v1130 = (v1126.m_imag + v1128.m_imag);
                                                                state.SetCoefficient(v1120, v1123, {v1129, v1130});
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
