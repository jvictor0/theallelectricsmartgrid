#pragma once

// Generated from DSP.SpectralModel.analyzeVocoder. Do not edit.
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

#include "SpectralMatcher32.hpp"
struct DeepVocoderAnalysis32
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                struct
                {
                    std::array<float, 2048> m_real;
                    std::array<float, 2048> m_imag;
                } m_spectrum;

                struct
                {
                    std::array<float, 4097> m_real;
                    std::array<float, 4097> m_imag;
                } m_hann;

                struct
                {
                    std::array<std::tuple<float, float, float>, 1023> m_entries;
                } m_peaks;

                size_t m_count;
            } m_extraction;

            struct
            {
                std::array<std::tuple<float, float, float>, 256> m_atoms;
                std::array<std::tuple<float, float>, 256> m_peaks;
                std::array<std::tuple<double, double>, 257> m_forward;
                std::array<std::tuple<double, double>, 257> m_backward;
                std::array<size_t, 256> m_assignment;
                std::array<std::tuple<std::tuple<size_t, size_t>, std::tuple<size_t, size_t>>, 9> m_pending;
            } m_matcher;

            struct
            {
                std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, size_t>, 512> m_entries;
            } m_atoms;

            size_t m_count;
            std::array<float, 2048> m_residual;
            std::array<float, 2048> m_binLogFrequencies;
            std::array<bool, 256> m_claimed;
        } m_model;

        std::array<size_t, 256> m_previousToCurrent;
    };

    struct Input
    {
        struct
        {
            float m_threshold;
        } m_extraction;

        struct
        {
            size_t m_budget;
            float m_attack;
            float m_decay;
        } m_tracking;

    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = 0;
        state.m_model.m_extraction.m_count = v0;
        const size_t v7 = 2048;
        std::array<float, 2048> v8;
        for (std::size_t v9 = 0; v9 < v7; ++v9)
        {
            const float v10 = state.m_model.m_extraction.m_spectrum.m_real[v9];
            const float v11 = state.m_model.m_extraction.m_spectrum.m_real[v9];
            const float v12 = (v10 * v11);
            const float v13 = state.m_model.m_extraction.m_spectrum.m_imag[v9];
            const float v14 = state.m_model.m_extraction.m_spectrum.m_imag[v9];
            const float v15 = (v13 * v14);
            const float v16 = (v12 + v15);
            const float v17 = std::sqrt(v16);
            v8[v9] = v17;
        }

        struct loop_v18_Type
        {
        };

        [[maybe_unused]] loop_v18_Type loop_v18;
        for (std::size_t v19 = 0; v19 < 2045; ++v19)
        {
            const size_t v20 = (static_cast<size_t>(2046) - static_cast<size_t>(v19));
            const size_t v21 = (static_cast<size_t>(v20) - static_cast<size_t>(1));
            const size_t v22 = (static_cast<size_t>(v20) + static_cast<size_t>(1));
            const bool v23 = (v8[v21] < v8[v20]);
            bool v24;
            if (v23)
            {
                v24 = true;
            }
            else
            {
                v24 = false;
            }

            bool v27;
            if (v24)
            {
                const bool v25 = (v8[v22] <= v8[v20]);
                bool v26;
                if (v25)
                {
                    v26 = true;
                }
                else
                {
                    v26 = false;
                }

                v27 = v26;
            }
            else
            {
                v27 = false;
            }

            bool v30;
            if (v27)
            {
                const bool v28 = (input.m_extraction.m_threshold <= v8[v20]);
                bool v29;
                if (v28)
                {
                    v29 = true;
                }
                else
                {
                    v29 = false;
                }

                v30 = v29;
            }
            else
            {
                v30 = false;
            }

            const bool v31 = (v30 == true);
            if (v31)
            {
                const float v32 = static_cast<float>(v20);
                const bool v33 = (v8[v21] <= 0xbce508p-90f);
                float v34;
                if (v33)
                {
                    v34 = 0xbce508p-90f;
                }
                else
                {
                    v34 = v8[v21];
                }

                const double v35 = static_cast<double>(v34);
                const double v36 = std::log(v35);
                const float v37 = static_cast<float>(v36);
                const bool v38 = (v8[v20] <= 0xbce508p-90f);
                float v39;
                if (v38)
                {
                    v39 = 0xbce508p-90f;
                }
                else
                {
                    v39 = v8[v20];
                }

                const double v40 = static_cast<double>(v39);
                const double v41 = std::log(v40);
                const float v42 = static_cast<float>(v41);
                const bool v43 = (v8[v22] <= 0xbce508p-90f);
                float v44;
                if (v43)
                {
                    v44 = 0xbce508p-90f;
                }
                else
                {
                    v44 = v8[v22];
                }

                const double v45 = static_cast<double>(v44);
                const double v46 = std::log(v45);
                const float v47 = static_cast<float>(v46);
                const float v48 = (0x800000p-22f * v42);
                const float v49 = (v37 - v48);
                const float v50 = (v49 + v47);
                const bool v51 = (v50 < 0.0f);
                float v53;
                if (v51)
                {
                    const float v52 = (-v50);
                    v53 = v52;
                }
                else
                {
                    v53 = v50;
                }

                const bool v54 = (0xdbe6ffp-57f < v53);
                float v58;
                if (v54)
                {
                    const float v55 = (v37 - v47);
                    const float v56 = (0x800000p-24f * v55);
                    const float v57 = (v56 / v50);
                    v58 = v57;
                }
                else
                {
                    v58 = 0.0f;
                }

                const float v59 = (v32 + v58);
                const float v60 = std::floor(v59);
                const double v61 = static_cast<double>(v60);
                const std::int64_t v62 = CodegenInteger::SaturatingFromFloat(v61);
                struct loop_v63_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v63_Type loop_v63;
                loop_v63.m_fst.m_real = 0.0f;
                loop_v63.m_fst.m_imag = 0.0f;
                loop_v63.m_snd = 0.0f;
                for (std::size_t v64 = 0; v64 < 17; ++v64)
                {
                    const bool v65 = (static_cast<std::int64_t>(-8LL) <= v62);
                    bool v66;
                    if (v65)
                    {
                        v66 = true;
                    }
                    else
                    {
                        v66 = false;
                    }

                    bool v81;
                    size_t v82;
                    if (v66)
                    {
                        const bool v67 = (v62 <= static_cast<std::int64_t>(2055LL));
                        bool v68;
                        if (v67)
                        {
                            v68 = true;
                        }
                        else
                        {
                            v68 = false;
                        }

                        bool v79;
                        size_t v80;
                        if (v68)
                        {
                            const std::int64_t v69 = static_cast<std::int64_t>(v64);
                            const std::int64_t v70 = (static_cast<std::int64_t>(v62) + static_cast<std::int64_t>(v69));
                            const std::int64_t v71 = (static_cast<std::int64_t>(v70) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v72 = (static_cast<std::int64_t>(0LL) < v71);
                            bool v77;
                            size_t v78;
                            if (v72)
                            {
                                const bool v73 = (v71 < static_cast<std::int64_t>(2048LL));
                                bool v75;
                                size_t v76;
                                if (v73)
                                {
                                    const size_t v74 = static_cast<size_t>(v71);
                                    v75 = true;
                                    v76 = v74;
                                }
                                else
                                {
                                    v75 = false;
                                    v76 = size_t{};
                                }

                                v77 = v75;
                                v78 = v76;
                            }
                            else
                            {
                                v77 = false;
                                v78 = size_t{};
                            }

                            v79 = v77;
                            v80 = v78;
                        }
                        else
                        {
                            v79 = false;
                            v80 = size_t{};
                        }

                        v81 = v79;
                        v82 = v80;
                    }
                    else
                    {
                        v81 = false;
                        v82 = size_t{};
                    }

                    float v149;
                    float v150;
                    float v151;
                    if (v81)
                    {
                        const float v89 = static_cast<float>(v82);
                        const float v90 = (v59 - v89);
                        const float v91 = (v90 + 0x800000p-20f);
                        const float v92 = (v91 * 0x800000p-11f);
                        const float v93 = (v92 / 0x880000p-19f);
                        const double v94 = static_cast<double>(v93);
                        const std::int64_t v95 = CodegenInteger::SaturatingFromFloat(v94);
                        const bool v96 = (v93 <= 0.0f);
                        float v125;
                        float v126;
                        if (v96)
                        {
                            const float v97 = state.m_model.m_extraction.m_hann.m_real[0];
                            const float v98 = state.m_model.m_extraction.m_hann.m_imag[0];
                            v125 = v97;
                            v126 = v98;
                        }
                        else
                        {
                            const bool v99 = (static_cast<std::int64_t>(0LL) <= v95);
                            float v123;
                            float v124;
                            if (v99)
                            {
                                const size_t v100 = static_cast<size_t>(v95);
                                const bool v101 = (v100 < 4096);
                                float v119;
                                float v120;
                                if (v101)
                                {
                                    const size_t v102 = (static_cast<size_t>(v100) + static_cast<size_t>(1));
                                    const float v103 = static_cast<float>(v100);
                                    const float v104 = (v93 - v103);
                                    const float v105 = state.m_model.m_extraction.m_hann.m_real[v100];
                                    const float v106 = (1.0f - v104);
                                    const float v107 = (v105 * v106);
                                    const float v108 = state.m_model.m_extraction.m_hann.m_real[v102];
                                    const float v109 = (v108 * v104);
                                    const float v110 = (v107 + v109);
                                    const float v111 = state.m_model.m_extraction.m_hann.m_imag[v100];
                                    const float v112 = (1.0f - v104);
                                    const float v113 = (v111 * v112);
                                    const float v114 = state.m_model.m_extraction.m_hann.m_imag[v102];
                                    const float v115 = (v114 * v104);
                                    const float v116 = (v113 + v115);
                                    v119 = v110;
                                    v120 = v116;
                                }
                                else
                                {
                                    const float v117 = state.m_model.m_extraction.m_hann.m_real[4096];
                                    const float v118 = state.m_model.m_extraction.m_hann.m_imag[4096];
                                    v119 = v117;
                                    v120 = v118;
                                }

                                v123 = v119;
                                v124 = v120;
                            }
                            else
                            {
                                const float v121 = state.m_model.m_extraction.m_hann.m_real[0];
                                const float v122 = state.m_model.m_extraction.m_hann.m_imag[0];
                                v123 = v121;
                                v124 = v122;
                            }

                            v125 = v123;
                            v126 = v124;
                        }

                        const float v133 = state.m_model.m_extraction.m_spectrum.m_real[v82];
                        const float v134 = state.m_model.m_extraction.m_spectrum.m_imag[v82];
                        const float v135 = (v125 * v133);
                        const float v136 = (-v126);
                        const float v137 = (v136 * v134);
                        const float v138 = (v135 - v137);
                        const float v139 = (v125 * v134);
                        const float v140 = (-v126);
                        const float v141 = (v140 * v133);
                        const float v142 = (v139 + v141);
                        const float v143 = (loop_v63.m_fst.m_real + v138);
                        const float v144 = (loop_v63.m_fst.m_imag + v142);
                        const float v145 = (v125 * v125);
                        const float v146 = (v126 * v126);
                        const float v147 = (v145 + v146);
                        const float v148 = (loop_v63.m_snd + v147);
                        v149 = v143;
                        v150 = v144;
                        v151 = v148;
                    }
                    else
                    {
                        v149 = loop_v63.m_fst.m_real;
                        v150 = loop_v63.m_fst.m_imag;
                        v151 = loop_v63.m_snd;
                    }

                    loop_v63.m_fst.m_real = v149;
                    loop_v63.m_fst.m_imag = v150;
                    loop_v63.m_snd = v151;
                }

                const bool v152 = (0.0f < loop_v63.m_snd);
                if (v152)
                {
                    const float v153 = (loop_v63.m_fst.m_real / loop_v63.m_snd);
                    const float v154 = (loop_v63.m_fst.m_imag / loop_v63.m_snd);
                    const float v155 = (v59 / 0x800000p-11f);
                    const float v156 = (v153 * v153);
                    const float v157 = (v154 * v154);
                    const float v158 = (v156 + v157);
                    const float v159 = std::sqrt(v158);
                    const float v160 = (0x800000p-24f * v159);
                    const float v161 = (Math::ATan2(v154, v153) / 0xC90FDBp-21f);
                    const float v162 = std::floor(v59);
                    const double v163 = static_cast<double>(v162);
                    const std::int64_t v164 = CodegenInteger::SaturatingFromFloat(v163);
                    const float v165 = (0x800000p-22f * v160);
                    const float v166 = (v161 + 0x800000p-24f);
                    const float v167 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v166))[0];
                    const float v168 = (v165 * v167);
                    const float v169 = (0x800000p-22f * v160);
                    const float v170 = (v161 + 0x800000p-24f);
                    const float v171 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v170))[0];
                    const float v172 = (v169 * v171);
                    struct loop_v173_Type
                    {
                    };

                    [[maybe_unused]] loop_v173_Type loop_v173;
                    for (std::size_t v174 = 0; v174 < 17; ++v174)
                    {
                        const bool v175 = (static_cast<std::int64_t>(-8LL) <= v164);
                        bool v176;
                        if (v175)
                        {
                            v176 = true;
                        }
                        else
                        {
                            v176 = false;
                        }

                        bool v191;
                        size_t v192;
                        if (v176)
                        {
                            const bool v177 = (v164 <= static_cast<std::int64_t>(2055LL));
                            bool v178;
                            if (v177)
                            {
                                v178 = true;
                            }
                            else
                            {
                                v178 = false;
                            }

                            bool v189;
                            size_t v190;
                            if (v178)
                            {
                                const std::int64_t v179 = static_cast<std::int64_t>(v174);
                                const std::int64_t v180 = (static_cast<std::int64_t>(v164) + static_cast<std::int64_t>(v179));
                                const std::int64_t v181 = (static_cast<std::int64_t>(v180) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v182 = (static_cast<std::int64_t>(0LL) < v181);
                                bool v187;
                                size_t v188;
                                if (v182)
                                {
                                    const bool v183 = (v181 < static_cast<std::int64_t>(2048LL));
                                    bool v185;
                                    size_t v186;
                                    if (v183)
                                    {
                                        const size_t v184 = static_cast<size_t>(v181);
                                        v185 = true;
                                        v186 = v184;
                                    }
                                    else
                                    {
                                        v185 = false;
                                        v186 = size_t{};
                                    }

                                    v187 = v185;
                                    v188 = v186;
                                }
                                else
                                {
                                    v187 = false;
                                    v188 = size_t{};
                                }

                                v189 = v187;
                                v190 = v188;
                            }
                            else
                            {
                                v189 = false;
                                v190 = size_t{};
                            }

                            v191 = v189;
                            v192 = v190;
                        }
                        else
                        {
                            v191 = false;
                            v192 = size_t{};
                        }

                        if (v191)
                        {
                            const float v199 = static_cast<float>(v192);
                            const float v200 = (v59 - v199);
                            const float v201 = (v200 + 0x800000p-20f);
                            const float v202 = (v201 * 0x800000p-11f);
                            const float v203 = (v202 / 0x880000p-19f);
                            const double v204 = static_cast<double>(v203);
                            const std::int64_t v205 = CodegenInteger::SaturatingFromFloat(v204);
                            const bool v206 = (v203 <= 0.0f);
                            float v235;
                            float v236;
                            if (v206)
                            {
                                const float v207 = state.m_model.m_extraction.m_hann.m_real[0];
                                const float v208 = state.m_model.m_extraction.m_hann.m_imag[0];
                                v235 = v207;
                                v236 = v208;
                            }
                            else
                            {
                                const bool v209 = (static_cast<std::int64_t>(0LL) <= v205);
                                float v233;
                                float v234;
                                if (v209)
                                {
                                    const size_t v210 = static_cast<size_t>(v205);
                                    const bool v211 = (v210 < 4096);
                                    float v229;
                                    float v230;
                                    if (v211)
                                    {
                                        const size_t v212 = (static_cast<size_t>(v210) + static_cast<size_t>(1));
                                        const float v213 = static_cast<float>(v210);
                                        const float v214 = (v203 - v213);
                                        const float v215 = state.m_model.m_extraction.m_hann.m_real[v210];
                                        const float v216 = (1.0f - v214);
                                        const float v217 = (v215 * v216);
                                        const float v218 = state.m_model.m_extraction.m_hann.m_real[v212];
                                        const float v219 = (v218 * v214);
                                        const float v220 = (v217 + v219);
                                        const float v221 = state.m_model.m_extraction.m_hann.m_imag[v210];
                                        const float v222 = (1.0f - v214);
                                        const float v223 = (v221 * v222);
                                        const float v224 = state.m_model.m_extraction.m_hann.m_imag[v212];
                                        const float v225 = (v224 * v214);
                                        const float v226 = (v223 + v225);
                                        v229 = v220;
                                        v230 = v226;
                                    }
                                    else
                                    {
                                        const float v227 = state.m_model.m_extraction.m_hann.m_real[4096];
                                        const float v228 = state.m_model.m_extraction.m_hann.m_imag[4096];
                                        v229 = v227;
                                        v230 = v228;
                                    }

                                    v233 = v229;
                                    v234 = v230;
                                }
                                else
                                {
                                    const float v231 = state.m_model.m_extraction.m_hann.m_real[0];
                                    const float v232 = state.m_model.m_extraction.m_hann.m_imag[0];
                                    v233 = v231;
                                    v234 = v232;
                                }

                                v235 = v233;
                                v236 = v234;
                            }

                            const float v237 = (v168 * v235);
                            const float v238 = (v172 * v236);
                            const float v239 = (v237 - v238);
                            const float v240 = (v168 * v236);
                            const float v241 = (v172 * v235);
                            const float v242 = (v240 + v241);
                            const float v243 = (state.m_model.m_extraction.m_spectrum.m_real[v192] + v239);
                            state.m_model.m_extraction.m_spectrum.m_real[v192] = v243;
                            const float v244 = (state.m_model.m_extraction.m_spectrum.m_imag[v192] + v242);
                            state.m_model.m_extraction.m_spectrum.m_imag[v192] = v244;
                        }
                        else
                        {
                        }

                    }

                    const size_t v250 = state.m_model.m_extraction.m_count;
                    const bool v251 = (v250 < 1023);
                    if (v251)
                    {
                        std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v250]) = v155;
                        std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v250]) = v160;
                        std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v250]) = v161;
                        const size_t v252 = (static_cast<size_t>(v250) + static_cast<size_t>(1));
                        state.m_model.m_extraction.m_count = v252;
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

        const size_t v266 = state.m_model.m_count;
        struct loop_v270_Type
        {
        };

        [[maybe_unused]] loop_v270_Type loop_v270;
        for (std::size_t v271 = 0; v271 < v266; ++v271)
        {
            std::get<7>(state.m_model.m_atoms.m_entries[v271]) = v271;
        }

        const size_t v303 = state.m_model.m_extraction.m_count;
        const bool v315 = (v303 < input.m_tracking.m_budget);
        size_t v316;
        if (v315)
        {
            v316 = v303;
        }
        else
        {
            v316 = input.m_tracking.m_budget;
        }

        const size_t v330 = state.m_model.m_count;
        const bool v334 = (input.m_tracking.m_budget < v303);
        size_t v335;
        if (v334)
        {
            v335 = v303;
        }
        else
        {
            v335 = 0;
        }

        const size_t v336 = (static_cast<size_t>(v335) / static_cast<size_t>(2));
        struct loop_v337_Type
        {
        };

        [[maybe_unused]] loop_v337_Type loop_v337;
        for (std::size_t v338 = 0; v338 < v336; ++v338)
        {
            const size_t v339 = (static_cast<size_t>(v338) + static_cast<size_t>(1));
            const size_t v340 = (static_cast<size_t>(v336) - static_cast<size_t>(v339));
            [[maybe_unused]] size_t loop_v341;
            loop_v341 = v340;
            for (std::size_t v342 = 0; v342 < 12; ++v342)
            {
                const size_t v343 = (static_cast<size_t>(loop_v341) * static_cast<size_t>(2));
                const size_t v344 = (static_cast<size_t>(v343) + static_cast<size_t>(1));
                const bool v345 = (v344 < v335);
                bool v406;
                size_t v407;
                if (v345)
                {
                    const size_t v346 = (static_cast<size_t>(v344) + static_cast<size_t>(1));
                    const bool v347 = (v346 < v335);
                    bool v404;
                    size_t v405;
                    if (v347)
                    {
                        const float v350 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v344]);
                        const float v354 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v346]);
                        const bool v356 = (v354 < v350);
                        bool v357;
                        if (v356)
                        {
                            v357 = true;
                        }
                        else
                        {
                            v357 = false;
                        }

                        const bool v358 = (v357 == true);
                        size_t v359;
                        if (v358)
                        {
                            v359 = v346;
                        }
                        else
                        {
                            v359 = v344;
                        }

                        const float v362 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                        const float v366 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v359]);
                        const bool v368 = (v366 < v362);
                        bool v369;
                        if (v368)
                        {
                            v369 = true;
                        }
                        else
                        {
                            v369 = false;
                        }

                        const bool v370 = (v369 == true);
                        bool v380;
                        size_t v381;
                        if (v370)
                        {
                            const float v372 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                            const float v373 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                            const float v374 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                            const float v376 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v359]);
                            const float v377 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v359]);
                            const float v378 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v359]);
                            const size_t v379 = loop_v341;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v379]) = v376;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v379]) = v377;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v379]) = v378;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v359]) = v372;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v359]) = v373;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v359]) = v374;
                            v380 = false;
                            v381 = v359;
                        }
                        else
                        {
                            v380 = true;
                            v381 = loop_v341;
                        }

                        v404 = v380;
                        v405 = v381;
                    }
                    else
                    {
                        const float v384 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                        const float v388 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v344]);
                        const bool v390 = (v388 < v384);
                        bool v391;
                        if (v390)
                        {
                            v391 = true;
                        }
                        else
                        {
                            v391 = false;
                        }

                        const bool v392 = (v391 == true);
                        bool v402;
                        size_t v403;
                        if (v392)
                        {
                            const float v394 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                            const float v395 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                            const float v396 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v341]);
                            const float v398 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v344]);
                            const float v399 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v344]);
                            const float v400 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v344]);
                            const size_t v401 = loop_v341;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v401]) = v398;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v401]) = v399;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v401]) = v400;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v344]) = v394;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v344]) = v395;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v344]) = v396;
                            v402 = false;
                            v403 = v344;
                        }
                        else
                        {
                            v402 = true;
                            v403 = loop_v341;
                        }

                        v404 = v402;
                        v405 = v403;
                    }

                    v406 = v404;
                    v407 = v405;
                }
                else
                {
                    v406 = true;
                    v407 = loop_v341;
                }

                loop_v341 = v407;
                if (v406)
                {
                    break;
                }
            }

        }

        struct loop_v408_Type
        {
        };

        [[maybe_unused]] loop_v408_Type loop_v408;
        for (std::size_t v409 = 0; v409 < v335; ++v409)
        {
            const size_t v410 = (static_cast<size_t>(v409) + static_cast<size_t>(1));
            const size_t v411 = (static_cast<size_t>(v335) - static_cast<size_t>(v410));
            const bool v412 = (0 < v411);
            if (v412)
            {
                const float v414 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v415 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v416 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v418 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v411]);
                const float v419 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v411]);
                const float v420 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v411]);
                const size_t v421 = 0;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v421]) = v418;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v421]) = v419;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v421]) = v420;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v411]) = v414;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v411]) = v415;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v411]) = v416;
                [[maybe_unused]] size_t loop_v422;
                loop_v422 = 0;
                for (std::size_t v423 = 0; v423 < 12; ++v423)
                {
                    const size_t v424 = (static_cast<size_t>(loop_v422) * static_cast<size_t>(2));
                    const size_t v425 = (static_cast<size_t>(v424) + static_cast<size_t>(1));
                    const bool v426 = (v425 < v411);
                    bool v487;
                    size_t v488;
                    if (v426)
                    {
                        const size_t v427 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                        const bool v428 = (v427 < v411);
                        bool v485;
                        size_t v486;
                        if (v428)
                        {
                            const float v431 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v425]);
                            const float v435 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v427]);
                            const bool v437 = (v435 < v431);
                            bool v438;
                            if (v437)
                            {
                                v438 = true;
                            }
                            else
                            {
                                v438 = false;
                            }

                            const bool v439 = (v438 == true);
                            size_t v440;
                            if (v439)
                            {
                                v440 = v427;
                            }
                            else
                            {
                                v440 = v425;
                            }

                            const float v443 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                            const float v447 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v440]);
                            const bool v449 = (v447 < v443);
                            bool v450;
                            if (v449)
                            {
                                v450 = true;
                            }
                            else
                            {
                                v450 = false;
                            }

                            const bool v451 = (v450 == true);
                            bool v461;
                            size_t v462;
                            if (v451)
                            {
                                const float v453 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                                const float v454 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                                const float v455 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                                const float v457 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v440]);
                                const float v458 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v440]);
                                const float v459 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v440]);
                                const size_t v460 = loop_v422;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v460]) = v457;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v460]) = v458;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v460]) = v459;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v440]) = v453;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v440]) = v454;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v440]) = v455;
                                v461 = false;
                                v462 = v440;
                            }
                            else
                            {
                                v461 = true;
                                v462 = loop_v422;
                            }

                            v485 = v461;
                            v486 = v462;
                        }
                        else
                        {
                            const float v465 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                            const float v469 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v425]);
                            const bool v471 = (v469 < v465);
                            bool v472;
                            if (v471)
                            {
                                v472 = true;
                            }
                            else
                            {
                                v472 = false;
                            }

                            const bool v473 = (v472 == true);
                            bool v483;
                            size_t v484;
                            if (v473)
                            {
                                const float v475 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                                const float v476 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                                const float v477 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v422]);
                                const float v479 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v425]);
                                const float v480 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v425]);
                                const float v481 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v425]);
                                const size_t v482 = loop_v422;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v482]) = v479;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v482]) = v480;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v482]) = v481;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v425]) = v475;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v425]) = v476;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v425]) = v477;
                                v483 = false;
                                v484 = v425;
                            }
                            else
                            {
                                v483 = true;
                                v484 = loop_v422;
                            }

                            v485 = v483;
                            v486 = v484;
                        }

                        v487 = v485;
                        v488 = v486;
                    }
                    else
                    {
                        v487 = true;
                        v488 = loop_v422;
                    }

                    loop_v422 = v488;
                    if (v487)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v489 = (static_cast<size_t>(v316) / static_cast<size_t>(2));
        struct loop_v490_Type
        {
        };

        [[maybe_unused]] loop_v490_Type loop_v490;
        for (std::size_t v491 = 0; v491 < v489; ++v491)
        {
            const size_t v492 = (static_cast<size_t>(v491) + static_cast<size_t>(1));
            const size_t v493 = (static_cast<size_t>(v489) - static_cast<size_t>(v492));
            [[maybe_unused]] size_t loop_v494;
            loop_v494 = v493;
            for (std::size_t v495 = 0; v495 < 12; ++v495)
            {
                const size_t v496 = (static_cast<size_t>(loop_v494) * static_cast<size_t>(2));
                const size_t v497 = (static_cast<size_t>(v496) + static_cast<size_t>(1));
                const bool v498 = (v497 < v316);
                bool v559;
                size_t v560;
                if (v498)
                {
                    const size_t v499 = (static_cast<size_t>(v497) + static_cast<size_t>(1));
                    const bool v500 = (v499 < v316);
                    bool v557;
                    size_t v558;
                    if (v500)
                    {
                        const float v502 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v497]);
                        const float v506 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v499]);
                        const bool v509 = (v502 < v506);
                        bool v510;
                        if (v509)
                        {
                            v510 = true;
                        }
                        else
                        {
                            v510 = false;
                        }

                        const bool v511 = (v510 == true);
                        size_t v512;
                        if (v511)
                        {
                            v512 = v499;
                        }
                        else
                        {
                            v512 = v497;
                        }

                        const float v514 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                        const float v518 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v512]);
                        const bool v521 = (v514 < v518);
                        bool v522;
                        if (v521)
                        {
                            v522 = true;
                        }
                        else
                        {
                            v522 = false;
                        }

                        const bool v523 = (v522 == true);
                        bool v533;
                        size_t v534;
                        if (v523)
                        {
                            const float v525 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                            const float v526 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                            const float v527 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                            const float v529 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v512]);
                            const float v530 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v512]);
                            const float v531 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v512]);
                            const size_t v532 = loop_v494;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v532]) = v529;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v532]) = v530;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v532]) = v531;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v512]) = v525;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v512]) = v526;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v512]) = v527;
                            v533 = false;
                            v534 = v512;
                        }
                        else
                        {
                            v533 = true;
                            v534 = loop_v494;
                        }

                        v557 = v533;
                        v558 = v534;
                    }
                    else
                    {
                        const float v536 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                        const float v540 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v497]);
                        const bool v543 = (v536 < v540);
                        bool v544;
                        if (v543)
                        {
                            v544 = true;
                        }
                        else
                        {
                            v544 = false;
                        }

                        const bool v545 = (v544 == true);
                        bool v555;
                        size_t v556;
                        if (v545)
                        {
                            const float v547 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                            const float v548 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                            const float v549 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v494]);
                            const float v551 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v497]);
                            const float v552 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v497]);
                            const float v553 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v497]);
                            const size_t v554 = loop_v494;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v554]) = v551;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v554]) = v552;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v554]) = v553;
                            std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v497]) = v547;
                            std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v497]) = v548;
                            std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v497]) = v549;
                            v555 = false;
                            v556 = v497;
                        }
                        else
                        {
                            v555 = true;
                            v556 = loop_v494;
                        }

                        v557 = v555;
                        v558 = v556;
                    }

                    v559 = v557;
                    v560 = v558;
                }
                else
                {
                    v559 = true;
                    v560 = loop_v494;
                }

                loop_v494 = v560;
                if (v559)
                {
                    break;
                }
            }

        }

        struct loop_v561_Type
        {
        };

        [[maybe_unused]] loop_v561_Type loop_v561;
        for (std::size_t v562 = 0; v562 < v316; ++v562)
        {
            const size_t v563 = (static_cast<size_t>(v562) + static_cast<size_t>(1));
            const size_t v564 = (static_cast<size_t>(v316) - static_cast<size_t>(v563));
            const bool v565 = (0 < v564);
            if (v565)
            {
                const float v567 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v568 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v569 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v571 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v564]);
                const float v572 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v564]);
                const float v573 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v564]);
                const size_t v574 = 0;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v574]) = v571;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v574]) = v572;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v574]) = v573;
                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v564]) = v567;
                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v564]) = v568;
                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v564]) = v569;
                [[maybe_unused]] size_t loop_v575;
                loop_v575 = 0;
                for (std::size_t v576 = 0; v576 < 12; ++v576)
                {
                    const size_t v577 = (static_cast<size_t>(loop_v575) * static_cast<size_t>(2));
                    const size_t v578 = (static_cast<size_t>(v577) + static_cast<size_t>(1));
                    const bool v579 = (v578 < v564);
                    bool v640;
                    size_t v641;
                    if (v579)
                    {
                        const size_t v580 = (static_cast<size_t>(v578) + static_cast<size_t>(1));
                        const bool v581 = (v580 < v564);
                        bool v638;
                        size_t v639;
                        if (v581)
                        {
                            const float v583 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v578]);
                            const float v587 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v580]);
                            const bool v590 = (v583 < v587);
                            bool v591;
                            if (v590)
                            {
                                v591 = true;
                            }
                            else
                            {
                                v591 = false;
                            }

                            const bool v592 = (v591 == true);
                            size_t v593;
                            if (v592)
                            {
                                v593 = v580;
                            }
                            else
                            {
                                v593 = v578;
                            }

                            const float v595 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                            const float v599 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v593]);
                            const bool v602 = (v595 < v599);
                            bool v603;
                            if (v602)
                            {
                                v603 = true;
                            }
                            else
                            {
                                v603 = false;
                            }

                            const bool v604 = (v603 == true);
                            bool v614;
                            size_t v615;
                            if (v604)
                            {
                                const float v606 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                                const float v607 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                                const float v608 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                                const float v610 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v593]);
                                const float v611 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v593]);
                                const float v612 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v593]);
                                const size_t v613 = loop_v575;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v613]) = v610;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v613]) = v611;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v613]) = v612;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v593]) = v606;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v593]) = v607;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v593]) = v608;
                                v614 = false;
                                v615 = v593;
                            }
                            else
                            {
                                v614 = true;
                                v615 = loop_v575;
                            }

                            v638 = v614;
                            v639 = v615;
                        }
                        else
                        {
                            const float v617 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                            const float v621 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v578]);
                            const bool v624 = (v617 < v621);
                            bool v625;
                            if (v624)
                            {
                                v625 = true;
                            }
                            else
                            {
                                v625 = false;
                            }

                            const bool v626 = (v625 == true);
                            bool v636;
                            size_t v637;
                            if (v626)
                            {
                                const float v628 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                                const float v629 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                                const float v630 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[loop_v575]);
                                const float v632 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v578]);
                                const float v633 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v578]);
                                const float v634 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v578]);
                                const size_t v635 = loop_v575;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v635]) = v632;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v635]) = v633;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v635]) = v634;
                                std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v578]) = v628;
                                std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v578]) = v629;
                                std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v578]) = v630;
                                v636 = false;
                                v637 = v578;
                            }
                            else
                            {
                                v636 = true;
                                v637 = loop_v575;
                            }

                            v638 = v636;
                            v639 = v637;
                        }

                        v640 = v638;
                        v641 = v639;
                    }
                    else
                    {
                        v640 = true;
                        v641 = loop_v575;
                    }

                    loop_v575 = v641;
                    if (v640)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v642 = (static_cast<size_t>(v330) / static_cast<size_t>(2));
        struct loop_v643_Type
        {
        };

        [[maybe_unused]] loop_v643_Type loop_v643;
        for (std::size_t v644 = 0; v644 < v642; ++v644)
        {
            const size_t v645 = (static_cast<size_t>(v644) + static_cast<size_t>(1));
            const size_t v646 = (static_cast<size_t>(v642) - static_cast<size_t>(v645));
            [[maybe_unused]] size_t loop_v647;
            loop_v647 = v646;
            for (std::size_t v648 = 0; v648 < 12; ++v648)
            {
                const size_t v649 = (static_cast<size_t>(loop_v647) * static_cast<size_t>(2));
                const size_t v650 = (static_cast<size_t>(v649) + static_cast<size_t>(1));
                const bool v651 = (v650 < v330);
                bool v772;
                size_t v773;
                if (v651)
                {
                    const size_t v652 = (static_cast<size_t>(v650) + static_cast<size_t>(1));
                    const bool v653 = (v652 < v330);
                    bool v770;
                    size_t v771;
                    if (v653)
                    {
                        const float v656 = std::get<1>(state.m_model.m_atoms.m_entries[v650]);
                        const float v666 = std::get<1>(state.m_model.m_atoms.m_entries[v652]);
                        const bool v674 = (v656 < v666);
                        bool v675;
                        if (v674)
                        {
                            v675 = true;
                        }
                        else
                        {
                            v675 = false;
                        }

                        const bool v676 = (v675 == true);
                        size_t v677;
                        if (v676)
                        {
                            v677 = v652;
                        }
                        else
                        {
                            v677 = v650;
                        }

                        const float v680 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v647]);
                        const float v690 = std::get<1>(state.m_model.m_atoms.m_entries[v677]);
                        const bool v698 = (v680 < v690);
                        bool v699;
                        if (v698)
                        {
                            v699 = true;
                        }
                        else
                        {
                            v699 = false;
                        }

                        const bool v700 = (v699 == true);
                        bool v722;
                        size_t v723;
                        if (v700)
                        {
                            const float v702 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v703 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v704 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v705 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v706 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v647]));
                            const size_t v707 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v647]));
                            const float v708 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v709 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const size_t v710 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v712 = std::get<0>(state.m_model.m_atoms.m_entries[v677]);
                            const float v713 = std::get<1>(state.m_model.m_atoms.m_entries[v677]);
                            const float v714 = std::get<2>(state.m_model.m_atoms.m_entries[v677]);
                            const float v715 = std::get<3>(state.m_model.m_atoms.m_entries[v677]);
                            const float v716 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v677]));
                            const size_t v717 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v677]));
                            const float v718 = std::get<5>(state.m_model.m_atoms.m_entries[v677]);
                            const float v719 = std::get<6>(state.m_model.m_atoms.m_entries[v677]);
                            const size_t v720 = std::get<7>(state.m_model.m_atoms.m_entries[v677]);
                            const size_t v721 = loop_v647;
                            std::get<0>(state.m_model.m_atoms.m_entries[v721]) = v712;
                            std::get<1>(state.m_model.m_atoms.m_entries[v721]) = v713;
                            std::get<2>(state.m_model.m_atoms.m_entries[v721]) = v714;
                            std::get<3>(state.m_model.m_atoms.m_entries[v721]) = v715;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v721])) = v716;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v721])) = v717;
                            std::get<5>(state.m_model.m_atoms.m_entries[v721]) = v718;
                            std::get<6>(state.m_model.m_atoms.m_entries[v721]) = v719;
                            std::get<7>(state.m_model.m_atoms.m_entries[v721]) = v720;
                            std::get<0>(state.m_model.m_atoms.m_entries[v677]) = v702;
                            std::get<1>(state.m_model.m_atoms.m_entries[v677]) = v703;
                            std::get<2>(state.m_model.m_atoms.m_entries[v677]) = v704;
                            std::get<3>(state.m_model.m_atoms.m_entries[v677]) = v705;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v677])) = v706;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v677])) = v707;
                            std::get<5>(state.m_model.m_atoms.m_entries[v677]) = v708;
                            std::get<6>(state.m_model.m_atoms.m_entries[v677]) = v709;
                            std::get<7>(state.m_model.m_atoms.m_entries[v677]) = v710;
                            v722 = false;
                            v723 = v677;
                        }
                        else
                        {
                            v722 = true;
                            v723 = loop_v647;
                        }

                        v770 = v722;
                        v771 = v723;
                    }
                    else
                    {
                        const float v726 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v647]);
                        const float v736 = std::get<1>(state.m_model.m_atoms.m_entries[v650]);
                        const bool v744 = (v726 < v736);
                        bool v745;
                        if (v744)
                        {
                            v745 = true;
                        }
                        else
                        {
                            v745 = false;
                        }

                        const bool v746 = (v745 == true);
                        bool v768;
                        size_t v769;
                        if (v746)
                        {
                            const float v748 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v749 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v750 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v751 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v752 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v647]));
                            const size_t v753 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v647]));
                            const float v754 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v755 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const size_t v756 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v647]);
                            const float v758 = std::get<0>(state.m_model.m_atoms.m_entries[v650]);
                            const float v759 = std::get<1>(state.m_model.m_atoms.m_entries[v650]);
                            const float v760 = std::get<2>(state.m_model.m_atoms.m_entries[v650]);
                            const float v761 = std::get<3>(state.m_model.m_atoms.m_entries[v650]);
                            const float v762 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v650]));
                            const size_t v763 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v650]));
                            const float v764 = std::get<5>(state.m_model.m_atoms.m_entries[v650]);
                            const float v765 = std::get<6>(state.m_model.m_atoms.m_entries[v650]);
                            const size_t v766 = std::get<7>(state.m_model.m_atoms.m_entries[v650]);
                            const size_t v767 = loop_v647;
                            std::get<0>(state.m_model.m_atoms.m_entries[v767]) = v758;
                            std::get<1>(state.m_model.m_atoms.m_entries[v767]) = v759;
                            std::get<2>(state.m_model.m_atoms.m_entries[v767]) = v760;
                            std::get<3>(state.m_model.m_atoms.m_entries[v767]) = v761;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v767])) = v762;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v767])) = v763;
                            std::get<5>(state.m_model.m_atoms.m_entries[v767]) = v764;
                            std::get<6>(state.m_model.m_atoms.m_entries[v767]) = v765;
                            std::get<7>(state.m_model.m_atoms.m_entries[v767]) = v766;
                            std::get<0>(state.m_model.m_atoms.m_entries[v650]) = v748;
                            std::get<1>(state.m_model.m_atoms.m_entries[v650]) = v749;
                            std::get<2>(state.m_model.m_atoms.m_entries[v650]) = v750;
                            std::get<3>(state.m_model.m_atoms.m_entries[v650]) = v751;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v650])) = v752;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v650])) = v753;
                            std::get<5>(state.m_model.m_atoms.m_entries[v650]) = v754;
                            std::get<6>(state.m_model.m_atoms.m_entries[v650]) = v755;
                            std::get<7>(state.m_model.m_atoms.m_entries[v650]) = v756;
                            v768 = false;
                            v769 = v650;
                        }
                        else
                        {
                            v768 = true;
                            v769 = loop_v647;
                        }

                        v770 = v768;
                        v771 = v769;
                    }

                    v772 = v770;
                    v773 = v771;
                }
                else
                {
                    v772 = true;
                    v773 = loop_v647;
                }

                loop_v647 = v773;
                if (v772)
                {
                    break;
                }
            }

        }

        struct loop_v774_Type
        {
        };

        [[maybe_unused]] loop_v774_Type loop_v774;
        for (std::size_t v775 = 0; v775 < v330; ++v775)
        {
            const size_t v776 = (static_cast<size_t>(v775) + static_cast<size_t>(1));
            const size_t v777 = (static_cast<size_t>(v330) - static_cast<size_t>(v776));
            const bool v778 = (0 < v777);
            if (v778)
            {
                const float v780 = std::get<0>(state.m_model.m_atoms.m_entries[0]);
                const float v781 = std::get<1>(state.m_model.m_atoms.m_entries[0]);
                const float v782 = std::get<2>(state.m_model.m_atoms.m_entries[0]);
                const float v783 = std::get<3>(state.m_model.m_atoms.m_entries[0]);
                const float v784 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const size_t v785 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const float v786 = std::get<5>(state.m_model.m_atoms.m_entries[0]);
                const float v787 = std::get<6>(state.m_model.m_atoms.m_entries[0]);
                const size_t v788 = std::get<7>(state.m_model.m_atoms.m_entries[0]);
                const float v790 = std::get<0>(state.m_model.m_atoms.m_entries[v777]);
                const float v791 = std::get<1>(state.m_model.m_atoms.m_entries[v777]);
                const float v792 = std::get<2>(state.m_model.m_atoms.m_entries[v777]);
                const float v793 = std::get<3>(state.m_model.m_atoms.m_entries[v777]);
                const float v794 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v777]));
                const size_t v795 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v777]));
                const float v796 = std::get<5>(state.m_model.m_atoms.m_entries[v777]);
                const float v797 = std::get<6>(state.m_model.m_atoms.m_entries[v777]);
                const size_t v798 = std::get<7>(state.m_model.m_atoms.m_entries[v777]);
                const size_t v799 = 0;
                std::get<0>(state.m_model.m_atoms.m_entries[v799]) = v790;
                std::get<1>(state.m_model.m_atoms.m_entries[v799]) = v791;
                std::get<2>(state.m_model.m_atoms.m_entries[v799]) = v792;
                std::get<3>(state.m_model.m_atoms.m_entries[v799]) = v793;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v799])) = v794;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v799])) = v795;
                std::get<5>(state.m_model.m_atoms.m_entries[v799]) = v796;
                std::get<6>(state.m_model.m_atoms.m_entries[v799]) = v797;
                std::get<7>(state.m_model.m_atoms.m_entries[v799]) = v798;
                std::get<0>(state.m_model.m_atoms.m_entries[v777]) = v780;
                std::get<1>(state.m_model.m_atoms.m_entries[v777]) = v781;
                std::get<2>(state.m_model.m_atoms.m_entries[v777]) = v782;
                std::get<3>(state.m_model.m_atoms.m_entries[v777]) = v783;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v777])) = v784;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v777])) = v785;
                std::get<5>(state.m_model.m_atoms.m_entries[v777]) = v786;
                std::get<6>(state.m_model.m_atoms.m_entries[v777]) = v787;
                std::get<7>(state.m_model.m_atoms.m_entries[v777]) = v788;
                [[maybe_unused]] size_t loop_v800;
                loop_v800 = 0;
                for (std::size_t v801 = 0; v801 < 12; ++v801)
                {
                    const size_t v802 = (static_cast<size_t>(loop_v800) * static_cast<size_t>(2));
                    const size_t v803 = (static_cast<size_t>(v802) + static_cast<size_t>(1));
                    const bool v804 = (v803 < v777);
                    bool v925;
                    size_t v926;
                    if (v804)
                    {
                        const size_t v805 = (static_cast<size_t>(v803) + static_cast<size_t>(1));
                        const bool v806 = (v805 < v777);
                        bool v923;
                        size_t v924;
                        if (v806)
                        {
                            const float v809 = std::get<1>(state.m_model.m_atoms.m_entries[v803]);
                            const float v819 = std::get<1>(state.m_model.m_atoms.m_entries[v805]);
                            const bool v827 = (v809 < v819);
                            bool v828;
                            if (v827)
                            {
                                v828 = true;
                            }
                            else
                            {
                                v828 = false;
                            }

                            const bool v829 = (v828 == true);
                            size_t v830;
                            if (v829)
                            {
                                v830 = v805;
                            }
                            else
                            {
                                v830 = v803;
                            }

                            const float v833 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v800]);
                            const float v843 = std::get<1>(state.m_model.m_atoms.m_entries[v830]);
                            const bool v851 = (v833 < v843);
                            bool v852;
                            if (v851)
                            {
                                v852 = true;
                            }
                            else
                            {
                                v852 = false;
                            }

                            const bool v853 = (v852 == true);
                            bool v875;
                            size_t v876;
                            if (v853)
                            {
                                const float v855 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v856 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v857 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v858 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v859 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v800]));
                                const size_t v860 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v800]));
                                const float v861 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v862 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const size_t v863 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v865 = std::get<0>(state.m_model.m_atoms.m_entries[v830]);
                                const float v866 = std::get<1>(state.m_model.m_atoms.m_entries[v830]);
                                const float v867 = std::get<2>(state.m_model.m_atoms.m_entries[v830]);
                                const float v868 = std::get<3>(state.m_model.m_atoms.m_entries[v830]);
                                const float v869 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v830]));
                                const size_t v870 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v830]));
                                const float v871 = std::get<5>(state.m_model.m_atoms.m_entries[v830]);
                                const float v872 = std::get<6>(state.m_model.m_atoms.m_entries[v830]);
                                const size_t v873 = std::get<7>(state.m_model.m_atoms.m_entries[v830]);
                                const size_t v874 = loop_v800;
                                std::get<0>(state.m_model.m_atoms.m_entries[v874]) = v865;
                                std::get<1>(state.m_model.m_atoms.m_entries[v874]) = v866;
                                std::get<2>(state.m_model.m_atoms.m_entries[v874]) = v867;
                                std::get<3>(state.m_model.m_atoms.m_entries[v874]) = v868;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v874])) = v869;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v874])) = v870;
                                std::get<5>(state.m_model.m_atoms.m_entries[v874]) = v871;
                                std::get<6>(state.m_model.m_atoms.m_entries[v874]) = v872;
                                std::get<7>(state.m_model.m_atoms.m_entries[v874]) = v873;
                                std::get<0>(state.m_model.m_atoms.m_entries[v830]) = v855;
                                std::get<1>(state.m_model.m_atoms.m_entries[v830]) = v856;
                                std::get<2>(state.m_model.m_atoms.m_entries[v830]) = v857;
                                std::get<3>(state.m_model.m_atoms.m_entries[v830]) = v858;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v830])) = v859;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v830])) = v860;
                                std::get<5>(state.m_model.m_atoms.m_entries[v830]) = v861;
                                std::get<6>(state.m_model.m_atoms.m_entries[v830]) = v862;
                                std::get<7>(state.m_model.m_atoms.m_entries[v830]) = v863;
                                v875 = false;
                                v876 = v830;
                            }
                            else
                            {
                                v875 = true;
                                v876 = loop_v800;
                            }

                            v923 = v875;
                            v924 = v876;
                        }
                        else
                        {
                            const float v879 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v800]);
                            const float v889 = std::get<1>(state.m_model.m_atoms.m_entries[v803]);
                            const bool v897 = (v879 < v889);
                            bool v898;
                            if (v897)
                            {
                                v898 = true;
                            }
                            else
                            {
                                v898 = false;
                            }

                            const bool v899 = (v898 == true);
                            bool v921;
                            size_t v922;
                            if (v899)
                            {
                                const float v901 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v902 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v903 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v904 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v905 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v800]));
                                const size_t v906 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v800]));
                                const float v907 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v908 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const size_t v909 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v800]);
                                const float v911 = std::get<0>(state.m_model.m_atoms.m_entries[v803]);
                                const float v912 = std::get<1>(state.m_model.m_atoms.m_entries[v803]);
                                const float v913 = std::get<2>(state.m_model.m_atoms.m_entries[v803]);
                                const float v914 = std::get<3>(state.m_model.m_atoms.m_entries[v803]);
                                const float v915 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v803]));
                                const size_t v916 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v803]));
                                const float v917 = std::get<5>(state.m_model.m_atoms.m_entries[v803]);
                                const float v918 = std::get<6>(state.m_model.m_atoms.m_entries[v803]);
                                const size_t v919 = std::get<7>(state.m_model.m_atoms.m_entries[v803]);
                                const size_t v920 = loop_v800;
                                std::get<0>(state.m_model.m_atoms.m_entries[v920]) = v911;
                                std::get<1>(state.m_model.m_atoms.m_entries[v920]) = v912;
                                std::get<2>(state.m_model.m_atoms.m_entries[v920]) = v913;
                                std::get<3>(state.m_model.m_atoms.m_entries[v920]) = v914;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v920])) = v915;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v920])) = v916;
                                std::get<5>(state.m_model.m_atoms.m_entries[v920]) = v917;
                                std::get<6>(state.m_model.m_atoms.m_entries[v920]) = v918;
                                std::get<7>(state.m_model.m_atoms.m_entries[v920]) = v919;
                                std::get<0>(state.m_model.m_atoms.m_entries[v803]) = v901;
                                std::get<1>(state.m_model.m_atoms.m_entries[v803]) = v902;
                                std::get<2>(state.m_model.m_atoms.m_entries[v803]) = v903;
                                std::get<3>(state.m_model.m_atoms.m_entries[v803]) = v904;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v803])) = v905;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v803])) = v906;
                                std::get<5>(state.m_model.m_atoms.m_entries[v803]) = v907;
                                std::get<6>(state.m_model.m_atoms.m_entries[v803]) = v908;
                                std::get<7>(state.m_model.m_atoms.m_entries[v803]) = v909;
                                v921 = false;
                                v922 = v803;
                            }
                            else
                            {
                                v921 = true;
                                v922 = loop_v800;
                            }

                            v923 = v921;
                            v924 = v922;
                        }

                        v925 = v923;
                        v926 = v924;
                    }
                    else
                    {
                        v925 = true;
                        v926 = loop_v800;
                    }

                    loop_v800 = v926;
                    if (v925)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v927_Type
        {
        };

        [[maybe_unused]] loop_v927_Type loop_v927;
        for (std::size_t v928 = 0; v928 < v330; ++v928)
        {
            const float v947 = std::get<1>(state.m_model.m_atoms.m_entries[v928]);
            const float v953 = std::get<6>(state.m_model.m_atoms.m_entries[v928]);
            const float v955 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_model.m_matcher.m_atoms[v928]) = v947;
            std::get<1>(state.m_model.m_matcher.m_atoms[v928]) = v953;
            std::get<2>(state.m_model.m_matcher.m_atoms[v928]) = v955;
        }

        struct loop_v956_Type
        {
        };

        [[maybe_unused]] loop_v956_Type loop_v956;
        for (std::size_t v957 = 0; v957 < v316; ++v957)
        {
            const float v975 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v957]);
            const float v976 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v957]);
            const double v978 = static_cast<double>(v975);
            const double v979 = std::log2(v978);
            const float v980 = static_cast<float>(v979);
            std::get<0>(state.m_model.m_matcher.m_peaks[v957]) = v980;
            std::get<1>(state.m_model.m_matcher.m_peaks[v957]) = v976;
            const bool v981 = false;
            state.m_model.m_claimed[v957] = v981;
        }

        SpectralMatcher32::Input v982;
        v982.m_atoms = v330;
        v982.m_peaks = v316;
        SpectralMatcher32::Process(state.m_model.m_matcher, v982);
        struct loop_v983_Type
        {
        };

        [[maybe_unused]] loop_v983_Type loop_v983;
        for (std::size_t v984 = 0; v984 < v330; ++v984)
        {
            const float v1002 = std::get<0>(state.m_model.m_atoms.m_entries[v984]);
            const float v1003 = std::get<1>(state.m_model.m_atoms.m_entries[v984]);
            const float v1005 = std::get<3>(state.m_model.m_atoms.m_entries[v984]);
            const float v1006 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v984]));
            const size_t v1007 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v984]));
            const float v1008 = std::get<5>(state.m_model.m_atoms.m_entries[v984]);
            const float v1009 = std::get<6>(state.m_model.m_atoms.m_entries[v984]);
            const size_t v1010 = std::get<7>(state.m_model.m_atoms.m_entries[v984]);
            const size_t v1028 = state.m_model.m_matcher.m_assignment[v984];
            const bool v1029 = (v1028 < v316);
            if (v1029)
            {
                const float v1047 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v1028]);
                const float v1048 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v1028]);
                const float v1049 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v1028]);
                const float v1067 = std::get<0>(state.m_model.m_matcher.m_peaks[v1028]);
                const bool v1069 = true;
                state.m_model.m_claimed[v1028] = v1069;
                const bool v1070 = (v1009 <= v1048);
                float v1071;
                float v1072;
                float v1073;
                float v1074;
                size_t v1075;
                if (v1070)
                {
                    v1071 = v1047;
                    v1072 = v1067;
                    v1073 = v1049;
                    v1074 = 0.0f;
                    v1075 = 0;
                }
                else
                {
                    v1071 = v1002;
                    v1072 = v1003;
                    v1073 = v1005;
                    v1074 = v1006;
                    v1075 = v1007;
                }

                const float v1076 = (v1071 - v1008);
                const float v1077 = (1.0f * v1076);
                const float v1078 = (v1008 + v1077);
                const bool v1079 = (v1009 < v1048);
                float v1080;
                if (v1079)
                {
                    v1080 = input.m_tracking.m_attack;
                }
                else
                {
                    v1080 = input.m_tracking.m_decay;
                }

                const float v1081 = (v1048 - v1009);
                const float v1082 = (v1080 * v1081);
                const float v1083 = (v1009 + v1082);
                std::get<0>(state.m_model.m_atoms.m_entries[v984]) = v1071;
                std::get<1>(state.m_model.m_atoms.m_entries[v984]) = v1072;
                std::get<2>(state.m_model.m_atoms.m_entries[v984]) = v1048;
                std::get<3>(state.m_model.m_atoms.m_entries[v984]) = v1073;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v984])) = v1074;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v984])) = v1075;
                std::get<5>(state.m_model.m_atoms.m_entries[v984]) = v1078;
                std::get<6>(state.m_model.m_atoms.m_entries[v984]) = v1083;
                std::get<7>(state.m_model.m_atoms.m_entries[v984]) = v1010;
            }
            else
            {
                const float v1103 = std::get<2>(state.m_model.m_matcher.m_atoms[v984]);
                const float v1104 = (v1003 + v1103);
                struct loop_v1105_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1105_Type loop_v1105;
                loop_v1105.m_fst = false;
                loop_v1105.m_snd = 0;
                for (std::size_t v1106 = 0; v1106 < v316; ++v1106)
                {
                    const bool v1107 = (loop_v1105.m_snd < 256);
                    bool v1154;
                    bool v1155;
                    size_t v1156;
                    if (v1107)
                    {
                        const float v1125 = std::get<0>(state.m_model.m_matcher.m_peaks[loop_v1105.m_snd]);
                        const float v1126 = std::get<1>(state.m_model.m_matcher.m_peaks[loop_v1105.m_snd]);
                        const bool v1127 = (v1104 < v1125);
                        bool v1151;
                        bool v1152;
                        size_t v1153;
                        if (v1127)
                        {
                            v1151 = true;
                            v1152 = false;
                            v1153 = loop_v1105.m_snd;
                        }
                        else
                        {
                            const float v1128 = (v1125 - v1003);
                            const bool v1129 = (v1128 < 0.0f);
                            float v1131;
                            if (v1129)
                            {
                                const float v1130 = (-v1128);
                                v1131 = v1130;
                            }
                            else
                            {
                                v1131 = v1128;
                            }

                            const bool v1132 = (v1103 < v1131);
                            bool v1133;
                            if (v1132)
                            {
                                v1133 = true;
                            }
                            else
                            {
                                v1133 = false;
                            }

                            bool v1137;
                            if (v1133)
                            {
                                v1137 = true;
                            }
                            else
                            {
                                const float v1134 = (v1126 / v1009);
                                const bool v1135 = (v1134 < 0x83126fp-33f);
                                bool v1136;
                                if (v1135)
                                {
                                    v1136 = true;
                                }
                                else
                                {
                                    v1136 = false;
                                }

                                v1137 = v1136;
                            }

                            const bool v1138 = (v1137 == true);
                            float v1145;
                            if (v1138)
                            {
                                const float v1139 = (-1.0f);
                                v1145 = v1139;
                            }
                            else
                            {
                                const bool v1140 = (v1103 <= 0.0f);
                                float v1144;
                                if (v1140)
                                {
                                    v1144 = v1126;
                                }
                                else
                                {
                                    const float v1141 = (v1131 / v1103);
                                    const float v1142 = (1.0f - v1141);
                                    const float v1143 = (v1126 * v1142);
                                    v1144 = v1143;
                                }

                                v1145 = v1144;
                            }

                            const bool v1146 = (v1009 < v1145);
                            bool v1148;
                            bool v1149;
                            size_t v1150;
                            if (v1146)
                            {
                                v1148 = true;
                                v1149 = true;
                                v1150 = loop_v1105.m_snd;
                            }
                            else
                            {
                                const size_t v1147 = (static_cast<size_t>(loop_v1105.m_snd) + static_cast<size_t>(1));
                                v1148 = false;
                                v1149 = false;
                                v1150 = v1147;
                            }

                            v1151 = v1148;
                            v1152 = v1149;
                            v1153 = v1150;
                        }

                        v1154 = v1151;
                        v1155 = v1152;
                        v1156 = v1153;
                    }
                    else
                    {
                        v1154 = true;
                        v1155 = false;
                        v1156 = loop_v1105.m_snd;
                    }

                    loop_v1105.m_fst = v1155;
                    loop_v1105.m_snd = v1156;
                    if (v1154)
                    {
                        break;
                    }
                }

                const bool v1157 = (loop_v1105.m_fst == true);
                float v1164;
                float v1165;
                if (v1157)
                {
                    v1164 = v1008;
                    v1165 = 0.0f;
                }
                else
                {
                    const float v1158 = (v1002 - v1008);
                    const float v1159 = (1.0f * v1158);
                    const float v1160 = (v1008 + v1159);
                    const float v1161 = (0.0f - v1009);
                    const float v1162 = (input.m_tracking.m_decay * v1161);
                    const float v1163 = (v1009 + v1162);
                    v1164 = v1160;
                    v1165 = v1163;
                }

                const float v1166 = 0.0f;
                std::get<0>(state.m_model.m_atoms.m_entries[v984]) = v1002;
                std::get<1>(state.m_model.m_atoms.m_entries[v984]) = v1003;
                std::get<2>(state.m_model.m_atoms.m_entries[v984]) = v1166;
                std::get<3>(state.m_model.m_atoms.m_entries[v984]) = v1005;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v984])) = v1006;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v984])) = v1007;
                std::get<5>(state.m_model.m_atoms.m_entries[v984]) = v1164;
                std::get<6>(state.m_model.m_atoms.m_entries[v984]) = v1165;
                std::get<7>(state.m_model.m_atoms.m_entries[v984]) = v1010;
            }

        }

        [[maybe_unused]] size_t loop_v1167;
        loop_v1167 = v330;
        for (std::size_t v1168 = 0; v1168 < v316; ++v1168)
        {
            const float v1186 = std::get<0>(state.m_model.m_extraction.m_peaks.m_entries[v1168]);
            const float v1187 = std::get<1>(state.m_model.m_extraction.m_peaks.m_entries[v1168]);
            const float v1188 = std::get<2>(state.m_model.m_extraction.m_peaks.m_entries[v1168]);
            const bool v1206 = state.m_model.m_claimed[v1168];
            const bool v1207 = !v1206;
            bool v1210;
            if (v1207)
            {
                const bool v1208 = (0xa7c5acp-40f <= v1187);
                bool v1209;
                if (v1208)
                {
                    v1209 = true;
                }
                else
                {
                    v1209 = false;
                }

                v1210 = v1209;
            }
            else
            {
                v1210 = false;
            }

            const bool v1211 = (v1210 == true);
            size_t v1246;
            if (v1211)
            {
                const bool v1212 = (loop_v1167 < 512);
                size_t v1245;
                if (v1212)
                {
                    const float v1230 = std::get<0>(state.m_model.m_matcher.m_peaks[v1168]);
                    const float v1232 = (v1187 - 0.0f);
                    const float v1233 = (input.m_tracking.m_attack * v1232);
                    const float v1234 = (0.0f + v1233);
                    const bool v1235 = (0xa7c5acp-40f <= v1234);
                    float v1239;
                    if (v1235)
                    {
                        const float v1236 = (v1187 - 0.0f);
                        const float v1237 = (input.m_tracking.m_attack * v1236);
                        const float v1238 = (0.0f + v1237);
                        v1239 = v1238;
                    }
                    else
                    {
                        v1239 = 0xa7c5acp-40f;
                    }

                    const size_t v1240 = loop_v1167;
                    const float v1241 = 0.0f;
                    const size_t v1242 = 0;
                    const size_t v1243 = 256;
                    std::get<0>(state.m_model.m_atoms.m_entries[v1240]) = v1186;
                    std::get<1>(state.m_model.m_atoms.m_entries[v1240]) = v1230;
                    std::get<2>(state.m_model.m_atoms.m_entries[v1240]) = v1187;
                    std::get<3>(state.m_model.m_atoms.m_entries[v1240]) = v1188;
                    std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1240])) = v1241;
                    std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1240])) = v1242;
                    std::get<5>(state.m_model.m_atoms.m_entries[v1240]) = v1186;
                    std::get<6>(state.m_model.m_atoms.m_entries[v1240]) = v1239;
                    std::get<7>(state.m_model.m_atoms.m_entries[v1240]) = v1243;
                    const size_t v1244 = (static_cast<size_t>(loop_v1167) + static_cast<size_t>(1));
                    v1245 = v1244;
                }
                else
                {
                    v1245 = loop_v1167;
                }

                v1246 = v1245;
            }
            else
            {
                v1246 = loop_v1167;
            }

            loop_v1167 = v1246;
        }

        const size_t v1247 = (static_cast<size_t>(loop_v1167) / static_cast<size_t>(2));
        struct loop_v1248_Type
        {
        };

        [[maybe_unused]] loop_v1248_Type loop_v1248;
        for (std::size_t v1249 = 0; v1249 < v1247; ++v1249)
        {
            const size_t v1250 = (static_cast<size_t>(v1249) + static_cast<size_t>(1));
            const size_t v1251 = (static_cast<size_t>(v1247) - static_cast<size_t>(v1250));
            [[maybe_unused]] size_t loop_v1252;
            loop_v1252 = v1251;
            for (std::size_t v1253 = 0; v1253 < 12; ++v1253)
            {
                const size_t v1254 = (static_cast<size_t>(loop_v1252) * static_cast<size_t>(2));
                const size_t v1255 = (static_cast<size_t>(v1254) + static_cast<size_t>(1));
                const bool v1256 = (v1255 < loop_v1167);
                bool v1401;
                size_t v1402;
                if (v1256)
                {
                    const size_t v1257 = (static_cast<size_t>(v1255) + static_cast<size_t>(1));
                    const bool v1258 = (v1257 < loop_v1167);
                    bool v1399;
                    size_t v1400;
                    if (v1258)
                    {
                        const float v1267 = std::get<6>(state.m_model.m_atoms.m_entries[v1255]);
                        const float v1277 = std::get<6>(state.m_model.m_atoms.m_entries[v1257]);
                        const double v1279 = static_cast<double>(v1267);
                        const bool v1280 = std::isfinite(v1279);
                        const bool v1281 = (v1280 == true);
                        bool v1288;
                        if (v1281)
                        {
                            const double v1282 = static_cast<double>(v1277);
                            const bool v1283 = std::isfinite(v1282);
                            const bool v1284 = !v1283;
                            bool v1287;
                            if (v1284)
                            {
                                v1287 = true;
                            }
                            else
                            {
                                const bool v1285 = (v1277 < v1267);
                                bool v1286;
                                if (v1285)
                                {
                                    v1286 = true;
                                }
                                else
                                {
                                    v1286 = false;
                                }

                                v1287 = v1286;
                            }

                            v1288 = v1287;
                        }
                        else
                        {
                            v1288 = false;
                        }

                        const bool v1289 = (v1288 == true);
                        size_t v1290;
                        if (v1289)
                        {
                            v1290 = v1257;
                        }
                        else
                        {
                            v1290 = v1255;
                        }

                        const float v1299 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1252]);
                        const float v1309 = std::get<6>(state.m_model.m_atoms.m_entries[v1290]);
                        const double v1311 = static_cast<double>(v1299);
                        const bool v1312 = std::isfinite(v1311);
                        const bool v1313 = (v1312 == true);
                        bool v1320;
                        if (v1313)
                        {
                            const double v1314 = static_cast<double>(v1309);
                            const bool v1315 = std::isfinite(v1314);
                            const bool v1316 = !v1315;
                            bool v1319;
                            if (v1316)
                            {
                                v1319 = true;
                            }
                            else
                            {
                                const bool v1317 = (v1309 < v1299);
                                bool v1318;
                                if (v1317)
                                {
                                    v1318 = true;
                                }
                                else
                                {
                                    v1318 = false;
                                }

                                v1319 = v1318;
                            }

                            v1320 = v1319;
                        }
                        else
                        {
                            v1320 = false;
                        }

                        const bool v1321 = (v1320 == true);
                        bool v1343;
                        size_t v1344;
                        if (v1321)
                        {
                            const float v1323 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1324 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1325 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1326 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1327 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1252]));
                            const size_t v1328 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1252]));
                            const float v1329 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1330 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const size_t v1331 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1333 = std::get<0>(state.m_model.m_atoms.m_entries[v1290]);
                            const float v1334 = std::get<1>(state.m_model.m_atoms.m_entries[v1290]);
                            const float v1335 = std::get<2>(state.m_model.m_atoms.m_entries[v1290]);
                            const float v1336 = std::get<3>(state.m_model.m_atoms.m_entries[v1290]);
                            const float v1337 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1290]));
                            const size_t v1338 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1290]));
                            const float v1339 = std::get<5>(state.m_model.m_atoms.m_entries[v1290]);
                            const float v1340 = std::get<6>(state.m_model.m_atoms.m_entries[v1290]);
                            const size_t v1341 = std::get<7>(state.m_model.m_atoms.m_entries[v1290]);
                            const size_t v1342 = loop_v1252;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1342]) = v1333;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1342]) = v1334;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1342]) = v1335;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1342]) = v1336;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1342])) = v1337;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1342])) = v1338;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1342]) = v1339;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1342]) = v1340;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1342]) = v1341;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1290]) = v1323;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1290]) = v1324;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1290]) = v1325;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1290]) = v1326;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1290])) = v1327;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1290])) = v1328;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1290]) = v1329;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1290]) = v1330;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1290]) = v1331;
                            v1343 = false;
                            v1344 = v1290;
                        }
                        else
                        {
                            v1343 = true;
                            v1344 = loop_v1252;
                        }

                        v1399 = v1343;
                        v1400 = v1344;
                    }
                    else
                    {
                        const float v1353 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1252]);
                        const float v1363 = std::get<6>(state.m_model.m_atoms.m_entries[v1255]);
                        const double v1365 = static_cast<double>(v1353);
                        const bool v1366 = std::isfinite(v1365);
                        const bool v1367 = (v1366 == true);
                        bool v1374;
                        if (v1367)
                        {
                            const double v1368 = static_cast<double>(v1363);
                            const bool v1369 = std::isfinite(v1368);
                            const bool v1370 = !v1369;
                            bool v1373;
                            if (v1370)
                            {
                                v1373 = true;
                            }
                            else
                            {
                                const bool v1371 = (v1363 < v1353);
                                bool v1372;
                                if (v1371)
                                {
                                    v1372 = true;
                                }
                                else
                                {
                                    v1372 = false;
                                }

                                v1373 = v1372;
                            }

                            v1374 = v1373;
                        }
                        else
                        {
                            v1374 = false;
                        }

                        const bool v1375 = (v1374 == true);
                        bool v1397;
                        size_t v1398;
                        if (v1375)
                        {
                            const float v1377 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1378 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1379 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1380 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1381 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1252]));
                            const size_t v1382 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1252]));
                            const float v1383 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1384 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const size_t v1385 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v1252]);
                            const float v1387 = std::get<0>(state.m_model.m_atoms.m_entries[v1255]);
                            const float v1388 = std::get<1>(state.m_model.m_atoms.m_entries[v1255]);
                            const float v1389 = std::get<2>(state.m_model.m_atoms.m_entries[v1255]);
                            const float v1390 = std::get<3>(state.m_model.m_atoms.m_entries[v1255]);
                            const float v1391 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1255]));
                            const size_t v1392 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1255]));
                            const float v1393 = std::get<5>(state.m_model.m_atoms.m_entries[v1255]);
                            const float v1394 = std::get<6>(state.m_model.m_atoms.m_entries[v1255]);
                            const size_t v1395 = std::get<7>(state.m_model.m_atoms.m_entries[v1255]);
                            const size_t v1396 = loop_v1252;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1396]) = v1387;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1396]) = v1388;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1396]) = v1389;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1396]) = v1390;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1396])) = v1391;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1396])) = v1392;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1396]) = v1393;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1396]) = v1394;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1396]) = v1395;
                            std::get<0>(state.m_model.m_atoms.m_entries[v1255]) = v1377;
                            std::get<1>(state.m_model.m_atoms.m_entries[v1255]) = v1378;
                            std::get<2>(state.m_model.m_atoms.m_entries[v1255]) = v1379;
                            std::get<3>(state.m_model.m_atoms.m_entries[v1255]) = v1380;
                            std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1255])) = v1381;
                            std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1255])) = v1382;
                            std::get<5>(state.m_model.m_atoms.m_entries[v1255]) = v1383;
                            std::get<6>(state.m_model.m_atoms.m_entries[v1255]) = v1384;
                            std::get<7>(state.m_model.m_atoms.m_entries[v1255]) = v1385;
                            v1397 = false;
                            v1398 = v1255;
                        }
                        else
                        {
                            v1397 = true;
                            v1398 = loop_v1252;
                        }

                        v1399 = v1397;
                        v1400 = v1398;
                    }

                    v1401 = v1399;
                    v1402 = v1400;
                }
                else
                {
                    v1401 = true;
                    v1402 = loop_v1252;
                }

                loop_v1252 = v1402;
                if (v1401)
                {
                    break;
                }
            }

        }

        const size_t v1403 = loop_v1167;
        struct loop_v1404_Type
        {
        };

        [[maybe_unused]] loop_v1404_Type loop_v1404;
        for (std::size_t v1405 = 0; v1405 < v1403; ++v1405)
        {
            const size_t v1406 = (static_cast<size_t>(v1405) + static_cast<size_t>(1));
            const size_t v1407 = (static_cast<size_t>(loop_v1167) - static_cast<size_t>(v1406));
            const bool v1408 = (0 < v1407);
            if (v1408)
            {
                const float v1410 = std::get<0>(state.m_model.m_atoms.m_entries[0]);
                const float v1411 = std::get<1>(state.m_model.m_atoms.m_entries[0]);
                const float v1412 = std::get<2>(state.m_model.m_atoms.m_entries[0]);
                const float v1413 = std::get<3>(state.m_model.m_atoms.m_entries[0]);
                const float v1414 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const size_t v1415 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[0]));
                const float v1416 = std::get<5>(state.m_model.m_atoms.m_entries[0]);
                const float v1417 = std::get<6>(state.m_model.m_atoms.m_entries[0]);
                const size_t v1418 = std::get<7>(state.m_model.m_atoms.m_entries[0]);
                const float v1420 = std::get<0>(state.m_model.m_atoms.m_entries[v1407]);
                const float v1421 = std::get<1>(state.m_model.m_atoms.m_entries[v1407]);
                const float v1422 = std::get<2>(state.m_model.m_atoms.m_entries[v1407]);
                const float v1423 = std::get<3>(state.m_model.m_atoms.m_entries[v1407]);
                const float v1424 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1407]));
                const size_t v1425 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1407]));
                const float v1426 = std::get<5>(state.m_model.m_atoms.m_entries[v1407]);
                const float v1427 = std::get<6>(state.m_model.m_atoms.m_entries[v1407]);
                const size_t v1428 = std::get<7>(state.m_model.m_atoms.m_entries[v1407]);
                const size_t v1429 = 0;
                std::get<0>(state.m_model.m_atoms.m_entries[v1429]) = v1420;
                std::get<1>(state.m_model.m_atoms.m_entries[v1429]) = v1421;
                std::get<2>(state.m_model.m_atoms.m_entries[v1429]) = v1422;
                std::get<3>(state.m_model.m_atoms.m_entries[v1429]) = v1423;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1429])) = v1424;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1429])) = v1425;
                std::get<5>(state.m_model.m_atoms.m_entries[v1429]) = v1426;
                std::get<6>(state.m_model.m_atoms.m_entries[v1429]) = v1427;
                std::get<7>(state.m_model.m_atoms.m_entries[v1429]) = v1428;
                std::get<0>(state.m_model.m_atoms.m_entries[v1407]) = v1410;
                std::get<1>(state.m_model.m_atoms.m_entries[v1407]) = v1411;
                std::get<2>(state.m_model.m_atoms.m_entries[v1407]) = v1412;
                std::get<3>(state.m_model.m_atoms.m_entries[v1407]) = v1413;
                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1407])) = v1414;
                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1407])) = v1415;
                std::get<5>(state.m_model.m_atoms.m_entries[v1407]) = v1416;
                std::get<6>(state.m_model.m_atoms.m_entries[v1407]) = v1417;
                std::get<7>(state.m_model.m_atoms.m_entries[v1407]) = v1418;
                [[maybe_unused]] size_t loop_v1430;
                loop_v1430 = 0;
                for (std::size_t v1431 = 0; v1431 < 12; ++v1431)
                {
                    const size_t v1432 = (static_cast<size_t>(loop_v1430) * static_cast<size_t>(2));
                    const size_t v1433 = (static_cast<size_t>(v1432) + static_cast<size_t>(1));
                    const bool v1434 = (v1433 < v1407);
                    bool v1579;
                    size_t v1580;
                    if (v1434)
                    {
                        const size_t v1435 = (static_cast<size_t>(v1433) + static_cast<size_t>(1));
                        const bool v1436 = (v1435 < v1407);
                        bool v1577;
                        size_t v1578;
                        if (v1436)
                        {
                            const float v1445 = std::get<6>(state.m_model.m_atoms.m_entries[v1433]);
                            const float v1455 = std::get<6>(state.m_model.m_atoms.m_entries[v1435]);
                            const double v1457 = static_cast<double>(v1445);
                            const bool v1458 = std::isfinite(v1457);
                            const bool v1459 = (v1458 == true);
                            bool v1466;
                            if (v1459)
                            {
                                const double v1460 = static_cast<double>(v1455);
                                const bool v1461 = std::isfinite(v1460);
                                const bool v1462 = !v1461;
                                bool v1465;
                                if (v1462)
                                {
                                    v1465 = true;
                                }
                                else
                                {
                                    const bool v1463 = (v1455 < v1445);
                                    bool v1464;
                                    if (v1463)
                                    {
                                        v1464 = true;
                                    }
                                    else
                                    {
                                        v1464 = false;
                                    }

                                    v1465 = v1464;
                                }

                                v1466 = v1465;
                            }
                            else
                            {
                                v1466 = false;
                            }

                            const bool v1467 = (v1466 == true);
                            size_t v1468;
                            if (v1467)
                            {
                                v1468 = v1435;
                            }
                            else
                            {
                                v1468 = v1433;
                            }

                            const float v1477 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1430]);
                            const float v1487 = std::get<6>(state.m_model.m_atoms.m_entries[v1468]);
                            const double v1489 = static_cast<double>(v1477);
                            const bool v1490 = std::isfinite(v1489);
                            const bool v1491 = (v1490 == true);
                            bool v1498;
                            if (v1491)
                            {
                                const double v1492 = static_cast<double>(v1487);
                                const bool v1493 = std::isfinite(v1492);
                                const bool v1494 = !v1493;
                                bool v1497;
                                if (v1494)
                                {
                                    v1497 = true;
                                }
                                else
                                {
                                    const bool v1495 = (v1487 < v1477);
                                    bool v1496;
                                    if (v1495)
                                    {
                                        v1496 = true;
                                    }
                                    else
                                    {
                                        v1496 = false;
                                    }

                                    v1497 = v1496;
                                }

                                v1498 = v1497;
                            }
                            else
                            {
                                v1498 = false;
                            }

                            const bool v1499 = (v1498 == true);
                            bool v1521;
                            size_t v1522;
                            if (v1499)
                            {
                                const float v1501 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1502 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1503 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1504 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1505 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1430]));
                                const size_t v1506 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1430]));
                                const float v1507 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1508 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const size_t v1509 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1511 = std::get<0>(state.m_model.m_atoms.m_entries[v1468]);
                                const float v1512 = std::get<1>(state.m_model.m_atoms.m_entries[v1468]);
                                const float v1513 = std::get<2>(state.m_model.m_atoms.m_entries[v1468]);
                                const float v1514 = std::get<3>(state.m_model.m_atoms.m_entries[v1468]);
                                const float v1515 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1468]));
                                const size_t v1516 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1468]));
                                const float v1517 = std::get<5>(state.m_model.m_atoms.m_entries[v1468]);
                                const float v1518 = std::get<6>(state.m_model.m_atoms.m_entries[v1468]);
                                const size_t v1519 = std::get<7>(state.m_model.m_atoms.m_entries[v1468]);
                                const size_t v1520 = loop_v1430;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1520]) = v1511;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1520]) = v1512;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1520]) = v1513;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1520]) = v1514;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1520])) = v1515;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1520])) = v1516;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1520]) = v1517;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1520]) = v1518;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1520]) = v1519;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1468]) = v1501;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1468]) = v1502;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1468]) = v1503;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1468]) = v1504;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1468])) = v1505;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1468])) = v1506;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1468]) = v1507;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1468]) = v1508;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1468]) = v1509;
                                v1521 = false;
                                v1522 = v1468;
                            }
                            else
                            {
                                v1521 = true;
                                v1522 = loop_v1430;
                            }

                            v1577 = v1521;
                            v1578 = v1522;
                        }
                        else
                        {
                            const float v1531 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1430]);
                            const float v1541 = std::get<6>(state.m_model.m_atoms.m_entries[v1433]);
                            const double v1543 = static_cast<double>(v1531);
                            const bool v1544 = std::isfinite(v1543);
                            const bool v1545 = (v1544 == true);
                            bool v1552;
                            if (v1545)
                            {
                                const double v1546 = static_cast<double>(v1541);
                                const bool v1547 = std::isfinite(v1546);
                                const bool v1548 = !v1547;
                                bool v1551;
                                if (v1548)
                                {
                                    v1551 = true;
                                }
                                else
                                {
                                    const bool v1549 = (v1541 < v1531);
                                    bool v1550;
                                    if (v1549)
                                    {
                                        v1550 = true;
                                    }
                                    else
                                    {
                                        v1550 = false;
                                    }

                                    v1551 = v1550;
                                }

                                v1552 = v1551;
                            }
                            else
                            {
                                v1552 = false;
                            }

                            const bool v1553 = (v1552 == true);
                            bool v1575;
                            size_t v1576;
                            if (v1553)
                            {
                                const float v1555 = std::get<0>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1556 = std::get<1>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1557 = std::get<2>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1558 = std::get<3>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1559 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1430]));
                                const size_t v1560 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[loop_v1430]));
                                const float v1561 = std::get<5>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1562 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const size_t v1563 = std::get<7>(state.m_model.m_atoms.m_entries[loop_v1430]);
                                const float v1565 = std::get<0>(state.m_model.m_atoms.m_entries[v1433]);
                                const float v1566 = std::get<1>(state.m_model.m_atoms.m_entries[v1433]);
                                const float v1567 = std::get<2>(state.m_model.m_atoms.m_entries[v1433]);
                                const float v1568 = std::get<3>(state.m_model.m_atoms.m_entries[v1433]);
                                const float v1569 = std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1433]));
                                const size_t v1570 = std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1433]));
                                const float v1571 = std::get<5>(state.m_model.m_atoms.m_entries[v1433]);
                                const float v1572 = std::get<6>(state.m_model.m_atoms.m_entries[v1433]);
                                const size_t v1573 = std::get<7>(state.m_model.m_atoms.m_entries[v1433]);
                                const size_t v1574 = loop_v1430;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1574]) = v1565;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1574]) = v1566;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1574]) = v1567;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1574]) = v1568;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1574])) = v1569;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1574])) = v1570;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1574]) = v1571;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1574]) = v1572;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1574]) = v1573;
                                std::get<0>(state.m_model.m_atoms.m_entries[v1433]) = v1555;
                                std::get<1>(state.m_model.m_atoms.m_entries[v1433]) = v1556;
                                std::get<2>(state.m_model.m_atoms.m_entries[v1433]) = v1557;
                                std::get<3>(state.m_model.m_atoms.m_entries[v1433]) = v1558;
                                std::get<0>(std::get<4>(state.m_model.m_atoms.m_entries[v1433])) = v1559;
                                std::get<1>(std::get<4>(state.m_model.m_atoms.m_entries[v1433])) = v1560;
                                std::get<5>(state.m_model.m_atoms.m_entries[v1433]) = v1561;
                                std::get<6>(state.m_model.m_atoms.m_entries[v1433]) = v1562;
                                std::get<7>(state.m_model.m_atoms.m_entries[v1433]) = v1563;
                                v1575 = false;
                                v1576 = v1433;
                            }
                            else
                            {
                                v1575 = true;
                                v1576 = loop_v1430;
                            }

                            v1577 = v1575;
                            v1578 = v1576;
                        }

                        v1579 = v1577;
                        v1580 = v1578;
                    }
                    else
                    {
                        v1579 = true;
                        v1580 = loop_v1430;
                    }

                    loop_v1430 = v1580;
                    if (v1579)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1581 = (loop_v1167 < input.m_tracking.m_budget);
        size_t v1582;
        if (v1581)
        {
            v1582 = loop_v1167;
        }
        else
        {
            v1582 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1583;
        loop_v1583 = 0;
        for (std::size_t v1584 = 0; v1584 < v1582; ++v1584)
        {
            const bool v1585 = (loop_v1583 < 256);
            bool v1621;
            size_t v1622;
            if (v1585)
            {
                const float v1610 = std::get<6>(state.m_model.m_atoms.m_entries[loop_v1583]);
                const double v1612 = static_cast<double>(v1610);
                const bool v1613 = std::isfinite(v1612);
                bool v1616;
                if (v1613)
                {
                    const bool v1614 = (0xa7c5acp-40f <= v1610);
                    bool v1615;
                    if (v1614)
                    {
                        v1615 = true;
                    }
                    else
                    {
                        v1615 = false;
                    }

                    v1616 = v1615;
                }
                else
                {
                    v1616 = false;
                }

                const bool v1617 = (v1616 == true);
                bool v1619;
                size_t v1620;
                if (v1617)
                {
                    const size_t v1618 = (static_cast<size_t>(loop_v1583) + static_cast<size_t>(1));
                    v1619 = false;
                    v1620 = v1618;
                }
                else
                {
                    v1619 = true;
                    v1620 = loop_v1583;
                }

                v1621 = v1619;
                v1622 = v1620;
            }
            else
            {
                v1621 = true;
                v1622 = loop_v1583;
            }

            loop_v1583 = v1622;
            if (v1621)
            {
                break;
            }
        }

        const size_t v1623 = loop_v1583;
        state.m_model.m_count = v1623;
        struct loop_v1624_Type
        {
        };

        [[maybe_unused]] loop_v1624_Type loop_v1624;
        for (std::size_t v1625 = 0; v1625 < 256; ++v1625)
        {
            const size_t v1626 = 256;
            state.m_previousToCurrent[v1625] = v1626;
        }

        const size_t v1640 = state.m_model.m_count;
        struct loop_v1645_Type
        {
        };

        [[maybe_unused]] loop_v1645_Type loop_v1645;
        for (std::size_t v1646 = 0; v1646 < v1640; ++v1646)
        {
            const size_t v1673 = std::get<7>(state.m_model.m_atoms.m_entries[v1646]);
            const bool v1674 = (v1673 < 256);
            if (v1674)
            {
                state.m_previousToCurrent[v1673] = v1646;
            }
            else
            {
            }

        }

    }

};
