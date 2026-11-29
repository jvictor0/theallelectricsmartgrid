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
                        const size_t v18 = CodegenInteger::Add<size_t>(v15, 1);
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
                        const size_t v42 = CodegenInteger::Add<size_t>(v39, 1);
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
                        [[maybe_unused]] const auto v94 = state.NextPhase();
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
                    bool v137;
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
                            const size_t v106 = CodegenInteger::Add<size_t>(v99.m_value.m_bin, 1);
                            const bool v107 = (v106 < 2047);
                            bool v109;
                            size_t v110;
                            if (v107)
                            {
                                const size_t v108 = CodegenInteger::Add<size_t>(v99.m_value.m_bin, 1);
                                v109 = true;
                                v110 = v108;
                            }
                            else
                            {
                                v109 = false;
                                v110 = size_t{};
                            }

                            if (v109)
                            {
                                [[maybe_unused]] const auto v111 = state.Computed(v63, v110);
                                const bool v112 = (v111 == true);
                                if (v112)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v113 = state.Link(v63, v99.m_value.m_bin);
                                    [[maybe_unused]] const auto v114 = state.AnalysisPhase(v63, v110);
                                    [[maybe_unused]] const auto v115 = state.AnalysisPhase(v63, v99.m_value.m_bin);
                                    const double v116 = (v114 - v115);
                                    const bool v117 = (v113.m_root == v99.m_value.m_bin);
                                    const bool v118 = (v117 == true);
                                    double v120;
                                    if (v118)
                                    {
                                        v120 = v116;
                                    }
                                    else
                                    {
                                        const double v119 = (v116 + v113.m_delta);
                                        v120 = v119;
                                    }

                                    state.Put(v63, v110, {v113.m_root, v120, false});
                                    [[maybe_unused]] const auto v121 = state.Magnitude(v63, v110);
                                    state.Push({v110, false, v121});
                                }

                            }
                            else
                            {
                            }

                            const bool v122 = (0 < v99.m_value.m_bin);
                            bool v124;
                            size_t v125;
                            if (v122)
                            {
                                const size_t v123 = (v99.m_value.m_bin < 1 ? 0 : v99.m_value.m_bin - 1);
                                v124 = true;
                                v125 = v123;
                            }
                            else
                            {
                                v124 = false;
                                v125 = size_t{};
                            }

                            if (v124)
                            {
                                [[maybe_unused]] const auto v126 = state.Computed(v63, v125);
                                const bool v127 = (v126 == true);
                                if (v127)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v128 = state.Link(v63, v99.m_value.m_bin);
                                    [[maybe_unused]] const auto v129 = state.AnalysisPhase(v63, v125);
                                    [[maybe_unused]] const auto v130 = state.AnalysisPhase(v63, v99.m_value.m_bin);
                                    const double v131 = (v129 - v130);
                                    const bool v132 = (v128.m_root == v99.m_value.m_bin);
                                    const bool v133 = (v132 == true);
                                    double v135;
                                    if (v133)
                                    {
                                        v135 = v131;
                                    }
                                    else
                                    {
                                        const double v134 = (v131 + v128.m_delta);
                                        v135 = v134;
                                    }

                                    state.Put(v63, v125, {v128.m_root, v135, false});
                                    [[maybe_unused]] const auto v136 = state.Magnitude(v63, v125);
                                    state.Push({v125, false, v136});
                                }

                            }
                            else
                            {
                            }

                        }

                        v137 = false;
                    }
                    else
                    {
                        v137 = true;
                    }

                    if (v137)
                    {
                        break;
                    }
                }

            }

            state.ClearOutput();
            const size_t v138 = input.m_frame.m_count;
            struct loop_v139_Type
            {
            };

            [[maybe_unused]] loop_v139_Type loop_v139;
            for (std::size_t v140 = 0; v140 < v138; ++v140)
            {
                [[maybe_unused]] const auto v141 = state.Controls(v140);
                struct loop_v142_Type
                {
                };

                [[maybe_unused]] loop_v142_Type loop_v142;
                for (std::size_t v143 = 0; v143 < 3; ++v143)
                {
                    [[maybe_unused]] const auto v144 = state.GraphSize(v140);
                    struct loop_v145_Type
                    {
                    };

                    [[maybe_unused]] loop_v145_Type loop_v145;
                    for (std::size_t v146 = 0; v146 < v144; ++v146)
                    {
                        [[maybe_unused]] const auto v147 = state.VisitAt(v140, v146);
                        const bool v148 = (v147.m_link.m_root == v147.m_bin);
                        const bool v149 = (v148 == true);
                        if (v149)
                        {
                            [[maybe_unused]] const auto v150 = state.Phase(v140, v143, v147.m_bin);
                            [[maybe_unused]] const auto v151 = state.AnalysisPhase(v140, v147.m_bin);
                            [[maybe_unused]] const auto v152 = state.Gate(v140, v147.m_bin);
                            bool v154;
                            if (v152 == 0u)
                            {
                                v154 = false;
                            }
                            else
                            {
                                bool v153;
                                if (v152 == 1u)
                                {
                                    v153 = true;
                                }
                                else
                                {
                                    v153 = false;
                                }

                                v154 = v153;
                            }

                            const bool v155 = (v154 == true);
                            double v163;
                            if (v155)
                            {
                                v163 = v151;
                            }
                            else
                            {
                                const bool v156 = (v143 == 0);
                                double v160;
                                if (v156)
                                {
                                    v160 = 1.0;
                                }
                                else
                                {
                                    const bool v157 = (v143 == 1);
                                    double v159;
                                    if (v157)
                                    {
                                        v159 = v141.m_unisonDetune;
                                    }
                                    else
                                    {
                                        const double v158 = (1.0 / v141.m_unisonDetune);
                                        v159 = v158;
                                    }

                                    v160 = v159;
                                }

                                const double v161 = (v147.m_link.m_delta * v160);
                                const double v162 = (v150 + v161);
                                v163 = v162;
                            }

                            state.SetPhase(v140, v143, v147.m_bin, v163);
                        }
                        else
                        {
                            [[maybe_unused]] const auto v164 = state.Phase(v140, v143, v147.m_link.m_root);
                            [[maybe_unused]] const auto v165 = state.Omega(v140, v147.m_link.m_root);
                            state.SetOmega(v140, v147.m_bin, v165);
                            const double v166 = (v164 + v147.m_link.m_delta);
                            state.SetPhase(v140, v143, v147.m_bin, v166);
                        }

                    }

                }

                const double v167 = (v141.m_fade * v141.m_fade);
                const double v168 = (v167 * v141.m_fade);
                const double v169 = (v168 * v141.m_fade);
                struct loop_v170_Type
                {
                };

                [[maybe_unused]] loop_v170_Type loop_v170;
                for (std::size_t v171 = 0; v171 < 3; ++v171)
                {
                    const bool v172 = (v171 == 0);
                    double v180;
                    if (v172)
                    {
                        const double v173 = (0x10000000000000p-51 * v141.m_unisonGain);
                        const double v174 = (v173 * v141.m_unisonGain);
                        const double v175 = (v174 / 0x18000000000000p-51);
                        const double v176 = (1.0 - v175);
                        const double v177 = std::sqrt(v176);
                        v180 = v177;
                    }
                    else
                    {
                        const double v178 = std::sqrt(0x18000000000000p-51);
                        const double v179 = (v141.m_unisonGain / v178);
                        v180 = v179;
                    }

                    struct loop_v181_Type
                    {
                    };

                    [[maybe_unused]] loop_v181_Type loop_v181;
                    for (std::size_t v182 = 0; v182 < 2047; ++v182)
                    {
                        [[maybe_unused]] const auto v183 = state.SynthesisMagnitude(v140, v182);
                        [[maybe_unused]] const auto v184 = state.Phase(v140, v171, v182);
                        [[maybe_unused]] const auto v185 = state.Coefficient(v140, v182);
                        const double v186 = (1.0 - v169);
                        const bool v187 = (0.0 <= v186);
                        double v189;
                        if (v187)
                        {
                            const double v188 = (1.0 - v169);
                            v189 = v188;
                        }
                        else
                        {
                            v189 = 0.0;
                        }

                        const double v190 = (v189 * v180);
                        const double v191 = (v190 * v183);
                        [[maybe_unused]] const auto v192 = state.Polar(v191, v184);
                        const double v193 = (v185.m_real + v192.m_real);
                        const double v194 = (v185.m_imag + v192.m_imag);
                        state.SetCoefficient(v140, v182, {v193, v194});
                    }

                    const std::int64_t v195 = CodegenInteger::FromIndex(1);
                    const bool v196 = (v141.m_shift.m_numerator == v195);
                    if (v196)
                    {
                        const std::int64_t v197 = CodegenInteger::FromIndex(1);
                        const bool v198 = (v141.m_shift.m_denominator == v197);
                        if (v198)
                        {
                            struct loop_v199_Type
                            {
                            };

                            [[maybe_unused]] loop_v199_Type loop_v199;
                            for (std::size_t v200 = 0; v200 < 2047; ++v200)
                            {
                                [[maybe_unused]] const auto v201 = state.SynthesisMagnitude(v140, v200);
                                [[maybe_unused]] const auto v202 = state.Phase(v140, v171, v200);
                                [[maybe_unused]] const auto v203 = state.Coefficient(v140, v200);
                                const bool v204 = (0.0 <= v169);
                                double v205;
                                if (v204)
                                {
                                    v205 = v169;
                                }
                                else
                                {
                                    v205 = 0.0;
                                }

                                const double v206 = (v205 * v180);
                                const double v207 = (v206 * v201);
                                [[maybe_unused]] const auto v208 = state.Polar(v207, v202);
                                const double v209 = (v203.m_real + v208.m_real);
                                const double v210 = (v203.m_imag + v208.m_imag);
                                state.SetCoefficient(v140, v200, {v209, v210});
                            }

                        }
                        else
                        {
                            [[maybe_unused]] const auto v211 = state.Ratio({v141.m_shift.m_numerator, v141.m_shift.m_denominator});
                            [[maybe_unused]] const auto v212 = state.GraphSize(v140);
                            struct loop_v213_Type
                            {
                            };

                            [[maybe_unused]] loop_v213_Type loop_v213;
                            for (std::size_t v214 = 0; v214 < v212; ++v214)
                            {
                                [[maybe_unused]] const auto v215 = state.VisitAt(v140, v214);
                                const bool v216 = (v215.m_link.m_small == true);
                                if (v216)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v217 = state.Omega(v140, v215.m_link.m_root);
                                    const double v218 = (v217 * v211);
                                    const double v219 = (v218 * 0x10000000000000p-40);
                                    [[maybe_unused]] const auto v220 = state.Round(v219);
                                    const std::int64_t v221 = CodegenInteger::FromIndex(1);
                                    const bool v222 = (v221 <= v220);
                                    std::int64_t v224;
                                    if (v222)
                                    {
                                        v224 = v220;
                                    }
                                    else
                                    {
                                        const std::int64_t v223 = CodegenInteger::FromIndex(1);
                                        v224 = v223;
                                    }

                                    const std::int64_t v225 = CodegenInteger::FromIndex(4096);
                                    const std::int64_t v226 = CodegenInteger::FromIndex(1);
                                    const std::int64_t v227 = CodegenInteger::Subtract(v225, v226);
                                    const bool v228 = (v224 <= v227);
                                    std::int64_t v236;
                                    if (v228)
                                    {
                                        const std::int64_t v229 = CodegenInteger::FromIndex(1);
                                        const bool v230 = (v229 <= v220);
                                        std::int64_t v232;
                                        if (v230)
                                        {
                                            v232 = v220;
                                        }
                                        else
                                        {
                                            const std::int64_t v231 = CodegenInteger::FromIndex(1);
                                            v232 = v231;
                                        }

                                        v236 = v232;
                                    }
                                    else
                                    {
                                        const std::int64_t v233 = CodegenInteger::FromIndex(4096);
                                        const std::int64_t v234 = CodegenInteger::FromIndex(1);
                                        const std::int64_t v235 = CodegenInteger::Subtract(v233, v234);
                                        v236 = v235;
                                    }

                                    [[maybe_unused]] const auto v237 = state.Phase(v140, v171, v215.m_link.m_root);
                                    const double v238 = (v237 * v211);
                                    const bool v239 = (v215.m_link.m_root == v215.m_bin);
                                    const bool v240 = (v239 == true);
                                    std::int64_t v247;
                                    if (v240)
                                    {
                                        v247 = v236;
                                    }
                                    else
                                    {
                                        const size_t v241 = CodegenInteger::Add<size_t>(v215.m_link.m_root, 1);
                                        const std::int64_t v242 = CodegenInteger::FromIndex(v241);
                                        const std::int64_t v243 = CodegenInteger::Subtract(v236, v242);
                                        const size_t v244 = CodegenInteger::Add<size_t>(v215.m_bin, 1);
                                        const std::int64_t v245 = CodegenInteger::FromIndex(v244);
                                        const std::int64_t v246 = CodegenInteger::Add<std::int64_t>(v243, v245);
                                        v247 = v246;
                                    }

                                    const bool v248 = (v215.m_link.m_root == v215.m_bin);
                                    const bool v249 = (v248 == true);
                                    double v251;
                                    if (v249)
                                    {
                                        v251 = v238;
                                    }
                                    else
                                    {
                                        const double v250 = (v238 + v215.m_link.m_delta);
                                        v251 = v250;
                                    }

                                    const std::int64_t v252 = CodegenInteger::FromIndex(0);
                                    const bool v253 = (v252 < v247);
                                    bool v254;
                                    if (v253)
                                    {
                                        v254 = true;
                                    }
                                    else
                                    {
                                        v254 = false;
                                    }

                                    bool v274;
                                    size_t v275;
                                    if (v254)
                                    {
                                        const std::int64_t v255 = CodegenInteger::FromIndex(2048);
                                        const bool v256 = (v247 < v255);
                                        bool v257;
                                        if (v256)
                                        {
                                            v257 = true;
                                        }
                                        else
                                        {
                                            v257 = false;
                                        }

                                        bool v272;
                                        size_t v273;
                                        if (v257)
                                        {
                                            const size_t v258 = CodegenInteger::ToIndex(v247);
                                            const size_t v259 = (v258 < 1 ? 0 : v258 - 1);
                                            const size_t v260 = CodegenInteger::Add<size_t>(v259, 1);
                                            const double v261 = static_cast<double>(v260);
                                            const double v262 = (v261 / 0x10000000000000p-40);
                                            const double v263 = (v218 - v262);
                                            const double v264 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                            const bool v265 = (v264 < v263);
                                            bool v270;
                                            size_t v271;
                                            if (v265)
                                            {
                                                v270 = false;
                                                v271 = size_t{};
                                            }
                                            else
                                            {
                                                const double v266 = (-v263);
                                                const bool v267 = (v264 < v266);
                                                bool v268;
                                                size_t v269;
                                                if (v267)
                                                {
                                                    v268 = false;
                                                    v269 = size_t{};
                                                }
                                                else
                                                {
                                                    v268 = true;
                                                    v269 = v259;
                                                }

                                                v270 = v268;
                                                v271 = v269;
                                            }

                                            v272 = v270;
                                            v273 = v271;
                                        }
                                        else
                                        {
                                            v272 = false;
                                            v273 = size_t{};
                                        }

                                        v274 = v272;
                                        v275 = v273;
                                    }
                                    else
                                    {
                                        v274 = false;
                                        v275 = size_t{};
                                    }

                                    if (v274)
                                    {
                                        [[maybe_unused]] const auto v276 = state.SynthesisMagnitude(v140, v215.m_bin);
                                        [[maybe_unused]] const auto v277 = state.Coefficient(v140, v275);
                                        const bool v278 = (0.0 <= v169);
                                        double v279;
                                        if (v278)
                                        {
                                            v279 = v169;
                                        }
                                        else
                                        {
                                            v279 = 0.0;
                                        }

                                        const double v280 = (v279 * v180);
                                        const double v281 = (v280 * v276);
                                        [[maybe_unused]] const auto v282 = state.Polar(v281, v251);
                                        const double v283 = (v277.m_real + v282.m_real);
                                        const double v284 = (v277.m_imag + v282.m_imag);
                                        state.SetCoefficient(v140, v275, {v283, v284});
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
                        [[maybe_unused]] const auto v285 = state.Ratio({v141.m_shift.m_numerator, v141.m_shift.m_denominator});
                        [[maybe_unused]] const auto v286 = state.GraphSize(v140);
                        struct loop_v287_Type
                        {
                        };

                        [[maybe_unused]] loop_v287_Type loop_v287;
                        for (std::size_t v288 = 0; v288 < v286; ++v288)
                        {
                            [[maybe_unused]] const auto v289 = state.VisitAt(v140, v288);
                            const bool v290 = (v289.m_link.m_small == true);
                            if (v290)
                            {
                            }
                            else
                            {
                                [[maybe_unused]] const auto v291 = state.Omega(v140, v289.m_link.m_root);
                                const double v292 = (v291 * v285);
                                const double v293 = (v292 * 0x10000000000000p-40);
                                [[maybe_unused]] const auto v294 = state.Round(v293);
                                const std::int64_t v295 = CodegenInteger::FromIndex(1);
                                const bool v296 = (v295 <= v294);
                                std::int64_t v298;
                                if (v296)
                                {
                                    v298 = v294;
                                }
                                else
                                {
                                    const std::int64_t v297 = CodegenInteger::FromIndex(1);
                                    v298 = v297;
                                }

                                const std::int64_t v299 = CodegenInteger::FromIndex(4096);
                                const std::int64_t v300 = CodegenInteger::FromIndex(1);
                                const std::int64_t v301 = CodegenInteger::Subtract(v299, v300);
                                const bool v302 = (v298 <= v301);
                                std::int64_t v310;
                                if (v302)
                                {
                                    const std::int64_t v303 = CodegenInteger::FromIndex(1);
                                    const bool v304 = (v303 <= v294);
                                    std::int64_t v306;
                                    if (v304)
                                    {
                                        v306 = v294;
                                    }
                                    else
                                    {
                                        const std::int64_t v305 = CodegenInteger::FromIndex(1);
                                        v306 = v305;
                                    }

                                    v310 = v306;
                                }
                                else
                                {
                                    const std::int64_t v307 = CodegenInteger::FromIndex(4096);
                                    const std::int64_t v308 = CodegenInteger::FromIndex(1);
                                    const std::int64_t v309 = CodegenInteger::Subtract(v307, v308);
                                    v310 = v309;
                                }

                                [[maybe_unused]] const auto v311 = state.Phase(v140, v171, v289.m_link.m_root);
                                const double v312 = (v311 * v285);
                                const bool v313 = (v289.m_link.m_root == v289.m_bin);
                                const bool v314 = (v313 == true);
                                std::int64_t v321;
                                if (v314)
                                {
                                    v321 = v310;
                                }
                                else
                                {
                                    const size_t v315 = CodegenInteger::Add<size_t>(v289.m_link.m_root, 1);
                                    const std::int64_t v316 = CodegenInteger::FromIndex(v315);
                                    const std::int64_t v317 = CodegenInteger::Subtract(v310, v316);
                                    const size_t v318 = CodegenInteger::Add<size_t>(v289.m_bin, 1);
                                    const std::int64_t v319 = CodegenInteger::FromIndex(v318);
                                    const std::int64_t v320 = CodegenInteger::Add<std::int64_t>(v317, v319);
                                    v321 = v320;
                                }

                                const bool v322 = (v289.m_link.m_root == v289.m_bin);
                                const bool v323 = (v322 == true);
                                double v325;
                                if (v323)
                                {
                                    v325 = v312;
                                }
                                else
                                {
                                    const double v324 = (v312 + v289.m_link.m_delta);
                                    v325 = v324;
                                }

                                const std::int64_t v326 = CodegenInteger::FromIndex(0);
                                const bool v327 = (v326 < v321);
                                bool v328;
                                if (v327)
                                {
                                    v328 = true;
                                }
                                else
                                {
                                    v328 = false;
                                }

                                bool v348;
                                size_t v349;
                                if (v328)
                                {
                                    const std::int64_t v329 = CodegenInteger::FromIndex(2048);
                                    const bool v330 = (v321 < v329);
                                    bool v331;
                                    if (v330)
                                    {
                                        v331 = true;
                                    }
                                    else
                                    {
                                        v331 = false;
                                    }

                                    bool v346;
                                    size_t v347;
                                    if (v331)
                                    {
                                        const size_t v332 = CodegenInteger::ToIndex(v321);
                                        const size_t v333 = (v332 < 1 ? 0 : v332 - 1);
                                        const size_t v334 = CodegenInteger::Add<size_t>(v333, 1);
                                        const double v335 = static_cast<double>(v334);
                                        const double v336 = (v335 / 0x10000000000000p-40);
                                        const double v337 = (v292 - v336);
                                        const double v338 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                        const bool v339 = (v338 < v337);
                                        bool v344;
                                        size_t v345;
                                        if (v339)
                                        {
                                            v344 = false;
                                            v345 = size_t{};
                                        }
                                        else
                                        {
                                            const double v340 = (-v337);
                                            const bool v341 = (v338 < v340);
                                            bool v342;
                                            size_t v343;
                                            if (v341)
                                            {
                                                v342 = false;
                                                v343 = size_t{};
                                            }
                                            else
                                            {
                                                v342 = true;
                                                v343 = v333;
                                            }

                                            v344 = v342;
                                            v345 = v343;
                                        }

                                        v346 = v344;
                                        v347 = v345;
                                    }
                                    else
                                    {
                                        v346 = false;
                                        v347 = size_t{};
                                    }

                                    v348 = v346;
                                    v349 = v347;
                                }
                                else
                                {
                                    v348 = false;
                                    v349 = size_t{};
                                }

                                if (v348)
                                {
                                    [[maybe_unused]] const auto v350 = state.SynthesisMagnitude(v140, v289.m_bin);
                                    [[maybe_unused]] const auto v351 = state.Coefficient(v140, v349);
                                    const bool v352 = (0.0 <= v169);
                                    double v353;
                                    if (v352)
                                    {
                                        v353 = v169;
                                    }
                                    else
                                    {
                                        v353 = 0.0;
                                    }

                                    const double v354 = (v353 * v180);
                                    const double v355 = (v354 * v350);
                                    [[maybe_unused]] const auto v356 = state.Polar(v355, v325);
                                    const double v357 = (v351.m_real + v356.m_real);
                                    const double v358 = (v351.m_imag + v356.m_imag);
                                    state.SetCoefficient(v140, v349, {v357, v358});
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
            const size_t v359 = input.m_frame.m_frameSize;
            struct loop_v360_Type
            {
            };

            [[maybe_unused]] loop_v360_Type loop_v360;
            for (std::size_t v361 = 0; v361 < v359; ++v361)
            {
                [[maybe_unused]] const auto v362 = state.Window(v361);
                const size_t v363 = input.m_frame.m_count;
                struct loop_v364_Type
                {
                };

                [[maybe_unused]] loop_v364_Type loop_v364;
                for (std::size_t v365 = 0; v365 < v363; ++v365)
                {
                    [[maybe_unused]] const auto v366 = state.GetSample(v365, v361);
                    const double v367 = (v366 * v362);
                    state.PutSample(v365, v361, v367);
                }

            }

        }
        else
        {
            if (input.m_frame.m_stage == 1u)
            {
                state.FFT(false);
                const size_t v368 = input.m_frame.m_count;
                struct loop_v369_Type
                {
                };

                [[maybe_unused]] loop_v369_Type loop_v369;
                for (std::size_t v370 = 0; v370 < v368; ++v370)
                {
                    [[maybe_unused]] const auto v371 = state.SlewCutoff(v370);
                    const bool v372 = (0x10000000000000p-53 <= v371);
                    if (v372)
                    {
                        struct loop_v373_Type
                        {
                        };

                        [[maybe_unused]] loop_v373_Type loop_v373;
                        for (std::size_t v374 = 0; v374 < 2047; ++v374)
                        {
                            [[maybe_unused]] const auto v375 = state.Measurement(v370, v374);
                            [[maybe_unused]] const auto v376 = state.PreviousPhase(v370, v374);
                            const size_t v377 = CodegenInteger::Add<size_t>(v374, 1);
                            const double v378 = static_cast<double>(v377);
                            const double v379 = (v378 / 0x10000000000000p-40);
                            const double v380 = (v375.m_phase - v376);
                            const double v381 = (v379 * 0x10000000000000p-42);
                            const double v382 = (v380 - v381);
                            const double v383 = std::floor(v382);
                            const double v384 = (v382 - v383);
                            const bool v385 = (0x10000000000000p-53 < v384);
                            double v387;
                            if (v385)
                            {
                                const double v386 = (v384 - 1.0);
                                v387 = v386;
                            }
                            else
                            {
                                v387 = v384;
                            }

                            const double v388 = (v387 / 0x10000000000000p-42);
                            const double v389 = (v388 + v379);
                            state.SetCurrent(v370, v374, {v375.m_magnitude, v375.m_phase}, v389);
                            [[maybe_unused]] const auto v390 = state.SynthesisMagnitude(v370, v374);
                            const bool v391 = (v390 < v375.m_magnitude);
                            double v395;
                            if (v391)
                            {
                                const double v392 = (v375.m_magnitude - v390);
                                const double v393 = (v392 * 1.0);
                                const double v394 = (v390 + v393);
                                v395 = v394;
                            }
                            else
                            {
                                v395 = v375.m_magnitude;
                            }

                            state.SetMagnitude(v370, v374, v395);
                        }

                    }
                    else
                    {
                        [[maybe_unused]] const auto v396 = state.SlewCoefficient(v371);
                        struct loop_v397_Type
                        {
                        };

                        [[maybe_unused]] loop_v397_Type loop_v397;
                        for (std::size_t v398 = 0; v398 < 2047; ++v398)
                        {
                            [[maybe_unused]] const auto v399 = state.Measurement(v370, v398);
                            [[maybe_unused]] const auto v400 = state.PreviousPhase(v370, v398);
                            const size_t v401 = CodegenInteger::Add<size_t>(v398, 1);
                            const double v402 = static_cast<double>(v401);
                            const double v403 = (v402 / 0x10000000000000p-40);
                            const double v404 = (v399.m_phase - v400);
                            const double v405 = (v403 * 0x10000000000000p-42);
                            const double v406 = (v404 - v405);
                            const double v407 = std::floor(v406);
                            const double v408 = (v406 - v407);
                            const bool v409 = (0x10000000000000p-53 < v408);
                            double v411;
                            if (v409)
                            {
                                const double v410 = (v408 - 1.0);
                                v411 = v410;
                            }
                            else
                            {
                                v411 = v408;
                            }

                            const double v412 = (v411 / 0x10000000000000p-42);
                            const double v413 = (v412 + v403);
                            state.SetCurrent(v370, v398, {v399.m_magnitude, v399.m_phase}, v413);
                            [[maybe_unused]] const auto v414 = state.SynthesisMagnitude(v370, v398);
                            const bool v415 = (v414 < v399.m_magnitude);
                            double v419;
                            if (v415)
                            {
                                const double v416 = (v399.m_magnitude - v414);
                                const double v417 = (v416 * v396);
                                const double v418 = (v414 + v417);
                                v419 = v418;
                            }
                            else
                            {
                                v419 = v399.m_magnitude;
                            }

                            state.SetMagnitude(v370, v398, v419);
                        }

                    }

                }

                const size_t v420 = input.m_frame.m_count;
                struct loop_v421_Type
                {
                };

                [[maybe_unused]] loop_v421_Type loop_v421;
                for (std::size_t v422 = 0; v422 < v420; ++v422)
                {
                    state.ClearOrder(v422);
                    [[maybe_unused]] double loop_v423;
                    loop_v423 = 0.0;
                    for (std::size_t v424 = 0; v424 < 2047; ++v424)
                    {
                        [[maybe_unused]] const auto v425 = state.Magnitude(v422, v424);
                        [[maybe_unused]] const auto v426 = state.PreviousMagnitude(v422, v424);
                        const bool v427 = (loop_v423 <= v425);
                        double v428;
                        if (v427)
                        {
                            v428 = v425;
                        }
                        else
                        {
                            v428 = loop_v423;
                        }

                        const bool v429 = (v428 <= v426);
                        double v432;
                        if (v429)
                        {
                            v432 = v426;
                        }
                        else
                        {
                            const bool v430 = (loop_v423 <= v425);
                            double v431;
                            if (v430)
                            {
                                v431 = v425;
                            }
                            else
                            {
                                v431 = loop_v423;
                            }

                            v432 = v431;
                        }

                        loop_v423 = v432;
                    }

                    const bool v433 = (input.m_schmitt == true);
                    double v434;
                    if (v433)
                    {
                        v434 = 0x10763f01e8e5aep-64;
                    }
                    else
                    {
                        v434 = input.m_fixedFloor;
                    }

                    const double v435 = (loop_v423 * v434);
                    const double v436 = (loop_v423 * 0x10624dd2f1a9fcp-62);
                    struct loop_v437_Type
                    {
                    };

                    [[maybe_unused]] loop_v437_Type loop_v437;
                    for (std::size_t v438 = 0; v438 < 2047; ++v438)
                    {
                        [[maybe_unused]] const auto v439 = state.Magnitude(v422, v438);
                        [[maybe_unused]] const auto v440 = state.Gate(v422, v438);
                        const bool v441 = (input.m_schmitt == true);
                        unsigned v452;
                        if (v441)
                        {
                            const bool v442 = (v439 <= 0.0);
                            unsigned v449;
                            if (v442)
                            {
                                v449 = 0u;
                            }
                            else
                            {
                                const bool v443 = (v439 < v435);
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
                            const bool v450 = (v439 < v435);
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

                        state.SetGate(v422, v438, v452);
                        if (v452 == 0u)
                        {
                            [[maybe_unused]] const auto v453 = state.NextPhase();
                            state.Put(v422, v438, {v438, v453, true});
                        }
                        else
                        {
                            if (v452 == 1u)
                            {
                                [[maybe_unused]] const auto v454 = state.PreviousMagnitude(v422, v438);
                                state.Push({v438, true, v454});
                            }
                            else
                            {
                                [[maybe_unused]] const auto v455 = state.PreviousMagnitude(v422, v438);
                                state.Push({v438, true, v455});
                            }

                        }

                    }

                    struct loop_v456_Type
                    {
                    };

                    [[maybe_unused]] loop_v456_Type loop_v456;
                    for (std::size_t v457 = 0; v457 < 4094; ++v457)
                    {
                        [[maybe_unused]] const auto v458 = state.Pop();
                        bool v496;
                        if (v458.m_present)
                        {
                            const bool v459 = (v458.m_value.m_previous == true);
                            if (v459)
                            {
                                [[maybe_unused]] const auto v460 = state.Computed(v422, v458.m_value.m_bin);
                                const bool v461 = (v460 == true);
                                if (v461)
                                {
                                }
                                else
                                {
                                    [[maybe_unused]] const auto v462 = state.Omega(v422, v458.m_value.m_bin);
                                    const double v463 = (v462 * 0x10000000000000p-42);
                                    state.Put(v422, v458.m_value.m_bin, {v458.m_value.m_bin, v463, false});
                                    [[maybe_unused]] const auto v464 = state.Magnitude(v422, v458.m_value.m_bin);
                                    state.Push({v458.m_value.m_bin, false, v464});
                                }

                            }
                            else
                            {
                                const size_t v465 = CodegenInteger::Add<size_t>(v458.m_value.m_bin, 1);
                                const bool v466 = (v465 < 2047);
                                bool v468;
                                size_t v469;
                                if (v466)
                                {
                                    const size_t v467 = CodegenInteger::Add<size_t>(v458.m_value.m_bin, 1);
                                    v468 = true;
                                    v469 = v467;
                                }
                                else
                                {
                                    v468 = false;
                                    v469 = size_t{};
                                }

                                if (v468)
                                {
                                    [[maybe_unused]] const auto v470 = state.Computed(v422, v469);
                                    const bool v471 = (v470 == true);
                                    if (v471)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v472 = state.Link(v422, v458.m_value.m_bin);
                                        [[maybe_unused]] const auto v473 = state.AnalysisPhase(v422, v469);
                                        [[maybe_unused]] const auto v474 = state.AnalysisPhase(v422, v458.m_value.m_bin);
                                        const double v475 = (v473 - v474);
                                        const bool v476 = (v472.m_root == v458.m_value.m_bin);
                                        const bool v477 = (v476 == true);
                                        double v479;
                                        if (v477)
                                        {
                                            v479 = v475;
                                        }
                                        else
                                        {
                                            const double v478 = (v475 + v472.m_delta);
                                            v479 = v478;
                                        }

                                        state.Put(v422, v469, {v472.m_root, v479, false});
                                        [[maybe_unused]] const auto v480 = state.Magnitude(v422, v469);
                                        state.Push({v469, false, v480});
                                    }

                                }
                                else
                                {
                                }

                                const bool v481 = (0 < v458.m_value.m_bin);
                                bool v483;
                                size_t v484;
                                if (v481)
                                {
                                    const size_t v482 = (v458.m_value.m_bin < 1 ? 0 : v458.m_value.m_bin - 1);
                                    v483 = true;
                                    v484 = v482;
                                }
                                else
                                {
                                    v483 = false;
                                    v484 = size_t{};
                                }

                                if (v483)
                                {
                                    [[maybe_unused]] const auto v485 = state.Computed(v422, v484);
                                    const bool v486 = (v485 == true);
                                    if (v486)
                                    {
                                    }
                                    else
                                    {
                                        [[maybe_unused]] const auto v487 = state.Link(v422, v458.m_value.m_bin);
                                        [[maybe_unused]] const auto v488 = state.AnalysisPhase(v422, v484);
                                        [[maybe_unused]] const auto v489 = state.AnalysisPhase(v422, v458.m_value.m_bin);
                                        const double v490 = (v488 - v489);
                                        const bool v491 = (v487.m_root == v458.m_value.m_bin);
                                        const bool v492 = (v491 == true);
                                        double v494;
                                        if (v492)
                                        {
                                            v494 = v490;
                                        }
                                        else
                                        {
                                            const double v493 = (v490 + v487.m_delta);
                                            v494 = v493;
                                        }

                                        state.Put(v422, v484, {v487.m_root, v494, false});
                                        [[maybe_unused]] const auto v495 = state.Magnitude(v422, v484);
                                        state.Push({v484, false, v495});
                                    }

                                }
                                else
                                {
                                }

                            }

                            v496 = false;
                        }
                        else
                        {
                            v496 = true;
                        }

                        if (v496)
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
                    const size_t v497 = input.m_frame.m_count;
                    struct loop_v498_Type
                    {
                    };

                    [[maybe_unused]] loop_v498_Type loop_v498;
                    for (std::size_t v499 = 0; v499 < v497; ++v499)
                    {
                        struct loop_v500_Type
                        {
                        };

                        [[maybe_unused]] loop_v500_Type loop_v500;
                        for (std::size_t v501 = 0; v501 < 2047; ++v501)
                        {
                            [[maybe_unused]] const auto v502 = state.Measurement(v499, v501);
                            state.SetPrevious(v499, v501, {v502.m_magnitude, v502.m_phase});
                        }

                    }

                }
                else
                {
                    if (input.m_frame.m_stage == 3u)
                    {
                        const size_t v503 = input.m_frame.m_count;
                        struct loop_v504_Type
                        {
                        };

                        [[maybe_unused]] loop_v504_Type loop_v504;
                        for (std::size_t v505 = 0; v505 < v503; ++v505)
                        {
                            struct loop_v506_Type
                            {
                            };

                            [[maybe_unused]] loop_v506_Type loop_v506;
                            for (std::size_t v507 = 0; v507 < 2047; ++v507)
                            {
                                [[maybe_unused]] const auto v508 = state.Measurement(v505, v507);
                                state.SetPrevious(v505, v507, {v508.m_magnitude, v508.m_phase});
                            }

                        }

                    }
                    else
                    {
                        if (input.m_frame.m_stage == 4u)
                        {
                            const size_t v509 = input.m_frame.m_count;
                            struct loop_v510_Type
                            {
                            };

                            [[maybe_unused]] loop_v510_Type loop_v510;
                            for (std::size_t v511 = 0; v511 < v509; ++v511)
                            {
                                [[maybe_unused]] const auto v512 = state.SlewCutoff(v511);
                                const bool v513 = (0x10000000000000p-53 <= v512);
                                if (v513)
                                {
                                    struct loop_v514_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v514_Type loop_v514;
                                    for (std::size_t v515 = 0; v515 < 2047; ++v515)
                                    {
                                        [[maybe_unused]] const auto v516 = state.Measurement(v511, v515);
                                        [[maybe_unused]] const auto v517 = state.PreviousPhase(v511, v515);
                                        const size_t v518 = CodegenInteger::Add<size_t>(v515, 1);
                                        const double v519 = static_cast<double>(v518);
                                        const double v520 = (v519 / 0x10000000000000p-40);
                                        const double v521 = (v516.m_phase - v517);
                                        const double v522 = (v520 * 0x10000000000000p-42);
                                        const double v523 = (v521 - v522);
                                        const double v524 = std::floor(v523);
                                        const double v525 = (v523 - v524);
                                        const bool v526 = (0x10000000000000p-53 < v525);
                                        double v528;
                                        if (v526)
                                        {
                                            const double v527 = (v525 - 1.0);
                                            v528 = v527;
                                        }
                                        else
                                        {
                                            v528 = v525;
                                        }

                                        const double v529 = (v528 / 0x10000000000000p-42);
                                        const double v530 = (v529 + v520);
                                        state.SetCurrent(v511, v515, {v516.m_magnitude, v516.m_phase}, v530);
                                        [[maybe_unused]] const auto v531 = state.SynthesisMagnitude(v511, v515);
                                        const bool v532 = (v531 < v516.m_magnitude);
                                        double v536;
                                        if (v532)
                                        {
                                            const double v533 = (v516.m_magnitude - v531);
                                            const double v534 = (v533 * 1.0);
                                            const double v535 = (v531 + v534);
                                            v536 = v535;
                                        }
                                        else
                                        {
                                            v536 = v516.m_magnitude;
                                        }

                                        state.SetMagnitude(v511, v515, v536);
                                    }

                                }
                                else
                                {
                                    [[maybe_unused]] const auto v537 = state.SlewCoefficient(v512);
                                    struct loop_v538_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v538_Type loop_v538;
                                    for (std::size_t v539 = 0; v539 < 2047; ++v539)
                                    {
                                        [[maybe_unused]] const auto v540 = state.Measurement(v511, v539);
                                        [[maybe_unused]] const auto v541 = state.PreviousPhase(v511, v539);
                                        const size_t v542 = CodegenInteger::Add<size_t>(v539, 1);
                                        const double v543 = static_cast<double>(v542);
                                        const double v544 = (v543 / 0x10000000000000p-40);
                                        const double v545 = (v540.m_phase - v541);
                                        const double v546 = (v544 * 0x10000000000000p-42);
                                        const double v547 = (v545 - v546);
                                        const double v548 = std::floor(v547);
                                        const double v549 = (v547 - v548);
                                        const bool v550 = (0x10000000000000p-53 < v549);
                                        double v552;
                                        if (v550)
                                        {
                                            const double v551 = (v549 - 1.0);
                                            v552 = v551;
                                        }
                                        else
                                        {
                                            v552 = v549;
                                        }

                                        const double v553 = (v552 / 0x10000000000000p-42);
                                        const double v554 = (v553 + v544);
                                        state.SetCurrent(v511, v539, {v540.m_magnitude, v540.m_phase}, v554);
                                        [[maybe_unused]] const auto v555 = state.SynthesisMagnitude(v511, v539);
                                        const bool v556 = (v555 < v540.m_magnitude);
                                        double v560;
                                        if (v556)
                                        {
                                            const double v557 = (v540.m_magnitude - v555);
                                            const double v558 = (v557 * v537);
                                            const double v559 = (v555 + v558);
                                            v560 = v559;
                                        }
                                        else
                                        {
                                            v560 = v540.m_magnitude;
                                        }

                                        state.SetMagnitude(v511, v539, v560);
                                    }

                                }

                            }

                        }
                        else
                        {
                            if (input.m_frame.m_stage == 5u)
                            {
                                const size_t v561 = input.m_frame.m_count;
                                struct loop_v562_Type
                                {
                                };

                                [[maybe_unused]] loop_v562_Type loop_v562;
                                for (std::size_t v563 = 0; v563 < v561; ++v563)
                                {
                                    struct loop_v564_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v564_Type loop_v564;
                                    for (std::size_t v565 = 0; v565 < 2047; ++v565)
                                    {
                                        [[maybe_unused]] const auto v566 = state.Current(v563, v565);
                                        state.SetPrevious(v563, v565, {v566.m_magnitude, v566.m_phase});
                                    }

                                }

                            }
                            else
                            {
                                if (input.m_frame.m_stage == 6u)
                                {
                                    const size_t v567 = input.m_frame.m_count;
                                    struct loop_v568_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v568_Type loop_v568;
                                    for (std::size_t v569 = 0; v569 < v567; ++v569)
                                    {
                                        [[maybe_unused]] const auto v570 = state.Current(v569, input.m_frame.m_bin);
                                        [[maybe_unused]] const auto v571 = state.PreviousPhase(v569, input.m_frame.m_bin);
                                        const size_t v572 = CodegenInteger::Add<size_t>(input.m_frame.m_bin, 1);
                                        const double v573 = static_cast<double>(v572);
                                        const double v574 = (v573 / 0x10000000000000p-40);
                                        const double v575 = (v570.m_phase - v571);
                                        const double v576 = (v574 * 0x10000000000000p-42);
                                        const double v577 = (v575 - v576);
                                        const double v578 = std::floor(v577);
                                        const double v579 = (v577 - v578);
                                        const bool v580 = (0x10000000000000p-53 < v579);
                                        double v582;
                                        if (v580)
                                        {
                                            const double v581 = (v579 - 1.0);
                                            v582 = v581;
                                        }
                                        else
                                        {
                                            v582 = v579;
                                        }

                                        const double v583 = (v582 / 0x10000000000000p-42);
                                        const double v584 = (v583 + v574);
                                        state.SetCurrent(v569, input.m_frame.m_bin, {v570.m_magnitude, v570.m_phase}, v584);
                                    }

                                }
                                else
                                {
                                    if (input.m_frame.m_stage == 7u)
                                    {
                                        const size_t v585 = input.m_frame.m_count;
                                        struct loop_v586_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v586_Type loop_v586;
                                        for (std::size_t v587 = 0; v587 < v585; ++v587)
                                        {
                                            state.ClearAnalysisMagnitude(v587);
                                            state.ClearPreviousMagnitude(v587);
                                            state.ClearAnalysisPhase(v587);
                                            state.ClearPreviousPhase(v587);
                                            state.ClearOmega(v587);
                                            struct loop_v588_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v588_Type loop_v588;
                                            for (std::size_t v589 = 0; v589 < 3; ++v589)
                                            {
                                                state.ClearOscillatorPhase(v587, v589);
                                            }

                                            state.ClearGates(v587);
                                            state.ClearOrder(v587);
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
                                            struct loop_v590_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v590_Type loop_v590;
                                            for (std::size_t v591 = 0; v591 < 3; ++v591)
                                            {
                                                state.ClearOscillatorPhase(input.m_frame.m_lane, v591);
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
                                                const size_t v592 = input.m_frame.m_count;
                                                struct loop_v593_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v593_Type loop_v593;
                                                for (std::size_t v594 = 0; v594 < v592; ++v594)
                                                {
                                                    state.SetSlewCutoff(v594, input.m_slewUp[v594]);
                                                }

                                                state.FFT(false);
                                                const size_t v595 = input.m_frame.m_count;
                                                struct loop_v596_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v596_Type loop_v596;
                                                for (std::size_t v597 = 0; v597 < v595; ++v597)
                                                {
                                                    [[maybe_unused]] const auto v598 = state.SlewCutoff(v597);
                                                    const bool v599 = (0x10000000000000p-53 <= v598);
                                                    if (v599)
                                                    {
                                                        struct loop_v600_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v600_Type loop_v600;
                                                        for (std::size_t v601 = 0; v601 < 2047; ++v601)
                                                        {
                                                            [[maybe_unused]] const auto v602 = state.Measurement(v597, v601);
                                                            [[maybe_unused]] const auto v603 = state.PreviousPhase(v597, v601);
                                                            const size_t v604 = CodegenInteger::Add<size_t>(v601, 1);
                                                            const double v605 = static_cast<double>(v604);
                                                            const double v606 = (v605 / 0x10000000000000p-40);
                                                            const double v607 = (v602.m_phase - v603);
                                                            const double v608 = (v606 * 0x10000000000000p-42);
                                                            const double v609 = (v607 - v608);
                                                            const double v610 = std::floor(v609);
                                                            const double v611 = (v609 - v610);
                                                            const bool v612 = (0x10000000000000p-53 < v611);
                                                            double v614;
                                                            if (v612)
                                                            {
                                                                const double v613 = (v611 - 1.0);
                                                                v614 = v613;
                                                            }
                                                            else
                                                            {
                                                                v614 = v611;
                                                            }

                                                            const double v615 = (v614 / 0x10000000000000p-42);
                                                            const double v616 = (v615 + v606);
                                                            state.SetCurrent(v597, v601, {v602.m_magnitude, v602.m_phase}, v616);
                                                            [[maybe_unused]] const auto v617 = state.SynthesisMagnitude(v597, v601);
                                                            const bool v618 = (v617 < v602.m_magnitude);
                                                            double v622;
                                                            if (v618)
                                                            {
                                                                const double v619 = (v602.m_magnitude - v617);
                                                                const double v620 = (v619 * 1.0);
                                                                const double v621 = (v617 + v620);
                                                                v622 = v621;
                                                            }
                                                            else
                                                            {
                                                                v622 = v602.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v597, v601, v622);
                                                        }

                                                    }
                                                    else
                                                    {
                                                        [[maybe_unused]] const auto v623 = state.SlewCoefficient(v598);
                                                        struct loop_v624_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v624_Type loop_v624;
                                                        for (std::size_t v625 = 0; v625 < 2047; ++v625)
                                                        {
                                                            [[maybe_unused]] const auto v626 = state.Measurement(v597, v625);
                                                            [[maybe_unused]] const auto v627 = state.PreviousPhase(v597, v625);
                                                            const size_t v628 = CodegenInteger::Add<size_t>(v625, 1);
                                                            const double v629 = static_cast<double>(v628);
                                                            const double v630 = (v629 / 0x10000000000000p-40);
                                                            const double v631 = (v626.m_phase - v627);
                                                            const double v632 = (v630 * 0x10000000000000p-42);
                                                            const double v633 = (v631 - v632);
                                                            const double v634 = std::floor(v633);
                                                            const double v635 = (v633 - v634);
                                                            const bool v636 = (0x10000000000000p-53 < v635);
                                                            double v638;
                                                            if (v636)
                                                            {
                                                                const double v637 = (v635 - 1.0);
                                                                v638 = v637;
                                                            }
                                                            else
                                                            {
                                                                v638 = v635;
                                                            }

                                                            const double v639 = (v638 / 0x10000000000000p-42);
                                                            const double v640 = (v639 + v630);
                                                            state.SetCurrent(v597, v625, {v626.m_magnitude, v626.m_phase}, v640);
                                                            [[maybe_unused]] const auto v641 = state.SynthesisMagnitude(v597, v625);
                                                            const bool v642 = (v641 < v626.m_magnitude);
                                                            double v646;
                                                            if (v642)
                                                            {
                                                                const double v643 = (v626.m_magnitude - v641);
                                                                const double v644 = (v643 * v623);
                                                                const double v645 = (v641 + v644);
                                                                v646 = v645;
                                                            }
                                                            else
                                                            {
                                                                v646 = v626.m_magnitude;
                                                            }

                                                            state.SetMagnitude(v597, v625, v646);
                                                        }

                                                    }

                                                }

                                                const size_t v647 = input.m_frame.m_count;
                                                struct loop_v648_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v648_Type loop_v648;
                                                for (std::size_t v649 = 0; v649 < v647; ++v649)
                                                {
                                                    state.ClearOrder(v649);
                                                    [[maybe_unused]] double loop_v650;
                                                    loop_v650 = 0.0;
                                                    for (std::size_t v651 = 0; v651 < 2047; ++v651)
                                                    {
                                                        [[maybe_unused]] const auto v652 = state.Magnitude(v649, v651);
                                                        [[maybe_unused]] const auto v653 = state.PreviousMagnitude(v649, v651);
                                                        const bool v654 = (loop_v650 <= v652);
                                                        double v655;
                                                        if (v654)
                                                        {
                                                            v655 = v652;
                                                        }
                                                        else
                                                        {
                                                            v655 = loop_v650;
                                                        }

                                                        const bool v656 = (v655 <= v653);
                                                        double v659;
                                                        if (v656)
                                                        {
                                                            v659 = v653;
                                                        }
                                                        else
                                                        {
                                                            const bool v657 = (loop_v650 <= v652);
                                                            double v658;
                                                            if (v657)
                                                            {
                                                                v658 = v652;
                                                            }
                                                            else
                                                            {
                                                                v658 = loop_v650;
                                                            }

                                                            v659 = v658;
                                                        }

                                                        loop_v650 = v659;
                                                    }

                                                    const bool v660 = (input.m_schmitt == true);
                                                    double v661;
                                                    if (v660)
                                                    {
                                                        v661 = 0x10763f01e8e5aep-64;
                                                    }
                                                    else
                                                    {
                                                        v661 = input.m_fixedFloor;
                                                    }

                                                    const double v662 = (loop_v650 * v661);
                                                    const double v663 = (loop_v650 * 0x10624dd2f1a9fcp-62);
                                                    struct loop_v664_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v664_Type loop_v664;
                                                    for (std::size_t v665 = 0; v665 < 2047; ++v665)
                                                    {
                                                        [[maybe_unused]] const auto v666 = state.Magnitude(v649, v665);
                                                        [[maybe_unused]] const auto v667 = state.Gate(v649, v665);
                                                        const bool v668 = (input.m_schmitt == true);
                                                        unsigned v679;
                                                        if (v668)
                                                        {
                                                            const bool v669 = (v666 <= 0.0);
                                                            unsigned v676;
                                                            if (v669)
                                                            {
                                                                v676 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v670 = (v666 < v662);
                                                                unsigned v675;
                                                                if (v670)
                                                                {
                                                                    v675 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v674;
                                                                    if (v667 == 0u)
                                                                    {
                                                                        const bool v671 = (v663 < v666);
                                                                        unsigned v672;
                                                                        if (v671)
                                                                        {
                                                                            v672 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v672 = 0u;
                                                                        }

                                                                        v674 = v672;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v673;
                                                                        if (v667 == 1u)
                                                                        {
                                                                            v673 = 2u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v673 = 2u;
                                                                        }

                                                                        v674 = v673;
                                                                    }

                                                                    v675 = v674;
                                                                }

                                                                v676 = v675;
                                                            }

                                                            v679 = v676;
                                                        }
                                                        else
                                                        {
                                                            const bool v677 = (v666 < v662);
                                                            unsigned v678;
                                                            if (v677)
                                                            {
                                                                v678 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v678 = 2u;
                                                            }

                                                            v679 = v678;
                                                        }

                                                        state.SetGate(v649, v665, v679);
                                                        if (v679 == 0u)
                                                        {
                                                            [[maybe_unused]] const auto v680 = state.NextPhase();
                                                            state.Put(v649, v665, {v665, v680, true});
                                                        }
                                                        else
                                                        {
                                                            if (v679 == 1u)
                                                            {
                                                                [[maybe_unused]] const auto v681 = state.PreviousMagnitude(v649, v665);
                                                                state.Push({v665, true, v681});
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v682 = state.PreviousMagnitude(v649, v665);
                                                                state.Push({v665, true, v682});
                                                            }

                                                        }

                                                    }

                                                    struct loop_v683_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v683_Type loop_v683;
                                                    for (std::size_t v684 = 0; v684 < 4094; ++v684)
                                                    {
                                                        [[maybe_unused]] const auto v685 = state.Pop();
                                                        bool v723;
                                                        if (v685.m_present)
                                                        {
                                                            const bool v686 = (v685.m_value.m_previous == true);
                                                            if (v686)
                                                            {
                                                                [[maybe_unused]] const auto v687 = state.Computed(v649, v685.m_value.m_bin);
                                                                const bool v688 = (v687 == true);
                                                                if (v688)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v689 = state.Omega(v649, v685.m_value.m_bin);
                                                                    const double v690 = (v689 * 0x10000000000000p-42);
                                                                    state.Put(v649, v685.m_value.m_bin, {v685.m_value.m_bin, v690, false});
                                                                    [[maybe_unused]] const auto v691 = state.Magnitude(v649, v685.m_value.m_bin);
                                                                    state.Push({v685.m_value.m_bin, false, v691});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v692 = CodegenInteger::Add<size_t>(v685.m_value.m_bin, 1);
                                                                const bool v693 = (v692 < 2047);
                                                                bool v695;
                                                                size_t v696;
                                                                if (v693)
                                                                {
                                                                    const size_t v694 = CodegenInteger::Add<size_t>(v685.m_value.m_bin, 1);
                                                                    v695 = true;
                                                                    v696 = v694;
                                                                }
                                                                else
                                                                {
                                                                    v695 = false;
                                                                    v696 = size_t{};
                                                                }

                                                                if (v695)
                                                                {
                                                                    [[maybe_unused]] const auto v697 = state.Computed(v649, v696);
                                                                    const bool v698 = (v697 == true);
                                                                    if (v698)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v699 = state.Link(v649, v685.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v700 = state.AnalysisPhase(v649, v696);
                                                                        [[maybe_unused]] const auto v701 = state.AnalysisPhase(v649, v685.m_value.m_bin);
                                                                        const double v702 = (v700 - v701);
                                                                        const bool v703 = (v699.m_root == v685.m_value.m_bin);
                                                                        const bool v704 = (v703 == true);
                                                                        double v706;
                                                                        if (v704)
                                                                        {
                                                                            v706 = v702;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v705 = (v702 + v699.m_delta);
                                                                            v706 = v705;
                                                                        }

                                                                        state.Put(v649, v696, {v699.m_root, v706, false});
                                                                        [[maybe_unused]] const auto v707 = state.Magnitude(v649, v696);
                                                                        state.Push({v696, false, v707});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                                const bool v708 = (0 < v685.m_value.m_bin);
                                                                bool v710;
                                                                size_t v711;
                                                                if (v708)
                                                                {
                                                                    const size_t v709 = (v685.m_value.m_bin < 1 ? 0 : v685.m_value.m_bin - 1);
                                                                    v710 = true;
                                                                    v711 = v709;
                                                                }
                                                                else
                                                                {
                                                                    v710 = false;
                                                                    v711 = size_t{};
                                                                }

                                                                if (v710)
                                                                {
                                                                    [[maybe_unused]] const auto v712 = state.Computed(v649, v711);
                                                                    const bool v713 = (v712 == true);
                                                                    if (v713)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v714 = state.Link(v649, v685.m_value.m_bin);
                                                                        [[maybe_unused]] const auto v715 = state.AnalysisPhase(v649, v711);
                                                                        [[maybe_unused]] const auto v716 = state.AnalysisPhase(v649, v685.m_value.m_bin);
                                                                        const double v717 = (v715 - v716);
                                                                        const bool v718 = (v714.m_root == v685.m_value.m_bin);
                                                                        const bool v719 = (v718 == true);
                                                                        double v721;
                                                                        if (v719)
                                                                        {
                                                                            v721 = v717;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v720 = (v717 + v714.m_delta);
                                                                            v721 = v720;
                                                                        }

                                                                        state.Put(v649, v711, {v714.m_root, v721, false});
                                                                        [[maybe_unused]] const auto v722 = state.Magnitude(v649, v711);
                                                                        state.Push({v711, false, v722});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                            v723 = false;
                                                        }
                                                        else
                                                        {
                                                            v723 = true;
                                                        }

                                                        if (v723)
                                                        {
                                                            break;
                                                        }
                                                    }

                                                }

                                                state.ClearOutput();
                                                const size_t v724 = input.m_frame.m_count;
                                                struct loop_v725_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v725_Type loop_v725;
                                                for (std::size_t v726 = 0; v726 < v724; ++v726)
                                                {
                                                    [[maybe_unused]] const auto v727 = state.Controls(v726);
                                                    struct loop_v728_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v728_Type loop_v728;
                                                    for (std::size_t v729 = 0; v729 < 3; ++v729)
                                                    {
                                                        [[maybe_unused]] const auto v730 = state.GraphSize(v726);
                                                        struct loop_v731_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v731_Type loop_v731;
                                                        for (std::size_t v732 = 0; v732 < v730; ++v732)
                                                        {
                                                            [[maybe_unused]] const auto v733 = state.VisitAt(v726, v732);
                                                            const bool v734 = (v733.m_link.m_root == v733.m_bin);
                                                            const bool v735 = (v734 == true);
                                                            if (v735)
                                                            {
                                                                [[maybe_unused]] const auto v736 = state.Phase(v726, v729, v733.m_bin);
                                                                [[maybe_unused]] const auto v737 = state.AnalysisPhase(v726, v733.m_bin);
                                                                [[maybe_unused]] const auto v738 = state.Gate(v726, v733.m_bin);
                                                                bool v740;
                                                                if (v738 == 0u)
                                                                {
                                                                    v740 = false;
                                                                }
                                                                else
                                                                {
                                                                    bool v739;
                                                                    if (v738 == 1u)
                                                                    {
                                                                        v739 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v739 = false;
                                                                    }

                                                                    v740 = v739;
                                                                }

                                                                const bool v741 = (v740 == true);
                                                                double v749;
                                                                if (v741)
                                                                {
                                                                    v749 = v737;
                                                                }
                                                                else
                                                                {
                                                                    const bool v742 = (v729 == 0);
                                                                    double v746;
                                                                    if (v742)
                                                                    {
                                                                        v746 = 1.0;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v743 = (v729 == 1);
                                                                        double v745;
                                                                        if (v743)
                                                                        {
                                                                            v745 = v727.m_unisonDetune;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v744 = (1.0 / v727.m_unisonDetune);
                                                                            v745 = v744;
                                                                        }

                                                                        v746 = v745;
                                                                    }

                                                                    const double v747 = (v733.m_link.m_delta * v746);
                                                                    const double v748 = (v736 + v747);
                                                                    v749 = v748;
                                                                }

                                                                state.SetPhase(v726, v729, v733.m_bin, v749);
                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v750 = state.Phase(v726, v729, v733.m_link.m_root);
                                                                [[maybe_unused]] const auto v751 = state.Omega(v726, v733.m_link.m_root);
                                                                state.SetOmega(v726, v733.m_bin, v751);
                                                                const double v752 = (v750 + v733.m_link.m_delta);
                                                                state.SetPhase(v726, v729, v733.m_bin, v752);
                                                            }

                                                        }

                                                    }

                                                    const double v753 = (v727.m_fade * v727.m_fade);
                                                    const double v754 = (v753 * v727.m_fade);
                                                    const double v755 = (v754 * v727.m_fade);
                                                    struct loop_v756_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v756_Type loop_v756;
                                                    for (std::size_t v757 = 0; v757 < 3; ++v757)
                                                    {
                                                        const bool v758 = (v757 == 0);
                                                        double v766;
                                                        if (v758)
                                                        {
                                                            const double v759 = (0x10000000000000p-51 * v727.m_unisonGain);
                                                            const double v760 = (v759 * v727.m_unisonGain);
                                                            const double v761 = (v760 / 0x18000000000000p-51);
                                                            const double v762 = (1.0 - v761);
                                                            const double v763 = std::sqrt(v762);
                                                            v766 = v763;
                                                        }
                                                        else
                                                        {
                                                            const double v764 = std::sqrt(0x18000000000000p-51);
                                                            const double v765 = (v727.m_unisonGain / v764);
                                                            v766 = v765;
                                                        }

                                                        struct loop_v767_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v767_Type loop_v767;
                                                        for (std::size_t v768 = 0; v768 < 2047; ++v768)
                                                        {
                                                            [[maybe_unused]] const auto v769 = state.SynthesisMagnitude(v726, v768);
                                                            [[maybe_unused]] const auto v770 = state.Phase(v726, v757, v768);
                                                            [[maybe_unused]] const auto v771 = state.Coefficient(v726, v768);
                                                            const double v772 = (1.0 - v755);
                                                            const bool v773 = (0.0 <= v772);
                                                            double v775;
                                                            if (v773)
                                                            {
                                                                const double v774 = (1.0 - v755);
                                                                v775 = v774;
                                                            }
                                                            else
                                                            {
                                                                v775 = 0.0;
                                                            }

                                                            const double v776 = (v775 * v766);
                                                            const double v777 = (v776 * v769);
                                                            [[maybe_unused]] const auto v778 = state.Polar(v777, v770);
                                                            const double v779 = (v771.m_real + v778.m_real);
                                                            const double v780 = (v771.m_imag + v778.m_imag);
                                                            state.SetCoefficient(v726, v768, {v779, v780});
                                                        }

                                                        const std::int64_t v781 = CodegenInteger::FromIndex(1);
                                                        const bool v782 = (v727.m_shift.m_numerator == v781);
                                                        if (v782)
                                                        {
                                                            const std::int64_t v783 = CodegenInteger::FromIndex(1);
                                                            const bool v784 = (v727.m_shift.m_denominator == v783);
                                                            if (v784)
                                                            {
                                                                struct loop_v785_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v785_Type loop_v785;
                                                                for (std::size_t v786 = 0; v786 < 2047; ++v786)
                                                                {
                                                                    [[maybe_unused]] const auto v787 = state.SynthesisMagnitude(v726, v786);
                                                                    [[maybe_unused]] const auto v788 = state.Phase(v726, v757, v786);
                                                                    [[maybe_unused]] const auto v789 = state.Coefficient(v726, v786);
                                                                    const bool v790 = (0.0 <= v755);
                                                                    double v791;
                                                                    if (v790)
                                                                    {
                                                                        v791 = v755;
                                                                    }
                                                                    else
                                                                    {
                                                                        v791 = 0.0;
                                                                    }

                                                                    const double v792 = (v791 * v766);
                                                                    const double v793 = (v792 * v787);
                                                                    [[maybe_unused]] const auto v794 = state.Polar(v793, v788);
                                                                    const double v795 = (v789.m_real + v794.m_real);
                                                                    const double v796 = (v789.m_imag + v794.m_imag);
                                                                    state.SetCoefficient(v726, v786, {v795, v796});
                                                                }

                                                            }
                                                            else
                                                            {
                                                                [[maybe_unused]] const auto v797 = state.Ratio({v727.m_shift.m_numerator, v727.m_shift.m_denominator});
                                                                [[maybe_unused]] const auto v798 = state.GraphSize(v726);
                                                                struct loop_v799_Type
                                                                {
                                                                };

                                                                [[maybe_unused]] loop_v799_Type loop_v799;
                                                                for (std::size_t v800 = 0; v800 < v798; ++v800)
                                                                {
                                                                    [[maybe_unused]] const auto v801 = state.VisitAt(v726, v800);
                                                                    const bool v802 = (v801.m_link.m_small == true);
                                                                    if (v802)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v803 = state.Omega(v726, v801.m_link.m_root);
                                                                        const double v804 = (v803 * v797);
                                                                        const double v805 = (v804 * 0x10000000000000p-40);
                                                                        [[maybe_unused]] const auto v806 = state.Round(v805);
                                                                        const std::int64_t v807 = CodegenInteger::FromIndex(1);
                                                                        const bool v808 = (v807 <= v806);
                                                                        std::int64_t v810;
                                                                        if (v808)
                                                                        {
                                                                            v810 = v806;
                                                                        }
                                                                        else
                                                                        {
                                                                            const std::int64_t v809 = CodegenInteger::FromIndex(1);
                                                                            v810 = v809;
                                                                        }

                                                                        const std::int64_t v811 = CodegenInteger::FromIndex(4096);
                                                                        const std::int64_t v812 = CodegenInteger::FromIndex(1);
                                                                        const std::int64_t v813 = CodegenInteger::Subtract(v811, v812);
                                                                        const bool v814 = (v810 <= v813);
                                                                        std::int64_t v822;
                                                                        if (v814)
                                                                        {
                                                                            const std::int64_t v815 = CodegenInteger::FromIndex(1);
                                                                            const bool v816 = (v815 <= v806);
                                                                            std::int64_t v818;
                                                                            if (v816)
                                                                            {
                                                                                v818 = v806;
                                                                            }
                                                                            else
                                                                            {
                                                                                const std::int64_t v817 = CodegenInteger::FromIndex(1);
                                                                                v818 = v817;
                                                                            }

                                                                            v822 = v818;
                                                                        }
                                                                        else
                                                                        {
                                                                            const std::int64_t v819 = CodegenInteger::FromIndex(4096);
                                                                            const std::int64_t v820 = CodegenInteger::FromIndex(1);
                                                                            const std::int64_t v821 = CodegenInteger::Subtract(v819, v820);
                                                                            v822 = v821;
                                                                        }

                                                                        [[maybe_unused]] const auto v823 = state.Phase(v726, v757, v801.m_link.m_root);
                                                                        const double v824 = (v823 * v797);
                                                                        const bool v825 = (v801.m_link.m_root == v801.m_bin);
                                                                        const bool v826 = (v825 == true);
                                                                        std::int64_t v833;
                                                                        if (v826)
                                                                        {
                                                                            v833 = v822;
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v827 = CodegenInteger::Add<size_t>(v801.m_link.m_root, 1);
                                                                            const std::int64_t v828 = CodegenInteger::FromIndex(v827);
                                                                            const std::int64_t v829 = CodegenInteger::Subtract(v822, v828);
                                                                            const size_t v830 = CodegenInteger::Add<size_t>(v801.m_bin, 1);
                                                                            const std::int64_t v831 = CodegenInteger::FromIndex(v830);
                                                                            const std::int64_t v832 = CodegenInteger::Add<std::int64_t>(v829, v831);
                                                                            v833 = v832;
                                                                        }

                                                                        const bool v834 = (v801.m_link.m_root == v801.m_bin);
                                                                        const bool v835 = (v834 == true);
                                                                        double v837;
                                                                        if (v835)
                                                                        {
                                                                            v837 = v824;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v836 = (v824 + v801.m_link.m_delta);
                                                                            v837 = v836;
                                                                        }

                                                                        const std::int64_t v838 = CodegenInteger::FromIndex(0);
                                                                        const bool v839 = (v838 < v833);
                                                                        bool v840;
                                                                        if (v839)
                                                                        {
                                                                            v840 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v840 = false;
                                                                        }

                                                                        bool v860;
                                                                        size_t v861;
                                                                        if (v840)
                                                                        {
                                                                            const std::int64_t v841 = CodegenInteger::FromIndex(2048);
                                                                            const bool v842 = (v833 < v841);
                                                                            bool v843;
                                                                            if (v842)
                                                                            {
                                                                                v843 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v843 = false;
                                                                            }

                                                                            bool v858;
                                                                            size_t v859;
                                                                            if (v843)
                                                                            {
                                                                                const size_t v844 = CodegenInteger::ToIndex(v833);
                                                                                const size_t v845 = (v844 < 1 ? 0 : v844 - 1);
                                                                                const size_t v846 = CodegenInteger::Add<size_t>(v845, 1);
                                                                                const double v847 = static_cast<double>(v846);
                                                                                const double v848 = (v847 / 0x10000000000000p-40);
                                                                                const double v849 = (v804 - v848);
                                                                                const double v850 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                const bool v851 = (v850 < v849);
                                                                                bool v856;
                                                                                size_t v857;
                                                                                if (v851)
                                                                                {
                                                                                    v856 = false;
                                                                                    v857 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v852 = (-v849);
                                                                                    const bool v853 = (v850 < v852);
                                                                                    bool v854;
                                                                                    size_t v855;
                                                                                    if (v853)
                                                                                    {
                                                                                        v854 = false;
                                                                                        v855 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v854 = true;
                                                                                        v855 = v845;
                                                                                    }

                                                                                    v856 = v854;
                                                                                    v857 = v855;
                                                                                }

                                                                                v858 = v856;
                                                                                v859 = v857;
                                                                            }
                                                                            else
                                                                            {
                                                                                v858 = false;
                                                                                v859 = size_t{};
                                                                            }

                                                                            v860 = v858;
                                                                            v861 = v859;
                                                                        }
                                                                        else
                                                                        {
                                                                            v860 = false;
                                                                            v861 = size_t{};
                                                                        }

                                                                        if (v860)
                                                                        {
                                                                            [[maybe_unused]] const auto v862 = state.SynthesisMagnitude(v726, v801.m_bin);
                                                                            [[maybe_unused]] const auto v863 = state.Coefficient(v726, v861);
                                                                            const bool v864 = (0.0 <= v755);
                                                                            double v865;
                                                                            if (v864)
                                                                            {
                                                                                v865 = v755;
                                                                            }
                                                                            else
                                                                            {
                                                                                v865 = 0.0;
                                                                            }

                                                                            const double v866 = (v865 * v766);
                                                                            const double v867 = (v866 * v862);
                                                                            [[maybe_unused]] const auto v868 = state.Polar(v867, v837);
                                                                            const double v869 = (v863.m_real + v868.m_real);
                                                                            const double v870 = (v863.m_imag + v868.m_imag);
                                                                            state.SetCoefficient(v726, v861, {v869, v870});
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
                                                            [[maybe_unused]] const auto v871 = state.Ratio({v727.m_shift.m_numerator, v727.m_shift.m_denominator});
                                                            [[maybe_unused]] const auto v872 = state.GraphSize(v726);
                                                            struct loop_v873_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v873_Type loop_v873;
                                                            for (std::size_t v874 = 0; v874 < v872; ++v874)
                                                            {
                                                                [[maybe_unused]] const auto v875 = state.VisitAt(v726, v874);
                                                                const bool v876 = (v875.m_link.m_small == true);
                                                                if (v876)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v877 = state.Omega(v726, v875.m_link.m_root);
                                                                    const double v878 = (v877 * v871);
                                                                    const double v879 = (v878 * 0x10000000000000p-40);
                                                                    [[maybe_unused]] const auto v880 = state.Round(v879);
                                                                    const std::int64_t v881 = CodegenInteger::FromIndex(1);
                                                                    const bool v882 = (v881 <= v880);
                                                                    std::int64_t v884;
                                                                    if (v882)
                                                                    {
                                                                        v884 = v880;
                                                                    }
                                                                    else
                                                                    {
                                                                        const std::int64_t v883 = CodegenInteger::FromIndex(1);
                                                                        v884 = v883;
                                                                    }

                                                                    const std::int64_t v885 = CodegenInteger::FromIndex(4096);
                                                                    const std::int64_t v886 = CodegenInteger::FromIndex(1);
                                                                    const std::int64_t v887 = CodegenInteger::Subtract(v885, v886);
                                                                    const bool v888 = (v884 <= v887);
                                                                    std::int64_t v896;
                                                                    if (v888)
                                                                    {
                                                                        const std::int64_t v889 = CodegenInteger::FromIndex(1);
                                                                        const bool v890 = (v889 <= v880);
                                                                        std::int64_t v892;
                                                                        if (v890)
                                                                        {
                                                                            v892 = v880;
                                                                        }
                                                                        else
                                                                        {
                                                                            const std::int64_t v891 = CodegenInteger::FromIndex(1);
                                                                            v892 = v891;
                                                                        }

                                                                        v896 = v892;
                                                                    }
                                                                    else
                                                                    {
                                                                        const std::int64_t v893 = CodegenInteger::FromIndex(4096);
                                                                        const std::int64_t v894 = CodegenInteger::FromIndex(1);
                                                                        const std::int64_t v895 = CodegenInteger::Subtract(v893, v894);
                                                                        v896 = v895;
                                                                    }

                                                                    [[maybe_unused]] const auto v897 = state.Phase(v726, v757, v875.m_link.m_root);
                                                                    const double v898 = (v897 * v871);
                                                                    const bool v899 = (v875.m_link.m_root == v875.m_bin);
                                                                    const bool v900 = (v899 == true);
                                                                    std::int64_t v907;
                                                                    if (v900)
                                                                    {
                                                                        v907 = v896;
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v901 = CodegenInteger::Add<size_t>(v875.m_link.m_root, 1);
                                                                        const std::int64_t v902 = CodegenInteger::FromIndex(v901);
                                                                        const std::int64_t v903 = CodegenInteger::Subtract(v896, v902);
                                                                        const size_t v904 = CodegenInteger::Add<size_t>(v875.m_bin, 1);
                                                                        const std::int64_t v905 = CodegenInteger::FromIndex(v904);
                                                                        const std::int64_t v906 = CodegenInteger::Add<std::int64_t>(v903, v905);
                                                                        v907 = v906;
                                                                    }

                                                                    const bool v908 = (v875.m_link.m_root == v875.m_bin);
                                                                    const bool v909 = (v908 == true);
                                                                    double v911;
                                                                    if (v909)
                                                                    {
                                                                        v911 = v898;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v910 = (v898 + v875.m_link.m_delta);
                                                                        v911 = v910;
                                                                    }

                                                                    const std::int64_t v912 = CodegenInteger::FromIndex(0);
                                                                    const bool v913 = (v912 < v907);
                                                                    bool v914;
                                                                    if (v913)
                                                                    {
                                                                        v914 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v914 = false;
                                                                    }

                                                                    bool v934;
                                                                    size_t v935;
                                                                    if (v914)
                                                                    {
                                                                        const std::int64_t v915 = CodegenInteger::FromIndex(2048);
                                                                        const bool v916 = (v907 < v915);
                                                                        bool v917;
                                                                        if (v916)
                                                                        {
                                                                            v917 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v917 = false;
                                                                        }

                                                                        bool v932;
                                                                        size_t v933;
                                                                        if (v917)
                                                                        {
                                                                            const size_t v918 = CodegenInteger::ToIndex(v907);
                                                                            const size_t v919 = (v918 < 1 ? 0 : v918 - 1);
                                                                            const size_t v920 = CodegenInteger::Add<size_t>(v919, 1);
                                                                            const double v921 = static_cast<double>(v920);
                                                                            const double v922 = (v921 / 0x10000000000000p-40);
                                                                            const double v923 = (v878 - v922);
                                                                            const double v924 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                            const bool v925 = (v924 < v923);
                                                                            bool v930;
                                                                            size_t v931;
                                                                            if (v925)
                                                                            {
                                                                                v930 = false;
                                                                                v931 = size_t{};
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v926 = (-v923);
                                                                                const bool v927 = (v924 < v926);
                                                                                bool v928;
                                                                                size_t v929;
                                                                                if (v927)
                                                                                {
                                                                                    v928 = false;
                                                                                    v929 = size_t{};
                                                                                }
                                                                                else
                                                                                {
                                                                                    v928 = true;
                                                                                    v929 = v919;
                                                                                }

                                                                                v930 = v928;
                                                                                v931 = v929;
                                                                            }

                                                                            v932 = v930;
                                                                            v933 = v931;
                                                                        }
                                                                        else
                                                                        {
                                                                            v932 = false;
                                                                            v933 = size_t{};
                                                                        }

                                                                        v934 = v932;
                                                                        v935 = v933;
                                                                    }
                                                                    else
                                                                    {
                                                                        v934 = false;
                                                                        v935 = size_t{};
                                                                    }

                                                                    if (v934)
                                                                    {
                                                                        [[maybe_unused]] const auto v936 = state.SynthesisMagnitude(v726, v875.m_bin);
                                                                        [[maybe_unused]] const auto v937 = state.Coefficient(v726, v935);
                                                                        const bool v938 = (0.0 <= v755);
                                                                        double v939;
                                                                        if (v938)
                                                                        {
                                                                            v939 = v755;
                                                                        }
                                                                        else
                                                                        {
                                                                            v939 = 0.0;
                                                                        }

                                                                        const double v940 = (v939 * v766);
                                                                        const double v941 = (v940 * v936);
                                                                        [[maybe_unused]] const auto v942 = state.Polar(v941, v911);
                                                                        const double v943 = (v937.m_real + v942.m_real);
                                                                        const double v944 = (v937.m_imag + v942.m_imag);
                                                                        state.SetCoefficient(v726, v935, {v943, v944});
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
                                                const size_t v945 = input.m_frame.m_frameSize;
                                                struct loop_v946_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v946_Type loop_v946;
                                                for (std::size_t v947 = 0; v947 < v945; ++v947)
                                                {
                                                    [[maybe_unused]] const auto v948 = state.Window(v947);
                                                    const size_t v949 = input.m_frame.m_count;
                                                    struct loop_v950_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v950_Type loop_v950;
                                                    for (std::size_t v951 = 0; v951 < v949; ++v951)
                                                    {
                                                        [[maybe_unused]] const auto v952 = state.GetSample(v951, v947);
                                                        const double v953 = (v952 * v948);
                                                        state.PutSample(v951, v947, v953);
                                                    }

                                                }

                                            }
                                            else
                                            {
                                                if (input.m_frame.m_stage == 10u)
                                                {
                                                    const size_t v954 = input.m_frame.m_count;
                                                    struct loop_v955_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v955_Type loop_v955;
                                                    for (std::size_t v956 = 0; v956 < v954; ++v956)
                                                    {
                                                        state.ClearOrder(v956);
                                                        [[maybe_unused]] double loop_v957;
                                                        loop_v957 = 0.0;
                                                        for (std::size_t v958 = 0; v958 < 2047; ++v958)
                                                        {
                                                            [[maybe_unused]] const auto v959 = state.Magnitude(v956, v958);
                                                            [[maybe_unused]] const auto v960 = state.PreviousMagnitude(v956, v958);
                                                            const bool v961 = (loop_v957 <= v959);
                                                            double v962;
                                                            if (v961)
                                                            {
                                                                v962 = v959;
                                                            }
                                                            else
                                                            {
                                                                v962 = loop_v957;
                                                            }

                                                            const bool v963 = (v962 <= v960);
                                                            double v966;
                                                            if (v963)
                                                            {
                                                                v966 = v960;
                                                            }
                                                            else
                                                            {
                                                                const bool v964 = (loop_v957 <= v959);
                                                                double v965;
                                                                if (v964)
                                                                {
                                                                    v965 = v959;
                                                                }
                                                                else
                                                                {
                                                                    v965 = loop_v957;
                                                                }

                                                                v966 = v965;
                                                            }

                                                            loop_v957 = v966;
                                                        }

                                                        const bool v967 = (input.m_schmitt == true);
                                                        double v968;
                                                        if (v967)
                                                        {
                                                            v968 = 0x10763f01e8e5aep-64;
                                                        }
                                                        else
                                                        {
                                                            v968 = input.m_fixedFloor;
                                                        }

                                                        const double v969 = (loop_v957 * v968);
                                                        const double v970 = (loop_v957 * 0x10624dd2f1a9fcp-62);
                                                        struct loop_v971_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v971_Type loop_v971;
                                                        for (std::size_t v972 = 0; v972 < 2047; ++v972)
                                                        {
                                                            [[maybe_unused]] const auto v973 = state.Magnitude(v956, v972);
                                                            [[maybe_unused]] const auto v974 = state.Gate(v956, v972);
                                                            const bool v975 = (input.m_schmitt == true);
                                                            unsigned v986;
                                                            if (v975)
                                                            {
                                                                const bool v976 = (v973 <= 0.0);
                                                                unsigned v983;
                                                                if (v976)
                                                                {
                                                                    v983 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v977 = (v973 < v969);
                                                                    unsigned v982;
                                                                    if (v977)
                                                                    {
                                                                        v982 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v981;
                                                                        if (v974 == 0u)
                                                                        {
                                                                            const bool v978 = (v970 < v973);
                                                                            unsigned v979;
                                                                            if (v978)
                                                                            {
                                                                                v979 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v979 = 0u;
                                                                            }

                                                                            v981 = v979;
                                                                        }
                                                                        else
                                                                        {
                                                                            unsigned v980;
                                                                            if (v974 == 1u)
                                                                            {
                                                                                v980 = 2u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v980 = 2u;
                                                                            }

                                                                            v981 = v980;
                                                                        }

                                                                        v982 = v981;
                                                                    }

                                                                    v983 = v982;
                                                                }

                                                                v986 = v983;
                                                            }
                                                            else
                                                            {
                                                                const bool v984 = (v973 < v969);
                                                                unsigned v985;
                                                                if (v984)
                                                                {
                                                                    v985 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v985 = 2u;
                                                                }

                                                                v986 = v985;
                                                            }

                                                            state.SetGate(v956, v972, v986);
                                                            if (v986 == 0u)
                                                            {
                                                                [[maybe_unused]] const auto v987 = state.NextPhase();
                                                                state.Put(v956, v972, {v972, v987, true});
                                                            }
                                                            else
                                                            {
                                                                if (v986 == 1u)
                                                                {
                                                                    [[maybe_unused]] const auto v988 = state.PreviousMagnitude(v956, v972);
                                                                    state.Push({v972, true, v988});
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v989 = state.PreviousMagnitude(v956, v972);
                                                                    state.Push({v972, true, v989});
                                                                }

                                                            }

                                                        }

                                                        struct loop_v990_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v990_Type loop_v990;
                                                        for (std::size_t v991 = 0; v991 < 4094; ++v991)
                                                        {
                                                            [[maybe_unused]] const auto v992 = state.Pop();
                                                            bool v1030;
                                                            if (v992.m_present)
                                                            {
                                                                const bool v993 = (v992.m_value.m_previous == true);
                                                                if (v993)
                                                                {
                                                                    [[maybe_unused]] const auto v994 = state.Computed(v956, v992.m_value.m_bin);
                                                                    const bool v995 = (v994 == true);
                                                                    if (v995)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        [[maybe_unused]] const auto v996 = state.Omega(v956, v992.m_value.m_bin);
                                                                        const double v997 = (v996 * 0x10000000000000p-42);
                                                                        state.Put(v956, v992.m_value.m_bin, {v992.m_value.m_bin, v997, false});
                                                                        [[maybe_unused]] const auto v998 = state.Magnitude(v956, v992.m_value.m_bin);
                                                                        state.Push({v992.m_value.m_bin, false, v998});
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v999 = CodegenInteger::Add<size_t>(v992.m_value.m_bin, 1);
                                                                    const bool v1000 = (v999 < 2047);
                                                                    bool v1002;
                                                                    size_t v1003;
                                                                    if (v1000)
                                                                    {
                                                                        const size_t v1001 = CodegenInteger::Add<size_t>(v992.m_value.m_bin, 1);
                                                                        v1002 = true;
                                                                        v1003 = v1001;
                                                                    }
                                                                    else
                                                                    {
                                                                        v1002 = false;
                                                                        v1003 = size_t{};
                                                                    }

                                                                    if (v1002)
                                                                    {
                                                                        [[maybe_unused]] const auto v1004 = state.Computed(v956, v1003);
                                                                        const bool v1005 = (v1004 == true);
                                                                        if (v1005)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v1006 = state.Link(v956, v992.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v1007 = state.AnalysisPhase(v956, v1003);
                                                                            [[maybe_unused]] const auto v1008 = state.AnalysisPhase(v956, v992.m_value.m_bin);
                                                                            const double v1009 = (v1007 - v1008);
                                                                            const bool v1010 = (v1006.m_root == v992.m_value.m_bin);
                                                                            const bool v1011 = (v1010 == true);
                                                                            double v1013;
                                                                            if (v1011)
                                                                            {
                                                                                v1013 = v1009;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v1012 = (v1009 + v1006.m_delta);
                                                                                v1013 = v1012;
                                                                            }

                                                                            state.Put(v956, v1003, {v1006.m_root, v1013, false});
                                                                            [[maybe_unused]] const auto v1014 = state.Magnitude(v956, v1003);
                                                                            state.Push({v1003, false, v1014});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const bool v1015 = (0 < v992.m_value.m_bin);
                                                                    bool v1017;
                                                                    size_t v1018;
                                                                    if (v1015)
                                                                    {
                                                                        const size_t v1016 = (v992.m_value.m_bin < 1 ? 0 : v992.m_value.m_bin - 1);
                                                                        v1017 = true;
                                                                        v1018 = v1016;
                                                                    }
                                                                    else
                                                                    {
                                                                        v1017 = false;
                                                                        v1018 = size_t{};
                                                                    }

                                                                    if (v1017)
                                                                    {
                                                                        [[maybe_unused]] const auto v1019 = state.Computed(v956, v1018);
                                                                        const bool v1020 = (v1019 == true);
                                                                        if (v1020)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            [[maybe_unused]] const auto v1021 = state.Link(v956, v992.m_value.m_bin);
                                                                            [[maybe_unused]] const auto v1022 = state.AnalysisPhase(v956, v1018);
                                                                            [[maybe_unused]] const auto v1023 = state.AnalysisPhase(v956, v992.m_value.m_bin);
                                                                            const double v1024 = (v1022 - v1023);
                                                                            const bool v1025 = (v1021.m_root == v992.m_value.m_bin);
                                                                            const bool v1026 = (v1025 == true);
                                                                            double v1028;
                                                                            if (v1026)
                                                                            {
                                                                                v1028 = v1024;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v1027 = (v1024 + v1021.m_delta);
                                                                                v1028 = v1027;
                                                                            }

                                                                            state.Put(v956, v1018, {v1021.m_root, v1028, false});
                                                                            [[maybe_unused]] const auto v1029 = state.Magnitude(v956, v1018);
                                                                            state.Push({v1018, false, v1029});
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                                v1030 = false;
                                                            }
                                                            else
                                                            {
                                                                v1030 = true;
                                                            }

                                                            if (v1030)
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
                                                        const size_t v1031 = input.m_frame.m_count;
                                                        struct loop_v1032_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1032_Type loop_v1032;
                                                        for (std::size_t v1033 = 0; v1033 < v1031; ++v1033)
                                                        {
                                                            [[maybe_unused]] const auto v1034 = state.Drive(v1033);
                                                            [[maybe_unused]] const auto v1035 = state.GraphSize(v1033);
                                                            struct loop_v1036_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1036_Type loop_v1036;
                                                            for (std::size_t v1037 = 0; v1037 < v1035; ++v1037)
                                                            {
                                                                [[maybe_unused]] const auto v1038 = state.VisitAt(v1033, v1037);
                                                                const bool v1039 = (v1038.m_link.m_root == v1038.m_bin);
                                                                const bool v1040 = (v1039 == true);
                                                                if (v1040)
                                                                {
                                                                    [[maybe_unused]] const auto v1041 = state.Phase(v1033, input.m_oscillator, v1038.m_bin);
                                                                    [[maybe_unused]] const auto v1042 = state.AnalysisPhase(v1033, v1038.m_bin);
                                                                    [[maybe_unused]] const auto v1043 = state.Gate(v1033, v1038.m_bin);
                                                                    bool v1045;
                                                                    if (v1043 == 0u)
                                                                    {
                                                                        v1045 = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        bool v1044;
                                                                        if (v1043 == 1u)
                                                                        {
                                                                            v1044 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v1044 = false;
                                                                        }

                                                                        v1045 = v1044;
                                                                    }

                                                                    const bool v1046 = (v1045 == true);
                                                                    double v1049;
                                                                    if (v1046)
                                                                    {
                                                                        v1049 = v1042;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v1047 = (v1038.m_link.m_delta * v1034);
                                                                        const double v1048 = (v1041 + v1047);
                                                                        v1049 = v1048;
                                                                    }

                                                                    state.SetPhase(v1033, input.m_oscillator, v1038.m_bin, v1049);
                                                                }
                                                                else
                                                                {
                                                                    [[maybe_unused]] const auto v1050 = state.Phase(v1033, input.m_oscillator, v1038.m_link.m_root);
                                                                    [[maybe_unused]] const auto v1051 = state.Omega(v1033, v1038.m_link.m_root);
                                                                    state.SetOmega(v1033, v1038.m_bin, v1051);
                                                                    const double v1052 = (v1050 + v1038.m_link.m_delta);
                                                                    state.SetPhase(v1033, input.m_oscillator, v1038.m_bin, v1052);
                                                                }

                                                            }

                                                        }

                                                    }
                                                    else
                                                    {
                                                        const size_t v1053 = input.m_frame.m_count;
                                                        struct loop_v1054_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v1054_Type loop_v1054;
                                                        for (std::size_t v1055 = 0; v1055 < v1053; ++v1055)
                                                        {
                                                            [[maybe_unused]] const auto v1056 = state.Drive(v1055);
                                                            struct loop_v1057_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v1057_Type loop_v1057;
                                                            for (std::size_t v1058 = 0; v1058 < 2047; ++v1058)
                                                            {
                                                                [[maybe_unused]] const auto v1059 = state.SynthesisMagnitude(v1055, v1058);
                                                                [[maybe_unused]] const auto v1060 = state.Phase(v1055, input.m_oscillator, v1058);
                                                                [[maybe_unused]] const auto v1061 = state.Coefficient(v1055, v1058);
                                                                const double v1062 = (v1056 * v1059);
                                                                [[maybe_unused]] const auto v1063 = state.Polar(v1062, v1060);
                                                                const double v1064 = (v1061.m_real + v1063.m_real);
                                                                const double v1065 = (v1061.m_imag + v1063.m_imag);
                                                                state.SetCoefficient(v1055, v1058, {v1064, v1065});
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
