#pragma once

// Generated from DSP.SpectralModel.analyze. Do not edit.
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
struct SpectralModel32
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
            std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, double>, 512> m_entries;
        } m_atoms;

        size_t m_count;
        std::array<float, 2048> m_residual;
        std::array<float, 2048> m_binLogFrequencies;
        std::array<bool, 256> m_claimed;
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
            std::array<float, 4> m_linearFrequency;
            std::array<float, 4> m_attack;
            std::array<float, 4> m_decay;
            std::array<float, 4> m_portamento;
            std::array<float, 4> m_density;
        } m_tracking;

    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = 0;
        state.m_extraction.m_count = v0;
        const size_t v7 = 2048;
        std::array<float, 2048> v8;
        for (std::size_t v9 = 0; v9 < v7; ++v9)
        {
            const float v10 = state.m_extraction.m_spectrum.m_real[v9];
            const float v11 = state.m_extraction.m_spectrum.m_real[v9];
            const float v12 = (v10 * v11);
            const float v13 = state.m_extraction.m_spectrum.m_imag[v9];
            const float v14 = state.m_extraction.m_spectrum.m_imag[v9];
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
                            const float v97 = state.m_extraction.m_hann.m_real[0];
                            const float v98 = state.m_extraction.m_hann.m_imag[0];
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
                                    const float v105 = state.m_extraction.m_hann.m_real[v100];
                                    const float v106 = (1.0f - v104);
                                    const float v107 = (v105 * v106);
                                    const float v108 = state.m_extraction.m_hann.m_real[v102];
                                    const float v109 = (v108 * v104);
                                    const float v110 = (v107 + v109);
                                    const float v111 = state.m_extraction.m_hann.m_imag[v100];
                                    const float v112 = (1.0f - v104);
                                    const float v113 = (v111 * v112);
                                    const float v114 = state.m_extraction.m_hann.m_imag[v102];
                                    const float v115 = (v114 * v104);
                                    const float v116 = (v113 + v115);
                                    v119 = v110;
                                    v120 = v116;
                                }
                                else
                                {
                                    const float v117 = state.m_extraction.m_hann.m_real[4096];
                                    const float v118 = state.m_extraction.m_hann.m_imag[4096];
                                    v119 = v117;
                                    v120 = v118;
                                }

                                v123 = v119;
                                v124 = v120;
                            }
                            else
                            {
                                const float v121 = state.m_extraction.m_hann.m_real[0];
                                const float v122 = state.m_extraction.m_hann.m_imag[0];
                                v123 = v121;
                                v124 = v122;
                            }

                            v125 = v123;
                            v126 = v124;
                        }

                        const float v133 = state.m_extraction.m_spectrum.m_real[v82];
                        const float v134 = state.m_extraction.m_spectrum.m_imag[v82];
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
                                const float v207 = state.m_extraction.m_hann.m_real[0];
                                const float v208 = state.m_extraction.m_hann.m_imag[0];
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
                                        const float v215 = state.m_extraction.m_hann.m_real[v210];
                                        const float v216 = (1.0f - v214);
                                        const float v217 = (v215 * v216);
                                        const float v218 = state.m_extraction.m_hann.m_real[v212];
                                        const float v219 = (v218 * v214);
                                        const float v220 = (v217 + v219);
                                        const float v221 = state.m_extraction.m_hann.m_imag[v210];
                                        const float v222 = (1.0f - v214);
                                        const float v223 = (v221 * v222);
                                        const float v224 = state.m_extraction.m_hann.m_imag[v212];
                                        const float v225 = (v224 * v214);
                                        const float v226 = (v223 + v225);
                                        v229 = v220;
                                        v230 = v226;
                                    }
                                    else
                                    {
                                        const float v227 = state.m_extraction.m_hann.m_real[4096];
                                        const float v228 = state.m_extraction.m_hann.m_imag[4096];
                                        v229 = v227;
                                        v230 = v228;
                                    }

                                    v233 = v229;
                                    v234 = v230;
                                }
                                else
                                {
                                    const float v231 = state.m_extraction.m_hann.m_real[0];
                                    const float v232 = state.m_extraction.m_hann.m_imag[0];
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
                            const float v243 = (state.m_extraction.m_spectrum.m_real[v192] + v239);
                            state.m_extraction.m_spectrum.m_real[v192] = v243;
                            const float v244 = (state.m_extraction.m_spectrum.m_imag[v192] + v242);
                            state.m_extraction.m_spectrum.m_imag[v192] = v244;
                        }
                        else
                        {
                        }

                    }

                    const size_t v250 = state.m_extraction.m_count;
                    const bool v251 = (v250 < 1023);
                    if (v251)
                    {
                        std::get<0>(state.m_extraction.m_peaks.m_entries[v250]) = v155;
                        std::get<1>(state.m_extraction.m_peaks.m_entries[v250]) = v160;
                        std::get<2>(state.m_extraction.m_peaks.m_entries[v250]) = v161;
                        const size_t v252 = (static_cast<size_t>(v250) + static_cast<size_t>(1));
                        state.m_extraction.m_count = v252;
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

        struct loop_v253_Type
        {
        };

        [[maybe_unused]] loop_v253_Type loop_v253;
        for (std::size_t v254 = 0; v254 < 2048; ++v254)
        {
            const float v272 = state.m_binLogFrequencies[v254];
            const bool v273 = (v272 <= 0.0f);
            float v322;
            if (v273)
            {
                const double v274 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                const bool v275 = (0x119799812dea11p-92 <= v274);
                double v277;
                if (v275)
                {
                    const double v276 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                    v277 = v276;
                }
                else
                {
                    v277 = 0x119799812dea11p-92;
                }

                const float v278 = static_cast<float>(v277);
                v322 = v278;
            }
            else
            {
                const bool v279 = (0xc00000p-21f < v272);
                float v321;
                if (v279)
                {
                    const double v280 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                    const bool v281 = (0x119799812dea11p-92 <= v280);
                    double v283;
                    if (v281)
                    {
                        const double v282 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                        v283 = v282;
                    }
                    else
                    {
                        v283 = 0x119799812dea11p-92;
                    }

                    const float v284 = static_cast<float>(v283);
                    v321 = v284;
                }
                else
                {
                    const bool v285 = (v272 <= 0x800000p-22f);
                    float v294;
                    size_t v295;
                    if (v285)
                    {
                        const float v286 = (v272 / 0x800000p-22f);
                        v294 = v286;
                        v295 = 0;
                    }
                    else
                    {
                        const bool v287 = (v272 <= 0x800000p-21f);
                        float v292;
                        size_t v293;
                        if (v287)
                        {
                            const float v288 = (v272 - 0x800000p-22f);
                            const float v289 = (v288 / 0x800000p-22f);
                            v292 = v289;
                            v293 = 1;
                        }
                        else
                        {
                            const float v290 = (v272 - 0x800000p-21f);
                            const float v291 = (v290 / 0x800000p-22f);
                            v292 = v291;
                            v293 = 2;
                        }

                        v294 = v292;
                        v295 = v293;
                    }

                    const double v296 = static_cast<double>(input.m_tracking.m_linearFrequency[v295]);
                    const bool v297 = (0x119799812dea11p-92 <= v296);
                    double v299;
                    if (v297)
                    {
                        const double v298 = static_cast<double>(input.m_tracking.m_linearFrequency[v295]);
                        v299 = v298;
                    }
                    else
                    {
                        v299 = 0x119799812dea11p-92;
                    }

                    const bool v300 = (v295 < 3);
                    size_t v302;
                    if (v300)
                    {
                        const size_t v301 = (static_cast<size_t>(v295) + static_cast<size_t>(1));
                        v302 = v301;
                    }
                    else
                    {
                        v302 = 0;
                    }

                    const double v303 = static_cast<double>(input.m_tracking.m_linearFrequency[v302]);
                    const bool v304 = (0x119799812dea11p-92 <= v303);
                    double v309;
                    if (v304)
                    {
                        const bool v305 = (v295 < 3);
                        size_t v307;
                        if (v305)
                        {
                            const size_t v306 = (static_cast<size_t>(v295) + static_cast<size_t>(1));
                            v307 = v306;
                        }
                        else
                        {
                            v307 = 0;
                        }

                        const double v308 = static_cast<double>(input.m_tracking.m_linearFrequency[v307]);
                        v309 = v308;
                    }
                    else
                    {
                        v309 = 0x119799812dea11p-92;
                    }

                    const bool v310 = (v299 == v309);
                    const bool v311 = (v310 == true);
                    float v320;
                    if (v311)
                    {
                        const float v312 = static_cast<float>(v299);
                        v320 = v312;
                    }
                    else
                    {
                        const double v313 = static_cast<double>(v294);
                        const double v314 = (v309 / v299);
                        const double v315 = std::log(v314);
                        const double v316 = (v313 * v315);
                        const double v317 = std::exp(v316);
                        const double v318 = (v299 * v317);
                        const float v319 = static_cast<float>(v318);
                        v320 = v319;
                    }

                    v321 = v320;
                }

                v322 = v321;
            }

            const float v323 = (v272 * v322);
            const float v324 = (v323 * 0x800000p-21f);
            const float v325 = std::floor(v324);
            const double v326 = static_cast<double>(v325);
            const std::int64_t v327 = CodegenInteger::SaturatingFromFloat(v326);
            const std::int64_t v328 = CodegenInteger::FloorMod(v327, static_cast<std::int64_t>(4LL));
            const float v329 = (v324 - v325);
            const size_t v330 = static_cast<size_t>(v328);
            const float v348 = state.m_extraction.m_spectrum.m_real[v254];
            const float v349 = state.m_extraction.m_spectrum.m_real[v254];
            const float v350 = (v348 * v349);
            const float v351 = state.m_extraction.m_spectrum.m_imag[v254];
            const float v352 = state.m_extraction.m_spectrum.m_imag[v254];
            const float v353 = (v351 * v352);
            const float v354 = (v350 + v353);
            const float v355 = std::sqrt(v354);
            const float v373 = state.m_residual[v254];
            const float v374 = state.m_residual[v254];
            const bool v375 = (v374 < v355);
            float v426;
            if (v375)
            {
                const double v376 = static_cast<double>(input.m_tracking.m_attack[v330]);
                const bool v377 = (0x119799812dea11p-92 <= v376);
                double v379;
                if (v377)
                {
                    const double v378 = static_cast<double>(input.m_tracking.m_attack[v330]);
                    v379 = v378;
                }
                else
                {
                    v379 = 0x119799812dea11p-92;
                }

                const bool v380 = (v330 < 3);
                size_t v382;
                if (v380)
                {
                    const size_t v381 = (static_cast<size_t>(v330) + static_cast<size_t>(1));
                    v382 = v381;
                }
                else
                {
                    v382 = 0;
                }

                const double v383 = static_cast<double>(input.m_tracking.m_attack[v382]);
                const bool v384 = (0x119799812dea11p-92 <= v383);
                double v389;
                if (v384)
                {
                    const bool v385 = (v330 < 3);
                    size_t v387;
                    if (v385)
                    {
                        const size_t v386 = (static_cast<size_t>(v330) + static_cast<size_t>(1));
                        v387 = v386;
                    }
                    else
                    {
                        v387 = 0;
                    }

                    const double v388 = static_cast<double>(input.m_tracking.m_attack[v387]);
                    v389 = v388;
                }
                else
                {
                    v389 = 0x119799812dea11p-92;
                }

                const bool v390 = (v379 == v389);
                const bool v391 = (v390 == true);
                float v400;
                if (v391)
                {
                    const float v392 = static_cast<float>(v379);
                    v400 = v392;
                }
                else
                {
                    const double v393 = static_cast<double>(v329);
                    const double v394 = (v389 / v379);
                    const double v395 = std::log(v394);
                    const double v396 = (v393 * v395);
                    const double v397 = std::exp(v396);
                    const double v398 = (v379 * v397);
                    const float v399 = static_cast<float>(v398);
                    v400 = v399;
                }

                v426 = v400;
            }
            else
            {
                const double v401 = static_cast<double>(input.m_tracking.m_decay[v330]);
                const bool v402 = (0x119799812dea11p-92 <= v401);
                double v404;
                if (v402)
                {
                    const double v403 = static_cast<double>(input.m_tracking.m_decay[v330]);
                    v404 = v403;
                }
                else
                {
                    v404 = 0x119799812dea11p-92;
                }

                const bool v405 = (v330 < 3);
                size_t v407;
                if (v405)
                {
                    const size_t v406 = (static_cast<size_t>(v330) + static_cast<size_t>(1));
                    v407 = v406;
                }
                else
                {
                    v407 = 0;
                }

                const double v408 = static_cast<double>(input.m_tracking.m_decay[v407]);
                const bool v409 = (0x119799812dea11p-92 <= v408);
                double v414;
                if (v409)
                {
                    const bool v410 = (v330 < 3);
                    size_t v412;
                    if (v410)
                    {
                        const size_t v411 = (static_cast<size_t>(v330) + static_cast<size_t>(1));
                        v412 = v411;
                    }
                    else
                    {
                        v412 = 0;
                    }

                    const double v413 = static_cast<double>(input.m_tracking.m_decay[v412]);
                    v414 = v413;
                }
                else
                {
                    v414 = 0x119799812dea11p-92;
                }

                const bool v415 = (v404 == v414);
                const bool v416 = (v415 == true);
                float v425;
                if (v416)
                {
                    const float v417 = static_cast<float>(v404);
                    v425 = v417;
                }
                else
                {
                    const double v418 = static_cast<double>(v329);
                    const double v419 = (v414 / v404);
                    const double v420 = std::log(v419);
                    const double v421 = (v418 * v420);
                    const double v422 = std::exp(v421);
                    const double v423 = (v404 * v422);
                    const float v424 = static_cast<float>(v423);
                    v425 = v424;
                }

                v426 = v425;
            }

            const float v427 = state.m_residual[v254];
            const float v428 = (v355 - v427);
            const float v429 = (v426 * v428);
            const float v430 = (v373 + v429);
            state.m_residual[v254] = v430;
        }

        const size_t v436 = state.m_extraction.m_count;
        const bool v448 = (v436 < input.m_tracking.m_budget);
        size_t v449;
        if (v448)
        {
            v449 = v436;
        }
        else
        {
            v449 = input.m_tracking.m_budget;
        }

        const size_t v463 = state.m_count;
        const bool v467 = (input.m_tracking.m_budget < v436);
        size_t v468;
        if (v467)
        {
            v468 = v436;
        }
        else
        {
            v468 = 0;
        }

        const size_t v469 = (static_cast<size_t>(v468) / static_cast<size_t>(2));
        struct loop_v470_Type
        {
        };

        [[maybe_unused]] loop_v470_Type loop_v470;
        for (std::size_t v471 = 0; v471 < v469; ++v471)
        {
            const size_t v472 = (static_cast<size_t>(v471) + static_cast<size_t>(1));
            const size_t v473 = (static_cast<size_t>(v469) - static_cast<size_t>(v472));
            [[maybe_unused]] size_t loop_v474;
            loop_v474 = v473;
            for (std::size_t v475 = 0; v475 < 12; ++v475)
            {
                const size_t v476 = (static_cast<size_t>(loop_v474) * static_cast<size_t>(2));
                const size_t v477 = (static_cast<size_t>(v476) + static_cast<size_t>(1));
                const bool v478 = (v477 < v468);
                bool v539;
                size_t v540;
                if (v478)
                {
                    const size_t v479 = (static_cast<size_t>(v477) + static_cast<size_t>(1));
                    const bool v480 = (v479 < v468);
                    bool v537;
                    size_t v538;
                    if (v480)
                    {
                        const float v483 = std::get<1>(state.m_extraction.m_peaks.m_entries[v477]);
                        const float v487 = std::get<1>(state.m_extraction.m_peaks.m_entries[v479]);
                        const bool v489 = (v487 < v483);
                        bool v490;
                        if (v489)
                        {
                            v490 = true;
                        }
                        else
                        {
                            v490 = false;
                        }

                        const bool v491 = (v490 == true);
                        size_t v492;
                        if (v491)
                        {
                            v492 = v479;
                        }
                        else
                        {
                            v492 = v477;
                        }

                        const float v495 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                        const float v499 = std::get<1>(state.m_extraction.m_peaks.m_entries[v492]);
                        const bool v501 = (v499 < v495);
                        bool v502;
                        if (v501)
                        {
                            v502 = true;
                        }
                        else
                        {
                            v502 = false;
                        }

                        const bool v503 = (v502 == true);
                        bool v513;
                        size_t v514;
                        if (v503)
                        {
                            const float v505 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                            const float v506 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                            const float v507 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                            const float v509 = std::get<0>(state.m_extraction.m_peaks.m_entries[v492]);
                            const float v510 = std::get<1>(state.m_extraction.m_peaks.m_entries[v492]);
                            const float v511 = std::get<2>(state.m_extraction.m_peaks.m_entries[v492]);
                            const size_t v512 = loop_v474;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v512]) = v509;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v512]) = v510;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v512]) = v511;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v492]) = v505;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v492]) = v506;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v492]) = v507;
                            v513 = false;
                            v514 = v492;
                        }
                        else
                        {
                            v513 = true;
                            v514 = loop_v474;
                        }

                        v537 = v513;
                        v538 = v514;
                    }
                    else
                    {
                        const float v517 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                        const float v521 = std::get<1>(state.m_extraction.m_peaks.m_entries[v477]);
                        const bool v523 = (v521 < v517);
                        bool v524;
                        if (v523)
                        {
                            v524 = true;
                        }
                        else
                        {
                            v524 = false;
                        }

                        const bool v525 = (v524 == true);
                        bool v535;
                        size_t v536;
                        if (v525)
                        {
                            const float v527 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                            const float v528 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                            const float v529 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v474]);
                            const float v531 = std::get<0>(state.m_extraction.m_peaks.m_entries[v477]);
                            const float v532 = std::get<1>(state.m_extraction.m_peaks.m_entries[v477]);
                            const float v533 = std::get<2>(state.m_extraction.m_peaks.m_entries[v477]);
                            const size_t v534 = loop_v474;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v534]) = v531;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v534]) = v532;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v534]) = v533;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v477]) = v527;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v477]) = v528;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v477]) = v529;
                            v535 = false;
                            v536 = v477;
                        }
                        else
                        {
                            v535 = true;
                            v536 = loop_v474;
                        }

                        v537 = v535;
                        v538 = v536;
                    }

                    v539 = v537;
                    v540 = v538;
                }
                else
                {
                    v539 = true;
                    v540 = loop_v474;
                }

                loop_v474 = v540;
                if (v539)
                {
                    break;
                }
            }

        }

        struct loop_v541_Type
        {
        };

        [[maybe_unused]] loop_v541_Type loop_v541;
        for (std::size_t v542 = 0; v542 < v468; ++v542)
        {
            const size_t v543 = (static_cast<size_t>(v542) + static_cast<size_t>(1));
            const size_t v544 = (static_cast<size_t>(v468) - static_cast<size_t>(v543));
            const bool v545 = (0 < v544);
            if (v545)
            {
                const float v547 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v548 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v549 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v551 = std::get<0>(state.m_extraction.m_peaks.m_entries[v544]);
                const float v552 = std::get<1>(state.m_extraction.m_peaks.m_entries[v544]);
                const float v553 = std::get<2>(state.m_extraction.m_peaks.m_entries[v544]);
                const size_t v554 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v554]) = v551;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v554]) = v552;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v554]) = v553;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v544]) = v547;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v544]) = v548;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v544]) = v549;
                [[maybe_unused]] size_t loop_v555;
                loop_v555 = 0;
                for (std::size_t v556 = 0; v556 < 12; ++v556)
                {
                    const size_t v557 = (static_cast<size_t>(loop_v555) * static_cast<size_t>(2));
                    const size_t v558 = (static_cast<size_t>(v557) + static_cast<size_t>(1));
                    const bool v559 = (v558 < v544);
                    bool v620;
                    size_t v621;
                    if (v559)
                    {
                        const size_t v560 = (static_cast<size_t>(v558) + static_cast<size_t>(1));
                        const bool v561 = (v560 < v544);
                        bool v618;
                        size_t v619;
                        if (v561)
                        {
                            const float v564 = std::get<1>(state.m_extraction.m_peaks.m_entries[v558]);
                            const float v568 = std::get<1>(state.m_extraction.m_peaks.m_entries[v560]);
                            const bool v570 = (v568 < v564);
                            bool v571;
                            if (v570)
                            {
                                v571 = true;
                            }
                            else
                            {
                                v571 = false;
                            }

                            const bool v572 = (v571 == true);
                            size_t v573;
                            if (v572)
                            {
                                v573 = v560;
                            }
                            else
                            {
                                v573 = v558;
                            }

                            const float v576 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                            const float v580 = std::get<1>(state.m_extraction.m_peaks.m_entries[v573]);
                            const bool v582 = (v580 < v576);
                            bool v583;
                            if (v582)
                            {
                                v583 = true;
                            }
                            else
                            {
                                v583 = false;
                            }

                            const bool v584 = (v583 == true);
                            bool v594;
                            size_t v595;
                            if (v584)
                            {
                                const float v586 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                                const float v587 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                                const float v588 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                                const float v590 = std::get<0>(state.m_extraction.m_peaks.m_entries[v573]);
                                const float v591 = std::get<1>(state.m_extraction.m_peaks.m_entries[v573]);
                                const float v592 = std::get<2>(state.m_extraction.m_peaks.m_entries[v573]);
                                const size_t v593 = loop_v555;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v593]) = v590;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v593]) = v591;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v593]) = v592;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v573]) = v586;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v573]) = v587;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v573]) = v588;
                                v594 = false;
                                v595 = v573;
                            }
                            else
                            {
                                v594 = true;
                                v595 = loop_v555;
                            }

                            v618 = v594;
                            v619 = v595;
                        }
                        else
                        {
                            const float v598 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                            const float v602 = std::get<1>(state.m_extraction.m_peaks.m_entries[v558]);
                            const bool v604 = (v602 < v598);
                            bool v605;
                            if (v604)
                            {
                                v605 = true;
                            }
                            else
                            {
                                v605 = false;
                            }

                            const bool v606 = (v605 == true);
                            bool v616;
                            size_t v617;
                            if (v606)
                            {
                                const float v608 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                                const float v609 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                                const float v610 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v555]);
                                const float v612 = std::get<0>(state.m_extraction.m_peaks.m_entries[v558]);
                                const float v613 = std::get<1>(state.m_extraction.m_peaks.m_entries[v558]);
                                const float v614 = std::get<2>(state.m_extraction.m_peaks.m_entries[v558]);
                                const size_t v615 = loop_v555;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v615]) = v612;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v615]) = v613;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v615]) = v614;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v558]) = v608;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v558]) = v609;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v558]) = v610;
                                v616 = false;
                                v617 = v558;
                            }
                            else
                            {
                                v616 = true;
                                v617 = loop_v555;
                            }

                            v618 = v616;
                            v619 = v617;
                        }

                        v620 = v618;
                        v621 = v619;
                    }
                    else
                    {
                        v620 = true;
                        v621 = loop_v555;
                    }

                    loop_v555 = v621;
                    if (v620)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v622 = (static_cast<size_t>(v449) / static_cast<size_t>(2));
        struct loop_v623_Type
        {
        };

        [[maybe_unused]] loop_v623_Type loop_v623;
        for (std::size_t v624 = 0; v624 < v622; ++v624)
        {
            const size_t v625 = (static_cast<size_t>(v624) + static_cast<size_t>(1));
            const size_t v626 = (static_cast<size_t>(v622) - static_cast<size_t>(v625));
            [[maybe_unused]] size_t loop_v627;
            loop_v627 = v626;
            for (std::size_t v628 = 0; v628 < 12; ++v628)
            {
                const size_t v629 = (static_cast<size_t>(loop_v627) * static_cast<size_t>(2));
                const size_t v630 = (static_cast<size_t>(v629) + static_cast<size_t>(1));
                const bool v631 = (v630 < v449);
                bool v692;
                size_t v693;
                if (v631)
                {
                    const size_t v632 = (static_cast<size_t>(v630) + static_cast<size_t>(1));
                    const bool v633 = (v632 < v449);
                    bool v690;
                    size_t v691;
                    if (v633)
                    {
                        const float v635 = std::get<0>(state.m_extraction.m_peaks.m_entries[v630]);
                        const float v639 = std::get<0>(state.m_extraction.m_peaks.m_entries[v632]);
                        const bool v642 = (v635 < v639);
                        bool v643;
                        if (v642)
                        {
                            v643 = true;
                        }
                        else
                        {
                            v643 = false;
                        }

                        const bool v644 = (v643 == true);
                        size_t v645;
                        if (v644)
                        {
                            v645 = v632;
                        }
                        else
                        {
                            v645 = v630;
                        }

                        const float v647 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                        const float v651 = std::get<0>(state.m_extraction.m_peaks.m_entries[v645]);
                        const bool v654 = (v647 < v651);
                        bool v655;
                        if (v654)
                        {
                            v655 = true;
                        }
                        else
                        {
                            v655 = false;
                        }

                        const bool v656 = (v655 == true);
                        bool v666;
                        size_t v667;
                        if (v656)
                        {
                            const float v658 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                            const float v659 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                            const float v660 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                            const float v662 = std::get<0>(state.m_extraction.m_peaks.m_entries[v645]);
                            const float v663 = std::get<1>(state.m_extraction.m_peaks.m_entries[v645]);
                            const float v664 = std::get<2>(state.m_extraction.m_peaks.m_entries[v645]);
                            const size_t v665 = loop_v627;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v665]) = v662;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v665]) = v663;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v665]) = v664;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v645]) = v658;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v645]) = v659;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v645]) = v660;
                            v666 = false;
                            v667 = v645;
                        }
                        else
                        {
                            v666 = true;
                            v667 = loop_v627;
                        }

                        v690 = v666;
                        v691 = v667;
                    }
                    else
                    {
                        const float v669 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                        const float v673 = std::get<0>(state.m_extraction.m_peaks.m_entries[v630]);
                        const bool v676 = (v669 < v673);
                        bool v677;
                        if (v676)
                        {
                            v677 = true;
                        }
                        else
                        {
                            v677 = false;
                        }

                        const bool v678 = (v677 == true);
                        bool v688;
                        size_t v689;
                        if (v678)
                        {
                            const float v680 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                            const float v681 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                            const float v682 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v627]);
                            const float v684 = std::get<0>(state.m_extraction.m_peaks.m_entries[v630]);
                            const float v685 = std::get<1>(state.m_extraction.m_peaks.m_entries[v630]);
                            const float v686 = std::get<2>(state.m_extraction.m_peaks.m_entries[v630]);
                            const size_t v687 = loop_v627;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v687]) = v684;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v687]) = v685;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v687]) = v686;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v630]) = v680;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v630]) = v681;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v630]) = v682;
                            v688 = false;
                            v689 = v630;
                        }
                        else
                        {
                            v688 = true;
                            v689 = loop_v627;
                        }

                        v690 = v688;
                        v691 = v689;
                    }

                    v692 = v690;
                    v693 = v691;
                }
                else
                {
                    v692 = true;
                    v693 = loop_v627;
                }

                loop_v627 = v693;
                if (v692)
                {
                    break;
                }
            }

        }

        struct loop_v694_Type
        {
        };

        [[maybe_unused]] loop_v694_Type loop_v694;
        for (std::size_t v695 = 0; v695 < v449; ++v695)
        {
            const size_t v696 = (static_cast<size_t>(v695) + static_cast<size_t>(1));
            const size_t v697 = (static_cast<size_t>(v449) - static_cast<size_t>(v696));
            const bool v698 = (0 < v697);
            if (v698)
            {
                const float v700 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v701 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v702 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v704 = std::get<0>(state.m_extraction.m_peaks.m_entries[v697]);
                const float v705 = std::get<1>(state.m_extraction.m_peaks.m_entries[v697]);
                const float v706 = std::get<2>(state.m_extraction.m_peaks.m_entries[v697]);
                const size_t v707 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v707]) = v704;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v707]) = v705;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v707]) = v706;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v697]) = v700;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v697]) = v701;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v697]) = v702;
                [[maybe_unused]] size_t loop_v708;
                loop_v708 = 0;
                for (std::size_t v709 = 0; v709 < 12; ++v709)
                {
                    const size_t v710 = (static_cast<size_t>(loop_v708) * static_cast<size_t>(2));
                    const size_t v711 = (static_cast<size_t>(v710) + static_cast<size_t>(1));
                    const bool v712 = (v711 < v697);
                    bool v773;
                    size_t v774;
                    if (v712)
                    {
                        const size_t v713 = (static_cast<size_t>(v711) + static_cast<size_t>(1));
                        const bool v714 = (v713 < v697);
                        bool v771;
                        size_t v772;
                        if (v714)
                        {
                            const float v716 = std::get<0>(state.m_extraction.m_peaks.m_entries[v711]);
                            const float v720 = std::get<0>(state.m_extraction.m_peaks.m_entries[v713]);
                            const bool v723 = (v716 < v720);
                            bool v724;
                            if (v723)
                            {
                                v724 = true;
                            }
                            else
                            {
                                v724 = false;
                            }

                            const bool v725 = (v724 == true);
                            size_t v726;
                            if (v725)
                            {
                                v726 = v713;
                            }
                            else
                            {
                                v726 = v711;
                            }

                            const float v728 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                            const float v732 = std::get<0>(state.m_extraction.m_peaks.m_entries[v726]);
                            const bool v735 = (v728 < v732);
                            bool v736;
                            if (v735)
                            {
                                v736 = true;
                            }
                            else
                            {
                                v736 = false;
                            }

                            const bool v737 = (v736 == true);
                            bool v747;
                            size_t v748;
                            if (v737)
                            {
                                const float v739 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                                const float v740 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                                const float v741 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                                const float v743 = std::get<0>(state.m_extraction.m_peaks.m_entries[v726]);
                                const float v744 = std::get<1>(state.m_extraction.m_peaks.m_entries[v726]);
                                const float v745 = std::get<2>(state.m_extraction.m_peaks.m_entries[v726]);
                                const size_t v746 = loop_v708;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v746]) = v743;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v746]) = v744;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v746]) = v745;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v726]) = v739;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v726]) = v740;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v726]) = v741;
                                v747 = false;
                                v748 = v726;
                            }
                            else
                            {
                                v747 = true;
                                v748 = loop_v708;
                            }

                            v771 = v747;
                            v772 = v748;
                        }
                        else
                        {
                            const float v750 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                            const float v754 = std::get<0>(state.m_extraction.m_peaks.m_entries[v711]);
                            const bool v757 = (v750 < v754);
                            bool v758;
                            if (v757)
                            {
                                v758 = true;
                            }
                            else
                            {
                                v758 = false;
                            }

                            const bool v759 = (v758 == true);
                            bool v769;
                            size_t v770;
                            if (v759)
                            {
                                const float v761 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                                const float v762 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                                const float v763 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v708]);
                                const float v765 = std::get<0>(state.m_extraction.m_peaks.m_entries[v711]);
                                const float v766 = std::get<1>(state.m_extraction.m_peaks.m_entries[v711]);
                                const float v767 = std::get<2>(state.m_extraction.m_peaks.m_entries[v711]);
                                const size_t v768 = loop_v708;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v768]) = v765;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v768]) = v766;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v768]) = v767;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v711]) = v761;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v711]) = v762;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v711]) = v763;
                                v769 = false;
                                v770 = v711;
                            }
                            else
                            {
                                v769 = true;
                                v770 = loop_v708;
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
                        v774 = loop_v708;
                    }

                    loop_v708 = v774;
                    if (v773)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v775 = (static_cast<size_t>(v463) / static_cast<size_t>(2));
        struct loop_v776_Type
        {
        };

        [[maybe_unused]] loop_v776_Type loop_v776;
        for (std::size_t v777 = 0; v777 < v775; ++v777)
        {
            const size_t v778 = (static_cast<size_t>(v777) + static_cast<size_t>(1));
            const size_t v779 = (static_cast<size_t>(v775) - static_cast<size_t>(v778));
            [[maybe_unused]] size_t loop_v780;
            loop_v780 = v779;
            for (std::size_t v781 = 0; v781 < 12; ++v781)
            {
                const size_t v782 = (static_cast<size_t>(loop_v780) * static_cast<size_t>(2));
                const size_t v783 = (static_cast<size_t>(v782) + static_cast<size_t>(1));
                const bool v784 = (v783 < v463);
                bool v905;
                size_t v906;
                if (v784)
                {
                    const size_t v785 = (static_cast<size_t>(v783) + static_cast<size_t>(1));
                    const bool v786 = (v785 < v463);
                    bool v903;
                    size_t v904;
                    if (v786)
                    {
                        const float v789 = std::get<1>(state.m_atoms.m_entries[v783]);
                        const float v799 = std::get<1>(state.m_atoms.m_entries[v785]);
                        const bool v807 = (v789 < v799);
                        bool v808;
                        if (v807)
                        {
                            v808 = true;
                        }
                        else
                        {
                            v808 = false;
                        }

                        const bool v809 = (v808 == true);
                        size_t v810;
                        if (v809)
                        {
                            v810 = v785;
                        }
                        else
                        {
                            v810 = v783;
                        }

                        const float v813 = std::get<1>(state.m_atoms.m_entries[loop_v780]);
                        const float v823 = std::get<1>(state.m_atoms.m_entries[v810]);
                        const bool v831 = (v813 < v823);
                        bool v832;
                        if (v831)
                        {
                            v832 = true;
                        }
                        else
                        {
                            v832 = false;
                        }

                        const bool v833 = (v832 == true);
                        bool v855;
                        size_t v856;
                        if (v833)
                        {
                            const float v835 = std::get<0>(state.m_atoms.m_entries[loop_v780]);
                            const float v836 = std::get<1>(state.m_atoms.m_entries[loop_v780]);
                            const float v837 = std::get<2>(state.m_atoms.m_entries[loop_v780]);
                            const float v838 = std::get<3>(state.m_atoms.m_entries[loop_v780]);
                            const float v839 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v780]));
                            const size_t v840 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v780]));
                            const float v841 = std::get<5>(state.m_atoms.m_entries[loop_v780]);
                            const float v842 = std::get<6>(state.m_atoms.m_entries[loop_v780]);
                            const double v843 = std::get<7>(state.m_atoms.m_entries[loop_v780]);
                            const float v845 = std::get<0>(state.m_atoms.m_entries[v810]);
                            const float v846 = std::get<1>(state.m_atoms.m_entries[v810]);
                            const float v847 = std::get<2>(state.m_atoms.m_entries[v810]);
                            const float v848 = std::get<3>(state.m_atoms.m_entries[v810]);
                            const float v849 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v810]));
                            const size_t v850 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v810]));
                            const float v851 = std::get<5>(state.m_atoms.m_entries[v810]);
                            const float v852 = std::get<6>(state.m_atoms.m_entries[v810]);
                            const double v853 = std::get<7>(state.m_atoms.m_entries[v810]);
                            const size_t v854 = loop_v780;
                            std::get<0>(state.m_atoms.m_entries[v854]) = v845;
                            std::get<1>(state.m_atoms.m_entries[v854]) = v846;
                            std::get<2>(state.m_atoms.m_entries[v854]) = v847;
                            std::get<3>(state.m_atoms.m_entries[v854]) = v848;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v854])) = v849;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v854])) = v850;
                            std::get<5>(state.m_atoms.m_entries[v854]) = v851;
                            std::get<6>(state.m_atoms.m_entries[v854]) = v852;
                            std::get<7>(state.m_atoms.m_entries[v854]) = v853;
                            std::get<0>(state.m_atoms.m_entries[v810]) = v835;
                            std::get<1>(state.m_atoms.m_entries[v810]) = v836;
                            std::get<2>(state.m_atoms.m_entries[v810]) = v837;
                            std::get<3>(state.m_atoms.m_entries[v810]) = v838;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v810])) = v839;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v810])) = v840;
                            std::get<5>(state.m_atoms.m_entries[v810]) = v841;
                            std::get<6>(state.m_atoms.m_entries[v810]) = v842;
                            std::get<7>(state.m_atoms.m_entries[v810]) = v843;
                            v855 = false;
                            v856 = v810;
                        }
                        else
                        {
                            v855 = true;
                            v856 = loop_v780;
                        }

                        v903 = v855;
                        v904 = v856;
                    }
                    else
                    {
                        const float v859 = std::get<1>(state.m_atoms.m_entries[loop_v780]);
                        const float v869 = std::get<1>(state.m_atoms.m_entries[v783]);
                        const bool v877 = (v859 < v869);
                        bool v878;
                        if (v877)
                        {
                            v878 = true;
                        }
                        else
                        {
                            v878 = false;
                        }

                        const bool v879 = (v878 == true);
                        bool v901;
                        size_t v902;
                        if (v879)
                        {
                            const float v881 = std::get<0>(state.m_atoms.m_entries[loop_v780]);
                            const float v882 = std::get<1>(state.m_atoms.m_entries[loop_v780]);
                            const float v883 = std::get<2>(state.m_atoms.m_entries[loop_v780]);
                            const float v884 = std::get<3>(state.m_atoms.m_entries[loop_v780]);
                            const float v885 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v780]));
                            const size_t v886 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v780]));
                            const float v887 = std::get<5>(state.m_atoms.m_entries[loop_v780]);
                            const float v888 = std::get<6>(state.m_atoms.m_entries[loop_v780]);
                            const double v889 = std::get<7>(state.m_atoms.m_entries[loop_v780]);
                            const float v891 = std::get<0>(state.m_atoms.m_entries[v783]);
                            const float v892 = std::get<1>(state.m_atoms.m_entries[v783]);
                            const float v893 = std::get<2>(state.m_atoms.m_entries[v783]);
                            const float v894 = std::get<3>(state.m_atoms.m_entries[v783]);
                            const float v895 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v783]));
                            const size_t v896 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v783]));
                            const float v897 = std::get<5>(state.m_atoms.m_entries[v783]);
                            const float v898 = std::get<6>(state.m_atoms.m_entries[v783]);
                            const double v899 = std::get<7>(state.m_atoms.m_entries[v783]);
                            const size_t v900 = loop_v780;
                            std::get<0>(state.m_atoms.m_entries[v900]) = v891;
                            std::get<1>(state.m_atoms.m_entries[v900]) = v892;
                            std::get<2>(state.m_atoms.m_entries[v900]) = v893;
                            std::get<3>(state.m_atoms.m_entries[v900]) = v894;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v900])) = v895;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v900])) = v896;
                            std::get<5>(state.m_atoms.m_entries[v900]) = v897;
                            std::get<6>(state.m_atoms.m_entries[v900]) = v898;
                            std::get<7>(state.m_atoms.m_entries[v900]) = v899;
                            std::get<0>(state.m_atoms.m_entries[v783]) = v881;
                            std::get<1>(state.m_atoms.m_entries[v783]) = v882;
                            std::get<2>(state.m_atoms.m_entries[v783]) = v883;
                            std::get<3>(state.m_atoms.m_entries[v783]) = v884;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v783])) = v885;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v783])) = v886;
                            std::get<5>(state.m_atoms.m_entries[v783]) = v887;
                            std::get<6>(state.m_atoms.m_entries[v783]) = v888;
                            std::get<7>(state.m_atoms.m_entries[v783]) = v889;
                            v901 = false;
                            v902 = v783;
                        }
                        else
                        {
                            v901 = true;
                            v902 = loop_v780;
                        }

                        v903 = v901;
                        v904 = v902;
                    }

                    v905 = v903;
                    v906 = v904;
                }
                else
                {
                    v905 = true;
                    v906 = loop_v780;
                }

                loop_v780 = v906;
                if (v905)
                {
                    break;
                }
            }

        }

        struct loop_v907_Type
        {
        };

        [[maybe_unused]] loop_v907_Type loop_v907;
        for (std::size_t v908 = 0; v908 < v463; ++v908)
        {
            const size_t v909 = (static_cast<size_t>(v908) + static_cast<size_t>(1));
            const size_t v910 = (static_cast<size_t>(v463) - static_cast<size_t>(v909));
            const bool v911 = (0 < v910);
            if (v911)
            {
                const float v913 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v914 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v915 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v916 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v917 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v918 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v919 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v920 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v921 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v923 = std::get<0>(state.m_atoms.m_entries[v910]);
                const float v924 = std::get<1>(state.m_atoms.m_entries[v910]);
                const float v925 = std::get<2>(state.m_atoms.m_entries[v910]);
                const float v926 = std::get<3>(state.m_atoms.m_entries[v910]);
                const float v927 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v910]));
                const size_t v928 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v910]));
                const float v929 = std::get<5>(state.m_atoms.m_entries[v910]);
                const float v930 = std::get<6>(state.m_atoms.m_entries[v910]);
                const double v931 = std::get<7>(state.m_atoms.m_entries[v910]);
                const size_t v932 = 0;
                std::get<0>(state.m_atoms.m_entries[v932]) = v923;
                std::get<1>(state.m_atoms.m_entries[v932]) = v924;
                std::get<2>(state.m_atoms.m_entries[v932]) = v925;
                std::get<3>(state.m_atoms.m_entries[v932]) = v926;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v932])) = v927;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v932])) = v928;
                std::get<5>(state.m_atoms.m_entries[v932]) = v929;
                std::get<6>(state.m_atoms.m_entries[v932]) = v930;
                std::get<7>(state.m_atoms.m_entries[v932]) = v931;
                std::get<0>(state.m_atoms.m_entries[v910]) = v913;
                std::get<1>(state.m_atoms.m_entries[v910]) = v914;
                std::get<2>(state.m_atoms.m_entries[v910]) = v915;
                std::get<3>(state.m_atoms.m_entries[v910]) = v916;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v910])) = v917;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v910])) = v918;
                std::get<5>(state.m_atoms.m_entries[v910]) = v919;
                std::get<6>(state.m_atoms.m_entries[v910]) = v920;
                std::get<7>(state.m_atoms.m_entries[v910]) = v921;
                [[maybe_unused]] size_t loop_v933;
                loop_v933 = 0;
                for (std::size_t v934 = 0; v934 < 12; ++v934)
                {
                    const size_t v935 = (static_cast<size_t>(loop_v933) * static_cast<size_t>(2));
                    const size_t v936 = (static_cast<size_t>(v935) + static_cast<size_t>(1));
                    const bool v937 = (v936 < v910);
                    bool v1058;
                    size_t v1059;
                    if (v937)
                    {
                        const size_t v938 = (static_cast<size_t>(v936) + static_cast<size_t>(1));
                        const bool v939 = (v938 < v910);
                        bool v1056;
                        size_t v1057;
                        if (v939)
                        {
                            const float v942 = std::get<1>(state.m_atoms.m_entries[v936]);
                            const float v952 = std::get<1>(state.m_atoms.m_entries[v938]);
                            const bool v960 = (v942 < v952);
                            bool v961;
                            if (v960)
                            {
                                v961 = true;
                            }
                            else
                            {
                                v961 = false;
                            }

                            const bool v962 = (v961 == true);
                            size_t v963;
                            if (v962)
                            {
                                v963 = v938;
                            }
                            else
                            {
                                v963 = v936;
                            }

                            const float v966 = std::get<1>(state.m_atoms.m_entries[loop_v933]);
                            const float v976 = std::get<1>(state.m_atoms.m_entries[v963]);
                            const bool v984 = (v966 < v976);
                            bool v985;
                            if (v984)
                            {
                                v985 = true;
                            }
                            else
                            {
                                v985 = false;
                            }

                            const bool v986 = (v985 == true);
                            bool v1008;
                            size_t v1009;
                            if (v986)
                            {
                                const float v988 = std::get<0>(state.m_atoms.m_entries[loop_v933]);
                                const float v989 = std::get<1>(state.m_atoms.m_entries[loop_v933]);
                                const float v990 = std::get<2>(state.m_atoms.m_entries[loop_v933]);
                                const float v991 = std::get<3>(state.m_atoms.m_entries[loop_v933]);
                                const float v992 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v933]));
                                const size_t v993 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v933]));
                                const float v994 = std::get<5>(state.m_atoms.m_entries[loop_v933]);
                                const float v995 = std::get<6>(state.m_atoms.m_entries[loop_v933]);
                                const double v996 = std::get<7>(state.m_atoms.m_entries[loop_v933]);
                                const float v998 = std::get<0>(state.m_atoms.m_entries[v963]);
                                const float v999 = std::get<1>(state.m_atoms.m_entries[v963]);
                                const float v1000 = std::get<2>(state.m_atoms.m_entries[v963]);
                                const float v1001 = std::get<3>(state.m_atoms.m_entries[v963]);
                                const float v1002 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v963]));
                                const size_t v1003 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v963]));
                                const float v1004 = std::get<5>(state.m_atoms.m_entries[v963]);
                                const float v1005 = std::get<6>(state.m_atoms.m_entries[v963]);
                                const double v1006 = std::get<7>(state.m_atoms.m_entries[v963]);
                                const size_t v1007 = loop_v933;
                                std::get<0>(state.m_atoms.m_entries[v1007]) = v998;
                                std::get<1>(state.m_atoms.m_entries[v1007]) = v999;
                                std::get<2>(state.m_atoms.m_entries[v1007]) = v1000;
                                std::get<3>(state.m_atoms.m_entries[v1007]) = v1001;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1007])) = v1002;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1007])) = v1003;
                                std::get<5>(state.m_atoms.m_entries[v1007]) = v1004;
                                std::get<6>(state.m_atoms.m_entries[v1007]) = v1005;
                                std::get<7>(state.m_atoms.m_entries[v1007]) = v1006;
                                std::get<0>(state.m_atoms.m_entries[v963]) = v988;
                                std::get<1>(state.m_atoms.m_entries[v963]) = v989;
                                std::get<2>(state.m_atoms.m_entries[v963]) = v990;
                                std::get<3>(state.m_atoms.m_entries[v963]) = v991;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v963])) = v992;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v963])) = v993;
                                std::get<5>(state.m_atoms.m_entries[v963]) = v994;
                                std::get<6>(state.m_atoms.m_entries[v963]) = v995;
                                std::get<7>(state.m_atoms.m_entries[v963]) = v996;
                                v1008 = false;
                                v1009 = v963;
                            }
                            else
                            {
                                v1008 = true;
                                v1009 = loop_v933;
                            }

                            v1056 = v1008;
                            v1057 = v1009;
                        }
                        else
                        {
                            const float v1012 = std::get<1>(state.m_atoms.m_entries[loop_v933]);
                            const float v1022 = std::get<1>(state.m_atoms.m_entries[v936]);
                            const bool v1030 = (v1012 < v1022);
                            bool v1031;
                            if (v1030)
                            {
                                v1031 = true;
                            }
                            else
                            {
                                v1031 = false;
                            }

                            const bool v1032 = (v1031 == true);
                            bool v1054;
                            size_t v1055;
                            if (v1032)
                            {
                                const float v1034 = std::get<0>(state.m_atoms.m_entries[loop_v933]);
                                const float v1035 = std::get<1>(state.m_atoms.m_entries[loop_v933]);
                                const float v1036 = std::get<2>(state.m_atoms.m_entries[loop_v933]);
                                const float v1037 = std::get<3>(state.m_atoms.m_entries[loop_v933]);
                                const float v1038 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v933]));
                                const size_t v1039 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v933]));
                                const float v1040 = std::get<5>(state.m_atoms.m_entries[loop_v933]);
                                const float v1041 = std::get<6>(state.m_atoms.m_entries[loop_v933]);
                                const double v1042 = std::get<7>(state.m_atoms.m_entries[loop_v933]);
                                const float v1044 = std::get<0>(state.m_atoms.m_entries[v936]);
                                const float v1045 = std::get<1>(state.m_atoms.m_entries[v936]);
                                const float v1046 = std::get<2>(state.m_atoms.m_entries[v936]);
                                const float v1047 = std::get<3>(state.m_atoms.m_entries[v936]);
                                const float v1048 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v936]));
                                const size_t v1049 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v936]));
                                const float v1050 = std::get<5>(state.m_atoms.m_entries[v936]);
                                const float v1051 = std::get<6>(state.m_atoms.m_entries[v936]);
                                const double v1052 = std::get<7>(state.m_atoms.m_entries[v936]);
                                const size_t v1053 = loop_v933;
                                std::get<0>(state.m_atoms.m_entries[v1053]) = v1044;
                                std::get<1>(state.m_atoms.m_entries[v1053]) = v1045;
                                std::get<2>(state.m_atoms.m_entries[v1053]) = v1046;
                                std::get<3>(state.m_atoms.m_entries[v1053]) = v1047;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1053])) = v1048;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1053])) = v1049;
                                std::get<5>(state.m_atoms.m_entries[v1053]) = v1050;
                                std::get<6>(state.m_atoms.m_entries[v1053]) = v1051;
                                std::get<7>(state.m_atoms.m_entries[v1053]) = v1052;
                                std::get<0>(state.m_atoms.m_entries[v936]) = v1034;
                                std::get<1>(state.m_atoms.m_entries[v936]) = v1035;
                                std::get<2>(state.m_atoms.m_entries[v936]) = v1036;
                                std::get<3>(state.m_atoms.m_entries[v936]) = v1037;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v936])) = v1038;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v936])) = v1039;
                                std::get<5>(state.m_atoms.m_entries[v936]) = v1040;
                                std::get<6>(state.m_atoms.m_entries[v936]) = v1041;
                                std::get<7>(state.m_atoms.m_entries[v936]) = v1042;
                                v1054 = false;
                                v1055 = v936;
                            }
                            else
                            {
                                v1054 = true;
                                v1055 = loop_v933;
                            }

                            v1056 = v1054;
                            v1057 = v1055;
                        }

                        v1058 = v1056;
                        v1059 = v1057;
                    }
                    else
                    {
                        v1058 = true;
                        v1059 = loop_v933;
                    }

                    loop_v933 = v1059;
                    if (v1058)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v1060_Type
        {
        };

        [[maybe_unused]] loop_v1060_Type loop_v1060;
        for (std::size_t v1061 = 0; v1061 < v463; ++v1061)
        {
            const float v1080 = std::get<1>(state.m_atoms.m_entries[v1061]);
            const float v1083 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1061]));
            const size_t v1084 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1061]));
            const float v1086 = std::get<6>(state.m_atoms.m_entries[v1061]);
            const double v1088 = static_cast<double>(input.m_tracking.m_density[v1084]);
            const bool v1089 = (0x119799812dea11p-92 <= v1088);
            double v1091;
            if (v1089)
            {
                const double v1090 = static_cast<double>(input.m_tracking.m_density[v1084]);
                v1091 = v1090;
            }
            else
            {
                v1091 = 0x119799812dea11p-92;
            }

            const bool v1092 = (v1084 < 3);
            size_t v1094;
            if (v1092)
            {
                const size_t v1093 = (static_cast<size_t>(v1084) + static_cast<size_t>(1));
                v1094 = v1093;
            }
            else
            {
                v1094 = 0;
            }

            const double v1095 = static_cast<double>(input.m_tracking.m_density[v1094]);
            const bool v1096 = (0x119799812dea11p-92 <= v1095);
            double v1101;
            if (v1096)
            {
                const bool v1097 = (v1084 < 3);
                size_t v1099;
                if (v1097)
                {
                    const size_t v1098 = (static_cast<size_t>(v1084) + static_cast<size_t>(1));
                    v1099 = v1098;
                }
                else
                {
                    v1099 = 0;
                }

                const double v1100 = static_cast<double>(input.m_tracking.m_density[v1099]);
                v1101 = v1100;
            }
            else
            {
                v1101 = 0x119799812dea11p-92;
            }

            const bool v1102 = (v1091 == v1101);
            const bool v1103 = (v1102 == true);
            float v1112;
            if (v1103)
            {
                const float v1104 = static_cast<float>(v1091);
                v1112 = v1104;
            }
            else
            {
                const double v1105 = static_cast<double>(v1083);
                const double v1106 = (v1101 / v1091);
                const double v1107 = std::log(v1106);
                const double v1108 = (v1105 * v1107);
                const double v1109 = std::exp(v1108);
                const double v1110 = (v1091 * v1109);
                const float v1111 = static_cast<float>(v1110);
                v1112 = v1111;
            }

            std::get<0>(state.m_matcher.m_atoms[v1061]) = v1080;
            std::get<1>(state.m_matcher.m_atoms[v1061]) = v1086;
            std::get<2>(state.m_matcher.m_atoms[v1061]) = v1112;
        }

        struct loop_v1113_Type
        {
        };

        [[maybe_unused]] loop_v1113_Type loop_v1113;
        for (std::size_t v1114 = 0; v1114 < v449; ++v1114)
        {
            const float v1132 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1114]);
            const float v1133 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1114]);
            const double v1135 = static_cast<double>(v1132);
            const double v1136 = std::log2(v1135);
            const float v1137 = static_cast<float>(v1136);
            std::get<0>(state.m_matcher.m_peaks[v1114]) = v1137;
            std::get<1>(state.m_matcher.m_peaks[v1114]) = v1133;
            const bool v1138 = false;
            state.m_claimed[v1114] = v1138;
        }

        SpectralMatcher32::Input v1139;
        v1139.m_atoms = v463;
        v1139.m_peaks = v449;
        SpectralMatcher32::Process(state.m_matcher, v1139);
        struct loop_v1140_Type
        {
        };

        [[maybe_unused]] loop_v1140_Type loop_v1140;
        for (std::size_t v1141 = 0; v1141 < v463; ++v1141)
        {
            const float v1159 = std::get<0>(state.m_atoms.m_entries[v1141]);
            const float v1160 = std::get<1>(state.m_atoms.m_entries[v1141]);
            const float v1162 = std::get<3>(state.m_atoms.m_entries[v1141]);
            const float v1163 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1141]));
            const size_t v1164 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1141]));
            const float v1165 = std::get<5>(state.m_atoms.m_entries[v1141]);
            const float v1166 = std::get<6>(state.m_atoms.m_entries[v1141]);
            const double v1167 = std::get<7>(state.m_atoms.m_entries[v1141]);
            const size_t v1185 = state.m_matcher.m_assignment[v1141];
            const bool v1186 = (v1185 < v449);
            if (v1186)
            {
                const float v1204 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1185]);
                const float v1205 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1185]);
                const float v1206 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1185]);
                const float v1224 = std::get<0>(state.m_matcher.m_peaks[v1185]);
                const bool v1226 = true;
                state.m_claimed[v1185] = v1226;
                const bool v1227 = (v1166 <= v1205);
                float v1294;
                float v1295;
                float v1296;
                float v1297;
                size_t v1298;
                if (v1227)
                {
                    const float v1228 = (v1224 + 0xa00000p-20f);
                    const bool v1229 = (v1228 <= 0.0f);
                    float v1284;
                    if (v1229)
                    {
                        const double v1230 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                        const bool v1231 = (0x119799812dea11p-92 <= v1230);
                        double v1233;
                        if (v1231)
                        {
                            const double v1232 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                            v1233 = v1232;
                        }
                        else
                        {
                            v1233 = 0x119799812dea11p-92;
                        }

                        const float v1234 = static_cast<float>(v1233);
                        v1284 = v1234;
                    }
                    else
                    {
                        const float v1235 = (v1224 + 0xa00000p-20f);
                        const bool v1236 = (0xc00000p-21f < v1235);
                        float v1283;
                        if (v1236)
                        {
                            const double v1237 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                            const bool v1238 = (0x119799812dea11p-92 <= v1237);
                            double v1240;
                            if (v1238)
                            {
                                const double v1239 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                                v1240 = v1239;
                            }
                            else
                            {
                                v1240 = 0x119799812dea11p-92;
                            }

                            const float v1241 = static_cast<float>(v1240);
                            v1283 = v1241;
                        }
                        else
                        {
                            const float v1242 = (v1224 + 0xa00000p-20f);
                            const bool v1243 = (v1242 <= 0x800000p-22f);
                            float v1256;
                            size_t v1257;
                            if (v1243)
                            {
                                const float v1244 = (v1224 + 0xa00000p-20f);
                                const float v1245 = (v1244 / 0x800000p-22f);
                                v1256 = v1245;
                                v1257 = 0;
                            }
                            else
                            {
                                const float v1246 = (v1224 + 0xa00000p-20f);
                                const bool v1247 = (v1246 <= 0x800000p-21f);
                                float v1254;
                                size_t v1255;
                                if (v1247)
                                {
                                    const float v1248 = (v1224 + 0xa00000p-20f);
                                    const float v1249 = (v1248 - 0x800000p-22f);
                                    const float v1250 = (v1249 / 0x800000p-22f);
                                    v1254 = v1250;
                                    v1255 = 1;
                                }
                                else
                                {
                                    const float v1251 = (v1224 + 0xa00000p-20f);
                                    const float v1252 = (v1251 - 0x800000p-21f);
                                    const float v1253 = (v1252 / 0x800000p-22f);
                                    v1254 = v1253;
                                    v1255 = 2;
                                }

                                v1256 = v1254;
                                v1257 = v1255;
                            }

                            const double v1258 = static_cast<double>(input.m_tracking.m_linearFrequency[v1257]);
                            const bool v1259 = (0x119799812dea11p-92 <= v1258);
                            double v1261;
                            if (v1259)
                            {
                                const double v1260 = static_cast<double>(input.m_tracking.m_linearFrequency[v1257]);
                                v1261 = v1260;
                            }
                            else
                            {
                                v1261 = 0x119799812dea11p-92;
                            }

                            const bool v1262 = (v1257 < 3);
                            size_t v1264;
                            if (v1262)
                            {
                                const size_t v1263 = (static_cast<size_t>(v1257) + static_cast<size_t>(1));
                                v1264 = v1263;
                            }
                            else
                            {
                                v1264 = 0;
                            }

                            const double v1265 = static_cast<double>(input.m_tracking.m_linearFrequency[v1264]);
                            const bool v1266 = (0x119799812dea11p-92 <= v1265);
                            double v1271;
                            if (v1266)
                            {
                                const bool v1267 = (v1257 < 3);
                                size_t v1269;
                                if (v1267)
                                {
                                    const size_t v1268 = (static_cast<size_t>(v1257) + static_cast<size_t>(1));
                                    v1269 = v1268;
                                }
                                else
                                {
                                    v1269 = 0;
                                }

                                const double v1270 = static_cast<double>(input.m_tracking.m_linearFrequency[v1269]);
                                v1271 = v1270;
                            }
                            else
                            {
                                v1271 = 0x119799812dea11p-92;
                            }

                            const bool v1272 = (v1261 == v1271);
                            const bool v1273 = (v1272 == true);
                            float v1282;
                            if (v1273)
                            {
                                const float v1274 = static_cast<float>(v1261);
                                v1282 = v1274;
                            }
                            else
                            {
                                const double v1275 = static_cast<double>(v1256);
                                const double v1276 = (v1271 / v1261);
                                const double v1277 = std::log(v1276);
                                const double v1278 = (v1275 * v1277);
                                const double v1279 = std::exp(v1278);
                                const double v1280 = (v1261 * v1279);
                                const float v1281 = static_cast<float>(v1280);
                                v1282 = v1281;
                            }

                            v1283 = v1282;
                        }

                        v1284 = v1283;
                    }

                    const float v1285 = (v1224 + 0xa00000p-20f);
                    const float v1286 = (v1285 * v1284);
                    const float v1287 = (v1286 * 0x800000p-21f);
                    const float v1288 = std::floor(v1287);
                    const double v1289 = static_cast<double>(v1288);
                    const std::int64_t v1290 = CodegenInteger::SaturatingFromFloat(v1289);
                    const std::int64_t v1291 = CodegenInteger::FloorMod(v1290, static_cast<std::int64_t>(4LL));
                    const float v1292 = (v1287 - v1288);
                    const size_t v1293 = static_cast<size_t>(v1291);
                    v1294 = v1204;
                    v1295 = v1224;
                    v1296 = v1206;
                    v1297 = v1292;
                    v1298 = v1293;
                }
                else
                {
                    v1294 = v1159;
                    v1295 = v1160;
                    v1296 = v1162;
                    v1297 = v1163;
                    v1298 = v1164;
                }

                const double v1299 = static_cast<double>(input.m_tracking.m_portamento[v1298]);
                const bool v1300 = (0x119799812dea11p-92 <= v1299);
                double v1302;
                if (v1300)
                {
                    const double v1301 = static_cast<double>(input.m_tracking.m_portamento[v1298]);
                    v1302 = v1301;
                }
                else
                {
                    v1302 = 0x119799812dea11p-92;
                }

                const bool v1303 = (v1298 < 3);
                size_t v1305;
                if (v1303)
                {
                    const size_t v1304 = (static_cast<size_t>(v1298) + static_cast<size_t>(1));
                    v1305 = v1304;
                }
                else
                {
                    v1305 = 0;
                }

                const double v1306 = static_cast<double>(input.m_tracking.m_portamento[v1305]);
                const bool v1307 = (0x119799812dea11p-92 <= v1306);
                double v1312;
                if (v1307)
                {
                    const bool v1308 = (v1298 < 3);
                    size_t v1310;
                    if (v1308)
                    {
                        const size_t v1309 = (static_cast<size_t>(v1298) + static_cast<size_t>(1));
                        v1310 = v1309;
                    }
                    else
                    {
                        v1310 = 0;
                    }

                    const double v1311 = static_cast<double>(input.m_tracking.m_portamento[v1310]);
                    v1312 = v1311;
                }
                else
                {
                    v1312 = 0x119799812dea11p-92;
                }

                const bool v1313 = (v1302 == v1312);
                const bool v1314 = (v1313 == true);
                float v1323;
                if (v1314)
                {
                    const float v1315 = static_cast<float>(v1302);
                    v1323 = v1315;
                }
                else
                {
                    const double v1316 = static_cast<double>(v1297);
                    const double v1317 = (v1312 / v1302);
                    const double v1318 = std::log(v1317);
                    const double v1319 = (v1316 * v1318);
                    const double v1320 = std::exp(v1319);
                    const double v1321 = (v1302 * v1320);
                    const float v1322 = static_cast<float>(v1321);
                    v1323 = v1322;
                }

                const float v1324 = (v1294 - v1165);
                const float v1325 = (v1323 * v1324);
                const float v1326 = (v1165 + v1325);
                const bool v1327 = (v1166 < v1205);
                float v1378;
                if (v1327)
                {
                    const double v1328 = static_cast<double>(input.m_tracking.m_attack[v1298]);
                    const bool v1329 = (0x119799812dea11p-92 <= v1328);
                    double v1331;
                    if (v1329)
                    {
                        const double v1330 = static_cast<double>(input.m_tracking.m_attack[v1298]);
                        v1331 = v1330;
                    }
                    else
                    {
                        v1331 = 0x119799812dea11p-92;
                    }

                    const bool v1332 = (v1298 < 3);
                    size_t v1334;
                    if (v1332)
                    {
                        const size_t v1333 = (static_cast<size_t>(v1298) + static_cast<size_t>(1));
                        v1334 = v1333;
                    }
                    else
                    {
                        v1334 = 0;
                    }

                    const double v1335 = static_cast<double>(input.m_tracking.m_attack[v1334]);
                    const bool v1336 = (0x119799812dea11p-92 <= v1335);
                    double v1341;
                    if (v1336)
                    {
                        const bool v1337 = (v1298 < 3);
                        size_t v1339;
                        if (v1337)
                        {
                            const size_t v1338 = (static_cast<size_t>(v1298) + static_cast<size_t>(1));
                            v1339 = v1338;
                        }
                        else
                        {
                            v1339 = 0;
                        }

                        const double v1340 = static_cast<double>(input.m_tracking.m_attack[v1339]);
                        v1341 = v1340;
                    }
                    else
                    {
                        v1341 = 0x119799812dea11p-92;
                    }

                    const bool v1342 = (v1331 == v1341);
                    const bool v1343 = (v1342 == true);
                    float v1352;
                    if (v1343)
                    {
                        const float v1344 = static_cast<float>(v1331);
                        v1352 = v1344;
                    }
                    else
                    {
                        const double v1345 = static_cast<double>(v1297);
                        const double v1346 = (v1341 / v1331);
                        const double v1347 = std::log(v1346);
                        const double v1348 = (v1345 * v1347);
                        const double v1349 = std::exp(v1348);
                        const double v1350 = (v1331 * v1349);
                        const float v1351 = static_cast<float>(v1350);
                        v1352 = v1351;
                    }

                    v1378 = v1352;
                }
                else
                {
                    const double v1353 = static_cast<double>(input.m_tracking.m_decay[v1298]);
                    const bool v1354 = (0x119799812dea11p-92 <= v1353);
                    double v1356;
                    if (v1354)
                    {
                        const double v1355 = static_cast<double>(input.m_tracking.m_decay[v1298]);
                        v1356 = v1355;
                    }
                    else
                    {
                        v1356 = 0x119799812dea11p-92;
                    }

                    const bool v1357 = (v1298 < 3);
                    size_t v1359;
                    if (v1357)
                    {
                        const size_t v1358 = (static_cast<size_t>(v1298) + static_cast<size_t>(1));
                        v1359 = v1358;
                    }
                    else
                    {
                        v1359 = 0;
                    }

                    const double v1360 = static_cast<double>(input.m_tracking.m_decay[v1359]);
                    const bool v1361 = (0x119799812dea11p-92 <= v1360);
                    double v1366;
                    if (v1361)
                    {
                        const bool v1362 = (v1298 < 3);
                        size_t v1364;
                        if (v1362)
                        {
                            const size_t v1363 = (static_cast<size_t>(v1298) + static_cast<size_t>(1));
                            v1364 = v1363;
                        }
                        else
                        {
                            v1364 = 0;
                        }

                        const double v1365 = static_cast<double>(input.m_tracking.m_decay[v1364]);
                        v1366 = v1365;
                    }
                    else
                    {
                        v1366 = 0x119799812dea11p-92;
                    }

                    const bool v1367 = (v1356 == v1366);
                    const bool v1368 = (v1367 == true);
                    float v1377;
                    if (v1368)
                    {
                        const float v1369 = static_cast<float>(v1356);
                        v1377 = v1369;
                    }
                    else
                    {
                        const double v1370 = static_cast<double>(v1297);
                        const double v1371 = (v1366 / v1356);
                        const double v1372 = std::log(v1371);
                        const double v1373 = (v1370 * v1372);
                        const double v1374 = std::exp(v1373);
                        const double v1375 = (v1356 * v1374);
                        const float v1376 = static_cast<float>(v1375);
                        v1377 = v1376;
                    }

                    v1378 = v1377;
                }

                const float v1379 = (v1205 - v1166);
                const float v1380 = (v1378 * v1379);
                const float v1381 = (v1166 + v1380);
                std::get<0>(state.m_atoms.m_entries[v1141]) = v1294;
                std::get<1>(state.m_atoms.m_entries[v1141]) = v1295;
                std::get<2>(state.m_atoms.m_entries[v1141]) = v1205;
                std::get<3>(state.m_atoms.m_entries[v1141]) = v1296;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1141])) = v1297;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1141])) = v1298;
                std::get<5>(state.m_atoms.m_entries[v1141]) = v1326;
                std::get<6>(state.m_atoms.m_entries[v1141]) = v1381;
                std::get<7>(state.m_atoms.m_entries[v1141]) = v1167;
            }
            else
            {
                const float v1401 = std::get<2>(state.m_matcher.m_atoms[v1141]);
                const float v1402 = (v1160 + v1401);
                struct loop_v1403_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1403_Type loop_v1403;
                loop_v1403.m_fst = false;
                loop_v1403.m_snd = 0;
                for (std::size_t v1404 = 0; v1404 < v449; ++v1404)
                {
                    const bool v1405 = (loop_v1403.m_snd < 256);
                    bool v1452;
                    bool v1453;
                    size_t v1454;
                    if (v1405)
                    {
                        const float v1423 = std::get<0>(state.m_matcher.m_peaks[loop_v1403.m_snd]);
                        const float v1424 = std::get<1>(state.m_matcher.m_peaks[loop_v1403.m_snd]);
                        const bool v1425 = (v1402 < v1423);
                        bool v1449;
                        bool v1450;
                        size_t v1451;
                        if (v1425)
                        {
                            v1449 = true;
                            v1450 = false;
                            v1451 = loop_v1403.m_snd;
                        }
                        else
                        {
                            const float v1426 = (v1423 - v1160);
                            const bool v1427 = (v1426 < 0.0f);
                            float v1429;
                            if (v1427)
                            {
                                const float v1428 = (-v1426);
                                v1429 = v1428;
                            }
                            else
                            {
                                v1429 = v1426;
                            }

                            const bool v1430 = (v1401 < v1429);
                            bool v1431;
                            if (v1430)
                            {
                                v1431 = true;
                            }
                            else
                            {
                                v1431 = false;
                            }

                            bool v1435;
                            if (v1431)
                            {
                                v1435 = true;
                            }
                            else
                            {
                                const float v1432 = (v1424 / v1166);
                                const bool v1433 = (v1432 < 0x83126fp-33f);
                                bool v1434;
                                if (v1433)
                                {
                                    v1434 = true;
                                }
                                else
                                {
                                    v1434 = false;
                                }

                                v1435 = v1434;
                            }

                            const bool v1436 = (v1435 == true);
                            float v1443;
                            if (v1436)
                            {
                                const float v1437 = (-1.0f);
                                v1443 = v1437;
                            }
                            else
                            {
                                const bool v1438 = (v1401 <= 0.0f);
                                float v1442;
                                if (v1438)
                                {
                                    v1442 = v1424;
                                }
                                else
                                {
                                    const float v1439 = (v1429 / v1401);
                                    const float v1440 = (1.0f - v1439);
                                    const float v1441 = (v1424 * v1440);
                                    v1442 = v1441;
                                }

                                v1443 = v1442;
                            }

                            const bool v1444 = (v1166 < v1443);
                            bool v1446;
                            bool v1447;
                            size_t v1448;
                            if (v1444)
                            {
                                v1446 = true;
                                v1447 = true;
                                v1448 = loop_v1403.m_snd;
                            }
                            else
                            {
                                const size_t v1445 = (static_cast<size_t>(loop_v1403.m_snd) + static_cast<size_t>(1));
                                v1446 = false;
                                v1447 = false;
                                v1448 = v1445;
                            }

                            v1449 = v1446;
                            v1450 = v1447;
                            v1451 = v1448;
                        }

                        v1452 = v1449;
                        v1453 = v1450;
                        v1454 = v1451;
                    }
                    else
                    {
                        v1452 = true;
                        v1453 = false;
                        v1454 = loop_v1403.m_snd;
                    }

                    loop_v1403.m_fst = v1453;
                    loop_v1403.m_snd = v1454;
                    if (v1452)
                    {
                        break;
                    }
                }

                const bool v1455 = (loop_v1403.m_fst == true);
                float v1512;
                float v1513;
                if (v1455)
                {
                    v1512 = v1165;
                    v1513 = 0.0f;
                }
                else
                {
                    const double v1456 = static_cast<double>(input.m_tracking.m_portamento[v1164]);
                    const bool v1457 = (0x119799812dea11p-92 <= v1456);
                    double v1459;
                    if (v1457)
                    {
                        const double v1458 = static_cast<double>(input.m_tracking.m_portamento[v1164]);
                        v1459 = v1458;
                    }
                    else
                    {
                        v1459 = 0x119799812dea11p-92;
                    }

                    const bool v1460 = (v1164 < 3);
                    size_t v1462;
                    if (v1460)
                    {
                        const size_t v1461 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                        v1462 = v1461;
                    }
                    else
                    {
                        v1462 = 0;
                    }

                    const double v1463 = static_cast<double>(input.m_tracking.m_portamento[v1462]);
                    const bool v1464 = (0x119799812dea11p-92 <= v1463);
                    double v1469;
                    if (v1464)
                    {
                        const bool v1465 = (v1164 < 3);
                        size_t v1467;
                        if (v1465)
                        {
                            const size_t v1466 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            v1467 = v1466;
                        }
                        else
                        {
                            v1467 = 0;
                        }

                        const double v1468 = static_cast<double>(input.m_tracking.m_portamento[v1467]);
                        v1469 = v1468;
                    }
                    else
                    {
                        v1469 = 0x119799812dea11p-92;
                    }

                    const bool v1470 = (v1459 == v1469);
                    const bool v1471 = (v1470 == true);
                    float v1480;
                    if (v1471)
                    {
                        const float v1472 = static_cast<float>(v1459);
                        v1480 = v1472;
                    }
                    else
                    {
                        const double v1473 = static_cast<double>(v1163);
                        const double v1474 = (v1469 / v1459);
                        const double v1475 = std::log(v1474);
                        const double v1476 = (v1473 * v1475);
                        const double v1477 = std::exp(v1476);
                        const double v1478 = (v1459 * v1477);
                        const float v1479 = static_cast<float>(v1478);
                        v1480 = v1479;
                    }

                    const float v1481 = (v1159 - v1165);
                    const float v1482 = (v1480 * v1481);
                    const float v1483 = (v1165 + v1482);
                    const double v1484 = static_cast<double>(input.m_tracking.m_decay[v1164]);
                    const bool v1485 = (0x119799812dea11p-92 <= v1484);
                    double v1487;
                    if (v1485)
                    {
                        const double v1486 = static_cast<double>(input.m_tracking.m_decay[v1164]);
                        v1487 = v1486;
                    }
                    else
                    {
                        v1487 = 0x119799812dea11p-92;
                    }

                    const bool v1488 = (v1164 < 3);
                    size_t v1490;
                    if (v1488)
                    {
                        const size_t v1489 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                        v1490 = v1489;
                    }
                    else
                    {
                        v1490 = 0;
                    }

                    const double v1491 = static_cast<double>(input.m_tracking.m_decay[v1490]);
                    const bool v1492 = (0x119799812dea11p-92 <= v1491);
                    double v1497;
                    if (v1492)
                    {
                        const bool v1493 = (v1164 < 3);
                        size_t v1495;
                        if (v1493)
                        {
                            const size_t v1494 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            v1495 = v1494;
                        }
                        else
                        {
                            v1495 = 0;
                        }

                        const double v1496 = static_cast<double>(input.m_tracking.m_decay[v1495]);
                        v1497 = v1496;
                    }
                    else
                    {
                        v1497 = 0x119799812dea11p-92;
                    }

                    const bool v1498 = (v1487 == v1497);
                    const bool v1499 = (v1498 == true);
                    float v1508;
                    if (v1499)
                    {
                        const float v1500 = static_cast<float>(v1487);
                        v1508 = v1500;
                    }
                    else
                    {
                        const double v1501 = static_cast<double>(v1163);
                        const double v1502 = (v1497 / v1487);
                        const double v1503 = std::log(v1502);
                        const double v1504 = (v1501 * v1503);
                        const double v1505 = std::exp(v1504);
                        const double v1506 = (v1487 * v1505);
                        const float v1507 = static_cast<float>(v1506);
                        v1508 = v1507;
                    }

                    const float v1509 = (0.0f - v1166);
                    const float v1510 = (v1508 * v1509);
                    const float v1511 = (v1166 + v1510);
                    v1512 = v1483;
                    v1513 = v1511;
                }

                const float v1514 = 0.0f;
                std::get<0>(state.m_atoms.m_entries[v1141]) = v1159;
                std::get<1>(state.m_atoms.m_entries[v1141]) = v1160;
                std::get<2>(state.m_atoms.m_entries[v1141]) = v1514;
                std::get<3>(state.m_atoms.m_entries[v1141]) = v1162;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1141])) = v1163;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1141])) = v1164;
                std::get<5>(state.m_atoms.m_entries[v1141]) = v1512;
                std::get<6>(state.m_atoms.m_entries[v1141]) = v1513;
                std::get<7>(state.m_atoms.m_entries[v1141]) = v1167;
            }

        }

        [[maybe_unused]] size_t loop_v1515;
        loop_v1515 = v463;
        for (std::size_t v1516 = 0; v1516 < v449; ++v1516)
        {
            const float v1534 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1516]);
            const float v1535 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1516]);
            const float v1536 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1516]);
            const bool v1554 = state.m_claimed[v1516];
            const bool v1555 = !v1554;
            bool v1558;
            if (v1555)
            {
                const bool v1556 = (0xa7c5acp-40f <= v1535);
                bool v1557;
                if (v1556)
                {
                    v1557 = true;
                }
                else
                {
                    v1557 = false;
                }

                v1558 = v1557;
            }
            else
            {
                v1558 = false;
            }

            const bool v1559 = (v1558 == true);
            size_t v1708;
            if (v1559)
            {
                const bool v1560 = (loop_v1515 < 512);
                size_t v1707;
                if (v1560)
                {
                    const float v1578 = std::get<0>(state.m_matcher.m_peaks[v1516]);
                    const float v1580 = (v1578 + 0xa00000p-20f);
                    const bool v1581 = (v1580 <= 0.0f);
                    float v1636;
                    if (v1581)
                    {
                        const double v1582 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                        const bool v1583 = (0x119799812dea11p-92 <= v1582);
                        double v1585;
                        if (v1583)
                        {
                            const double v1584 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                            v1585 = v1584;
                        }
                        else
                        {
                            v1585 = 0x119799812dea11p-92;
                        }

                        const float v1586 = static_cast<float>(v1585);
                        v1636 = v1586;
                    }
                    else
                    {
                        const float v1587 = (v1578 + 0xa00000p-20f);
                        const bool v1588 = (0xc00000p-21f < v1587);
                        float v1635;
                        if (v1588)
                        {
                            const double v1589 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                            const bool v1590 = (0x119799812dea11p-92 <= v1589);
                            double v1592;
                            if (v1590)
                            {
                                const double v1591 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                                v1592 = v1591;
                            }
                            else
                            {
                                v1592 = 0x119799812dea11p-92;
                            }

                            const float v1593 = static_cast<float>(v1592);
                            v1635 = v1593;
                        }
                        else
                        {
                            const float v1594 = (v1578 + 0xa00000p-20f);
                            const bool v1595 = (v1594 <= 0x800000p-22f);
                            float v1608;
                            size_t v1609;
                            if (v1595)
                            {
                                const float v1596 = (v1578 + 0xa00000p-20f);
                                const float v1597 = (v1596 / 0x800000p-22f);
                                v1608 = v1597;
                                v1609 = 0;
                            }
                            else
                            {
                                const float v1598 = (v1578 + 0xa00000p-20f);
                                const bool v1599 = (v1598 <= 0x800000p-21f);
                                float v1606;
                                size_t v1607;
                                if (v1599)
                                {
                                    const float v1600 = (v1578 + 0xa00000p-20f);
                                    const float v1601 = (v1600 - 0x800000p-22f);
                                    const float v1602 = (v1601 / 0x800000p-22f);
                                    v1606 = v1602;
                                    v1607 = 1;
                                }
                                else
                                {
                                    const float v1603 = (v1578 + 0xa00000p-20f);
                                    const float v1604 = (v1603 - 0x800000p-21f);
                                    const float v1605 = (v1604 / 0x800000p-22f);
                                    v1606 = v1605;
                                    v1607 = 2;
                                }

                                v1608 = v1606;
                                v1609 = v1607;
                            }

                            const double v1610 = static_cast<double>(input.m_tracking.m_linearFrequency[v1609]);
                            const bool v1611 = (0x119799812dea11p-92 <= v1610);
                            double v1613;
                            if (v1611)
                            {
                                const double v1612 = static_cast<double>(input.m_tracking.m_linearFrequency[v1609]);
                                v1613 = v1612;
                            }
                            else
                            {
                                v1613 = 0x119799812dea11p-92;
                            }

                            const bool v1614 = (v1609 < 3);
                            size_t v1616;
                            if (v1614)
                            {
                                const size_t v1615 = (static_cast<size_t>(v1609) + static_cast<size_t>(1));
                                v1616 = v1615;
                            }
                            else
                            {
                                v1616 = 0;
                            }

                            const double v1617 = static_cast<double>(input.m_tracking.m_linearFrequency[v1616]);
                            const bool v1618 = (0x119799812dea11p-92 <= v1617);
                            double v1623;
                            if (v1618)
                            {
                                const bool v1619 = (v1609 < 3);
                                size_t v1621;
                                if (v1619)
                                {
                                    const size_t v1620 = (static_cast<size_t>(v1609) + static_cast<size_t>(1));
                                    v1621 = v1620;
                                }
                                else
                                {
                                    v1621 = 0;
                                }

                                const double v1622 = static_cast<double>(input.m_tracking.m_linearFrequency[v1621]);
                                v1623 = v1622;
                            }
                            else
                            {
                                v1623 = 0x119799812dea11p-92;
                            }

                            const bool v1624 = (v1613 == v1623);
                            const bool v1625 = (v1624 == true);
                            float v1634;
                            if (v1625)
                            {
                                const float v1626 = static_cast<float>(v1613);
                                v1634 = v1626;
                            }
                            else
                            {
                                const double v1627 = static_cast<double>(v1608);
                                const double v1628 = (v1623 / v1613);
                                const double v1629 = std::log(v1628);
                                const double v1630 = (v1627 * v1629);
                                const double v1631 = std::exp(v1630);
                                const double v1632 = (v1613 * v1631);
                                const float v1633 = static_cast<float>(v1632);
                                v1634 = v1633;
                            }

                            v1635 = v1634;
                        }

                        v1636 = v1635;
                    }

                    const float v1637 = (v1578 + 0xa00000p-20f);
                    const float v1638 = (v1637 * v1636);
                    const float v1639 = (v1638 * 0x800000p-21f);
                    const float v1640 = std::floor(v1639);
                    const double v1641 = static_cast<double>(v1640);
                    const std::int64_t v1642 = CodegenInteger::SaturatingFromFloat(v1641);
                    const std::int64_t v1643 = CodegenInteger::FloorMod(v1642, static_cast<std::int64_t>(4LL));
                    const float v1644 = (v1639 - v1640);
                    const size_t v1645 = static_cast<size_t>(v1643);
                    const double v1646 = static_cast<double>(input.m_tracking.m_attack[v1645]);
                    const bool v1647 = (0x119799812dea11p-92 <= v1646);
                    double v1649;
                    if (v1647)
                    {
                        const double v1648 = static_cast<double>(input.m_tracking.m_attack[v1645]);
                        v1649 = v1648;
                    }
                    else
                    {
                        v1649 = 0x119799812dea11p-92;
                    }

                    const bool v1650 = (v1645 < 3);
                    size_t v1652;
                    if (v1650)
                    {
                        const size_t v1651 = (static_cast<size_t>(v1645) + static_cast<size_t>(1));
                        v1652 = v1651;
                    }
                    else
                    {
                        v1652 = 0;
                    }

                    const double v1653 = static_cast<double>(input.m_tracking.m_attack[v1652]);
                    const bool v1654 = (0x119799812dea11p-92 <= v1653);
                    double v1659;
                    if (v1654)
                    {
                        const bool v1655 = (v1645 < 3);
                        size_t v1657;
                        if (v1655)
                        {
                            const size_t v1656 = (static_cast<size_t>(v1645) + static_cast<size_t>(1));
                            v1657 = v1656;
                        }
                        else
                        {
                            v1657 = 0;
                        }

                        const double v1658 = static_cast<double>(input.m_tracking.m_attack[v1657]);
                        v1659 = v1658;
                    }
                    else
                    {
                        v1659 = 0x119799812dea11p-92;
                    }

                    const bool v1660 = (v1649 == v1659);
                    const bool v1661 = (v1660 == true);
                    float v1670;
                    if (v1661)
                    {
                        const float v1662 = static_cast<float>(v1649);
                        v1670 = v1662;
                    }
                    else
                    {
                        const double v1663 = static_cast<double>(v1644);
                        const double v1664 = (v1659 / v1649);
                        const double v1665 = std::log(v1664);
                        const double v1666 = (v1663 * v1665);
                        const double v1667 = std::exp(v1666);
                        const double v1668 = (v1649 * v1667);
                        const float v1669 = static_cast<float>(v1668);
                        v1670 = v1669;
                    }

                    const float v1671 = (v1535 - 0.0f);
                    const float v1672 = (v1670 * v1671);
                    const float v1673 = (0.0f + v1672);
                    const bool v1674 = (0xa7c5acp-40f <= v1673);
                    float v1703;
                    if (v1674)
                    {
                        const double v1675 = static_cast<double>(input.m_tracking.m_attack[v1645]);
                        const bool v1676 = (0x119799812dea11p-92 <= v1675);
                        double v1678;
                        if (v1676)
                        {
                            const double v1677 = static_cast<double>(input.m_tracking.m_attack[v1645]);
                            v1678 = v1677;
                        }
                        else
                        {
                            v1678 = 0x119799812dea11p-92;
                        }

                        const bool v1679 = (v1645 < 3);
                        size_t v1681;
                        if (v1679)
                        {
                            const size_t v1680 = (static_cast<size_t>(v1645) + static_cast<size_t>(1));
                            v1681 = v1680;
                        }
                        else
                        {
                            v1681 = 0;
                        }

                        const double v1682 = static_cast<double>(input.m_tracking.m_attack[v1681]);
                        const bool v1683 = (0x119799812dea11p-92 <= v1682);
                        double v1688;
                        if (v1683)
                        {
                            const bool v1684 = (v1645 < 3);
                            size_t v1686;
                            if (v1684)
                            {
                                const size_t v1685 = (static_cast<size_t>(v1645) + static_cast<size_t>(1));
                                v1686 = v1685;
                            }
                            else
                            {
                                v1686 = 0;
                            }

                            const double v1687 = static_cast<double>(input.m_tracking.m_attack[v1686]);
                            v1688 = v1687;
                        }
                        else
                        {
                            v1688 = 0x119799812dea11p-92;
                        }

                        const bool v1689 = (v1678 == v1688);
                        const bool v1690 = (v1689 == true);
                        float v1699;
                        if (v1690)
                        {
                            const float v1691 = static_cast<float>(v1678);
                            v1699 = v1691;
                        }
                        else
                        {
                            const double v1692 = static_cast<double>(v1644);
                            const double v1693 = (v1688 / v1678);
                            const double v1694 = std::log(v1693);
                            const double v1695 = (v1692 * v1694);
                            const double v1696 = std::exp(v1695);
                            const double v1697 = (v1678 * v1696);
                            const float v1698 = static_cast<float>(v1697);
                            v1699 = v1698;
                        }

                        const float v1700 = (v1535 - 0.0f);
                        const float v1701 = (v1699 * v1700);
                        const float v1702 = (0.0f + v1701);
                        v1703 = v1702;
                    }
                    else
                    {
                        v1703 = 0xa7c5acp-40f;
                    }

                    const size_t v1704 = loop_v1515;
                    const double v1705 = 0.0;
                    std::get<0>(state.m_atoms.m_entries[v1704]) = v1534;
                    std::get<1>(state.m_atoms.m_entries[v1704]) = v1578;
                    std::get<2>(state.m_atoms.m_entries[v1704]) = v1535;
                    std::get<3>(state.m_atoms.m_entries[v1704]) = v1536;
                    std::get<0>(std::get<4>(state.m_atoms.m_entries[v1704])) = v1644;
                    std::get<1>(std::get<4>(state.m_atoms.m_entries[v1704])) = v1645;
                    std::get<5>(state.m_atoms.m_entries[v1704]) = v1534;
                    std::get<6>(state.m_atoms.m_entries[v1704]) = v1703;
                    std::get<7>(state.m_atoms.m_entries[v1704]) = v1705;
                    const size_t v1706 = (static_cast<size_t>(loop_v1515) + static_cast<size_t>(1));
                    v1707 = v1706;
                }
                else
                {
                    v1707 = loop_v1515;
                }

                v1708 = v1707;
            }
            else
            {
                v1708 = loop_v1515;
            }

            loop_v1515 = v1708;
        }

        const size_t v1709 = (static_cast<size_t>(loop_v1515) / static_cast<size_t>(2));
        struct loop_v1710_Type
        {
        };

        [[maybe_unused]] loop_v1710_Type loop_v1710;
        for (std::size_t v1711 = 0; v1711 < v1709; ++v1711)
        {
            const size_t v1712 = (static_cast<size_t>(v1711) + static_cast<size_t>(1));
            const size_t v1713 = (static_cast<size_t>(v1709) - static_cast<size_t>(v1712));
            [[maybe_unused]] size_t loop_v1714;
            loop_v1714 = v1713;
            for (std::size_t v1715 = 0; v1715 < 12; ++v1715)
            {
                const size_t v1716 = (static_cast<size_t>(loop_v1714) * static_cast<size_t>(2));
                const size_t v1717 = (static_cast<size_t>(v1716) + static_cast<size_t>(1));
                const bool v1718 = (v1717 < loop_v1515);
                bool v1863;
                size_t v1864;
                if (v1718)
                {
                    const size_t v1719 = (static_cast<size_t>(v1717) + static_cast<size_t>(1));
                    const bool v1720 = (v1719 < loop_v1515);
                    bool v1861;
                    size_t v1862;
                    if (v1720)
                    {
                        const float v1729 = std::get<6>(state.m_atoms.m_entries[v1717]);
                        const float v1739 = std::get<6>(state.m_atoms.m_entries[v1719]);
                        const double v1741 = static_cast<double>(v1729);
                        const bool v1742 = std::isfinite(v1741);
                        const bool v1743 = (v1742 == true);
                        bool v1750;
                        if (v1743)
                        {
                            const double v1744 = static_cast<double>(v1739);
                            const bool v1745 = std::isfinite(v1744);
                            const bool v1746 = !v1745;
                            bool v1749;
                            if (v1746)
                            {
                                v1749 = true;
                            }
                            else
                            {
                                const bool v1747 = (v1739 < v1729);
                                bool v1748;
                                if (v1747)
                                {
                                    v1748 = true;
                                }
                                else
                                {
                                    v1748 = false;
                                }

                                v1749 = v1748;
                            }

                            v1750 = v1749;
                        }
                        else
                        {
                            v1750 = false;
                        }

                        const bool v1751 = (v1750 == true);
                        size_t v1752;
                        if (v1751)
                        {
                            v1752 = v1719;
                        }
                        else
                        {
                            v1752 = v1717;
                        }

                        const float v1761 = std::get<6>(state.m_atoms.m_entries[loop_v1714]);
                        const float v1771 = std::get<6>(state.m_atoms.m_entries[v1752]);
                        const double v1773 = static_cast<double>(v1761);
                        const bool v1774 = std::isfinite(v1773);
                        const bool v1775 = (v1774 == true);
                        bool v1782;
                        if (v1775)
                        {
                            const double v1776 = static_cast<double>(v1771);
                            const bool v1777 = std::isfinite(v1776);
                            const bool v1778 = !v1777;
                            bool v1781;
                            if (v1778)
                            {
                                v1781 = true;
                            }
                            else
                            {
                                const bool v1779 = (v1771 < v1761);
                                bool v1780;
                                if (v1779)
                                {
                                    v1780 = true;
                                }
                                else
                                {
                                    v1780 = false;
                                }

                                v1781 = v1780;
                            }

                            v1782 = v1781;
                        }
                        else
                        {
                            v1782 = false;
                        }

                        const bool v1783 = (v1782 == true);
                        bool v1805;
                        size_t v1806;
                        if (v1783)
                        {
                            const float v1785 = std::get<0>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1786 = std::get<1>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1787 = std::get<2>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1788 = std::get<3>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1789 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1714]));
                            const size_t v1790 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1714]));
                            const float v1791 = std::get<5>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1792 = std::get<6>(state.m_atoms.m_entries[loop_v1714]);
                            const double v1793 = std::get<7>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1795 = std::get<0>(state.m_atoms.m_entries[v1752]);
                            const float v1796 = std::get<1>(state.m_atoms.m_entries[v1752]);
                            const float v1797 = std::get<2>(state.m_atoms.m_entries[v1752]);
                            const float v1798 = std::get<3>(state.m_atoms.m_entries[v1752]);
                            const float v1799 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1752]));
                            const size_t v1800 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1752]));
                            const float v1801 = std::get<5>(state.m_atoms.m_entries[v1752]);
                            const float v1802 = std::get<6>(state.m_atoms.m_entries[v1752]);
                            const double v1803 = std::get<7>(state.m_atoms.m_entries[v1752]);
                            const size_t v1804 = loop_v1714;
                            std::get<0>(state.m_atoms.m_entries[v1804]) = v1795;
                            std::get<1>(state.m_atoms.m_entries[v1804]) = v1796;
                            std::get<2>(state.m_atoms.m_entries[v1804]) = v1797;
                            std::get<3>(state.m_atoms.m_entries[v1804]) = v1798;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1804])) = v1799;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1804])) = v1800;
                            std::get<5>(state.m_atoms.m_entries[v1804]) = v1801;
                            std::get<6>(state.m_atoms.m_entries[v1804]) = v1802;
                            std::get<7>(state.m_atoms.m_entries[v1804]) = v1803;
                            std::get<0>(state.m_atoms.m_entries[v1752]) = v1785;
                            std::get<1>(state.m_atoms.m_entries[v1752]) = v1786;
                            std::get<2>(state.m_atoms.m_entries[v1752]) = v1787;
                            std::get<3>(state.m_atoms.m_entries[v1752]) = v1788;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1752])) = v1789;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1752])) = v1790;
                            std::get<5>(state.m_atoms.m_entries[v1752]) = v1791;
                            std::get<6>(state.m_atoms.m_entries[v1752]) = v1792;
                            std::get<7>(state.m_atoms.m_entries[v1752]) = v1793;
                            v1805 = false;
                            v1806 = v1752;
                        }
                        else
                        {
                            v1805 = true;
                            v1806 = loop_v1714;
                        }

                        v1861 = v1805;
                        v1862 = v1806;
                    }
                    else
                    {
                        const float v1815 = std::get<6>(state.m_atoms.m_entries[loop_v1714]);
                        const float v1825 = std::get<6>(state.m_atoms.m_entries[v1717]);
                        const double v1827 = static_cast<double>(v1815);
                        const bool v1828 = std::isfinite(v1827);
                        const bool v1829 = (v1828 == true);
                        bool v1836;
                        if (v1829)
                        {
                            const double v1830 = static_cast<double>(v1825);
                            const bool v1831 = std::isfinite(v1830);
                            const bool v1832 = !v1831;
                            bool v1835;
                            if (v1832)
                            {
                                v1835 = true;
                            }
                            else
                            {
                                const bool v1833 = (v1825 < v1815);
                                bool v1834;
                                if (v1833)
                                {
                                    v1834 = true;
                                }
                                else
                                {
                                    v1834 = false;
                                }

                                v1835 = v1834;
                            }

                            v1836 = v1835;
                        }
                        else
                        {
                            v1836 = false;
                        }

                        const bool v1837 = (v1836 == true);
                        bool v1859;
                        size_t v1860;
                        if (v1837)
                        {
                            const float v1839 = std::get<0>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1840 = std::get<1>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1841 = std::get<2>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1842 = std::get<3>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1843 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1714]));
                            const size_t v1844 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1714]));
                            const float v1845 = std::get<5>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1846 = std::get<6>(state.m_atoms.m_entries[loop_v1714]);
                            const double v1847 = std::get<7>(state.m_atoms.m_entries[loop_v1714]);
                            const float v1849 = std::get<0>(state.m_atoms.m_entries[v1717]);
                            const float v1850 = std::get<1>(state.m_atoms.m_entries[v1717]);
                            const float v1851 = std::get<2>(state.m_atoms.m_entries[v1717]);
                            const float v1852 = std::get<3>(state.m_atoms.m_entries[v1717]);
                            const float v1853 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1717]));
                            const size_t v1854 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1717]));
                            const float v1855 = std::get<5>(state.m_atoms.m_entries[v1717]);
                            const float v1856 = std::get<6>(state.m_atoms.m_entries[v1717]);
                            const double v1857 = std::get<7>(state.m_atoms.m_entries[v1717]);
                            const size_t v1858 = loop_v1714;
                            std::get<0>(state.m_atoms.m_entries[v1858]) = v1849;
                            std::get<1>(state.m_atoms.m_entries[v1858]) = v1850;
                            std::get<2>(state.m_atoms.m_entries[v1858]) = v1851;
                            std::get<3>(state.m_atoms.m_entries[v1858]) = v1852;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1858])) = v1853;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1858])) = v1854;
                            std::get<5>(state.m_atoms.m_entries[v1858]) = v1855;
                            std::get<6>(state.m_atoms.m_entries[v1858]) = v1856;
                            std::get<7>(state.m_atoms.m_entries[v1858]) = v1857;
                            std::get<0>(state.m_atoms.m_entries[v1717]) = v1839;
                            std::get<1>(state.m_atoms.m_entries[v1717]) = v1840;
                            std::get<2>(state.m_atoms.m_entries[v1717]) = v1841;
                            std::get<3>(state.m_atoms.m_entries[v1717]) = v1842;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1717])) = v1843;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1717])) = v1844;
                            std::get<5>(state.m_atoms.m_entries[v1717]) = v1845;
                            std::get<6>(state.m_atoms.m_entries[v1717]) = v1846;
                            std::get<7>(state.m_atoms.m_entries[v1717]) = v1847;
                            v1859 = false;
                            v1860 = v1717;
                        }
                        else
                        {
                            v1859 = true;
                            v1860 = loop_v1714;
                        }

                        v1861 = v1859;
                        v1862 = v1860;
                    }

                    v1863 = v1861;
                    v1864 = v1862;
                }
                else
                {
                    v1863 = true;
                    v1864 = loop_v1714;
                }

                loop_v1714 = v1864;
                if (v1863)
                {
                    break;
                }
            }

        }

        const size_t v1865 = loop_v1515;
        struct loop_v1866_Type
        {
        };

        [[maybe_unused]] loop_v1866_Type loop_v1866;
        for (std::size_t v1867 = 0; v1867 < v1865; ++v1867)
        {
            const size_t v1868 = (static_cast<size_t>(v1867) + static_cast<size_t>(1));
            const size_t v1869 = (static_cast<size_t>(loop_v1515) - static_cast<size_t>(v1868));
            const bool v1870 = (0 < v1869);
            if (v1870)
            {
                const float v1872 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v1873 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v1874 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v1875 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v1876 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v1877 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v1878 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v1879 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v1880 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v1882 = std::get<0>(state.m_atoms.m_entries[v1869]);
                const float v1883 = std::get<1>(state.m_atoms.m_entries[v1869]);
                const float v1884 = std::get<2>(state.m_atoms.m_entries[v1869]);
                const float v1885 = std::get<3>(state.m_atoms.m_entries[v1869]);
                const float v1886 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1869]));
                const size_t v1887 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1869]));
                const float v1888 = std::get<5>(state.m_atoms.m_entries[v1869]);
                const float v1889 = std::get<6>(state.m_atoms.m_entries[v1869]);
                const double v1890 = std::get<7>(state.m_atoms.m_entries[v1869]);
                const size_t v1891 = 0;
                std::get<0>(state.m_atoms.m_entries[v1891]) = v1882;
                std::get<1>(state.m_atoms.m_entries[v1891]) = v1883;
                std::get<2>(state.m_atoms.m_entries[v1891]) = v1884;
                std::get<3>(state.m_atoms.m_entries[v1891]) = v1885;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1891])) = v1886;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1891])) = v1887;
                std::get<5>(state.m_atoms.m_entries[v1891]) = v1888;
                std::get<6>(state.m_atoms.m_entries[v1891]) = v1889;
                std::get<7>(state.m_atoms.m_entries[v1891]) = v1890;
                std::get<0>(state.m_atoms.m_entries[v1869]) = v1872;
                std::get<1>(state.m_atoms.m_entries[v1869]) = v1873;
                std::get<2>(state.m_atoms.m_entries[v1869]) = v1874;
                std::get<3>(state.m_atoms.m_entries[v1869]) = v1875;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1869])) = v1876;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1869])) = v1877;
                std::get<5>(state.m_atoms.m_entries[v1869]) = v1878;
                std::get<6>(state.m_atoms.m_entries[v1869]) = v1879;
                std::get<7>(state.m_atoms.m_entries[v1869]) = v1880;
                [[maybe_unused]] size_t loop_v1892;
                loop_v1892 = 0;
                for (std::size_t v1893 = 0; v1893 < 12; ++v1893)
                {
                    const size_t v1894 = (static_cast<size_t>(loop_v1892) * static_cast<size_t>(2));
                    const size_t v1895 = (static_cast<size_t>(v1894) + static_cast<size_t>(1));
                    const bool v1896 = (v1895 < v1869);
                    bool v2041;
                    size_t v2042;
                    if (v1896)
                    {
                        const size_t v1897 = (static_cast<size_t>(v1895) + static_cast<size_t>(1));
                        const bool v1898 = (v1897 < v1869);
                        bool v2039;
                        size_t v2040;
                        if (v1898)
                        {
                            const float v1907 = std::get<6>(state.m_atoms.m_entries[v1895]);
                            const float v1917 = std::get<6>(state.m_atoms.m_entries[v1897]);
                            const double v1919 = static_cast<double>(v1907);
                            const bool v1920 = std::isfinite(v1919);
                            const bool v1921 = (v1920 == true);
                            bool v1928;
                            if (v1921)
                            {
                                const double v1922 = static_cast<double>(v1917);
                                const bool v1923 = std::isfinite(v1922);
                                const bool v1924 = !v1923;
                                bool v1927;
                                if (v1924)
                                {
                                    v1927 = true;
                                }
                                else
                                {
                                    const bool v1925 = (v1917 < v1907);
                                    bool v1926;
                                    if (v1925)
                                    {
                                        v1926 = true;
                                    }
                                    else
                                    {
                                        v1926 = false;
                                    }

                                    v1927 = v1926;
                                }

                                v1928 = v1927;
                            }
                            else
                            {
                                v1928 = false;
                            }

                            const bool v1929 = (v1928 == true);
                            size_t v1930;
                            if (v1929)
                            {
                                v1930 = v1897;
                            }
                            else
                            {
                                v1930 = v1895;
                            }

                            const float v1939 = std::get<6>(state.m_atoms.m_entries[loop_v1892]);
                            const float v1949 = std::get<6>(state.m_atoms.m_entries[v1930]);
                            const double v1951 = static_cast<double>(v1939);
                            const bool v1952 = std::isfinite(v1951);
                            const bool v1953 = (v1952 == true);
                            bool v1960;
                            if (v1953)
                            {
                                const double v1954 = static_cast<double>(v1949);
                                const bool v1955 = std::isfinite(v1954);
                                const bool v1956 = !v1955;
                                bool v1959;
                                if (v1956)
                                {
                                    v1959 = true;
                                }
                                else
                                {
                                    const bool v1957 = (v1949 < v1939);
                                    bool v1958;
                                    if (v1957)
                                    {
                                        v1958 = true;
                                    }
                                    else
                                    {
                                        v1958 = false;
                                    }

                                    v1959 = v1958;
                                }

                                v1960 = v1959;
                            }
                            else
                            {
                                v1960 = false;
                            }

                            const bool v1961 = (v1960 == true);
                            bool v1983;
                            size_t v1984;
                            if (v1961)
                            {
                                const float v1963 = std::get<0>(state.m_atoms.m_entries[loop_v1892]);
                                const float v1964 = std::get<1>(state.m_atoms.m_entries[loop_v1892]);
                                const float v1965 = std::get<2>(state.m_atoms.m_entries[loop_v1892]);
                                const float v1966 = std::get<3>(state.m_atoms.m_entries[loop_v1892]);
                                const float v1967 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1892]));
                                const size_t v1968 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1892]));
                                const float v1969 = std::get<5>(state.m_atoms.m_entries[loop_v1892]);
                                const float v1970 = std::get<6>(state.m_atoms.m_entries[loop_v1892]);
                                const double v1971 = std::get<7>(state.m_atoms.m_entries[loop_v1892]);
                                const float v1973 = std::get<0>(state.m_atoms.m_entries[v1930]);
                                const float v1974 = std::get<1>(state.m_atoms.m_entries[v1930]);
                                const float v1975 = std::get<2>(state.m_atoms.m_entries[v1930]);
                                const float v1976 = std::get<3>(state.m_atoms.m_entries[v1930]);
                                const float v1977 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1930]));
                                const size_t v1978 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1930]));
                                const float v1979 = std::get<5>(state.m_atoms.m_entries[v1930]);
                                const float v1980 = std::get<6>(state.m_atoms.m_entries[v1930]);
                                const double v1981 = std::get<7>(state.m_atoms.m_entries[v1930]);
                                const size_t v1982 = loop_v1892;
                                std::get<0>(state.m_atoms.m_entries[v1982]) = v1973;
                                std::get<1>(state.m_atoms.m_entries[v1982]) = v1974;
                                std::get<2>(state.m_atoms.m_entries[v1982]) = v1975;
                                std::get<3>(state.m_atoms.m_entries[v1982]) = v1976;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1982])) = v1977;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1982])) = v1978;
                                std::get<5>(state.m_atoms.m_entries[v1982]) = v1979;
                                std::get<6>(state.m_atoms.m_entries[v1982]) = v1980;
                                std::get<7>(state.m_atoms.m_entries[v1982]) = v1981;
                                std::get<0>(state.m_atoms.m_entries[v1930]) = v1963;
                                std::get<1>(state.m_atoms.m_entries[v1930]) = v1964;
                                std::get<2>(state.m_atoms.m_entries[v1930]) = v1965;
                                std::get<3>(state.m_atoms.m_entries[v1930]) = v1966;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1930])) = v1967;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1930])) = v1968;
                                std::get<5>(state.m_atoms.m_entries[v1930]) = v1969;
                                std::get<6>(state.m_atoms.m_entries[v1930]) = v1970;
                                std::get<7>(state.m_atoms.m_entries[v1930]) = v1971;
                                v1983 = false;
                                v1984 = v1930;
                            }
                            else
                            {
                                v1983 = true;
                                v1984 = loop_v1892;
                            }

                            v2039 = v1983;
                            v2040 = v1984;
                        }
                        else
                        {
                            const float v1993 = std::get<6>(state.m_atoms.m_entries[loop_v1892]);
                            const float v2003 = std::get<6>(state.m_atoms.m_entries[v1895]);
                            const double v2005 = static_cast<double>(v1993);
                            const bool v2006 = std::isfinite(v2005);
                            const bool v2007 = (v2006 == true);
                            bool v2014;
                            if (v2007)
                            {
                                const double v2008 = static_cast<double>(v2003);
                                const bool v2009 = std::isfinite(v2008);
                                const bool v2010 = !v2009;
                                bool v2013;
                                if (v2010)
                                {
                                    v2013 = true;
                                }
                                else
                                {
                                    const bool v2011 = (v2003 < v1993);
                                    bool v2012;
                                    if (v2011)
                                    {
                                        v2012 = true;
                                    }
                                    else
                                    {
                                        v2012 = false;
                                    }

                                    v2013 = v2012;
                                }

                                v2014 = v2013;
                            }
                            else
                            {
                                v2014 = false;
                            }

                            const bool v2015 = (v2014 == true);
                            bool v2037;
                            size_t v2038;
                            if (v2015)
                            {
                                const float v2017 = std::get<0>(state.m_atoms.m_entries[loop_v1892]);
                                const float v2018 = std::get<1>(state.m_atoms.m_entries[loop_v1892]);
                                const float v2019 = std::get<2>(state.m_atoms.m_entries[loop_v1892]);
                                const float v2020 = std::get<3>(state.m_atoms.m_entries[loop_v1892]);
                                const float v2021 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1892]));
                                const size_t v2022 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1892]));
                                const float v2023 = std::get<5>(state.m_atoms.m_entries[loop_v1892]);
                                const float v2024 = std::get<6>(state.m_atoms.m_entries[loop_v1892]);
                                const double v2025 = std::get<7>(state.m_atoms.m_entries[loop_v1892]);
                                const float v2027 = std::get<0>(state.m_atoms.m_entries[v1895]);
                                const float v2028 = std::get<1>(state.m_atoms.m_entries[v1895]);
                                const float v2029 = std::get<2>(state.m_atoms.m_entries[v1895]);
                                const float v2030 = std::get<3>(state.m_atoms.m_entries[v1895]);
                                const float v2031 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1895]));
                                const size_t v2032 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1895]));
                                const float v2033 = std::get<5>(state.m_atoms.m_entries[v1895]);
                                const float v2034 = std::get<6>(state.m_atoms.m_entries[v1895]);
                                const double v2035 = std::get<7>(state.m_atoms.m_entries[v1895]);
                                const size_t v2036 = loop_v1892;
                                std::get<0>(state.m_atoms.m_entries[v2036]) = v2027;
                                std::get<1>(state.m_atoms.m_entries[v2036]) = v2028;
                                std::get<2>(state.m_atoms.m_entries[v2036]) = v2029;
                                std::get<3>(state.m_atoms.m_entries[v2036]) = v2030;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v2036])) = v2031;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v2036])) = v2032;
                                std::get<5>(state.m_atoms.m_entries[v2036]) = v2033;
                                std::get<6>(state.m_atoms.m_entries[v2036]) = v2034;
                                std::get<7>(state.m_atoms.m_entries[v2036]) = v2035;
                                std::get<0>(state.m_atoms.m_entries[v1895]) = v2017;
                                std::get<1>(state.m_atoms.m_entries[v1895]) = v2018;
                                std::get<2>(state.m_atoms.m_entries[v1895]) = v2019;
                                std::get<3>(state.m_atoms.m_entries[v1895]) = v2020;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1895])) = v2021;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1895])) = v2022;
                                std::get<5>(state.m_atoms.m_entries[v1895]) = v2023;
                                std::get<6>(state.m_atoms.m_entries[v1895]) = v2024;
                                std::get<7>(state.m_atoms.m_entries[v1895]) = v2025;
                                v2037 = false;
                                v2038 = v1895;
                            }
                            else
                            {
                                v2037 = true;
                                v2038 = loop_v1892;
                            }

                            v2039 = v2037;
                            v2040 = v2038;
                        }

                        v2041 = v2039;
                        v2042 = v2040;
                    }
                    else
                    {
                        v2041 = true;
                        v2042 = loop_v1892;
                    }

                    loop_v1892 = v2042;
                    if (v2041)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v2043 = (loop_v1515 < input.m_tracking.m_budget);
        size_t v2044;
        if (v2043)
        {
            v2044 = loop_v1515;
        }
        else
        {
            v2044 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v2045;
        loop_v2045 = 0;
        for (std::size_t v2046 = 0; v2046 < v2044; ++v2046)
        {
            const bool v2047 = (loop_v2045 < 256);
            bool v2083;
            size_t v2084;
            if (v2047)
            {
                const float v2072 = std::get<6>(state.m_atoms.m_entries[loop_v2045]);
                const double v2074 = static_cast<double>(v2072);
                const bool v2075 = std::isfinite(v2074);
                bool v2078;
                if (v2075)
                {
                    const bool v2076 = (0xa7c5acp-40f <= v2072);
                    bool v2077;
                    if (v2076)
                    {
                        v2077 = true;
                    }
                    else
                    {
                        v2077 = false;
                    }

                    v2078 = v2077;
                }
                else
                {
                    v2078 = false;
                }

                const bool v2079 = (v2078 == true);
                bool v2081;
                size_t v2082;
                if (v2079)
                {
                    const size_t v2080 = (static_cast<size_t>(loop_v2045) + static_cast<size_t>(1));
                    v2081 = false;
                    v2082 = v2080;
                }
                else
                {
                    v2081 = true;
                    v2082 = loop_v2045;
                }

                v2083 = v2081;
                v2084 = v2082;
            }
            else
            {
                v2083 = true;
                v2084 = loop_v2045;
            }

            loop_v2045 = v2084;
            if (v2083)
            {
                break;
            }
        }

        const size_t v2085 = loop_v2045;
        state.m_count = v2085;
    }

};
