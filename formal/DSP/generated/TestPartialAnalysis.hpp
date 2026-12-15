#pragma once

// Generated from DSP.Tests.PartialMachineKernels.analysis. Do not edit.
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

#include "FourierStorage.hpp"
#include "SpectralMatcher32.hpp"
struct TestPartialAnalysis
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1>
    struct Input
    {
        struct
        {
            const Borrowed0& m_value;
        } m_kernel;

        struct
        {
            const Borrowed1& m_value;
        } m_binLogs;

        struct
        {
            struct
            {
                float m_threshold;
            } m_extraction;

            struct
            {
                size_t m_budget;
                std::array<float, 4> m_linearFrequency;
                std::array<float, 4> m_attack;
                std::array<float, 4> m_decay;
                std::array<float, 4> m_portamento;
                std::array<float, 4> m_density;
            } m_tracking;

        } m_controls;

    };

    template<typename State, typename Borrowed0, typename Borrowed1>
    static void Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1>& input)
    {
        const size_t v0 = 0;
        state.m_extraction.m_count = v0;
        const size_t v1 = 2048;
        std::array<float, 2048> v2;
        for (std::size_t v3 = 0; v3 < v1; ++v3)
        {
            const float v4 = state.m_extraction.m_transform.m_analysis.m_components[v3].m_real[0];
            const float v5 = state.m_extraction.m_transform.m_analysis.m_components[v3].m_real[0];
            const float v6 = (v4 * v5);
            const float v7 = state.m_extraction.m_transform.m_analysis.m_components[v3].m_imag[0];
            const float v8 = state.m_extraction.m_transform.m_analysis.m_components[v3].m_imag[0];
            const float v9 = (v7 * v8);
            const float v10 = (v6 + v9);
            const float v11 = std::sqrt(v10);
            v2[v3] = v11;
        }

        struct loop_v12_Type
        {
        };

        [[maybe_unused]] loop_v12_Type loop_v12;
        for (std::size_t v13 = 0; v13 < 2045; ++v13)
        {
            const size_t v14 = (static_cast<size_t>(2046) - static_cast<size_t>(v13));
            const size_t v15 = (static_cast<size_t>(v14) - static_cast<size_t>(1));
            const size_t v16 = (static_cast<size_t>(v14) + static_cast<size_t>(1));
            const bool v17 = (v2[v15] < v2[v14]);
            bool v18;
            if (v17)
            {
                v18 = true;
            }
            else
            {
                v18 = false;
            }

            bool v21;
            if (v18)
            {
                const bool v19 = (v2[v16] <= v2[v14]);
                bool v20;
                if (v19)
                {
                    v20 = true;
                }
                else
                {
                    v20 = false;
                }

                v21 = v20;
            }
            else
            {
                v21 = false;
            }

            bool v24;
            if (v21)
            {
                const bool v22 = (input.m_controls.m_extraction.m_threshold <= v2[v14]);
                bool v23;
                if (v22)
                {
                    v23 = true;
                }
                else
                {
                    v23 = false;
                }

                v24 = v23;
            }
            else
            {
                v24 = false;
            }

            const bool v25 = (v24 == true);
            if (v25)
            {
                const float v26 = static_cast<float>(v14);
                const bool v27 = (v2[v15] <= 0xbce508p-90f);
                float v28;
                if (v27)
                {
                    v28 = 0xbce508p-90f;
                }
                else
                {
                    v28 = v2[v15];
                }

                const double v29 = static_cast<double>(v28);
                const double v30 = std::log(v29);
                const float v31 = static_cast<float>(v30);
                const bool v32 = (v2[v14] <= 0xbce508p-90f);
                float v33;
                if (v32)
                {
                    v33 = 0xbce508p-90f;
                }
                else
                {
                    v33 = v2[v14];
                }

                const double v34 = static_cast<double>(v33);
                const double v35 = std::log(v34);
                const float v36 = static_cast<float>(v35);
                const bool v37 = (v2[v16] <= 0xbce508p-90f);
                float v38;
                if (v37)
                {
                    v38 = 0xbce508p-90f;
                }
                else
                {
                    v38 = v2[v16];
                }

                const double v39 = static_cast<double>(v38);
                const double v40 = std::log(v39);
                const float v41 = static_cast<float>(v40);
                const float v42 = (0x800000p-22f * v36);
                const float v43 = (v31 - v42);
                const float v44 = (v43 + v41);
                const bool v45 = (v44 < 0.0f);
                float v47;
                if (v45)
                {
                    const float v46 = (-v44);
                    v47 = v46;
                }
                else
                {
                    v47 = v44;
                }

                const bool v48 = (0xdbe6ffp-57f < v47);
                float v52;
                if (v48)
                {
                    const float v49 = (v31 - v41);
                    const float v50 = (0x800000p-24f * v49);
                    const float v51 = (v50 / v44);
                    v52 = v51;
                }
                else
                {
                    v52 = 0.0f;
                }

                const float v53 = (v26 + v52);
                const float v54 = std::floor(v53);
                const double v55 = static_cast<double>(v54);
                const std::int64_t v56 = CodegenInteger::SaturatingFromFloat(v55);
                struct loop_v57_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v57_Type loop_v57;
                loop_v57.m_fst.m_real = 0.0f;
                loop_v57.m_fst.m_imag = 0.0f;
                loop_v57.m_snd = 0.0f;
                for (std::size_t v58 = 0; v58 < 17; ++v58)
                {
                    const bool v59 = (static_cast<std::int64_t>(-8LL) <= v56);
                    bool v60;
                    if (v59)
                    {
                        v60 = true;
                    }
                    else
                    {
                        v60 = false;
                    }

                    bool v75;
                    size_t v76;
                    if (v60)
                    {
                        const bool v61 = (v56 <= static_cast<std::int64_t>(2055LL));
                        bool v62;
                        if (v61)
                        {
                            v62 = true;
                        }
                        else
                        {
                            v62 = false;
                        }

                        bool v73;
                        size_t v74;
                        if (v62)
                        {
                            const std::int64_t v63 = static_cast<std::int64_t>(v58);
                            const std::int64_t v64 = (static_cast<std::int64_t>(v56) + static_cast<std::int64_t>(v63));
                            const std::int64_t v65 = (static_cast<std::int64_t>(v64) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v66 = (static_cast<std::int64_t>(0LL) < v65);
                            bool v71;
                            size_t v72;
                            if (v66)
                            {
                                const bool v67 = (v65 < static_cast<std::int64_t>(2048LL));
                                bool v69;
                                size_t v70;
                                if (v67)
                                {
                                    const size_t v68 = static_cast<size_t>(v65);
                                    v69 = true;
                                    v70 = v68;
                                }
                                else
                                {
                                    v69 = false;
                                    v70 = size_t{};
                                }

                                v71 = v69;
                                v72 = v70;
                            }
                            else
                            {
                                v71 = false;
                                v72 = size_t{};
                            }

                            v73 = v71;
                            v74 = v72;
                        }
                        else
                        {
                            v73 = false;
                            v74 = size_t{};
                        }

                        v75 = v73;
                        v76 = v74;
                    }
                    else
                    {
                        v75 = false;
                        v76 = size_t{};
                    }

                    float v121;
                    float v122;
                    float v123;
                    if (v75)
                    {
                        const float v77 = static_cast<float>(v76);
                        const float v78 = (v53 - v77);
                        const float v79 = (v78 + 0x800000p-20f);
                        const float v80 = (v79 * 0x800000p-11f);
                        const float v81 = (v80 / 0x880000p-19f);
                        const double v82 = static_cast<double>(v81);
                        const std::int64_t v83 = CodegenInteger::SaturatingFromFloat(v82);
                        const bool v84 = (v81 <= 0.0f);
                        float v103;
                        float v104;
                        if (v84)
                        {
                            v103 = input.m_kernel.m_value.m_real[0];
                            v104 = input.m_kernel.m_value.m_imag[0];
                        }
                        else
                        {
                            const bool v85 = (static_cast<std::int64_t>(0LL) <= v83);
                            float v101;
                            float v102;
                            if (v85)
                            {
                                const size_t v86 = static_cast<size_t>(v83);
                                const bool v87 = (v86 < 4096);
                                float v99;
                                float v100;
                                if (v87)
                                {
                                    const size_t v88 = (static_cast<size_t>(v86) + static_cast<size_t>(1));
                                    const float v89 = static_cast<float>(v86);
                                    const float v90 = (v81 - v89);
                                    const float v91 = (1.0f - v90);
                                    const float v92 = (input.m_kernel.m_value.m_real[v86] * v91);
                                    const float v93 = (input.m_kernel.m_value.m_real[v88] * v90);
                                    const float v94 = (v92 + v93);
                                    const float v95 = (1.0f - v90);
                                    const float v96 = (input.m_kernel.m_value.m_imag[v86] * v95);
                                    const float v97 = (input.m_kernel.m_value.m_imag[v88] * v90);
                                    const float v98 = (v96 + v97);
                                    v99 = v94;
                                    v100 = v98;
                                }
                                else
                                {
                                    v99 = input.m_kernel.m_value.m_real[4096];
                                    v100 = input.m_kernel.m_value.m_imag[4096];
                                }

                                v101 = v99;
                                v102 = v100;
                            }
                            else
                            {
                                v101 = input.m_kernel.m_value.m_real[0];
                                v102 = input.m_kernel.m_value.m_imag[0];
                            }

                            v103 = v101;
                            v104 = v102;
                        }

                        const float v105 = state.m_extraction.m_transform.m_analysis.m_components[v76].m_real[0];
                        const float v106 = state.m_extraction.m_transform.m_analysis.m_components[v76].m_imag[0];
                        const float v107 = (v103 * v105);
                        const float v108 = (-v104);
                        const float v109 = (v108 * v106);
                        const float v110 = (v107 - v109);
                        const float v111 = (v103 * v106);
                        const float v112 = (-v104);
                        const float v113 = (v112 * v105);
                        const float v114 = (v111 + v113);
                        const float v115 = (loop_v57.m_fst.m_real + v110);
                        const float v116 = (loop_v57.m_fst.m_imag + v114);
                        const float v117 = (v103 * v103);
                        const float v118 = (v104 * v104);
                        const float v119 = (v117 + v118);
                        const float v120 = (loop_v57.m_snd + v119);
                        v121 = v115;
                        v122 = v116;
                        v123 = v120;
                    }
                    else
                    {
                        v121 = loop_v57.m_fst.m_real;
                        v122 = loop_v57.m_fst.m_imag;
                        v123 = loop_v57.m_snd;
                    }

                    loop_v57.m_fst.m_real = v121;
                    loop_v57.m_fst.m_imag = v122;
                    loop_v57.m_snd = v123;
                }

                const bool v124 = (0.0f < loop_v57.m_snd);
                if (v124)
                {
                    const float v125 = (loop_v57.m_fst.m_real / loop_v57.m_snd);
                    const float v126 = (loop_v57.m_fst.m_imag / loop_v57.m_snd);
                    const float v127 = (v53 / 0x800000p-11f);
                    const float v128 = (v125 * v125);
                    const float v129 = (v126 * v126);
                    const float v130 = (v128 + v129);
                    const float v131 = std::sqrt(v130);
                    const float v132 = (0x800000p-24f * v131);
                    const float v133 = (Math::ATan2(v126, v125) / 0xC90FDBp-21f);
                    const float v134 = std::floor(v53);
                    const double v135 = static_cast<double>(v134);
                    const std::int64_t v136 = CodegenInteger::SaturatingFromFloat(v135);
                    const float v137 = (0x800000p-22f * v132);
                    const float v138 = (v133 + 0x800000p-24f);
                    const float v139 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v138))[0];
                    const float v140 = (v137 * v139);
                    const float v141 = (0x800000p-22f * v132);
                    const float v142 = (v133 + 0x800000p-24f);
                    const float v143 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v142))[0];
                    const float v144 = (v141 * v143);
                    struct loop_v145_Type
                    {
                    };

                    [[maybe_unused]] loop_v145_Type loop_v145;
                    for (std::size_t v146 = 0; v146 < 17; ++v146)
                    {
                        const bool v147 = (static_cast<std::int64_t>(-8LL) <= v136);
                        bool v148;
                        if (v147)
                        {
                            v148 = true;
                        }
                        else
                        {
                            v148 = false;
                        }

                        bool v163;
                        size_t v164;
                        if (v148)
                        {
                            const bool v149 = (v136 <= static_cast<std::int64_t>(2055LL));
                            bool v150;
                            if (v149)
                            {
                                v150 = true;
                            }
                            else
                            {
                                v150 = false;
                            }

                            bool v161;
                            size_t v162;
                            if (v150)
                            {
                                const std::int64_t v151 = static_cast<std::int64_t>(v146);
                                const std::int64_t v152 = (static_cast<std::int64_t>(v136) + static_cast<std::int64_t>(v151));
                                const std::int64_t v153 = (static_cast<std::int64_t>(v152) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v154 = (static_cast<std::int64_t>(0LL) < v153);
                                bool v159;
                                size_t v160;
                                if (v154)
                                {
                                    const bool v155 = (v153 < static_cast<std::int64_t>(2048LL));
                                    bool v157;
                                    size_t v158;
                                    if (v155)
                                    {
                                        const size_t v156 = static_cast<size_t>(v153);
                                        v157 = true;
                                        v158 = v156;
                                    }
                                    else
                                    {
                                        v157 = false;
                                        v158 = size_t{};
                                    }

                                    v159 = v157;
                                    v160 = v158;
                                }
                                else
                                {
                                    v159 = false;
                                    v160 = size_t{};
                                }

                                v161 = v159;
                                v162 = v160;
                            }
                            else
                            {
                                v161 = false;
                                v162 = size_t{};
                            }

                            v163 = v161;
                            v164 = v162;
                        }
                        else
                        {
                            v163 = false;
                            v164 = size_t{};
                        }

                        if (v163)
                        {
                            const float v165 = static_cast<float>(v164);
                            const float v166 = (v53 - v165);
                            const float v167 = (v166 + 0x800000p-20f);
                            const float v168 = (v167 * 0x800000p-11f);
                            const float v169 = (v168 / 0x880000p-19f);
                            const double v170 = static_cast<double>(v169);
                            const std::int64_t v171 = CodegenInteger::SaturatingFromFloat(v170);
                            const bool v172 = (v169 <= 0.0f);
                            float v191;
                            float v192;
                            if (v172)
                            {
                                v191 = input.m_kernel.m_value.m_real[0];
                                v192 = input.m_kernel.m_value.m_imag[0];
                            }
                            else
                            {
                                const bool v173 = (static_cast<std::int64_t>(0LL) <= v171);
                                float v189;
                                float v190;
                                if (v173)
                                {
                                    const size_t v174 = static_cast<size_t>(v171);
                                    const bool v175 = (v174 < 4096);
                                    float v187;
                                    float v188;
                                    if (v175)
                                    {
                                        const size_t v176 = (static_cast<size_t>(v174) + static_cast<size_t>(1));
                                        const float v177 = static_cast<float>(v174);
                                        const float v178 = (v169 - v177);
                                        const float v179 = (1.0f - v178);
                                        const float v180 = (input.m_kernel.m_value.m_real[v174] * v179);
                                        const float v181 = (input.m_kernel.m_value.m_real[v176] * v178);
                                        const float v182 = (v180 + v181);
                                        const float v183 = (1.0f - v178);
                                        const float v184 = (input.m_kernel.m_value.m_imag[v174] * v183);
                                        const float v185 = (input.m_kernel.m_value.m_imag[v176] * v178);
                                        const float v186 = (v184 + v185);
                                        v187 = v182;
                                        v188 = v186;
                                    }
                                    else
                                    {
                                        v187 = input.m_kernel.m_value.m_real[4096];
                                        v188 = input.m_kernel.m_value.m_imag[4096];
                                    }

                                    v189 = v187;
                                    v190 = v188;
                                }
                                else
                                {
                                    v189 = input.m_kernel.m_value.m_real[0];
                                    v190 = input.m_kernel.m_value.m_imag[0];
                                }

                                v191 = v189;
                                v192 = v190;
                            }

                            const float v193 = (v140 * v191);
                            const float v194 = (v144 * v192);
                            const float v195 = (v193 - v194);
                            const float v196 = (v140 * v192);
                            const float v197 = (v144 * v191);
                            const float v198 = (v196 + v197);
                            const float v199 = state.m_extraction.m_transform.m_analysis.m_components[v164].m_real[0];
                            const float v200 = (v199 + v195);
                            state.m_extraction.m_transform.m_analysis.m_components[v164].m_real[0] = v200;
                            const float v201 = state.m_extraction.m_transform.m_analysis.m_components[v164].m_imag[0];
                            const float v202 = (v201 + v198);
                            state.m_extraction.m_transform.m_analysis.m_components[v164].m_imag[0] = v202;
                        }
                        else
                        {
                        }

                    }

                    const size_t v203 = state.m_extraction.m_count;
                    const bool v204 = (v203 < 1023);
                    if (v204)
                    {
                        std::get<0>(state.m_extraction.m_peaks.m_entries[v203]) = v127;
                        std::get<1>(state.m_extraction.m_peaks.m_entries[v203]) = v132;
                        std::get<2>(state.m_extraction.m_peaks.m_entries[v203]) = v133;
                        const size_t v205 = (static_cast<size_t>(v203) + static_cast<size_t>(1));
                        state.m_extraction.m_count = v205;
                    }
                    else
                    {
                    }

                }
                else
                {
                }

            }
            else
            {
            }

        }

        struct loop_v206_Type
        {
        };

        [[maybe_unused]] loop_v206_Type loop_v206;
        for (std::size_t v207 = 0; v207 < 2048; ++v207)
        {
            const float v208 = input.m_binLogs.m_value.m_values[v207];
            const bool v209 = (v208 <= 0.0f);
            float v258;
            if (v209)
            {
                const double v210 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[0]);
                const bool v211 = (0x119799812dea11p-92 <= v210);
                double v213;
                if (v211)
                {
                    const double v212 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[0]);
                    v213 = v212;
                }
                else
                {
                    v213 = 0x119799812dea11p-92;
                }

                const float v214 = static_cast<float>(v213);
                v258 = v214;
            }
            else
            {
                const bool v215 = (0xc00000p-21f < v208);
                float v257;
                if (v215)
                {
                    const double v216 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[3]);
                    const bool v217 = (0x119799812dea11p-92 <= v216);
                    double v219;
                    if (v217)
                    {
                        const double v218 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[3]);
                        v219 = v218;
                    }
                    else
                    {
                        v219 = 0x119799812dea11p-92;
                    }

                    const float v220 = static_cast<float>(v219);
                    v257 = v220;
                }
                else
                {
                    const bool v221 = (v208 <= 0x800000p-22f);
                    float v230;
                    size_t v231;
                    if (v221)
                    {
                        const float v222 = (v208 / 0x800000p-22f);
                        v230 = v222;
                        v231 = 0;
                    }
                    else
                    {
                        const bool v223 = (v208 <= 0x800000p-21f);
                        float v228;
                        size_t v229;
                        if (v223)
                        {
                            const float v224 = (v208 - 0x800000p-22f);
                            const float v225 = (v224 / 0x800000p-22f);
                            v228 = v225;
                            v229 = 1;
                        }
                        else
                        {
                            const float v226 = (v208 - 0x800000p-21f);
                            const float v227 = (v226 / 0x800000p-22f);
                            v228 = v227;
                            v229 = 2;
                        }

                        v230 = v228;
                        v231 = v229;
                    }

                    const double v232 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v231]);
                    const bool v233 = (0x119799812dea11p-92 <= v232);
                    double v235;
                    if (v233)
                    {
                        const double v234 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v231]);
                        v235 = v234;
                    }
                    else
                    {
                        v235 = 0x119799812dea11p-92;
                    }

                    const bool v236 = (v231 < 3);
                    size_t v238;
                    if (v236)
                    {
                        const size_t v237 = (static_cast<size_t>(v231) + static_cast<size_t>(1));
                        v238 = v237;
                    }
                    else
                    {
                        v238 = 0;
                    }

                    const double v239 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v238]);
                    const bool v240 = (0x119799812dea11p-92 <= v239);
                    double v245;
                    if (v240)
                    {
                        const bool v241 = (v231 < 3);
                        size_t v243;
                        if (v241)
                        {
                            const size_t v242 = (static_cast<size_t>(v231) + static_cast<size_t>(1));
                            v243 = v242;
                        }
                        else
                        {
                            v243 = 0;
                        }

                        const double v244 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v243]);
                        v245 = v244;
                    }
                    else
                    {
                        v245 = 0x119799812dea11p-92;
                    }

                    const bool v246 = (v235 == v245);
                    const bool v247 = (v246 == true);
                    float v256;
                    if (v247)
                    {
                        const float v248 = static_cast<float>(v235);
                        v256 = v248;
                    }
                    else
                    {
                        const double v249 = static_cast<double>(v230);
                        const double v250 = (v245 / v235);
                        const double v251 = std::log(v250);
                        const double v252 = (v249 * v251);
                        const double v253 = std::exp(v252);
                        const double v254 = (v235 * v253);
                        const float v255 = static_cast<float>(v254);
                        v256 = v255;
                    }

                    v257 = v256;
                }

                v258 = v257;
            }

            const float v259 = (v208 * v258);
            const float v260 = (v259 * 0x800000p-21f);
            const float v261 = std::floor(v260);
            const double v262 = static_cast<double>(v261);
            const std::int64_t v263 = CodegenInteger::SaturatingFromFloat(v262);
            const std::int64_t v264 = CodegenInteger::FloorMod(v263, static_cast<std::int64_t>(4LL));
            const float v265 = (v260 - v261);
            const size_t v266 = static_cast<size_t>(v264);
            const float v267 = state.m_extraction.m_transform.m_analysis.m_components[v207].m_real[0];
            const float v268 = state.m_extraction.m_transform.m_analysis.m_components[v207].m_real[0];
            const float v269 = (v267 * v268);
            const float v270 = state.m_extraction.m_transform.m_analysis.m_components[v207].m_imag[0];
            const float v271 = state.m_extraction.m_transform.m_analysis.m_components[v207].m_imag[0];
            const float v272 = (v270 * v271);
            const float v273 = (v269 + v272);
            const float v274 = std::sqrt(v273);
            const float v275 = state.m_residual[v207];
            const bool v276 = (v275 < v274);
            float v327;
            if (v276)
            {
                const double v277 = static_cast<double>(input.m_controls.m_tracking.m_attack[v266]);
                const bool v278 = (0x119799812dea11p-92 <= v277);
                double v280;
                if (v278)
                {
                    const double v279 = static_cast<double>(input.m_controls.m_tracking.m_attack[v266]);
                    v280 = v279;
                }
                else
                {
                    v280 = 0x119799812dea11p-92;
                }

                const bool v281 = (v266 < 3);
                size_t v283;
                if (v281)
                {
                    const size_t v282 = (static_cast<size_t>(v266) + static_cast<size_t>(1));
                    v283 = v282;
                }
                else
                {
                    v283 = 0;
                }

                const double v284 = static_cast<double>(input.m_controls.m_tracking.m_attack[v283]);
                const bool v285 = (0x119799812dea11p-92 <= v284);
                double v290;
                if (v285)
                {
                    const bool v286 = (v266 < 3);
                    size_t v288;
                    if (v286)
                    {
                        const size_t v287 = (static_cast<size_t>(v266) + static_cast<size_t>(1));
                        v288 = v287;
                    }
                    else
                    {
                        v288 = 0;
                    }

                    const double v289 = static_cast<double>(input.m_controls.m_tracking.m_attack[v288]);
                    v290 = v289;
                }
                else
                {
                    v290 = 0x119799812dea11p-92;
                }

                const bool v291 = (v280 == v290);
                const bool v292 = (v291 == true);
                float v301;
                if (v292)
                {
                    const float v293 = static_cast<float>(v280);
                    v301 = v293;
                }
                else
                {
                    const double v294 = static_cast<double>(v265);
                    const double v295 = (v290 / v280);
                    const double v296 = std::log(v295);
                    const double v297 = (v294 * v296);
                    const double v298 = std::exp(v297);
                    const double v299 = (v280 * v298);
                    const float v300 = static_cast<float>(v299);
                    v301 = v300;
                }

                v327 = v301;
            }
            else
            {
                const double v302 = static_cast<double>(input.m_controls.m_tracking.m_decay[v266]);
                const bool v303 = (0x119799812dea11p-92 <= v302);
                double v305;
                if (v303)
                {
                    const double v304 = static_cast<double>(input.m_controls.m_tracking.m_decay[v266]);
                    v305 = v304;
                }
                else
                {
                    v305 = 0x119799812dea11p-92;
                }

                const bool v306 = (v266 < 3);
                size_t v308;
                if (v306)
                {
                    const size_t v307 = (static_cast<size_t>(v266) + static_cast<size_t>(1));
                    v308 = v307;
                }
                else
                {
                    v308 = 0;
                }

                const double v309 = static_cast<double>(input.m_controls.m_tracking.m_decay[v308]);
                const bool v310 = (0x119799812dea11p-92 <= v309);
                double v315;
                if (v310)
                {
                    const bool v311 = (v266 < 3);
                    size_t v313;
                    if (v311)
                    {
                        const size_t v312 = (static_cast<size_t>(v266) + static_cast<size_t>(1));
                        v313 = v312;
                    }
                    else
                    {
                        v313 = 0;
                    }

                    const double v314 = static_cast<double>(input.m_controls.m_tracking.m_decay[v313]);
                    v315 = v314;
                }
                else
                {
                    v315 = 0x119799812dea11p-92;
                }

                const bool v316 = (v305 == v315);
                const bool v317 = (v316 == true);
                float v326;
                if (v317)
                {
                    const float v318 = static_cast<float>(v305);
                    v326 = v318;
                }
                else
                {
                    const double v319 = static_cast<double>(v265);
                    const double v320 = (v315 / v305);
                    const double v321 = std::log(v320);
                    const double v322 = (v319 * v321);
                    const double v323 = std::exp(v322);
                    const double v324 = (v305 * v323);
                    const float v325 = static_cast<float>(v324);
                    v326 = v325;
                }

                v327 = v326;
            }

            const float v328 = (v274 - v275);
            const float v329 = (v327 * v328);
            const float v330 = (v275 + v329);
            state.m_residual[v207] = v330;
        }

        const size_t v331 = state.m_extraction.m_count;
        const bool v332 = (v331 < input.m_controls.m_tracking.m_budget);
        size_t v333;
        if (v332)
        {
            v333 = v331;
        }
        else
        {
            v333 = input.m_controls.m_tracking.m_budget;
        }

        const size_t v334 = state.m_count;
        const bool v335 = (input.m_controls.m_tracking.m_budget < v331);
        size_t v336;
        if (v335)
        {
            v336 = v331;
        }
        else
        {
            v336 = 0;
        }

        const size_t v337 = (static_cast<size_t>(v336) / static_cast<size_t>(2));
        struct loop_v338_Type
        {
        };

        [[maybe_unused]] loop_v338_Type loop_v338;
        for (std::size_t v339 = 0; v339 < v337; ++v339)
        {
            const size_t v340 = (static_cast<size_t>(v339) + static_cast<size_t>(1));
            const size_t v341 = (static_cast<size_t>(v337) - static_cast<size_t>(v340));
            [[maybe_unused]] size_t loop_v342;
            loop_v342 = v341;
            for (std::size_t v343 = 0; v343 < 12; ++v343)
            {
                const size_t v344 = (static_cast<size_t>(loop_v342) * static_cast<size_t>(2));
                const size_t v345 = (static_cast<size_t>(v344) + static_cast<size_t>(1));
                const bool v346 = (v345 < v336);
                bool v407;
                size_t v408;
                if (v346)
                {
                    const size_t v347 = (static_cast<size_t>(v345) + static_cast<size_t>(1));
                    const bool v348 = (v347 < v336);
                    bool v405;
                    size_t v406;
                    if (v348)
                    {
                        const float v351 = std::get<1>(state.m_extraction.m_peaks.m_entries[v345]);
                        const float v355 = std::get<1>(state.m_extraction.m_peaks.m_entries[v347]);
                        const bool v357 = (v355 < v351);
                        bool v358;
                        if (v357)
                        {
                            v358 = true;
                        }
                        else
                        {
                            v358 = false;
                        }

                        const bool v359 = (v358 == true);
                        size_t v360;
                        if (v359)
                        {
                            v360 = v347;
                        }
                        else
                        {
                            v360 = v345;
                        }

                        const float v363 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                        const float v367 = std::get<1>(state.m_extraction.m_peaks.m_entries[v360]);
                        const bool v369 = (v367 < v363);
                        bool v370;
                        if (v369)
                        {
                            v370 = true;
                        }
                        else
                        {
                            v370 = false;
                        }

                        const bool v371 = (v370 == true);
                        bool v381;
                        size_t v382;
                        if (v371)
                        {
                            const float v373 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                            const float v374 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                            const float v375 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                            const float v377 = std::get<0>(state.m_extraction.m_peaks.m_entries[v360]);
                            const float v378 = std::get<1>(state.m_extraction.m_peaks.m_entries[v360]);
                            const float v379 = std::get<2>(state.m_extraction.m_peaks.m_entries[v360]);
                            const size_t v380 = loop_v342;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v380]) = v377;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v380]) = v378;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v380]) = v379;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v360]) = v373;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v360]) = v374;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v360]) = v375;
                            v381 = false;
                            v382 = v360;
                        }
                        else
                        {
                            v381 = true;
                            v382 = loop_v342;
                        }

                        v405 = v381;
                        v406 = v382;
                    }
                    else
                    {
                        const float v385 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                        const float v389 = std::get<1>(state.m_extraction.m_peaks.m_entries[v345]);
                        const bool v391 = (v389 < v385);
                        bool v392;
                        if (v391)
                        {
                            v392 = true;
                        }
                        else
                        {
                            v392 = false;
                        }

                        const bool v393 = (v392 == true);
                        bool v403;
                        size_t v404;
                        if (v393)
                        {
                            const float v395 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                            const float v396 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                            const float v397 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v342]);
                            const float v399 = std::get<0>(state.m_extraction.m_peaks.m_entries[v345]);
                            const float v400 = std::get<1>(state.m_extraction.m_peaks.m_entries[v345]);
                            const float v401 = std::get<2>(state.m_extraction.m_peaks.m_entries[v345]);
                            const size_t v402 = loop_v342;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v402]) = v399;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v402]) = v400;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v402]) = v401;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v345]) = v395;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v345]) = v396;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v345]) = v397;
                            v403 = false;
                            v404 = v345;
                        }
                        else
                        {
                            v403 = true;
                            v404 = loop_v342;
                        }

                        v405 = v403;
                        v406 = v404;
                    }

                    v407 = v405;
                    v408 = v406;
                }
                else
                {
                    v407 = true;
                    v408 = loop_v342;
                }

                loop_v342 = v408;
                if (v407)
                {
                    break;
                }
            }

        }

        struct loop_v409_Type
        {
        };

        [[maybe_unused]] loop_v409_Type loop_v409;
        for (std::size_t v410 = 0; v410 < v336; ++v410)
        {
            const size_t v411 = (static_cast<size_t>(v410) + static_cast<size_t>(1));
            const size_t v412 = (static_cast<size_t>(v336) - static_cast<size_t>(v411));
            const bool v413 = (0 < v412);
            if (v413)
            {
                const float v415 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v416 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v417 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v419 = std::get<0>(state.m_extraction.m_peaks.m_entries[v412]);
                const float v420 = std::get<1>(state.m_extraction.m_peaks.m_entries[v412]);
                const float v421 = std::get<2>(state.m_extraction.m_peaks.m_entries[v412]);
                const size_t v422 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v422]) = v419;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v422]) = v420;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v422]) = v421;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v412]) = v415;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v412]) = v416;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v412]) = v417;
                [[maybe_unused]] size_t loop_v423;
                loop_v423 = 0;
                for (std::size_t v424 = 0; v424 < 12; ++v424)
                {
                    const size_t v425 = (static_cast<size_t>(loop_v423) * static_cast<size_t>(2));
                    const size_t v426 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                    const bool v427 = (v426 < v412);
                    bool v488;
                    size_t v489;
                    if (v427)
                    {
                        const size_t v428 = (static_cast<size_t>(v426) + static_cast<size_t>(1));
                        const bool v429 = (v428 < v412);
                        bool v486;
                        size_t v487;
                        if (v429)
                        {
                            const float v432 = std::get<1>(state.m_extraction.m_peaks.m_entries[v426]);
                            const float v436 = std::get<1>(state.m_extraction.m_peaks.m_entries[v428]);
                            const bool v438 = (v436 < v432);
                            bool v439;
                            if (v438)
                            {
                                v439 = true;
                            }
                            else
                            {
                                v439 = false;
                            }

                            const bool v440 = (v439 == true);
                            size_t v441;
                            if (v440)
                            {
                                v441 = v428;
                            }
                            else
                            {
                                v441 = v426;
                            }

                            const float v444 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                            const float v448 = std::get<1>(state.m_extraction.m_peaks.m_entries[v441]);
                            const bool v450 = (v448 < v444);
                            bool v451;
                            if (v450)
                            {
                                v451 = true;
                            }
                            else
                            {
                                v451 = false;
                            }

                            const bool v452 = (v451 == true);
                            bool v462;
                            size_t v463;
                            if (v452)
                            {
                                const float v454 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                                const float v455 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                                const float v456 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                                const float v458 = std::get<0>(state.m_extraction.m_peaks.m_entries[v441]);
                                const float v459 = std::get<1>(state.m_extraction.m_peaks.m_entries[v441]);
                                const float v460 = std::get<2>(state.m_extraction.m_peaks.m_entries[v441]);
                                const size_t v461 = loop_v423;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v461]) = v458;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v461]) = v459;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v461]) = v460;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v441]) = v454;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v441]) = v455;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v441]) = v456;
                                v462 = false;
                                v463 = v441;
                            }
                            else
                            {
                                v462 = true;
                                v463 = loop_v423;
                            }

                            v486 = v462;
                            v487 = v463;
                        }
                        else
                        {
                            const float v466 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                            const float v470 = std::get<1>(state.m_extraction.m_peaks.m_entries[v426]);
                            const bool v472 = (v470 < v466);
                            bool v473;
                            if (v472)
                            {
                                v473 = true;
                            }
                            else
                            {
                                v473 = false;
                            }

                            const bool v474 = (v473 == true);
                            bool v484;
                            size_t v485;
                            if (v474)
                            {
                                const float v476 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                                const float v477 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                                const float v478 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v423]);
                                const float v480 = std::get<0>(state.m_extraction.m_peaks.m_entries[v426]);
                                const float v481 = std::get<1>(state.m_extraction.m_peaks.m_entries[v426]);
                                const float v482 = std::get<2>(state.m_extraction.m_peaks.m_entries[v426]);
                                const size_t v483 = loop_v423;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v483]) = v480;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v483]) = v481;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v483]) = v482;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v426]) = v476;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v426]) = v477;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v426]) = v478;
                                v484 = false;
                                v485 = v426;
                            }
                            else
                            {
                                v484 = true;
                                v485 = loop_v423;
                            }

                            v486 = v484;
                            v487 = v485;
                        }

                        v488 = v486;
                        v489 = v487;
                    }
                    else
                    {
                        v488 = true;
                        v489 = loop_v423;
                    }

                    loop_v423 = v489;
                    if (v488)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v490 = (static_cast<size_t>(v333) / static_cast<size_t>(2));
        struct loop_v491_Type
        {
        };

        [[maybe_unused]] loop_v491_Type loop_v491;
        for (std::size_t v492 = 0; v492 < v490; ++v492)
        {
            const size_t v493 = (static_cast<size_t>(v492) + static_cast<size_t>(1));
            const size_t v494 = (static_cast<size_t>(v490) - static_cast<size_t>(v493));
            [[maybe_unused]] size_t loop_v495;
            loop_v495 = v494;
            for (std::size_t v496 = 0; v496 < 12; ++v496)
            {
                const size_t v497 = (static_cast<size_t>(loop_v495) * static_cast<size_t>(2));
                const size_t v498 = (static_cast<size_t>(v497) + static_cast<size_t>(1));
                const bool v499 = (v498 < v333);
                bool v560;
                size_t v561;
                if (v499)
                {
                    const size_t v500 = (static_cast<size_t>(v498) + static_cast<size_t>(1));
                    const bool v501 = (v500 < v333);
                    bool v558;
                    size_t v559;
                    if (v501)
                    {
                        const float v503 = std::get<0>(state.m_extraction.m_peaks.m_entries[v498]);
                        const float v507 = std::get<0>(state.m_extraction.m_peaks.m_entries[v500]);
                        const bool v510 = (v503 < v507);
                        bool v511;
                        if (v510)
                        {
                            v511 = true;
                        }
                        else
                        {
                            v511 = false;
                        }

                        const bool v512 = (v511 == true);
                        size_t v513;
                        if (v512)
                        {
                            v513 = v500;
                        }
                        else
                        {
                            v513 = v498;
                        }

                        const float v515 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                        const float v519 = std::get<0>(state.m_extraction.m_peaks.m_entries[v513]);
                        const bool v522 = (v515 < v519);
                        bool v523;
                        if (v522)
                        {
                            v523 = true;
                        }
                        else
                        {
                            v523 = false;
                        }

                        const bool v524 = (v523 == true);
                        bool v534;
                        size_t v535;
                        if (v524)
                        {
                            const float v526 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                            const float v527 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                            const float v528 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                            const float v530 = std::get<0>(state.m_extraction.m_peaks.m_entries[v513]);
                            const float v531 = std::get<1>(state.m_extraction.m_peaks.m_entries[v513]);
                            const float v532 = std::get<2>(state.m_extraction.m_peaks.m_entries[v513]);
                            const size_t v533 = loop_v495;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v533]) = v530;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v533]) = v531;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v533]) = v532;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v513]) = v526;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v513]) = v527;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v513]) = v528;
                            v534 = false;
                            v535 = v513;
                        }
                        else
                        {
                            v534 = true;
                            v535 = loop_v495;
                        }

                        v558 = v534;
                        v559 = v535;
                    }
                    else
                    {
                        const float v537 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                        const float v541 = std::get<0>(state.m_extraction.m_peaks.m_entries[v498]);
                        const bool v544 = (v537 < v541);
                        bool v545;
                        if (v544)
                        {
                            v545 = true;
                        }
                        else
                        {
                            v545 = false;
                        }

                        const bool v546 = (v545 == true);
                        bool v556;
                        size_t v557;
                        if (v546)
                        {
                            const float v548 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                            const float v549 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                            const float v550 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v495]);
                            const float v552 = std::get<0>(state.m_extraction.m_peaks.m_entries[v498]);
                            const float v553 = std::get<1>(state.m_extraction.m_peaks.m_entries[v498]);
                            const float v554 = std::get<2>(state.m_extraction.m_peaks.m_entries[v498]);
                            const size_t v555 = loop_v495;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v555]) = v552;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v555]) = v553;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v555]) = v554;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v498]) = v548;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v498]) = v549;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v498]) = v550;
                            v556 = false;
                            v557 = v498;
                        }
                        else
                        {
                            v556 = true;
                            v557 = loop_v495;
                        }

                        v558 = v556;
                        v559 = v557;
                    }

                    v560 = v558;
                    v561 = v559;
                }
                else
                {
                    v560 = true;
                    v561 = loop_v495;
                }

                loop_v495 = v561;
                if (v560)
                {
                    break;
                }
            }

        }

        struct loop_v562_Type
        {
        };

        [[maybe_unused]] loop_v562_Type loop_v562;
        for (std::size_t v563 = 0; v563 < v333; ++v563)
        {
            const size_t v564 = (static_cast<size_t>(v563) + static_cast<size_t>(1));
            const size_t v565 = (static_cast<size_t>(v333) - static_cast<size_t>(v564));
            const bool v566 = (0 < v565);
            if (v566)
            {
                const float v568 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v569 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v570 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v572 = std::get<0>(state.m_extraction.m_peaks.m_entries[v565]);
                const float v573 = std::get<1>(state.m_extraction.m_peaks.m_entries[v565]);
                const float v574 = std::get<2>(state.m_extraction.m_peaks.m_entries[v565]);
                const size_t v575 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v575]) = v572;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v575]) = v573;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v575]) = v574;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v565]) = v568;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v565]) = v569;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v565]) = v570;
                [[maybe_unused]] size_t loop_v576;
                loop_v576 = 0;
                for (std::size_t v577 = 0; v577 < 12; ++v577)
                {
                    const size_t v578 = (static_cast<size_t>(loop_v576) * static_cast<size_t>(2));
                    const size_t v579 = (static_cast<size_t>(v578) + static_cast<size_t>(1));
                    const bool v580 = (v579 < v565);
                    bool v641;
                    size_t v642;
                    if (v580)
                    {
                        const size_t v581 = (static_cast<size_t>(v579) + static_cast<size_t>(1));
                        const bool v582 = (v581 < v565);
                        bool v639;
                        size_t v640;
                        if (v582)
                        {
                            const float v584 = std::get<0>(state.m_extraction.m_peaks.m_entries[v579]);
                            const float v588 = std::get<0>(state.m_extraction.m_peaks.m_entries[v581]);
                            const bool v591 = (v584 < v588);
                            bool v592;
                            if (v591)
                            {
                                v592 = true;
                            }
                            else
                            {
                                v592 = false;
                            }

                            const bool v593 = (v592 == true);
                            size_t v594;
                            if (v593)
                            {
                                v594 = v581;
                            }
                            else
                            {
                                v594 = v579;
                            }

                            const float v596 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                            const float v600 = std::get<0>(state.m_extraction.m_peaks.m_entries[v594]);
                            const bool v603 = (v596 < v600);
                            bool v604;
                            if (v603)
                            {
                                v604 = true;
                            }
                            else
                            {
                                v604 = false;
                            }

                            const bool v605 = (v604 == true);
                            bool v615;
                            size_t v616;
                            if (v605)
                            {
                                const float v607 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                                const float v608 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                                const float v609 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                                const float v611 = std::get<0>(state.m_extraction.m_peaks.m_entries[v594]);
                                const float v612 = std::get<1>(state.m_extraction.m_peaks.m_entries[v594]);
                                const float v613 = std::get<2>(state.m_extraction.m_peaks.m_entries[v594]);
                                const size_t v614 = loop_v576;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v614]) = v611;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v614]) = v612;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v614]) = v613;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v594]) = v607;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v594]) = v608;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v594]) = v609;
                                v615 = false;
                                v616 = v594;
                            }
                            else
                            {
                                v615 = true;
                                v616 = loop_v576;
                            }

                            v639 = v615;
                            v640 = v616;
                        }
                        else
                        {
                            const float v618 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                            const float v622 = std::get<0>(state.m_extraction.m_peaks.m_entries[v579]);
                            const bool v625 = (v618 < v622);
                            bool v626;
                            if (v625)
                            {
                                v626 = true;
                            }
                            else
                            {
                                v626 = false;
                            }

                            const bool v627 = (v626 == true);
                            bool v637;
                            size_t v638;
                            if (v627)
                            {
                                const float v629 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                                const float v630 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                                const float v631 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v576]);
                                const float v633 = std::get<0>(state.m_extraction.m_peaks.m_entries[v579]);
                                const float v634 = std::get<1>(state.m_extraction.m_peaks.m_entries[v579]);
                                const float v635 = std::get<2>(state.m_extraction.m_peaks.m_entries[v579]);
                                const size_t v636 = loop_v576;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v636]) = v633;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v636]) = v634;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v636]) = v635;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v579]) = v629;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v579]) = v630;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v579]) = v631;
                                v637 = false;
                                v638 = v579;
                            }
                            else
                            {
                                v637 = true;
                                v638 = loop_v576;
                            }

                            v639 = v637;
                            v640 = v638;
                        }

                        v641 = v639;
                        v642 = v640;
                    }
                    else
                    {
                        v641 = true;
                        v642 = loop_v576;
                    }

                    loop_v576 = v642;
                    if (v641)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v643 = (static_cast<size_t>(v334) / static_cast<size_t>(2));
        struct loop_v644_Type
        {
        };

        [[maybe_unused]] loop_v644_Type loop_v644;
        for (std::size_t v645 = 0; v645 < v643; ++v645)
        {
            const size_t v646 = (static_cast<size_t>(v645) + static_cast<size_t>(1));
            const size_t v647 = (static_cast<size_t>(v643) - static_cast<size_t>(v646));
            [[maybe_unused]] size_t loop_v648;
            loop_v648 = v647;
            for (std::size_t v649 = 0; v649 < 12; ++v649)
            {
                const size_t v650 = (static_cast<size_t>(loop_v648) * static_cast<size_t>(2));
                const size_t v651 = (static_cast<size_t>(v650) + static_cast<size_t>(1));
                const bool v652 = (v651 < v334);
                bool v773;
                size_t v774;
                if (v652)
                {
                    const size_t v653 = (static_cast<size_t>(v651) + static_cast<size_t>(1));
                    const bool v654 = (v653 < v334);
                    bool v771;
                    size_t v772;
                    if (v654)
                    {
                        const float v657 = std::get<1>(state.m_atoms.m_entries[v651]);
                        const float v667 = std::get<1>(state.m_atoms.m_entries[v653]);
                        const bool v675 = (v657 < v667);
                        bool v676;
                        if (v675)
                        {
                            v676 = true;
                        }
                        else
                        {
                            v676 = false;
                        }

                        const bool v677 = (v676 == true);
                        size_t v678;
                        if (v677)
                        {
                            v678 = v653;
                        }
                        else
                        {
                            v678 = v651;
                        }

                        const float v681 = std::get<1>(state.m_atoms.m_entries[loop_v648]);
                        const float v691 = std::get<1>(state.m_atoms.m_entries[v678]);
                        const bool v699 = (v681 < v691);
                        bool v700;
                        if (v699)
                        {
                            v700 = true;
                        }
                        else
                        {
                            v700 = false;
                        }

                        const bool v701 = (v700 == true);
                        bool v723;
                        size_t v724;
                        if (v701)
                        {
                            const float v703 = std::get<0>(state.m_atoms.m_entries[loop_v648]);
                            const float v704 = std::get<1>(state.m_atoms.m_entries[loop_v648]);
                            const float v705 = std::get<2>(state.m_atoms.m_entries[loop_v648]);
                            const float v706 = std::get<3>(state.m_atoms.m_entries[loop_v648]);
                            const float v707 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v648]));
                            const size_t v708 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v648]));
                            const float v709 = std::get<5>(state.m_atoms.m_entries[loop_v648]);
                            const float v710 = std::get<6>(state.m_atoms.m_entries[loop_v648]);
                            const double v711 = std::get<7>(state.m_atoms.m_entries[loop_v648]);
                            const float v713 = std::get<0>(state.m_atoms.m_entries[v678]);
                            const float v714 = std::get<1>(state.m_atoms.m_entries[v678]);
                            const float v715 = std::get<2>(state.m_atoms.m_entries[v678]);
                            const float v716 = std::get<3>(state.m_atoms.m_entries[v678]);
                            const float v717 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v678]));
                            const size_t v718 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v678]));
                            const float v719 = std::get<5>(state.m_atoms.m_entries[v678]);
                            const float v720 = std::get<6>(state.m_atoms.m_entries[v678]);
                            const double v721 = std::get<7>(state.m_atoms.m_entries[v678]);
                            const size_t v722 = loop_v648;
                            std::get<0>(state.m_atoms.m_entries[v722]) = v713;
                            std::get<1>(state.m_atoms.m_entries[v722]) = v714;
                            std::get<2>(state.m_atoms.m_entries[v722]) = v715;
                            std::get<3>(state.m_atoms.m_entries[v722]) = v716;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v722])) = v717;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v722])) = v718;
                            std::get<5>(state.m_atoms.m_entries[v722]) = v719;
                            std::get<6>(state.m_atoms.m_entries[v722]) = v720;
                            std::get<7>(state.m_atoms.m_entries[v722]) = v721;
                            std::get<0>(state.m_atoms.m_entries[v678]) = v703;
                            std::get<1>(state.m_atoms.m_entries[v678]) = v704;
                            std::get<2>(state.m_atoms.m_entries[v678]) = v705;
                            std::get<3>(state.m_atoms.m_entries[v678]) = v706;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v678])) = v707;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v678])) = v708;
                            std::get<5>(state.m_atoms.m_entries[v678]) = v709;
                            std::get<6>(state.m_atoms.m_entries[v678]) = v710;
                            std::get<7>(state.m_atoms.m_entries[v678]) = v711;
                            v723 = false;
                            v724 = v678;
                        }
                        else
                        {
                            v723 = true;
                            v724 = loop_v648;
                        }

                        v771 = v723;
                        v772 = v724;
                    }
                    else
                    {
                        const float v727 = std::get<1>(state.m_atoms.m_entries[loop_v648]);
                        const float v737 = std::get<1>(state.m_atoms.m_entries[v651]);
                        const bool v745 = (v727 < v737);
                        bool v746;
                        if (v745)
                        {
                            v746 = true;
                        }
                        else
                        {
                            v746 = false;
                        }

                        const bool v747 = (v746 == true);
                        bool v769;
                        size_t v770;
                        if (v747)
                        {
                            const float v749 = std::get<0>(state.m_atoms.m_entries[loop_v648]);
                            const float v750 = std::get<1>(state.m_atoms.m_entries[loop_v648]);
                            const float v751 = std::get<2>(state.m_atoms.m_entries[loop_v648]);
                            const float v752 = std::get<3>(state.m_atoms.m_entries[loop_v648]);
                            const float v753 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v648]));
                            const size_t v754 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v648]));
                            const float v755 = std::get<5>(state.m_atoms.m_entries[loop_v648]);
                            const float v756 = std::get<6>(state.m_atoms.m_entries[loop_v648]);
                            const double v757 = std::get<7>(state.m_atoms.m_entries[loop_v648]);
                            const float v759 = std::get<0>(state.m_atoms.m_entries[v651]);
                            const float v760 = std::get<1>(state.m_atoms.m_entries[v651]);
                            const float v761 = std::get<2>(state.m_atoms.m_entries[v651]);
                            const float v762 = std::get<3>(state.m_atoms.m_entries[v651]);
                            const float v763 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v651]));
                            const size_t v764 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v651]));
                            const float v765 = std::get<5>(state.m_atoms.m_entries[v651]);
                            const float v766 = std::get<6>(state.m_atoms.m_entries[v651]);
                            const double v767 = std::get<7>(state.m_atoms.m_entries[v651]);
                            const size_t v768 = loop_v648;
                            std::get<0>(state.m_atoms.m_entries[v768]) = v759;
                            std::get<1>(state.m_atoms.m_entries[v768]) = v760;
                            std::get<2>(state.m_atoms.m_entries[v768]) = v761;
                            std::get<3>(state.m_atoms.m_entries[v768]) = v762;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v768])) = v763;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v768])) = v764;
                            std::get<5>(state.m_atoms.m_entries[v768]) = v765;
                            std::get<6>(state.m_atoms.m_entries[v768]) = v766;
                            std::get<7>(state.m_atoms.m_entries[v768]) = v767;
                            std::get<0>(state.m_atoms.m_entries[v651]) = v749;
                            std::get<1>(state.m_atoms.m_entries[v651]) = v750;
                            std::get<2>(state.m_atoms.m_entries[v651]) = v751;
                            std::get<3>(state.m_atoms.m_entries[v651]) = v752;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v651])) = v753;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v651])) = v754;
                            std::get<5>(state.m_atoms.m_entries[v651]) = v755;
                            std::get<6>(state.m_atoms.m_entries[v651]) = v756;
                            std::get<7>(state.m_atoms.m_entries[v651]) = v757;
                            v769 = false;
                            v770 = v651;
                        }
                        else
                        {
                            v769 = true;
                            v770 = loop_v648;
                        }

                        v771 = v769;
                        v772 = v770;
                    }

                    v773 = v771;
                    v774 = v772;
                }
                else
                {
                    v773 = true;
                    v774 = loop_v648;
                }

                loop_v648 = v774;
                if (v773)
                {
                    break;
                }
            }

        }

        struct loop_v775_Type
        {
        };

        [[maybe_unused]] loop_v775_Type loop_v775;
        for (std::size_t v776 = 0; v776 < v334; ++v776)
        {
            const size_t v777 = (static_cast<size_t>(v776) + static_cast<size_t>(1));
            const size_t v778 = (static_cast<size_t>(v334) - static_cast<size_t>(v777));
            const bool v779 = (0 < v778);
            if (v779)
            {
                const float v781 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v782 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v783 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v784 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v785 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v786 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v787 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v788 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v789 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v791 = std::get<0>(state.m_atoms.m_entries[v778]);
                const float v792 = std::get<1>(state.m_atoms.m_entries[v778]);
                const float v793 = std::get<2>(state.m_atoms.m_entries[v778]);
                const float v794 = std::get<3>(state.m_atoms.m_entries[v778]);
                const float v795 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v778]));
                const size_t v796 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v778]));
                const float v797 = std::get<5>(state.m_atoms.m_entries[v778]);
                const float v798 = std::get<6>(state.m_atoms.m_entries[v778]);
                const double v799 = std::get<7>(state.m_atoms.m_entries[v778]);
                const size_t v800 = 0;
                std::get<0>(state.m_atoms.m_entries[v800]) = v791;
                std::get<1>(state.m_atoms.m_entries[v800]) = v792;
                std::get<2>(state.m_atoms.m_entries[v800]) = v793;
                std::get<3>(state.m_atoms.m_entries[v800]) = v794;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v800])) = v795;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v800])) = v796;
                std::get<5>(state.m_atoms.m_entries[v800]) = v797;
                std::get<6>(state.m_atoms.m_entries[v800]) = v798;
                std::get<7>(state.m_atoms.m_entries[v800]) = v799;
                std::get<0>(state.m_atoms.m_entries[v778]) = v781;
                std::get<1>(state.m_atoms.m_entries[v778]) = v782;
                std::get<2>(state.m_atoms.m_entries[v778]) = v783;
                std::get<3>(state.m_atoms.m_entries[v778]) = v784;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v778])) = v785;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v778])) = v786;
                std::get<5>(state.m_atoms.m_entries[v778]) = v787;
                std::get<6>(state.m_atoms.m_entries[v778]) = v788;
                std::get<7>(state.m_atoms.m_entries[v778]) = v789;
                [[maybe_unused]] size_t loop_v801;
                loop_v801 = 0;
                for (std::size_t v802 = 0; v802 < 12; ++v802)
                {
                    const size_t v803 = (static_cast<size_t>(loop_v801) * static_cast<size_t>(2));
                    const size_t v804 = (static_cast<size_t>(v803) + static_cast<size_t>(1));
                    const bool v805 = (v804 < v778);
                    bool v926;
                    size_t v927;
                    if (v805)
                    {
                        const size_t v806 = (static_cast<size_t>(v804) + static_cast<size_t>(1));
                        const bool v807 = (v806 < v778);
                        bool v924;
                        size_t v925;
                        if (v807)
                        {
                            const float v810 = std::get<1>(state.m_atoms.m_entries[v804]);
                            const float v820 = std::get<1>(state.m_atoms.m_entries[v806]);
                            const bool v828 = (v810 < v820);
                            bool v829;
                            if (v828)
                            {
                                v829 = true;
                            }
                            else
                            {
                                v829 = false;
                            }

                            const bool v830 = (v829 == true);
                            size_t v831;
                            if (v830)
                            {
                                v831 = v806;
                            }
                            else
                            {
                                v831 = v804;
                            }

                            const float v834 = std::get<1>(state.m_atoms.m_entries[loop_v801]);
                            const float v844 = std::get<1>(state.m_atoms.m_entries[v831]);
                            const bool v852 = (v834 < v844);
                            bool v853;
                            if (v852)
                            {
                                v853 = true;
                            }
                            else
                            {
                                v853 = false;
                            }

                            const bool v854 = (v853 == true);
                            bool v876;
                            size_t v877;
                            if (v854)
                            {
                                const float v856 = std::get<0>(state.m_atoms.m_entries[loop_v801]);
                                const float v857 = std::get<1>(state.m_atoms.m_entries[loop_v801]);
                                const float v858 = std::get<2>(state.m_atoms.m_entries[loop_v801]);
                                const float v859 = std::get<3>(state.m_atoms.m_entries[loop_v801]);
                                const float v860 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v801]));
                                const size_t v861 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v801]));
                                const float v862 = std::get<5>(state.m_atoms.m_entries[loop_v801]);
                                const float v863 = std::get<6>(state.m_atoms.m_entries[loop_v801]);
                                const double v864 = std::get<7>(state.m_atoms.m_entries[loop_v801]);
                                const float v866 = std::get<0>(state.m_atoms.m_entries[v831]);
                                const float v867 = std::get<1>(state.m_atoms.m_entries[v831]);
                                const float v868 = std::get<2>(state.m_atoms.m_entries[v831]);
                                const float v869 = std::get<3>(state.m_atoms.m_entries[v831]);
                                const float v870 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v831]));
                                const size_t v871 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v831]));
                                const float v872 = std::get<5>(state.m_atoms.m_entries[v831]);
                                const float v873 = std::get<6>(state.m_atoms.m_entries[v831]);
                                const double v874 = std::get<7>(state.m_atoms.m_entries[v831]);
                                const size_t v875 = loop_v801;
                                std::get<0>(state.m_atoms.m_entries[v875]) = v866;
                                std::get<1>(state.m_atoms.m_entries[v875]) = v867;
                                std::get<2>(state.m_atoms.m_entries[v875]) = v868;
                                std::get<3>(state.m_atoms.m_entries[v875]) = v869;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v875])) = v870;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v875])) = v871;
                                std::get<5>(state.m_atoms.m_entries[v875]) = v872;
                                std::get<6>(state.m_atoms.m_entries[v875]) = v873;
                                std::get<7>(state.m_atoms.m_entries[v875]) = v874;
                                std::get<0>(state.m_atoms.m_entries[v831]) = v856;
                                std::get<1>(state.m_atoms.m_entries[v831]) = v857;
                                std::get<2>(state.m_atoms.m_entries[v831]) = v858;
                                std::get<3>(state.m_atoms.m_entries[v831]) = v859;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v831])) = v860;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v831])) = v861;
                                std::get<5>(state.m_atoms.m_entries[v831]) = v862;
                                std::get<6>(state.m_atoms.m_entries[v831]) = v863;
                                std::get<7>(state.m_atoms.m_entries[v831]) = v864;
                                v876 = false;
                                v877 = v831;
                            }
                            else
                            {
                                v876 = true;
                                v877 = loop_v801;
                            }

                            v924 = v876;
                            v925 = v877;
                        }
                        else
                        {
                            const float v880 = std::get<1>(state.m_atoms.m_entries[loop_v801]);
                            const float v890 = std::get<1>(state.m_atoms.m_entries[v804]);
                            const bool v898 = (v880 < v890);
                            bool v899;
                            if (v898)
                            {
                                v899 = true;
                            }
                            else
                            {
                                v899 = false;
                            }

                            const bool v900 = (v899 == true);
                            bool v922;
                            size_t v923;
                            if (v900)
                            {
                                const float v902 = std::get<0>(state.m_atoms.m_entries[loop_v801]);
                                const float v903 = std::get<1>(state.m_atoms.m_entries[loop_v801]);
                                const float v904 = std::get<2>(state.m_atoms.m_entries[loop_v801]);
                                const float v905 = std::get<3>(state.m_atoms.m_entries[loop_v801]);
                                const float v906 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v801]));
                                const size_t v907 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v801]));
                                const float v908 = std::get<5>(state.m_atoms.m_entries[loop_v801]);
                                const float v909 = std::get<6>(state.m_atoms.m_entries[loop_v801]);
                                const double v910 = std::get<7>(state.m_atoms.m_entries[loop_v801]);
                                const float v912 = std::get<0>(state.m_atoms.m_entries[v804]);
                                const float v913 = std::get<1>(state.m_atoms.m_entries[v804]);
                                const float v914 = std::get<2>(state.m_atoms.m_entries[v804]);
                                const float v915 = std::get<3>(state.m_atoms.m_entries[v804]);
                                const float v916 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v804]));
                                const size_t v917 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v804]));
                                const float v918 = std::get<5>(state.m_atoms.m_entries[v804]);
                                const float v919 = std::get<6>(state.m_atoms.m_entries[v804]);
                                const double v920 = std::get<7>(state.m_atoms.m_entries[v804]);
                                const size_t v921 = loop_v801;
                                std::get<0>(state.m_atoms.m_entries[v921]) = v912;
                                std::get<1>(state.m_atoms.m_entries[v921]) = v913;
                                std::get<2>(state.m_atoms.m_entries[v921]) = v914;
                                std::get<3>(state.m_atoms.m_entries[v921]) = v915;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v921])) = v916;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v921])) = v917;
                                std::get<5>(state.m_atoms.m_entries[v921]) = v918;
                                std::get<6>(state.m_atoms.m_entries[v921]) = v919;
                                std::get<7>(state.m_atoms.m_entries[v921]) = v920;
                                std::get<0>(state.m_atoms.m_entries[v804]) = v902;
                                std::get<1>(state.m_atoms.m_entries[v804]) = v903;
                                std::get<2>(state.m_atoms.m_entries[v804]) = v904;
                                std::get<3>(state.m_atoms.m_entries[v804]) = v905;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v804])) = v906;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v804])) = v907;
                                std::get<5>(state.m_atoms.m_entries[v804]) = v908;
                                std::get<6>(state.m_atoms.m_entries[v804]) = v909;
                                std::get<7>(state.m_atoms.m_entries[v804]) = v910;
                                v922 = false;
                                v923 = v804;
                            }
                            else
                            {
                                v922 = true;
                                v923 = loop_v801;
                            }

                            v924 = v922;
                            v925 = v923;
                        }

                        v926 = v924;
                        v927 = v925;
                    }
                    else
                    {
                        v926 = true;
                        v927 = loop_v801;
                    }

                    loop_v801 = v927;
                    if (v926)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v928_Type
        {
        };

        [[maybe_unused]] loop_v928_Type loop_v928;
        for (std::size_t v929 = 0; v929 < v334; ++v929)
        {
            const float v931 = std::get<1>(state.m_atoms.m_entries[v929]);
            const float v934 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v929]));
            const size_t v935 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v929]));
            const float v937 = std::get<6>(state.m_atoms.m_entries[v929]);
            const double v939 = static_cast<double>(input.m_controls.m_tracking.m_density[v935]);
            const bool v940 = (0x119799812dea11p-92 <= v939);
            double v942;
            if (v940)
            {
                const double v941 = static_cast<double>(input.m_controls.m_tracking.m_density[v935]);
                v942 = v941;
            }
            else
            {
                v942 = 0x119799812dea11p-92;
            }

            const bool v943 = (v935 < 3);
            size_t v945;
            if (v943)
            {
                const size_t v944 = (static_cast<size_t>(v935) + static_cast<size_t>(1));
                v945 = v944;
            }
            else
            {
                v945 = 0;
            }

            const double v946 = static_cast<double>(input.m_controls.m_tracking.m_density[v945]);
            const bool v947 = (0x119799812dea11p-92 <= v946);
            double v952;
            if (v947)
            {
                const bool v948 = (v935 < 3);
                size_t v950;
                if (v948)
                {
                    const size_t v949 = (static_cast<size_t>(v935) + static_cast<size_t>(1));
                    v950 = v949;
                }
                else
                {
                    v950 = 0;
                }

                const double v951 = static_cast<double>(input.m_controls.m_tracking.m_density[v950]);
                v952 = v951;
            }
            else
            {
                v952 = 0x119799812dea11p-92;
            }

            const bool v953 = (v942 == v952);
            const bool v954 = (v953 == true);
            float v963;
            if (v954)
            {
                const float v955 = static_cast<float>(v942);
                v963 = v955;
            }
            else
            {
                const double v956 = static_cast<double>(v934);
                const double v957 = (v952 / v942);
                const double v958 = std::log(v957);
                const double v959 = (v956 * v958);
                const double v960 = std::exp(v959);
                const double v961 = (v942 * v960);
                const float v962 = static_cast<float>(v961);
                v963 = v962;
            }

            std::get<0>(state.m_matcher.m_atoms[v929]) = v931;
            std::get<1>(state.m_matcher.m_atoms[v929]) = v937;
            std::get<2>(state.m_matcher.m_atoms[v929]) = v963;
        }

        struct loop_v964_Type
        {
        };

        [[maybe_unused]] loop_v964_Type loop_v964;
        for (std::size_t v965 = 0; v965 < v333; ++v965)
        {
            const float v966 = std::get<0>(state.m_extraction.m_peaks.m_entries[v965]);
            const float v967 = std::get<1>(state.m_extraction.m_peaks.m_entries[v965]);
            const double v969 = static_cast<double>(v966);
            const double v970 = std::log2(v969);
            const float v971 = static_cast<float>(v970);
            std::get<0>(state.m_matcher.m_peaks[v965]) = v971;
            std::get<1>(state.m_matcher.m_peaks[v965]) = v967;
            const bool v972 = false;
            state.m_claimed[v965] = v972;
        }

        SpectralMatcher32::Input v973;
        v973.m_atoms = v334;
        v973.m_peaks = v333;
        SpectralMatcher32::Process(state.m_matcher, v973);
        struct loop_v974_Type
        {
        };

        [[maybe_unused]] loop_v974_Type loop_v974;
        for (std::size_t v975 = 0; v975 < v334; ++v975)
        {
            const float v976 = std::get<0>(state.m_atoms.m_entries[v975]);
            const float v977 = std::get<1>(state.m_atoms.m_entries[v975]);
            const float v979 = std::get<3>(state.m_atoms.m_entries[v975]);
            const float v980 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v975]));
            const size_t v981 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v975]));
            const float v982 = std::get<5>(state.m_atoms.m_entries[v975]);
            const float v983 = std::get<6>(state.m_atoms.m_entries[v975]);
            const double v984 = std::get<7>(state.m_atoms.m_entries[v975]);
            const size_t v985 = state.m_matcher.m_assignment[v975];
            const bool v986 = (v985 < v333);
            if (v986)
            {
                const float v987 = std::get<0>(state.m_extraction.m_peaks.m_entries[v985]);
                const float v988 = std::get<1>(state.m_extraction.m_peaks.m_entries[v985]);
                const float v989 = std::get<2>(state.m_extraction.m_peaks.m_entries[v985]);
                const float v990 = std::get<0>(state.m_matcher.m_peaks[v985]);
                const bool v991 = true;
                state.m_claimed[v985] = v991;
                const bool v992 = (v983 <= v988);
                float v1059;
                float v1060;
                float v1061;
                float v1062;
                size_t v1063;
                if (v992)
                {
                    const float v993 = (v990 + 0xa00000p-20f);
                    const bool v994 = (v993 <= 0.0f);
                    float v1049;
                    if (v994)
                    {
                        const double v995 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[0]);
                        const bool v996 = (0x119799812dea11p-92 <= v995);
                        double v998;
                        if (v996)
                        {
                            const double v997 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[0]);
                            v998 = v997;
                        }
                        else
                        {
                            v998 = 0x119799812dea11p-92;
                        }

                        const float v999 = static_cast<float>(v998);
                        v1049 = v999;
                    }
                    else
                    {
                        const float v1000 = (v990 + 0xa00000p-20f);
                        const bool v1001 = (0xc00000p-21f < v1000);
                        float v1048;
                        if (v1001)
                        {
                            const double v1002 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[3]);
                            const bool v1003 = (0x119799812dea11p-92 <= v1002);
                            double v1005;
                            if (v1003)
                            {
                                const double v1004 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[3]);
                                v1005 = v1004;
                            }
                            else
                            {
                                v1005 = 0x119799812dea11p-92;
                            }

                            const float v1006 = static_cast<float>(v1005);
                            v1048 = v1006;
                        }
                        else
                        {
                            const float v1007 = (v990 + 0xa00000p-20f);
                            const bool v1008 = (v1007 <= 0x800000p-22f);
                            float v1021;
                            size_t v1022;
                            if (v1008)
                            {
                                const float v1009 = (v990 + 0xa00000p-20f);
                                const float v1010 = (v1009 / 0x800000p-22f);
                                v1021 = v1010;
                                v1022 = 0;
                            }
                            else
                            {
                                const float v1011 = (v990 + 0xa00000p-20f);
                                const bool v1012 = (v1011 <= 0x800000p-21f);
                                float v1019;
                                size_t v1020;
                                if (v1012)
                                {
                                    const float v1013 = (v990 + 0xa00000p-20f);
                                    const float v1014 = (v1013 - 0x800000p-22f);
                                    const float v1015 = (v1014 / 0x800000p-22f);
                                    v1019 = v1015;
                                    v1020 = 1;
                                }
                                else
                                {
                                    const float v1016 = (v990 + 0xa00000p-20f);
                                    const float v1017 = (v1016 - 0x800000p-21f);
                                    const float v1018 = (v1017 / 0x800000p-22f);
                                    v1019 = v1018;
                                    v1020 = 2;
                                }

                                v1021 = v1019;
                                v1022 = v1020;
                            }

                            const double v1023 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1022]);
                            const bool v1024 = (0x119799812dea11p-92 <= v1023);
                            double v1026;
                            if (v1024)
                            {
                                const double v1025 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1022]);
                                v1026 = v1025;
                            }
                            else
                            {
                                v1026 = 0x119799812dea11p-92;
                            }

                            const bool v1027 = (v1022 < 3);
                            size_t v1029;
                            if (v1027)
                            {
                                const size_t v1028 = (static_cast<size_t>(v1022) + static_cast<size_t>(1));
                                v1029 = v1028;
                            }
                            else
                            {
                                v1029 = 0;
                            }

                            const double v1030 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1029]);
                            const bool v1031 = (0x119799812dea11p-92 <= v1030);
                            double v1036;
                            if (v1031)
                            {
                                const bool v1032 = (v1022 < 3);
                                size_t v1034;
                                if (v1032)
                                {
                                    const size_t v1033 = (static_cast<size_t>(v1022) + static_cast<size_t>(1));
                                    v1034 = v1033;
                                }
                                else
                                {
                                    v1034 = 0;
                                }

                                const double v1035 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1034]);
                                v1036 = v1035;
                            }
                            else
                            {
                                v1036 = 0x119799812dea11p-92;
                            }

                            const bool v1037 = (v1026 == v1036);
                            const bool v1038 = (v1037 == true);
                            float v1047;
                            if (v1038)
                            {
                                const float v1039 = static_cast<float>(v1026);
                                v1047 = v1039;
                            }
                            else
                            {
                                const double v1040 = static_cast<double>(v1021);
                                const double v1041 = (v1036 / v1026);
                                const double v1042 = std::log(v1041);
                                const double v1043 = (v1040 * v1042);
                                const double v1044 = std::exp(v1043);
                                const double v1045 = (v1026 * v1044);
                                const float v1046 = static_cast<float>(v1045);
                                v1047 = v1046;
                            }

                            v1048 = v1047;
                        }

                        v1049 = v1048;
                    }

                    const float v1050 = (v990 + 0xa00000p-20f);
                    const float v1051 = (v1050 * v1049);
                    const float v1052 = (v1051 * 0x800000p-21f);
                    const float v1053 = std::floor(v1052);
                    const double v1054 = static_cast<double>(v1053);
                    const std::int64_t v1055 = CodegenInteger::SaturatingFromFloat(v1054);
                    const std::int64_t v1056 = CodegenInteger::FloorMod(v1055, static_cast<std::int64_t>(4LL));
                    const float v1057 = (v1052 - v1053);
                    const size_t v1058 = static_cast<size_t>(v1056);
                    v1059 = v987;
                    v1060 = v990;
                    v1061 = v989;
                    v1062 = v1057;
                    v1063 = v1058;
                }
                else
                {
                    v1059 = v976;
                    v1060 = v977;
                    v1061 = v979;
                    v1062 = v980;
                    v1063 = v981;
                }

                const double v1064 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v1063]);
                const bool v1065 = (0x119799812dea11p-92 <= v1064);
                double v1067;
                if (v1065)
                {
                    const double v1066 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v1063]);
                    v1067 = v1066;
                }
                else
                {
                    v1067 = 0x119799812dea11p-92;
                }

                const bool v1068 = (v1063 < 3);
                size_t v1070;
                if (v1068)
                {
                    const size_t v1069 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                    v1070 = v1069;
                }
                else
                {
                    v1070 = 0;
                }

                const double v1071 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v1070]);
                const bool v1072 = (0x119799812dea11p-92 <= v1071);
                double v1077;
                if (v1072)
                {
                    const bool v1073 = (v1063 < 3);
                    size_t v1075;
                    if (v1073)
                    {
                        const size_t v1074 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                        v1075 = v1074;
                    }
                    else
                    {
                        v1075 = 0;
                    }

                    const double v1076 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v1075]);
                    v1077 = v1076;
                }
                else
                {
                    v1077 = 0x119799812dea11p-92;
                }

                const bool v1078 = (v1067 == v1077);
                const bool v1079 = (v1078 == true);
                float v1088;
                if (v1079)
                {
                    const float v1080 = static_cast<float>(v1067);
                    v1088 = v1080;
                }
                else
                {
                    const double v1081 = static_cast<double>(v1062);
                    const double v1082 = (v1077 / v1067);
                    const double v1083 = std::log(v1082);
                    const double v1084 = (v1081 * v1083);
                    const double v1085 = std::exp(v1084);
                    const double v1086 = (v1067 * v1085);
                    const float v1087 = static_cast<float>(v1086);
                    v1088 = v1087;
                }

                const float v1089 = (v1059 - v982);
                const float v1090 = (v1088 * v1089);
                const float v1091 = (v982 + v1090);
                const bool v1092 = (v983 < v988);
                float v1143;
                if (v1092)
                {
                    const double v1093 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1063]);
                    const bool v1094 = (0x119799812dea11p-92 <= v1093);
                    double v1096;
                    if (v1094)
                    {
                        const double v1095 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1063]);
                        v1096 = v1095;
                    }
                    else
                    {
                        v1096 = 0x119799812dea11p-92;
                    }

                    const bool v1097 = (v1063 < 3);
                    size_t v1099;
                    if (v1097)
                    {
                        const size_t v1098 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                        v1099 = v1098;
                    }
                    else
                    {
                        v1099 = 0;
                    }

                    const double v1100 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1099]);
                    const bool v1101 = (0x119799812dea11p-92 <= v1100);
                    double v1106;
                    if (v1101)
                    {
                        const bool v1102 = (v1063 < 3);
                        size_t v1104;
                        if (v1102)
                        {
                            const size_t v1103 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                            v1104 = v1103;
                        }
                        else
                        {
                            v1104 = 0;
                        }

                        const double v1105 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1104]);
                        v1106 = v1105;
                    }
                    else
                    {
                        v1106 = 0x119799812dea11p-92;
                    }

                    const bool v1107 = (v1096 == v1106);
                    const bool v1108 = (v1107 == true);
                    float v1117;
                    if (v1108)
                    {
                        const float v1109 = static_cast<float>(v1096);
                        v1117 = v1109;
                    }
                    else
                    {
                        const double v1110 = static_cast<double>(v1062);
                        const double v1111 = (v1106 / v1096);
                        const double v1112 = std::log(v1111);
                        const double v1113 = (v1110 * v1112);
                        const double v1114 = std::exp(v1113);
                        const double v1115 = (v1096 * v1114);
                        const float v1116 = static_cast<float>(v1115);
                        v1117 = v1116;
                    }

                    v1143 = v1117;
                }
                else
                {
                    const double v1118 = static_cast<double>(input.m_controls.m_tracking.m_decay[v1063]);
                    const bool v1119 = (0x119799812dea11p-92 <= v1118);
                    double v1121;
                    if (v1119)
                    {
                        const double v1120 = static_cast<double>(input.m_controls.m_tracking.m_decay[v1063]);
                        v1121 = v1120;
                    }
                    else
                    {
                        v1121 = 0x119799812dea11p-92;
                    }

                    const bool v1122 = (v1063 < 3);
                    size_t v1124;
                    if (v1122)
                    {
                        const size_t v1123 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                        v1124 = v1123;
                    }
                    else
                    {
                        v1124 = 0;
                    }

                    const double v1125 = static_cast<double>(input.m_controls.m_tracking.m_decay[v1124]);
                    const bool v1126 = (0x119799812dea11p-92 <= v1125);
                    double v1131;
                    if (v1126)
                    {
                        const bool v1127 = (v1063 < 3);
                        size_t v1129;
                        if (v1127)
                        {
                            const size_t v1128 = (static_cast<size_t>(v1063) + static_cast<size_t>(1));
                            v1129 = v1128;
                        }
                        else
                        {
                            v1129 = 0;
                        }

                        const double v1130 = static_cast<double>(input.m_controls.m_tracking.m_decay[v1129]);
                        v1131 = v1130;
                    }
                    else
                    {
                        v1131 = 0x119799812dea11p-92;
                    }

                    const bool v1132 = (v1121 == v1131);
                    const bool v1133 = (v1132 == true);
                    float v1142;
                    if (v1133)
                    {
                        const float v1134 = static_cast<float>(v1121);
                        v1142 = v1134;
                    }
                    else
                    {
                        const double v1135 = static_cast<double>(v1062);
                        const double v1136 = (v1131 / v1121);
                        const double v1137 = std::log(v1136);
                        const double v1138 = (v1135 * v1137);
                        const double v1139 = std::exp(v1138);
                        const double v1140 = (v1121 * v1139);
                        const float v1141 = static_cast<float>(v1140);
                        v1142 = v1141;
                    }

                    v1143 = v1142;
                }

                const float v1144 = (v988 - v983);
                const float v1145 = (v1143 * v1144);
                const float v1146 = (v983 + v1145);
                std::get<0>(state.m_atoms.m_entries[v975]) = v1059;
                std::get<1>(state.m_atoms.m_entries[v975]) = v1060;
                std::get<2>(state.m_atoms.m_entries[v975]) = v988;
                std::get<3>(state.m_atoms.m_entries[v975]) = v1061;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v975])) = v1062;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v975])) = v1063;
                std::get<5>(state.m_atoms.m_entries[v975]) = v1091;
                std::get<6>(state.m_atoms.m_entries[v975]) = v1146;
                std::get<7>(state.m_atoms.m_entries[v975]) = v984;
            }
            else
            {
                const float v1147 = std::get<2>(state.m_matcher.m_atoms[v975]);
                const float v1148 = (v977 + v1147);
                struct loop_v1149_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1149_Type loop_v1149;
                loop_v1149.m_fst = false;
                loop_v1149.m_snd = 0;
                for (std::size_t v1150 = 0; v1150 < v333; ++v1150)
                {
                    const bool v1151 = (loop_v1149.m_snd < 256);
                    bool v1181;
                    bool v1182;
                    size_t v1183;
                    if (v1151)
                    {
                        const float v1152 = std::get<0>(state.m_matcher.m_peaks[loop_v1149.m_snd]);
                        const float v1153 = std::get<1>(state.m_matcher.m_peaks[loop_v1149.m_snd]);
                        const bool v1154 = (v1148 < v1152);
                        bool v1178;
                        bool v1179;
                        size_t v1180;
                        if (v1154)
                        {
                            v1178 = true;
                            v1179 = false;
                            v1180 = loop_v1149.m_snd;
                        }
                        else
                        {
                            const float v1155 = (v1152 - v977);
                            const bool v1156 = (v1155 < 0.0f);
                            float v1158;
                            if (v1156)
                            {
                                const float v1157 = (-v1155);
                                v1158 = v1157;
                            }
                            else
                            {
                                v1158 = v1155;
                            }

                            const bool v1159 = (v1147 < v1158);
                            bool v1160;
                            if (v1159)
                            {
                                v1160 = true;
                            }
                            else
                            {
                                v1160 = false;
                            }

                            bool v1164;
                            if (v1160)
                            {
                                v1164 = true;
                            }
                            else
                            {
                                const float v1161 = (v1153 / v983);
                                const bool v1162 = (v1161 < 0x83126fp-33f);
                                bool v1163;
                                if (v1162)
                                {
                                    v1163 = true;
                                }
                                else
                                {
                                    v1163 = false;
                                }

                                v1164 = v1163;
                            }

                            const bool v1165 = (v1164 == true);
                            float v1172;
                            if (v1165)
                            {
                                const float v1166 = (-1.0f);
                                v1172 = v1166;
                            }
                            else
                            {
                                const bool v1167 = (v1147 <= 0.0f);
                                float v1171;
                                if (v1167)
                                {
                                    v1171 = v1153;
                                }
                                else
                                {
                                    const float v1168 = (v1158 / v1147);
                                    const float v1169 = (1.0f - v1168);
                                    const float v1170 = (v1153 * v1169);
                                    v1171 = v1170;
                                }

                                v1172 = v1171;
                            }

                            const bool v1173 = (v983 < v1172);
                            bool v1175;
                            bool v1176;
                            size_t v1177;
                            if (v1173)
                            {
                                v1175 = true;
                                v1176 = true;
                                v1177 = loop_v1149.m_snd;
                            }
                            else
                            {
                                const size_t v1174 = (static_cast<size_t>(loop_v1149.m_snd) + static_cast<size_t>(1));
                                v1175 = false;
                                v1176 = false;
                                v1177 = v1174;
                            }

                            v1178 = v1175;
                            v1179 = v1176;
                            v1180 = v1177;
                        }

                        v1181 = v1178;
                        v1182 = v1179;
                        v1183 = v1180;
                    }
                    else
                    {
                        v1181 = true;
                        v1182 = false;
                        v1183 = loop_v1149.m_snd;
                    }

                    loop_v1149.m_fst = v1182;
                    loop_v1149.m_snd = v1183;
                    if (v1181)
                    {
                        break;
                    }
                }

                const bool v1184 = (loop_v1149.m_fst == true);
                float v1241;
                float v1242;
                if (v1184)
                {
                    v1241 = v982;
                    v1242 = 0.0f;
                }
                else
                {
                    const double v1185 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v981]);
                    const bool v1186 = (0x119799812dea11p-92 <= v1185);
                    double v1188;
                    if (v1186)
                    {
                        const double v1187 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v981]);
                        v1188 = v1187;
                    }
                    else
                    {
                        v1188 = 0x119799812dea11p-92;
                    }

                    const bool v1189 = (v981 < 3);
                    size_t v1191;
                    if (v1189)
                    {
                        const size_t v1190 = (static_cast<size_t>(v981) + static_cast<size_t>(1));
                        v1191 = v1190;
                    }
                    else
                    {
                        v1191 = 0;
                    }

                    const double v1192 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v1191]);
                    const bool v1193 = (0x119799812dea11p-92 <= v1192);
                    double v1198;
                    if (v1193)
                    {
                        const bool v1194 = (v981 < 3);
                        size_t v1196;
                        if (v1194)
                        {
                            const size_t v1195 = (static_cast<size_t>(v981) + static_cast<size_t>(1));
                            v1196 = v1195;
                        }
                        else
                        {
                            v1196 = 0;
                        }

                        const double v1197 = static_cast<double>(input.m_controls.m_tracking.m_portamento[v1196]);
                        v1198 = v1197;
                    }
                    else
                    {
                        v1198 = 0x119799812dea11p-92;
                    }

                    const bool v1199 = (v1188 == v1198);
                    const bool v1200 = (v1199 == true);
                    float v1209;
                    if (v1200)
                    {
                        const float v1201 = static_cast<float>(v1188);
                        v1209 = v1201;
                    }
                    else
                    {
                        const double v1202 = static_cast<double>(v980);
                        const double v1203 = (v1198 / v1188);
                        const double v1204 = std::log(v1203);
                        const double v1205 = (v1202 * v1204);
                        const double v1206 = std::exp(v1205);
                        const double v1207 = (v1188 * v1206);
                        const float v1208 = static_cast<float>(v1207);
                        v1209 = v1208;
                    }

                    const float v1210 = (v976 - v982);
                    const float v1211 = (v1209 * v1210);
                    const float v1212 = (v982 + v1211);
                    const double v1213 = static_cast<double>(input.m_controls.m_tracking.m_decay[v981]);
                    const bool v1214 = (0x119799812dea11p-92 <= v1213);
                    double v1216;
                    if (v1214)
                    {
                        const double v1215 = static_cast<double>(input.m_controls.m_tracking.m_decay[v981]);
                        v1216 = v1215;
                    }
                    else
                    {
                        v1216 = 0x119799812dea11p-92;
                    }

                    const bool v1217 = (v981 < 3);
                    size_t v1219;
                    if (v1217)
                    {
                        const size_t v1218 = (static_cast<size_t>(v981) + static_cast<size_t>(1));
                        v1219 = v1218;
                    }
                    else
                    {
                        v1219 = 0;
                    }

                    const double v1220 = static_cast<double>(input.m_controls.m_tracking.m_decay[v1219]);
                    const bool v1221 = (0x119799812dea11p-92 <= v1220);
                    double v1226;
                    if (v1221)
                    {
                        const bool v1222 = (v981 < 3);
                        size_t v1224;
                        if (v1222)
                        {
                            const size_t v1223 = (static_cast<size_t>(v981) + static_cast<size_t>(1));
                            v1224 = v1223;
                        }
                        else
                        {
                            v1224 = 0;
                        }

                        const double v1225 = static_cast<double>(input.m_controls.m_tracking.m_decay[v1224]);
                        v1226 = v1225;
                    }
                    else
                    {
                        v1226 = 0x119799812dea11p-92;
                    }

                    const bool v1227 = (v1216 == v1226);
                    const bool v1228 = (v1227 == true);
                    float v1237;
                    if (v1228)
                    {
                        const float v1229 = static_cast<float>(v1216);
                        v1237 = v1229;
                    }
                    else
                    {
                        const double v1230 = static_cast<double>(v980);
                        const double v1231 = (v1226 / v1216);
                        const double v1232 = std::log(v1231);
                        const double v1233 = (v1230 * v1232);
                        const double v1234 = std::exp(v1233);
                        const double v1235 = (v1216 * v1234);
                        const float v1236 = static_cast<float>(v1235);
                        v1237 = v1236;
                    }

                    const float v1238 = (0.0f - v983);
                    const float v1239 = (v1237 * v1238);
                    const float v1240 = (v983 + v1239);
                    v1241 = v1212;
                    v1242 = v1240;
                }

                const float v1243 = 0.0f;
                std::get<0>(state.m_atoms.m_entries[v975]) = v976;
                std::get<1>(state.m_atoms.m_entries[v975]) = v977;
                std::get<2>(state.m_atoms.m_entries[v975]) = v1243;
                std::get<3>(state.m_atoms.m_entries[v975]) = v979;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v975])) = v980;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v975])) = v981;
                std::get<5>(state.m_atoms.m_entries[v975]) = v1241;
                std::get<6>(state.m_atoms.m_entries[v975]) = v1242;
                std::get<7>(state.m_atoms.m_entries[v975]) = v984;
            }

        }

        [[maybe_unused]] size_t loop_v1244;
        loop_v1244 = v334;
        for (std::size_t v1245 = 0; v1245 < v333; ++v1245)
        {
            const float v1246 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1245]);
            const float v1247 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1245]);
            const float v1248 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1245]);
            const bool v1249 = state.m_claimed[v1245];
            const bool v1250 = !v1249;
            bool v1253;
            if (v1250)
            {
                const bool v1251 = (0xa7c5acp-40f <= v1247);
                bool v1252;
                if (v1251)
                {
                    v1252 = true;
                }
                else
                {
                    v1252 = false;
                }

                v1253 = v1252;
            }
            else
            {
                v1253 = false;
            }

            const bool v1254 = (v1253 == true);
            size_t v1385;
            if (v1254)
            {
                const bool v1255 = (loop_v1244 < 512);
                size_t v1384;
                if (v1255)
                {
                    const float v1256 = std::get<0>(state.m_matcher.m_peaks[v1245]);
                    const float v1257 = (v1256 + 0xa00000p-20f);
                    const bool v1258 = (v1257 <= 0.0f);
                    float v1313;
                    if (v1258)
                    {
                        const double v1259 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[0]);
                        const bool v1260 = (0x119799812dea11p-92 <= v1259);
                        double v1262;
                        if (v1260)
                        {
                            const double v1261 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[0]);
                            v1262 = v1261;
                        }
                        else
                        {
                            v1262 = 0x119799812dea11p-92;
                        }

                        const float v1263 = static_cast<float>(v1262);
                        v1313 = v1263;
                    }
                    else
                    {
                        const float v1264 = (v1256 + 0xa00000p-20f);
                        const bool v1265 = (0xc00000p-21f < v1264);
                        float v1312;
                        if (v1265)
                        {
                            const double v1266 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[3]);
                            const bool v1267 = (0x119799812dea11p-92 <= v1266);
                            double v1269;
                            if (v1267)
                            {
                                const double v1268 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[3]);
                                v1269 = v1268;
                            }
                            else
                            {
                                v1269 = 0x119799812dea11p-92;
                            }

                            const float v1270 = static_cast<float>(v1269);
                            v1312 = v1270;
                        }
                        else
                        {
                            const float v1271 = (v1256 + 0xa00000p-20f);
                            const bool v1272 = (v1271 <= 0x800000p-22f);
                            float v1285;
                            size_t v1286;
                            if (v1272)
                            {
                                const float v1273 = (v1256 + 0xa00000p-20f);
                                const float v1274 = (v1273 / 0x800000p-22f);
                                v1285 = v1274;
                                v1286 = 0;
                            }
                            else
                            {
                                const float v1275 = (v1256 + 0xa00000p-20f);
                                const bool v1276 = (v1275 <= 0x800000p-21f);
                                float v1283;
                                size_t v1284;
                                if (v1276)
                                {
                                    const float v1277 = (v1256 + 0xa00000p-20f);
                                    const float v1278 = (v1277 - 0x800000p-22f);
                                    const float v1279 = (v1278 / 0x800000p-22f);
                                    v1283 = v1279;
                                    v1284 = 1;
                                }
                                else
                                {
                                    const float v1280 = (v1256 + 0xa00000p-20f);
                                    const float v1281 = (v1280 - 0x800000p-21f);
                                    const float v1282 = (v1281 / 0x800000p-22f);
                                    v1283 = v1282;
                                    v1284 = 2;
                                }

                                v1285 = v1283;
                                v1286 = v1284;
                            }

                            const double v1287 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1286]);
                            const bool v1288 = (0x119799812dea11p-92 <= v1287);
                            double v1290;
                            if (v1288)
                            {
                                const double v1289 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1286]);
                                v1290 = v1289;
                            }
                            else
                            {
                                v1290 = 0x119799812dea11p-92;
                            }

                            const bool v1291 = (v1286 < 3);
                            size_t v1293;
                            if (v1291)
                            {
                                const size_t v1292 = (static_cast<size_t>(v1286) + static_cast<size_t>(1));
                                v1293 = v1292;
                            }
                            else
                            {
                                v1293 = 0;
                            }

                            const double v1294 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1293]);
                            const bool v1295 = (0x119799812dea11p-92 <= v1294);
                            double v1300;
                            if (v1295)
                            {
                                const bool v1296 = (v1286 < 3);
                                size_t v1298;
                                if (v1296)
                                {
                                    const size_t v1297 = (static_cast<size_t>(v1286) + static_cast<size_t>(1));
                                    v1298 = v1297;
                                }
                                else
                                {
                                    v1298 = 0;
                                }

                                const double v1299 = static_cast<double>(input.m_controls.m_tracking.m_linearFrequency[v1298]);
                                v1300 = v1299;
                            }
                            else
                            {
                                v1300 = 0x119799812dea11p-92;
                            }

                            const bool v1301 = (v1290 == v1300);
                            const bool v1302 = (v1301 == true);
                            float v1311;
                            if (v1302)
                            {
                                const float v1303 = static_cast<float>(v1290);
                                v1311 = v1303;
                            }
                            else
                            {
                                const double v1304 = static_cast<double>(v1285);
                                const double v1305 = (v1300 / v1290);
                                const double v1306 = std::log(v1305);
                                const double v1307 = (v1304 * v1306);
                                const double v1308 = std::exp(v1307);
                                const double v1309 = (v1290 * v1308);
                                const float v1310 = static_cast<float>(v1309);
                                v1311 = v1310;
                            }

                            v1312 = v1311;
                        }

                        v1313 = v1312;
                    }

                    const float v1314 = (v1256 + 0xa00000p-20f);
                    const float v1315 = (v1314 * v1313);
                    const float v1316 = (v1315 * 0x800000p-21f);
                    const float v1317 = std::floor(v1316);
                    const double v1318 = static_cast<double>(v1317);
                    const std::int64_t v1319 = CodegenInteger::SaturatingFromFloat(v1318);
                    const std::int64_t v1320 = CodegenInteger::FloorMod(v1319, static_cast<std::int64_t>(4LL));
                    const float v1321 = (v1316 - v1317);
                    const size_t v1322 = static_cast<size_t>(v1320);
                    const double v1323 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1322]);
                    const bool v1324 = (0x119799812dea11p-92 <= v1323);
                    double v1326;
                    if (v1324)
                    {
                        const double v1325 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1322]);
                        v1326 = v1325;
                    }
                    else
                    {
                        v1326 = 0x119799812dea11p-92;
                    }

                    const bool v1327 = (v1322 < 3);
                    size_t v1329;
                    if (v1327)
                    {
                        const size_t v1328 = (static_cast<size_t>(v1322) + static_cast<size_t>(1));
                        v1329 = v1328;
                    }
                    else
                    {
                        v1329 = 0;
                    }

                    const double v1330 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1329]);
                    const bool v1331 = (0x119799812dea11p-92 <= v1330);
                    double v1336;
                    if (v1331)
                    {
                        const bool v1332 = (v1322 < 3);
                        size_t v1334;
                        if (v1332)
                        {
                            const size_t v1333 = (static_cast<size_t>(v1322) + static_cast<size_t>(1));
                            v1334 = v1333;
                        }
                        else
                        {
                            v1334 = 0;
                        }

                        const double v1335 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1334]);
                        v1336 = v1335;
                    }
                    else
                    {
                        v1336 = 0x119799812dea11p-92;
                    }

                    const bool v1337 = (v1326 == v1336);
                    const bool v1338 = (v1337 == true);
                    float v1347;
                    if (v1338)
                    {
                        const float v1339 = static_cast<float>(v1326);
                        v1347 = v1339;
                    }
                    else
                    {
                        const double v1340 = static_cast<double>(v1321);
                        const double v1341 = (v1336 / v1326);
                        const double v1342 = std::log(v1341);
                        const double v1343 = (v1340 * v1342);
                        const double v1344 = std::exp(v1343);
                        const double v1345 = (v1326 * v1344);
                        const float v1346 = static_cast<float>(v1345);
                        v1347 = v1346;
                    }

                    const float v1348 = (v1247 - 0.0f);
                    const float v1349 = (v1347 * v1348);
                    const float v1350 = (0.0f + v1349);
                    const bool v1351 = (0xa7c5acp-40f <= v1350);
                    float v1380;
                    if (v1351)
                    {
                        const double v1352 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1322]);
                        const bool v1353 = (0x119799812dea11p-92 <= v1352);
                        double v1355;
                        if (v1353)
                        {
                            const double v1354 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1322]);
                            v1355 = v1354;
                        }
                        else
                        {
                            v1355 = 0x119799812dea11p-92;
                        }

                        const bool v1356 = (v1322 < 3);
                        size_t v1358;
                        if (v1356)
                        {
                            const size_t v1357 = (static_cast<size_t>(v1322) + static_cast<size_t>(1));
                            v1358 = v1357;
                        }
                        else
                        {
                            v1358 = 0;
                        }

                        const double v1359 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1358]);
                        const bool v1360 = (0x119799812dea11p-92 <= v1359);
                        double v1365;
                        if (v1360)
                        {
                            const bool v1361 = (v1322 < 3);
                            size_t v1363;
                            if (v1361)
                            {
                                const size_t v1362 = (static_cast<size_t>(v1322) + static_cast<size_t>(1));
                                v1363 = v1362;
                            }
                            else
                            {
                                v1363 = 0;
                            }

                            const double v1364 = static_cast<double>(input.m_controls.m_tracking.m_attack[v1363]);
                            v1365 = v1364;
                        }
                        else
                        {
                            v1365 = 0x119799812dea11p-92;
                        }

                        const bool v1366 = (v1355 == v1365);
                        const bool v1367 = (v1366 == true);
                        float v1376;
                        if (v1367)
                        {
                            const float v1368 = static_cast<float>(v1355);
                            v1376 = v1368;
                        }
                        else
                        {
                            const double v1369 = static_cast<double>(v1321);
                            const double v1370 = (v1365 / v1355);
                            const double v1371 = std::log(v1370);
                            const double v1372 = (v1369 * v1371);
                            const double v1373 = std::exp(v1372);
                            const double v1374 = (v1355 * v1373);
                            const float v1375 = static_cast<float>(v1374);
                            v1376 = v1375;
                        }

                        const float v1377 = (v1247 - 0.0f);
                        const float v1378 = (v1376 * v1377);
                        const float v1379 = (0.0f + v1378);
                        v1380 = v1379;
                    }
                    else
                    {
                        v1380 = 0xa7c5acp-40f;
                    }

                    const size_t v1381 = loop_v1244;
                    const double v1382 = 0.0;
                    std::get<0>(state.m_atoms.m_entries[v1381]) = v1246;
                    std::get<1>(state.m_atoms.m_entries[v1381]) = v1256;
                    std::get<2>(state.m_atoms.m_entries[v1381]) = v1247;
                    std::get<3>(state.m_atoms.m_entries[v1381]) = v1248;
                    std::get<0>(std::get<4>(state.m_atoms.m_entries[v1381])) = v1321;
                    std::get<1>(std::get<4>(state.m_atoms.m_entries[v1381])) = v1322;
                    std::get<5>(state.m_atoms.m_entries[v1381]) = v1246;
                    std::get<6>(state.m_atoms.m_entries[v1381]) = v1380;
                    std::get<7>(state.m_atoms.m_entries[v1381]) = v1382;
                    const size_t v1383 = (static_cast<size_t>(loop_v1244) + static_cast<size_t>(1));
                    v1384 = v1383;
                }
                else
                {
                    v1384 = loop_v1244;
                }

                v1385 = v1384;
            }
            else
            {
                v1385 = loop_v1244;
            }

            loop_v1244 = v1385;
        }

        const size_t v1386 = (static_cast<size_t>(loop_v1244) / static_cast<size_t>(2));
        struct loop_v1387_Type
        {
        };

        [[maybe_unused]] loop_v1387_Type loop_v1387;
        for (std::size_t v1388 = 0; v1388 < v1386; ++v1388)
        {
            const size_t v1389 = (static_cast<size_t>(v1388) + static_cast<size_t>(1));
            const size_t v1390 = (static_cast<size_t>(v1386) - static_cast<size_t>(v1389));
            [[maybe_unused]] size_t loop_v1391;
            loop_v1391 = v1390;
            for (std::size_t v1392 = 0; v1392 < 12; ++v1392)
            {
                const size_t v1393 = (static_cast<size_t>(loop_v1391) * static_cast<size_t>(2));
                const size_t v1394 = (static_cast<size_t>(v1393) + static_cast<size_t>(1));
                const bool v1395 = (v1394 < loop_v1244);
                bool v1540;
                size_t v1541;
                if (v1395)
                {
                    const size_t v1396 = (static_cast<size_t>(v1394) + static_cast<size_t>(1));
                    const bool v1397 = (v1396 < loop_v1244);
                    bool v1538;
                    size_t v1539;
                    if (v1397)
                    {
                        const float v1406 = std::get<6>(state.m_atoms.m_entries[v1394]);
                        const float v1416 = std::get<6>(state.m_atoms.m_entries[v1396]);
                        const double v1418 = static_cast<double>(v1406);
                        const bool v1419 = std::isfinite(v1418);
                        const bool v1420 = (v1419 == true);
                        bool v1427;
                        if (v1420)
                        {
                            const double v1421 = static_cast<double>(v1416);
                            const bool v1422 = std::isfinite(v1421);
                            const bool v1423 = !v1422;
                            bool v1426;
                            if (v1423)
                            {
                                v1426 = true;
                            }
                            else
                            {
                                const bool v1424 = (v1416 < v1406);
                                bool v1425;
                                if (v1424)
                                {
                                    v1425 = true;
                                }
                                else
                                {
                                    v1425 = false;
                                }

                                v1426 = v1425;
                            }

                            v1427 = v1426;
                        }
                        else
                        {
                            v1427 = false;
                        }

                        const bool v1428 = (v1427 == true);
                        size_t v1429;
                        if (v1428)
                        {
                            v1429 = v1396;
                        }
                        else
                        {
                            v1429 = v1394;
                        }

                        const float v1438 = std::get<6>(state.m_atoms.m_entries[loop_v1391]);
                        const float v1448 = std::get<6>(state.m_atoms.m_entries[v1429]);
                        const double v1450 = static_cast<double>(v1438);
                        const bool v1451 = std::isfinite(v1450);
                        const bool v1452 = (v1451 == true);
                        bool v1459;
                        if (v1452)
                        {
                            const double v1453 = static_cast<double>(v1448);
                            const bool v1454 = std::isfinite(v1453);
                            const bool v1455 = !v1454;
                            bool v1458;
                            if (v1455)
                            {
                                v1458 = true;
                            }
                            else
                            {
                                const bool v1456 = (v1448 < v1438);
                                bool v1457;
                                if (v1456)
                                {
                                    v1457 = true;
                                }
                                else
                                {
                                    v1457 = false;
                                }

                                v1458 = v1457;
                            }

                            v1459 = v1458;
                        }
                        else
                        {
                            v1459 = false;
                        }

                        const bool v1460 = (v1459 == true);
                        bool v1482;
                        size_t v1483;
                        if (v1460)
                        {
                            const float v1462 = std::get<0>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1463 = std::get<1>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1464 = std::get<2>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1465 = std::get<3>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1466 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1391]));
                            const size_t v1467 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1391]));
                            const float v1468 = std::get<5>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1469 = std::get<6>(state.m_atoms.m_entries[loop_v1391]);
                            const double v1470 = std::get<7>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1472 = std::get<0>(state.m_atoms.m_entries[v1429]);
                            const float v1473 = std::get<1>(state.m_atoms.m_entries[v1429]);
                            const float v1474 = std::get<2>(state.m_atoms.m_entries[v1429]);
                            const float v1475 = std::get<3>(state.m_atoms.m_entries[v1429]);
                            const float v1476 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1429]));
                            const size_t v1477 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1429]));
                            const float v1478 = std::get<5>(state.m_atoms.m_entries[v1429]);
                            const float v1479 = std::get<6>(state.m_atoms.m_entries[v1429]);
                            const double v1480 = std::get<7>(state.m_atoms.m_entries[v1429]);
                            const size_t v1481 = loop_v1391;
                            std::get<0>(state.m_atoms.m_entries[v1481]) = v1472;
                            std::get<1>(state.m_atoms.m_entries[v1481]) = v1473;
                            std::get<2>(state.m_atoms.m_entries[v1481]) = v1474;
                            std::get<3>(state.m_atoms.m_entries[v1481]) = v1475;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1481])) = v1476;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1481])) = v1477;
                            std::get<5>(state.m_atoms.m_entries[v1481]) = v1478;
                            std::get<6>(state.m_atoms.m_entries[v1481]) = v1479;
                            std::get<7>(state.m_atoms.m_entries[v1481]) = v1480;
                            std::get<0>(state.m_atoms.m_entries[v1429]) = v1462;
                            std::get<1>(state.m_atoms.m_entries[v1429]) = v1463;
                            std::get<2>(state.m_atoms.m_entries[v1429]) = v1464;
                            std::get<3>(state.m_atoms.m_entries[v1429]) = v1465;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1429])) = v1466;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1429])) = v1467;
                            std::get<5>(state.m_atoms.m_entries[v1429]) = v1468;
                            std::get<6>(state.m_atoms.m_entries[v1429]) = v1469;
                            std::get<7>(state.m_atoms.m_entries[v1429]) = v1470;
                            v1482 = false;
                            v1483 = v1429;
                        }
                        else
                        {
                            v1482 = true;
                            v1483 = loop_v1391;
                        }

                        v1538 = v1482;
                        v1539 = v1483;
                    }
                    else
                    {
                        const float v1492 = std::get<6>(state.m_atoms.m_entries[loop_v1391]);
                        const float v1502 = std::get<6>(state.m_atoms.m_entries[v1394]);
                        const double v1504 = static_cast<double>(v1492);
                        const bool v1505 = std::isfinite(v1504);
                        const bool v1506 = (v1505 == true);
                        bool v1513;
                        if (v1506)
                        {
                            const double v1507 = static_cast<double>(v1502);
                            const bool v1508 = std::isfinite(v1507);
                            const bool v1509 = !v1508;
                            bool v1512;
                            if (v1509)
                            {
                                v1512 = true;
                            }
                            else
                            {
                                const bool v1510 = (v1502 < v1492);
                                bool v1511;
                                if (v1510)
                                {
                                    v1511 = true;
                                }
                                else
                                {
                                    v1511 = false;
                                }

                                v1512 = v1511;
                            }

                            v1513 = v1512;
                        }
                        else
                        {
                            v1513 = false;
                        }

                        const bool v1514 = (v1513 == true);
                        bool v1536;
                        size_t v1537;
                        if (v1514)
                        {
                            const float v1516 = std::get<0>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1517 = std::get<1>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1518 = std::get<2>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1519 = std::get<3>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1520 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1391]));
                            const size_t v1521 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1391]));
                            const float v1522 = std::get<5>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1523 = std::get<6>(state.m_atoms.m_entries[loop_v1391]);
                            const double v1524 = std::get<7>(state.m_atoms.m_entries[loop_v1391]);
                            const float v1526 = std::get<0>(state.m_atoms.m_entries[v1394]);
                            const float v1527 = std::get<1>(state.m_atoms.m_entries[v1394]);
                            const float v1528 = std::get<2>(state.m_atoms.m_entries[v1394]);
                            const float v1529 = std::get<3>(state.m_atoms.m_entries[v1394]);
                            const float v1530 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1394]));
                            const size_t v1531 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1394]));
                            const float v1532 = std::get<5>(state.m_atoms.m_entries[v1394]);
                            const float v1533 = std::get<6>(state.m_atoms.m_entries[v1394]);
                            const double v1534 = std::get<7>(state.m_atoms.m_entries[v1394]);
                            const size_t v1535 = loop_v1391;
                            std::get<0>(state.m_atoms.m_entries[v1535]) = v1526;
                            std::get<1>(state.m_atoms.m_entries[v1535]) = v1527;
                            std::get<2>(state.m_atoms.m_entries[v1535]) = v1528;
                            std::get<3>(state.m_atoms.m_entries[v1535]) = v1529;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1535])) = v1530;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1535])) = v1531;
                            std::get<5>(state.m_atoms.m_entries[v1535]) = v1532;
                            std::get<6>(state.m_atoms.m_entries[v1535]) = v1533;
                            std::get<7>(state.m_atoms.m_entries[v1535]) = v1534;
                            std::get<0>(state.m_atoms.m_entries[v1394]) = v1516;
                            std::get<1>(state.m_atoms.m_entries[v1394]) = v1517;
                            std::get<2>(state.m_atoms.m_entries[v1394]) = v1518;
                            std::get<3>(state.m_atoms.m_entries[v1394]) = v1519;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1394])) = v1520;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1394])) = v1521;
                            std::get<5>(state.m_atoms.m_entries[v1394]) = v1522;
                            std::get<6>(state.m_atoms.m_entries[v1394]) = v1523;
                            std::get<7>(state.m_atoms.m_entries[v1394]) = v1524;
                            v1536 = false;
                            v1537 = v1394;
                        }
                        else
                        {
                            v1536 = true;
                            v1537 = loop_v1391;
                        }

                        v1538 = v1536;
                        v1539 = v1537;
                    }

                    v1540 = v1538;
                    v1541 = v1539;
                }
                else
                {
                    v1540 = true;
                    v1541 = loop_v1391;
                }

                loop_v1391 = v1541;
                if (v1540)
                {
                    break;
                }
            }

        }

        const size_t v1542 = loop_v1244;
        struct loop_v1543_Type
        {
        };

        [[maybe_unused]] loop_v1543_Type loop_v1543;
        for (std::size_t v1544 = 0; v1544 < v1542; ++v1544)
        {
            const size_t v1545 = (static_cast<size_t>(v1544) + static_cast<size_t>(1));
            const size_t v1546 = (static_cast<size_t>(loop_v1244) - static_cast<size_t>(v1545));
            const bool v1547 = (0 < v1546);
            if (v1547)
            {
                const float v1549 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v1550 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v1551 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v1552 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v1553 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v1554 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v1555 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v1556 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v1557 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v1559 = std::get<0>(state.m_atoms.m_entries[v1546]);
                const float v1560 = std::get<1>(state.m_atoms.m_entries[v1546]);
                const float v1561 = std::get<2>(state.m_atoms.m_entries[v1546]);
                const float v1562 = std::get<3>(state.m_atoms.m_entries[v1546]);
                const float v1563 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1546]));
                const size_t v1564 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1546]));
                const float v1565 = std::get<5>(state.m_atoms.m_entries[v1546]);
                const float v1566 = std::get<6>(state.m_atoms.m_entries[v1546]);
                const double v1567 = std::get<7>(state.m_atoms.m_entries[v1546]);
                const size_t v1568 = 0;
                std::get<0>(state.m_atoms.m_entries[v1568]) = v1559;
                std::get<1>(state.m_atoms.m_entries[v1568]) = v1560;
                std::get<2>(state.m_atoms.m_entries[v1568]) = v1561;
                std::get<3>(state.m_atoms.m_entries[v1568]) = v1562;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1568])) = v1563;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1568])) = v1564;
                std::get<5>(state.m_atoms.m_entries[v1568]) = v1565;
                std::get<6>(state.m_atoms.m_entries[v1568]) = v1566;
                std::get<7>(state.m_atoms.m_entries[v1568]) = v1567;
                std::get<0>(state.m_atoms.m_entries[v1546]) = v1549;
                std::get<1>(state.m_atoms.m_entries[v1546]) = v1550;
                std::get<2>(state.m_atoms.m_entries[v1546]) = v1551;
                std::get<3>(state.m_atoms.m_entries[v1546]) = v1552;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1546])) = v1553;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1546])) = v1554;
                std::get<5>(state.m_atoms.m_entries[v1546]) = v1555;
                std::get<6>(state.m_atoms.m_entries[v1546]) = v1556;
                std::get<7>(state.m_atoms.m_entries[v1546]) = v1557;
                [[maybe_unused]] size_t loop_v1569;
                loop_v1569 = 0;
                for (std::size_t v1570 = 0; v1570 < 12; ++v1570)
                {
                    const size_t v1571 = (static_cast<size_t>(loop_v1569) * static_cast<size_t>(2));
                    const size_t v1572 = (static_cast<size_t>(v1571) + static_cast<size_t>(1));
                    const bool v1573 = (v1572 < v1546);
                    bool v1718;
                    size_t v1719;
                    if (v1573)
                    {
                        const size_t v1574 = (static_cast<size_t>(v1572) + static_cast<size_t>(1));
                        const bool v1575 = (v1574 < v1546);
                        bool v1716;
                        size_t v1717;
                        if (v1575)
                        {
                            const float v1584 = std::get<6>(state.m_atoms.m_entries[v1572]);
                            const float v1594 = std::get<6>(state.m_atoms.m_entries[v1574]);
                            const double v1596 = static_cast<double>(v1584);
                            const bool v1597 = std::isfinite(v1596);
                            const bool v1598 = (v1597 == true);
                            bool v1605;
                            if (v1598)
                            {
                                const double v1599 = static_cast<double>(v1594);
                                const bool v1600 = std::isfinite(v1599);
                                const bool v1601 = !v1600;
                                bool v1604;
                                if (v1601)
                                {
                                    v1604 = true;
                                }
                                else
                                {
                                    const bool v1602 = (v1594 < v1584);
                                    bool v1603;
                                    if (v1602)
                                    {
                                        v1603 = true;
                                    }
                                    else
                                    {
                                        v1603 = false;
                                    }

                                    v1604 = v1603;
                                }

                                v1605 = v1604;
                            }
                            else
                            {
                                v1605 = false;
                            }

                            const bool v1606 = (v1605 == true);
                            size_t v1607;
                            if (v1606)
                            {
                                v1607 = v1574;
                            }
                            else
                            {
                                v1607 = v1572;
                            }

                            const float v1616 = std::get<6>(state.m_atoms.m_entries[loop_v1569]);
                            const float v1626 = std::get<6>(state.m_atoms.m_entries[v1607]);
                            const double v1628 = static_cast<double>(v1616);
                            const bool v1629 = std::isfinite(v1628);
                            const bool v1630 = (v1629 == true);
                            bool v1637;
                            if (v1630)
                            {
                                const double v1631 = static_cast<double>(v1626);
                                const bool v1632 = std::isfinite(v1631);
                                const bool v1633 = !v1632;
                                bool v1636;
                                if (v1633)
                                {
                                    v1636 = true;
                                }
                                else
                                {
                                    const bool v1634 = (v1626 < v1616);
                                    bool v1635;
                                    if (v1634)
                                    {
                                        v1635 = true;
                                    }
                                    else
                                    {
                                        v1635 = false;
                                    }

                                    v1636 = v1635;
                                }

                                v1637 = v1636;
                            }
                            else
                            {
                                v1637 = false;
                            }

                            const bool v1638 = (v1637 == true);
                            bool v1660;
                            size_t v1661;
                            if (v1638)
                            {
                                const float v1640 = std::get<0>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1641 = std::get<1>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1642 = std::get<2>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1643 = std::get<3>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1644 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1569]));
                                const size_t v1645 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1569]));
                                const float v1646 = std::get<5>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1647 = std::get<6>(state.m_atoms.m_entries[loop_v1569]);
                                const double v1648 = std::get<7>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1650 = std::get<0>(state.m_atoms.m_entries[v1607]);
                                const float v1651 = std::get<1>(state.m_atoms.m_entries[v1607]);
                                const float v1652 = std::get<2>(state.m_atoms.m_entries[v1607]);
                                const float v1653 = std::get<3>(state.m_atoms.m_entries[v1607]);
                                const float v1654 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1607]));
                                const size_t v1655 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1607]));
                                const float v1656 = std::get<5>(state.m_atoms.m_entries[v1607]);
                                const float v1657 = std::get<6>(state.m_atoms.m_entries[v1607]);
                                const double v1658 = std::get<7>(state.m_atoms.m_entries[v1607]);
                                const size_t v1659 = loop_v1569;
                                std::get<0>(state.m_atoms.m_entries[v1659]) = v1650;
                                std::get<1>(state.m_atoms.m_entries[v1659]) = v1651;
                                std::get<2>(state.m_atoms.m_entries[v1659]) = v1652;
                                std::get<3>(state.m_atoms.m_entries[v1659]) = v1653;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1659])) = v1654;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1659])) = v1655;
                                std::get<5>(state.m_atoms.m_entries[v1659]) = v1656;
                                std::get<6>(state.m_atoms.m_entries[v1659]) = v1657;
                                std::get<7>(state.m_atoms.m_entries[v1659]) = v1658;
                                std::get<0>(state.m_atoms.m_entries[v1607]) = v1640;
                                std::get<1>(state.m_atoms.m_entries[v1607]) = v1641;
                                std::get<2>(state.m_atoms.m_entries[v1607]) = v1642;
                                std::get<3>(state.m_atoms.m_entries[v1607]) = v1643;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1607])) = v1644;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1607])) = v1645;
                                std::get<5>(state.m_atoms.m_entries[v1607]) = v1646;
                                std::get<6>(state.m_atoms.m_entries[v1607]) = v1647;
                                std::get<7>(state.m_atoms.m_entries[v1607]) = v1648;
                                v1660 = false;
                                v1661 = v1607;
                            }
                            else
                            {
                                v1660 = true;
                                v1661 = loop_v1569;
                            }

                            v1716 = v1660;
                            v1717 = v1661;
                        }
                        else
                        {
                            const float v1670 = std::get<6>(state.m_atoms.m_entries[loop_v1569]);
                            const float v1680 = std::get<6>(state.m_atoms.m_entries[v1572]);
                            const double v1682 = static_cast<double>(v1670);
                            const bool v1683 = std::isfinite(v1682);
                            const bool v1684 = (v1683 == true);
                            bool v1691;
                            if (v1684)
                            {
                                const double v1685 = static_cast<double>(v1680);
                                const bool v1686 = std::isfinite(v1685);
                                const bool v1687 = !v1686;
                                bool v1690;
                                if (v1687)
                                {
                                    v1690 = true;
                                }
                                else
                                {
                                    const bool v1688 = (v1680 < v1670);
                                    bool v1689;
                                    if (v1688)
                                    {
                                        v1689 = true;
                                    }
                                    else
                                    {
                                        v1689 = false;
                                    }

                                    v1690 = v1689;
                                }

                                v1691 = v1690;
                            }
                            else
                            {
                                v1691 = false;
                            }

                            const bool v1692 = (v1691 == true);
                            bool v1714;
                            size_t v1715;
                            if (v1692)
                            {
                                const float v1694 = std::get<0>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1695 = std::get<1>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1696 = std::get<2>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1697 = std::get<3>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1698 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1569]));
                                const size_t v1699 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1569]));
                                const float v1700 = std::get<5>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1701 = std::get<6>(state.m_atoms.m_entries[loop_v1569]);
                                const double v1702 = std::get<7>(state.m_atoms.m_entries[loop_v1569]);
                                const float v1704 = std::get<0>(state.m_atoms.m_entries[v1572]);
                                const float v1705 = std::get<1>(state.m_atoms.m_entries[v1572]);
                                const float v1706 = std::get<2>(state.m_atoms.m_entries[v1572]);
                                const float v1707 = std::get<3>(state.m_atoms.m_entries[v1572]);
                                const float v1708 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1572]));
                                const size_t v1709 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1572]));
                                const float v1710 = std::get<5>(state.m_atoms.m_entries[v1572]);
                                const float v1711 = std::get<6>(state.m_atoms.m_entries[v1572]);
                                const double v1712 = std::get<7>(state.m_atoms.m_entries[v1572]);
                                const size_t v1713 = loop_v1569;
                                std::get<0>(state.m_atoms.m_entries[v1713]) = v1704;
                                std::get<1>(state.m_atoms.m_entries[v1713]) = v1705;
                                std::get<2>(state.m_atoms.m_entries[v1713]) = v1706;
                                std::get<3>(state.m_atoms.m_entries[v1713]) = v1707;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1713])) = v1708;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1713])) = v1709;
                                std::get<5>(state.m_atoms.m_entries[v1713]) = v1710;
                                std::get<6>(state.m_atoms.m_entries[v1713]) = v1711;
                                std::get<7>(state.m_atoms.m_entries[v1713]) = v1712;
                                std::get<0>(state.m_atoms.m_entries[v1572]) = v1694;
                                std::get<1>(state.m_atoms.m_entries[v1572]) = v1695;
                                std::get<2>(state.m_atoms.m_entries[v1572]) = v1696;
                                std::get<3>(state.m_atoms.m_entries[v1572]) = v1697;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1572])) = v1698;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1572])) = v1699;
                                std::get<5>(state.m_atoms.m_entries[v1572]) = v1700;
                                std::get<6>(state.m_atoms.m_entries[v1572]) = v1701;
                                std::get<7>(state.m_atoms.m_entries[v1572]) = v1702;
                                v1714 = false;
                                v1715 = v1572;
                            }
                            else
                            {
                                v1714 = true;
                                v1715 = loop_v1569;
                            }

                            v1716 = v1714;
                            v1717 = v1715;
                        }

                        v1718 = v1716;
                        v1719 = v1717;
                    }
                    else
                    {
                        v1718 = true;
                        v1719 = loop_v1569;
                    }

                    loop_v1569 = v1719;
                    if (v1718)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1720 = (loop_v1244 < input.m_controls.m_tracking.m_budget);
        size_t v1721;
        if (v1720)
        {
            v1721 = loop_v1244;
        }
        else
        {
            v1721 = input.m_controls.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1722;
        loop_v1722 = 0;
        for (std::size_t v1723 = 0; v1723 < v1721; ++v1723)
        {
            const bool v1724 = (loop_v1722 < 256);
            bool v1743;
            size_t v1744;
            if (v1724)
            {
                const float v1732 = std::get<6>(state.m_atoms.m_entries[loop_v1722]);
                const double v1734 = static_cast<double>(v1732);
                const bool v1735 = std::isfinite(v1734);
                bool v1738;
                if (v1735)
                {
                    const bool v1736 = (0xa7c5acp-40f <= v1732);
                    bool v1737;
                    if (v1736)
                    {
                        v1737 = true;
                    }
                    else
                    {
                        v1737 = false;
                    }

                    v1738 = v1737;
                }
                else
                {
                    v1738 = false;
                }

                const bool v1739 = (v1738 == true);
                bool v1741;
                size_t v1742;
                if (v1739)
                {
                    const size_t v1740 = (static_cast<size_t>(loop_v1722) + static_cast<size_t>(1));
                    v1741 = false;
                    v1742 = v1740;
                }
                else
                {
                    v1741 = true;
                    v1742 = loop_v1722;
                }

                v1743 = v1741;
                v1744 = v1742;
            }
            else
            {
                v1743 = true;
                v1744 = loop_v1722;
            }

            loop_v1722 = v1744;
            if (v1743)
            {
                break;
            }
        }

        const size_t v1745 = loop_v1722;
        state.m_count = v1745;
    }

};
