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
                struct
                {
                    std::array<float, 4096> m_table;
                } m_input;

                struct
                {
                    std::array<float, 2048> m_real;
                    std::array<float, 2048> m_imag;
                } m_analysis;

                struct
                {
                    std::array<float, 2048> m_real;
                    std::array<float, 2048> m_imag;
                } m_synthesis;

                struct
                {
                    std::array<float, 4096> m_table;
                } m_output;

            } m_transform;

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
        const size_t v11 = 2048;
        std::array<float, 2048> v12;
        for (std::size_t v13 = 0; v13 < v11; ++v13)
        {
            const float v14 = state.m_extraction.m_transform.m_analysis.m_real[v13];
            const float v15 = state.m_extraction.m_transform.m_analysis.m_real[v13];
            const float v16 = (v14 * v15);
            const float v17 = state.m_extraction.m_transform.m_analysis.m_imag[v13];
            const float v18 = state.m_extraction.m_transform.m_analysis.m_imag[v13];
            const float v19 = (v17 * v18);
            const float v20 = (v16 + v19);
            const float v21 = std::sqrt(v20);
            v12[v13] = v21;
        }

        struct loop_v22_Type
        {
        };

        [[maybe_unused]] loop_v22_Type loop_v22;
        for (std::size_t v23 = 0; v23 < 2045; ++v23)
        {
            const size_t v24 = (static_cast<size_t>(2046) - static_cast<size_t>(v23));
            const size_t v25 = (static_cast<size_t>(v24) - static_cast<size_t>(1));
            const size_t v26 = (static_cast<size_t>(v24) + static_cast<size_t>(1));
            const bool v27 = (v12[v25] < v12[v24]);
            bool v28;
            if (v27)
            {
                v28 = true;
            }
            else
            {
                v28 = false;
            }

            bool v31;
            if (v28)
            {
                const bool v29 = (v12[v26] <= v12[v24]);
                bool v30;
                if (v29)
                {
                    v30 = true;
                }
                else
                {
                    v30 = false;
                }

                v31 = v30;
            }
            else
            {
                v31 = false;
            }

            bool v34;
            if (v31)
            {
                const bool v32 = (input.m_extraction.m_threshold <= v12[v24]);
                bool v33;
                if (v32)
                {
                    v33 = true;
                }
                else
                {
                    v33 = false;
                }

                v34 = v33;
            }
            else
            {
                v34 = false;
            }

            const bool v35 = (v34 == true);
            if (v35)
            {
                const float v36 = static_cast<float>(v24);
                const bool v37 = (v12[v25] <= 0xbce508p-90f);
                float v38;
                if (v37)
                {
                    v38 = 0xbce508p-90f;
                }
                else
                {
                    v38 = v12[v25];
                }

                const double v39 = static_cast<double>(v38);
                const double v40 = std::log(v39);
                const float v41 = static_cast<float>(v40);
                const bool v42 = (v12[v24] <= 0xbce508p-90f);
                float v43;
                if (v42)
                {
                    v43 = 0xbce508p-90f;
                }
                else
                {
                    v43 = v12[v24];
                }

                const double v44 = static_cast<double>(v43);
                const double v45 = std::log(v44);
                const float v46 = static_cast<float>(v45);
                const bool v47 = (v12[v26] <= 0xbce508p-90f);
                float v48;
                if (v47)
                {
                    v48 = 0xbce508p-90f;
                }
                else
                {
                    v48 = v12[v26];
                }

                const double v49 = static_cast<double>(v48);
                const double v50 = std::log(v49);
                const float v51 = static_cast<float>(v50);
                const float v52 = (0x800000p-22f * v46);
                const float v53 = (v41 - v52);
                const float v54 = (v53 + v51);
                const bool v55 = (v54 < 0.0f);
                float v57;
                if (v55)
                {
                    const float v56 = (-v54);
                    v57 = v56;
                }
                else
                {
                    v57 = v54;
                }

                const bool v58 = (0xdbe6ffp-57f < v57);
                float v62;
                if (v58)
                {
                    const float v59 = (v41 - v51);
                    const float v60 = (0x800000p-24f * v59);
                    const float v61 = (v60 / v54);
                    v62 = v61;
                }
                else
                {
                    v62 = 0.0f;
                }

                const float v63 = (v36 + v62);
                const float v64 = std::floor(v63);
                const double v65 = static_cast<double>(v64);
                const std::int64_t v66 = CodegenInteger::SaturatingFromFloat(v65);
                struct loop_v67_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v67_Type loop_v67;
                loop_v67.m_fst.m_real = 0.0f;
                loop_v67.m_fst.m_imag = 0.0f;
                loop_v67.m_snd = 0.0f;
                for (std::size_t v68 = 0; v68 < 17; ++v68)
                {
                    const bool v69 = (static_cast<std::int64_t>(-8LL) <= v66);
                    bool v70;
                    if (v69)
                    {
                        v70 = true;
                    }
                    else
                    {
                        v70 = false;
                    }

                    bool v85;
                    size_t v86;
                    if (v70)
                    {
                        const bool v71 = (v66 <= static_cast<std::int64_t>(2055LL));
                        bool v72;
                        if (v71)
                        {
                            v72 = true;
                        }
                        else
                        {
                            v72 = false;
                        }

                        bool v83;
                        size_t v84;
                        if (v72)
                        {
                            const std::int64_t v73 = static_cast<std::int64_t>(v68);
                            const std::int64_t v74 = (static_cast<std::int64_t>(v66) + static_cast<std::int64_t>(v73));
                            const std::int64_t v75 = (static_cast<std::int64_t>(v74) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v76 = (static_cast<std::int64_t>(0LL) < v75);
                            bool v81;
                            size_t v82;
                            if (v76)
                            {
                                const bool v77 = (v75 < static_cast<std::int64_t>(2048LL));
                                bool v79;
                                size_t v80;
                                if (v77)
                                {
                                    const size_t v78 = static_cast<size_t>(v75);
                                    v79 = true;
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

                            v83 = v81;
                            v84 = v82;
                        }
                        else
                        {
                            v83 = false;
                            v84 = size_t{};
                        }

                        v85 = v83;
                        v86 = v84;
                    }
                    else
                    {
                        v85 = false;
                        v86 = size_t{};
                    }

                    float v161;
                    float v162;
                    float v163;
                    if (v85)
                    {
                        const float v97 = static_cast<float>(v86);
                        const float v98 = (v63 - v97);
                        const float v99 = (v98 + 0x800000p-20f);
                        const float v100 = (v99 * 0x800000p-11f);
                        const float v101 = (v100 / 0x880000p-19f);
                        const double v102 = static_cast<double>(v101);
                        const std::int64_t v103 = CodegenInteger::SaturatingFromFloat(v102);
                        const bool v104 = (v101 <= 0.0f);
                        float v133;
                        float v134;
                        if (v104)
                        {
                            const float v105 = state.m_extraction.m_hann.m_real[0];
                            const float v106 = state.m_extraction.m_hann.m_imag[0];
                            v133 = v105;
                            v134 = v106;
                        }
                        else
                        {
                            const bool v107 = (static_cast<std::int64_t>(0LL) <= v103);
                            float v131;
                            float v132;
                            if (v107)
                            {
                                const size_t v108 = static_cast<size_t>(v103);
                                const bool v109 = (v108 < 4096);
                                float v127;
                                float v128;
                                if (v109)
                                {
                                    const size_t v110 = (static_cast<size_t>(v108) + static_cast<size_t>(1));
                                    const float v111 = static_cast<float>(v108);
                                    const float v112 = (v101 - v111);
                                    const float v113 = state.m_extraction.m_hann.m_real[v108];
                                    const float v114 = (1.0f - v112);
                                    const float v115 = (v113 * v114);
                                    const float v116 = state.m_extraction.m_hann.m_real[v110];
                                    const float v117 = (v116 * v112);
                                    const float v118 = (v115 + v117);
                                    const float v119 = state.m_extraction.m_hann.m_imag[v108];
                                    const float v120 = (1.0f - v112);
                                    const float v121 = (v119 * v120);
                                    const float v122 = state.m_extraction.m_hann.m_imag[v110];
                                    const float v123 = (v122 * v112);
                                    const float v124 = (v121 + v123);
                                    v127 = v118;
                                    v128 = v124;
                                }
                                else
                                {
                                    const float v125 = state.m_extraction.m_hann.m_real[4096];
                                    const float v126 = state.m_extraction.m_hann.m_imag[4096];
                                    v127 = v125;
                                    v128 = v126;
                                }

                                v131 = v127;
                                v132 = v128;
                            }
                            else
                            {
                                const float v129 = state.m_extraction.m_hann.m_real[0];
                                const float v130 = state.m_extraction.m_hann.m_imag[0];
                                v131 = v129;
                                v132 = v130;
                            }

                            v133 = v131;
                            v134 = v132;
                        }

                        const float v145 = state.m_extraction.m_transform.m_analysis.m_real[v86];
                        const float v146 = state.m_extraction.m_transform.m_analysis.m_imag[v86];
                        const float v147 = (v133 * v145);
                        const float v148 = (-v134);
                        const float v149 = (v148 * v146);
                        const float v150 = (v147 - v149);
                        const float v151 = (v133 * v146);
                        const float v152 = (-v134);
                        const float v153 = (v152 * v145);
                        const float v154 = (v151 + v153);
                        const float v155 = (loop_v67.m_fst.m_real + v150);
                        const float v156 = (loop_v67.m_fst.m_imag + v154);
                        const float v157 = (v133 * v133);
                        const float v158 = (v134 * v134);
                        const float v159 = (v157 + v158);
                        const float v160 = (loop_v67.m_snd + v159);
                        v161 = v155;
                        v162 = v156;
                        v163 = v160;
                    }
                    else
                    {
                        v161 = loop_v67.m_fst.m_real;
                        v162 = loop_v67.m_fst.m_imag;
                        v163 = loop_v67.m_snd;
                    }

                    loop_v67.m_fst.m_real = v161;
                    loop_v67.m_fst.m_imag = v162;
                    loop_v67.m_snd = v163;
                }

                const bool v164 = (0.0f < loop_v67.m_snd);
                if (v164)
                {
                    const float v165 = (loop_v67.m_fst.m_real / loop_v67.m_snd);
                    const float v166 = (loop_v67.m_fst.m_imag / loop_v67.m_snd);
                    const float v167 = (v63 / 0x800000p-11f);
                    const float v168 = (v165 * v165);
                    const float v169 = (v166 * v166);
                    const float v170 = (v168 + v169);
                    const float v171 = std::sqrt(v170);
                    const float v172 = (0x800000p-24f * v171);
                    const float v173 = (Math::ATan2(v166, v165) / 0xC90FDBp-21f);
                    const float v174 = std::floor(v63);
                    const double v175 = static_cast<double>(v174);
                    const std::int64_t v176 = CodegenInteger::SaturatingFromFloat(v175);
                    const float v177 = (0x800000p-22f * v172);
                    const float v178 = (v173 + 0x800000p-24f);
                    const float v179 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v178))[0];
                    const float v180 = (v177 * v179);
                    const float v181 = (0x800000p-22f * v172);
                    const float v182 = (v173 + 0x800000p-24f);
                    const float v183 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v182))[0];
                    const float v184 = (v181 * v183);
                    struct loop_v185_Type
                    {
                    };

                    [[maybe_unused]] loop_v185_Type loop_v185;
                    for (std::size_t v186 = 0; v186 < 17; ++v186)
                    {
                        const bool v187 = (static_cast<std::int64_t>(-8LL) <= v176);
                        bool v188;
                        if (v187)
                        {
                            v188 = true;
                        }
                        else
                        {
                            v188 = false;
                        }

                        bool v203;
                        size_t v204;
                        if (v188)
                        {
                            const bool v189 = (v176 <= static_cast<std::int64_t>(2055LL));
                            bool v190;
                            if (v189)
                            {
                                v190 = true;
                            }
                            else
                            {
                                v190 = false;
                            }

                            bool v201;
                            size_t v202;
                            if (v190)
                            {
                                const std::int64_t v191 = static_cast<std::int64_t>(v186);
                                const std::int64_t v192 = (static_cast<std::int64_t>(v176) + static_cast<std::int64_t>(v191));
                                const std::int64_t v193 = (static_cast<std::int64_t>(v192) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v194 = (static_cast<std::int64_t>(0LL) < v193);
                                bool v199;
                                size_t v200;
                                if (v194)
                                {
                                    const bool v195 = (v193 < static_cast<std::int64_t>(2048LL));
                                    bool v197;
                                    size_t v198;
                                    if (v195)
                                    {
                                        const size_t v196 = static_cast<size_t>(v193);
                                        v197 = true;
                                        v198 = v196;
                                    }
                                    else
                                    {
                                        v197 = false;
                                        v198 = size_t{};
                                    }

                                    v199 = v197;
                                    v200 = v198;
                                }
                                else
                                {
                                    v199 = false;
                                    v200 = size_t{};
                                }

                                v201 = v199;
                                v202 = v200;
                            }
                            else
                            {
                                v201 = false;
                                v202 = size_t{};
                            }

                            v203 = v201;
                            v204 = v202;
                        }
                        else
                        {
                            v203 = false;
                            v204 = size_t{};
                        }

                        if (v203)
                        {
                            const float v215 = static_cast<float>(v204);
                            const float v216 = (v63 - v215);
                            const float v217 = (v216 + 0x800000p-20f);
                            const float v218 = (v217 * 0x800000p-11f);
                            const float v219 = (v218 / 0x880000p-19f);
                            const double v220 = static_cast<double>(v219);
                            const std::int64_t v221 = CodegenInteger::SaturatingFromFloat(v220);
                            const bool v222 = (v219 <= 0.0f);
                            float v251;
                            float v252;
                            if (v222)
                            {
                                const float v223 = state.m_extraction.m_hann.m_real[0];
                                const float v224 = state.m_extraction.m_hann.m_imag[0];
                                v251 = v223;
                                v252 = v224;
                            }
                            else
                            {
                                const bool v225 = (static_cast<std::int64_t>(0LL) <= v221);
                                float v249;
                                float v250;
                                if (v225)
                                {
                                    const size_t v226 = static_cast<size_t>(v221);
                                    const bool v227 = (v226 < 4096);
                                    float v245;
                                    float v246;
                                    if (v227)
                                    {
                                        const size_t v228 = (static_cast<size_t>(v226) + static_cast<size_t>(1));
                                        const float v229 = static_cast<float>(v226);
                                        const float v230 = (v219 - v229);
                                        const float v231 = state.m_extraction.m_hann.m_real[v226];
                                        const float v232 = (1.0f - v230);
                                        const float v233 = (v231 * v232);
                                        const float v234 = state.m_extraction.m_hann.m_real[v228];
                                        const float v235 = (v234 * v230);
                                        const float v236 = (v233 + v235);
                                        const float v237 = state.m_extraction.m_hann.m_imag[v226];
                                        const float v238 = (1.0f - v230);
                                        const float v239 = (v237 * v238);
                                        const float v240 = state.m_extraction.m_hann.m_imag[v228];
                                        const float v241 = (v240 * v230);
                                        const float v242 = (v239 + v241);
                                        v245 = v236;
                                        v246 = v242;
                                    }
                                    else
                                    {
                                        const float v243 = state.m_extraction.m_hann.m_real[4096];
                                        const float v244 = state.m_extraction.m_hann.m_imag[4096];
                                        v245 = v243;
                                        v246 = v244;
                                    }

                                    v249 = v245;
                                    v250 = v246;
                                }
                                else
                                {
                                    const float v247 = state.m_extraction.m_hann.m_real[0];
                                    const float v248 = state.m_extraction.m_hann.m_imag[0];
                                    v249 = v247;
                                    v250 = v248;
                                }

                                v251 = v249;
                                v252 = v250;
                            }

                            const float v253 = (v180 * v251);
                            const float v254 = (v184 * v252);
                            const float v255 = (v253 - v254);
                            const float v256 = (v180 * v252);
                            const float v257 = (v184 * v251);
                            const float v258 = (v256 + v257);
                            const float v259 = (state.m_extraction.m_transform.m_analysis.m_real[v204] + v255);
                            state.m_extraction.m_transform.m_analysis.m_real[v204] = v259;
                            const float v260 = (state.m_extraction.m_transform.m_analysis.m_imag[v204] + v258);
                            state.m_extraction.m_transform.m_analysis.m_imag[v204] = v260;
                        }
                        else
                        {
                        }

                    }

                    const size_t v270 = state.m_extraction.m_count;
                    const bool v271 = (v270 < 1023);
                    if (v271)
                    {
                        std::get<0>(state.m_extraction.m_peaks.m_entries[v270]) = v167;
                        std::get<1>(state.m_extraction.m_peaks.m_entries[v270]) = v172;
                        std::get<2>(state.m_extraction.m_peaks.m_entries[v270]) = v173;
                        const size_t v272 = (static_cast<size_t>(v270) + static_cast<size_t>(1));
                        state.m_extraction.m_count = v272;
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

        struct loop_v273_Type
        {
        };

        [[maybe_unused]] loop_v273_Type loop_v273;
        for (std::size_t v274 = 0; v274 < 2048; ++v274)
        {
            const float v296 = state.m_binLogFrequencies[v274];
            const bool v297 = (v296 <= 0.0f);
            float v346;
            if (v297)
            {
                const double v298 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                const bool v299 = (0x119799812dea11p-92 <= v298);
                double v301;
                if (v299)
                {
                    const double v300 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                    v301 = v300;
                }
                else
                {
                    v301 = 0x119799812dea11p-92;
                }

                const float v302 = static_cast<float>(v301);
                v346 = v302;
            }
            else
            {
                const bool v303 = (0xc00000p-21f < v296);
                float v345;
                if (v303)
                {
                    const double v304 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                    const bool v305 = (0x119799812dea11p-92 <= v304);
                    double v307;
                    if (v305)
                    {
                        const double v306 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                        v307 = v306;
                    }
                    else
                    {
                        v307 = 0x119799812dea11p-92;
                    }

                    const float v308 = static_cast<float>(v307);
                    v345 = v308;
                }
                else
                {
                    const bool v309 = (v296 <= 0x800000p-22f);
                    float v318;
                    size_t v319;
                    if (v309)
                    {
                        const float v310 = (v296 / 0x800000p-22f);
                        v318 = v310;
                        v319 = 0;
                    }
                    else
                    {
                        const bool v311 = (v296 <= 0x800000p-21f);
                        float v316;
                        size_t v317;
                        if (v311)
                        {
                            const float v312 = (v296 - 0x800000p-22f);
                            const float v313 = (v312 / 0x800000p-22f);
                            v316 = v313;
                            v317 = 1;
                        }
                        else
                        {
                            const float v314 = (v296 - 0x800000p-21f);
                            const float v315 = (v314 / 0x800000p-22f);
                            v316 = v315;
                            v317 = 2;
                        }

                        v318 = v316;
                        v319 = v317;
                    }

                    const double v320 = static_cast<double>(input.m_tracking.m_linearFrequency[v319]);
                    const bool v321 = (0x119799812dea11p-92 <= v320);
                    double v323;
                    if (v321)
                    {
                        const double v322 = static_cast<double>(input.m_tracking.m_linearFrequency[v319]);
                        v323 = v322;
                    }
                    else
                    {
                        v323 = 0x119799812dea11p-92;
                    }

                    const bool v324 = (v319 < 3);
                    size_t v326;
                    if (v324)
                    {
                        const size_t v325 = (static_cast<size_t>(v319) + static_cast<size_t>(1));
                        v326 = v325;
                    }
                    else
                    {
                        v326 = 0;
                    }

                    const double v327 = static_cast<double>(input.m_tracking.m_linearFrequency[v326]);
                    const bool v328 = (0x119799812dea11p-92 <= v327);
                    double v333;
                    if (v328)
                    {
                        const bool v329 = (v319 < 3);
                        size_t v331;
                        if (v329)
                        {
                            const size_t v330 = (static_cast<size_t>(v319) + static_cast<size_t>(1));
                            v331 = v330;
                        }
                        else
                        {
                            v331 = 0;
                        }

                        const double v332 = static_cast<double>(input.m_tracking.m_linearFrequency[v331]);
                        v333 = v332;
                    }
                    else
                    {
                        v333 = 0x119799812dea11p-92;
                    }

                    const bool v334 = (v323 == v333);
                    const bool v335 = (v334 == true);
                    float v344;
                    if (v335)
                    {
                        const float v336 = static_cast<float>(v323);
                        v344 = v336;
                    }
                    else
                    {
                        const double v337 = static_cast<double>(v318);
                        const double v338 = (v333 / v323);
                        const double v339 = std::log(v338);
                        const double v340 = (v337 * v339);
                        const double v341 = std::exp(v340);
                        const double v342 = (v323 * v341);
                        const float v343 = static_cast<float>(v342);
                        v344 = v343;
                    }

                    v345 = v344;
                }

                v346 = v345;
            }

            const float v347 = (v296 * v346);
            const float v348 = (v347 * 0x800000p-21f);
            const float v349 = std::floor(v348);
            const double v350 = static_cast<double>(v349);
            const std::int64_t v351 = CodegenInteger::SaturatingFromFloat(v350);
            const std::int64_t v352 = CodegenInteger::FloorMod(v351, static_cast<std::int64_t>(4LL));
            const float v353 = (v348 - v349);
            const size_t v354 = static_cast<size_t>(v352);
            const float v376 = state.m_extraction.m_transform.m_analysis.m_real[v274];
            const float v377 = state.m_extraction.m_transform.m_analysis.m_real[v274];
            const float v378 = (v376 * v377);
            const float v379 = state.m_extraction.m_transform.m_analysis.m_imag[v274];
            const float v380 = state.m_extraction.m_transform.m_analysis.m_imag[v274];
            const float v381 = (v379 * v380);
            const float v382 = (v378 + v381);
            const float v383 = std::sqrt(v382);
            const float v405 = state.m_residual[v274];
            const float v406 = state.m_residual[v274];
            const bool v407 = (v406 < v383);
            float v458;
            if (v407)
            {
                const double v408 = static_cast<double>(input.m_tracking.m_attack[v354]);
                const bool v409 = (0x119799812dea11p-92 <= v408);
                double v411;
                if (v409)
                {
                    const double v410 = static_cast<double>(input.m_tracking.m_attack[v354]);
                    v411 = v410;
                }
                else
                {
                    v411 = 0x119799812dea11p-92;
                }

                const bool v412 = (v354 < 3);
                size_t v414;
                if (v412)
                {
                    const size_t v413 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
                    v414 = v413;
                }
                else
                {
                    v414 = 0;
                }

                const double v415 = static_cast<double>(input.m_tracking.m_attack[v414]);
                const bool v416 = (0x119799812dea11p-92 <= v415);
                double v421;
                if (v416)
                {
                    const bool v417 = (v354 < 3);
                    size_t v419;
                    if (v417)
                    {
                        const size_t v418 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
                        v419 = v418;
                    }
                    else
                    {
                        v419 = 0;
                    }

                    const double v420 = static_cast<double>(input.m_tracking.m_attack[v419]);
                    v421 = v420;
                }
                else
                {
                    v421 = 0x119799812dea11p-92;
                }

                const bool v422 = (v411 == v421);
                const bool v423 = (v422 == true);
                float v432;
                if (v423)
                {
                    const float v424 = static_cast<float>(v411);
                    v432 = v424;
                }
                else
                {
                    const double v425 = static_cast<double>(v353);
                    const double v426 = (v421 / v411);
                    const double v427 = std::log(v426);
                    const double v428 = (v425 * v427);
                    const double v429 = std::exp(v428);
                    const double v430 = (v411 * v429);
                    const float v431 = static_cast<float>(v430);
                    v432 = v431;
                }

                v458 = v432;
            }
            else
            {
                const double v433 = static_cast<double>(input.m_tracking.m_decay[v354]);
                const bool v434 = (0x119799812dea11p-92 <= v433);
                double v436;
                if (v434)
                {
                    const double v435 = static_cast<double>(input.m_tracking.m_decay[v354]);
                    v436 = v435;
                }
                else
                {
                    v436 = 0x119799812dea11p-92;
                }

                const bool v437 = (v354 < 3);
                size_t v439;
                if (v437)
                {
                    const size_t v438 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
                    v439 = v438;
                }
                else
                {
                    v439 = 0;
                }

                const double v440 = static_cast<double>(input.m_tracking.m_decay[v439]);
                const bool v441 = (0x119799812dea11p-92 <= v440);
                double v446;
                if (v441)
                {
                    const bool v442 = (v354 < 3);
                    size_t v444;
                    if (v442)
                    {
                        const size_t v443 = (static_cast<size_t>(v354) + static_cast<size_t>(1));
                        v444 = v443;
                    }
                    else
                    {
                        v444 = 0;
                    }

                    const double v445 = static_cast<double>(input.m_tracking.m_decay[v444]);
                    v446 = v445;
                }
                else
                {
                    v446 = 0x119799812dea11p-92;
                }

                const bool v447 = (v436 == v446);
                const bool v448 = (v447 == true);
                float v457;
                if (v448)
                {
                    const float v449 = static_cast<float>(v436);
                    v457 = v449;
                }
                else
                {
                    const double v450 = static_cast<double>(v353);
                    const double v451 = (v446 / v436);
                    const double v452 = std::log(v451);
                    const double v453 = (v450 * v452);
                    const double v454 = std::exp(v453);
                    const double v455 = (v436 * v454);
                    const float v456 = static_cast<float>(v455);
                    v457 = v456;
                }

                v458 = v457;
            }

            const float v459 = state.m_residual[v274];
            const float v460 = (v383 - v459);
            const float v461 = (v458 * v460);
            const float v462 = (v405 + v461);
            state.m_residual[v274] = v462;
        }

        const size_t v472 = state.m_extraction.m_count;
        const bool v484 = (v472 < input.m_tracking.m_budget);
        size_t v485;
        if (v484)
        {
            v485 = v472;
        }
        else
        {
            v485 = input.m_tracking.m_budget;
        }

        const size_t v503 = state.m_count;
        const bool v507 = (input.m_tracking.m_budget < v472);
        size_t v508;
        if (v507)
        {
            v508 = v472;
        }
        else
        {
            v508 = 0;
        }

        const size_t v509 = (static_cast<size_t>(v508) / static_cast<size_t>(2));
        struct loop_v510_Type
        {
        };

        [[maybe_unused]] loop_v510_Type loop_v510;
        for (std::size_t v511 = 0; v511 < v509; ++v511)
        {
            const size_t v512 = (static_cast<size_t>(v511) + static_cast<size_t>(1));
            const size_t v513 = (static_cast<size_t>(v509) - static_cast<size_t>(v512));
            [[maybe_unused]] size_t loop_v514;
            loop_v514 = v513;
            for (std::size_t v515 = 0; v515 < 12; ++v515)
            {
                const size_t v516 = (static_cast<size_t>(loop_v514) * static_cast<size_t>(2));
                const size_t v517 = (static_cast<size_t>(v516) + static_cast<size_t>(1));
                const bool v518 = (v517 < v508);
                bool v579;
                size_t v580;
                if (v518)
                {
                    const size_t v519 = (static_cast<size_t>(v517) + static_cast<size_t>(1));
                    const bool v520 = (v519 < v508);
                    bool v577;
                    size_t v578;
                    if (v520)
                    {
                        const float v523 = std::get<1>(state.m_extraction.m_peaks.m_entries[v517]);
                        const float v527 = std::get<1>(state.m_extraction.m_peaks.m_entries[v519]);
                        const bool v529 = (v527 < v523);
                        bool v530;
                        if (v529)
                        {
                            v530 = true;
                        }
                        else
                        {
                            v530 = false;
                        }

                        const bool v531 = (v530 == true);
                        size_t v532;
                        if (v531)
                        {
                            v532 = v519;
                        }
                        else
                        {
                            v532 = v517;
                        }

                        const float v535 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                        const float v539 = std::get<1>(state.m_extraction.m_peaks.m_entries[v532]);
                        const bool v541 = (v539 < v535);
                        bool v542;
                        if (v541)
                        {
                            v542 = true;
                        }
                        else
                        {
                            v542 = false;
                        }

                        const bool v543 = (v542 == true);
                        bool v553;
                        size_t v554;
                        if (v543)
                        {
                            const float v545 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                            const float v546 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                            const float v547 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                            const float v549 = std::get<0>(state.m_extraction.m_peaks.m_entries[v532]);
                            const float v550 = std::get<1>(state.m_extraction.m_peaks.m_entries[v532]);
                            const float v551 = std::get<2>(state.m_extraction.m_peaks.m_entries[v532]);
                            const size_t v552 = loop_v514;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v552]) = v549;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v552]) = v550;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v552]) = v551;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v532]) = v545;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v532]) = v546;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v532]) = v547;
                            v553 = false;
                            v554 = v532;
                        }
                        else
                        {
                            v553 = true;
                            v554 = loop_v514;
                        }

                        v577 = v553;
                        v578 = v554;
                    }
                    else
                    {
                        const float v557 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                        const float v561 = std::get<1>(state.m_extraction.m_peaks.m_entries[v517]);
                        const bool v563 = (v561 < v557);
                        bool v564;
                        if (v563)
                        {
                            v564 = true;
                        }
                        else
                        {
                            v564 = false;
                        }

                        const bool v565 = (v564 == true);
                        bool v575;
                        size_t v576;
                        if (v565)
                        {
                            const float v567 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                            const float v568 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                            const float v569 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v514]);
                            const float v571 = std::get<0>(state.m_extraction.m_peaks.m_entries[v517]);
                            const float v572 = std::get<1>(state.m_extraction.m_peaks.m_entries[v517]);
                            const float v573 = std::get<2>(state.m_extraction.m_peaks.m_entries[v517]);
                            const size_t v574 = loop_v514;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v574]) = v571;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v574]) = v572;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v574]) = v573;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v517]) = v567;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v517]) = v568;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v517]) = v569;
                            v575 = false;
                            v576 = v517;
                        }
                        else
                        {
                            v575 = true;
                            v576 = loop_v514;
                        }

                        v577 = v575;
                        v578 = v576;
                    }

                    v579 = v577;
                    v580 = v578;
                }
                else
                {
                    v579 = true;
                    v580 = loop_v514;
                }

                loop_v514 = v580;
                if (v579)
                {
                    break;
                }
            }

        }

        struct loop_v581_Type
        {
        };

        [[maybe_unused]] loop_v581_Type loop_v581;
        for (std::size_t v582 = 0; v582 < v508; ++v582)
        {
            const size_t v583 = (static_cast<size_t>(v582) + static_cast<size_t>(1));
            const size_t v584 = (static_cast<size_t>(v508) - static_cast<size_t>(v583));
            const bool v585 = (0 < v584);
            if (v585)
            {
                const float v587 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v588 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v589 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v591 = std::get<0>(state.m_extraction.m_peaks.m_entries[v584]);
                const float v592 = std::get<1>(state.m_extraction.m_peaks.m_entries[v584]);
                const float v593 = std::get<2>(state.m_extraction.m_peaks.m_entries[v584]);
                const size_t v594 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v594]) = v591;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v594]) = v592;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v594]) = v593;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v584]) = v587;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v584]) = v588;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v584]) = v589;
                [[maybe_unused]] size_t loop_v595;
                loop_v595 = 0;
                for (std::size_t v596 = 0; v596 < 12; ++v596)
                {
                    const size_t v597 = (static_cast<size_t>(loop_v595) * static_cast<size_t>(2));
                    const size_t v598 = (static_cast<size_t>(v597) + static_cast<size_t>(1));
                    const bool v599 = (v598 < v584);
                    bool v660;
                    size_t v661;
                    if (v599)
                    {
                        const size_t v600 = (static_cast<size_t>(v598) + static_cast<size_t>(1));
                        const bool v601 = (v600 < v584);
                        bool v658;
                        size_t v659;
                        if (v601)
                        {
                            const float v604 = std::get<1>(state.m_extraction.m_peaks.m_entries[v598]);
                            const float v608 = std::get<1>(state.m_extraction.m_peaks.m_entries[v600]);
                            const bool v610 = (v608 < v604);
                            bool v611;
                            if (v610)
                            {
                                v611 = true;
                            }
                            else
                            {
                                v611 = false;
                            }

                            const bool v612 = (v611 == true);
                            size_t v613;
                            if (v612)
                            {
                                v613 = v600;
                            }
                            else
                            {
                                v613 = v598;
                            }

                            const float v616 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                            const float v620 = std::get<1>(state.m_extraction.m_peaks.m_entries[v613]);
                            const bool v622 = (v620 < v616);
                            bool v623;
                            if (v622)
                            {
                                v623 = true;
                            }
                            else
                            {
                                v623 = false;
                            }

                            const bool v624 = (v623 == true);
                            bool v634;
                            size_t v635;
                            if (v624)
                            {
                                const float v626 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                                const float v627 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                                const float v628 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                                const float v630 = std::get<0>(state.m_extraction.m_peaks.m_entries[v613]);
                                const float v631 = std::get<1>(state.m_extraction.m_peaks.m_entries[v613]);
                                const float v632 = std::get<2>(state.m_extraction.m_peaks.m_entries[v613]);
                                const size_t v633 = loop_v595;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v633]) = v630;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v633]) = v631;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v633]) = v632;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v613]) = v626;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v613]) = v627;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v613]) = v628;
                                v634 = false;
                                v635 = v613;
                            }
                            else
                            {
                                v634 = true;
                                v635 = loop_v595;
                            }

                            v658 = v634;
                            v659 = v635;
                        }
                        else
                        {
                            const float v638 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                            const float v642 = std::get<1>(state.m_extraction.m_peaks.m_entries[v598]);
                            const bool v644 = (v642 < v638);
                            bool v645;
                            if (v644)
                            {
                                v645 = true;
                            }
                            else
                            {
                                v645 = false;
                            }

                            const bool v646 = (v645 == true);
                            bool v656;
                            size_t v657;
                            if (v646)
                            {
                                const float v648 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                                const float v649 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                                const float v650 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v595]);
                                const float v652 = std::get<0>(state.m_extraction.m_peaks.m_entries[v598]);
                                const float v653 = std::get<1>(state.m_extraction.m_peaks.m_entries[v598]);
                                const float v654 = std::get<2>(state.m_extraction.m_peaks.m_entries[v598]);
                                const size_t v655 = loop_v595;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v655]) = v652;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v655]) = v653;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v655]) = v654;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v598]) = v648;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v598]) = v649;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v598]) = v650;
                                v656 = false;
                                v657 = v598;
                            }
                            else
                            {
                                v656 = true;
                                v657 = loop_v595;
                            }

                            v658 = v656;
                            v659 = v657;
                        }

                        v660 = v658;
                        v661 = v659;
                    }
                    else
                    {
                        v660 = true;
                        v661 = loop_v595;
                    }

                    loop_v595 = v661;
                    if (v660)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v662 = (static_cast<size_t>(v485) / static_cast<size_t>(2));
        struct loop_v663_Type
        {
        };

        [[maybe_unused]] loop_v663_Type loop_v663;
        for (std::size_t v664 = 0; v664 < v662; ++v664)
        {
            const size_t v665 = (static_cast<size_t>(v664) + static_cast<size_t>(1));
            const size_t v666 = (static_cast<size_t>(v662) - static_cast<size_t>(v665));
            [[maybe_unused]] size_t loop_v667;
            loop_v667 = v666;
            for (std::size_t v668 = 0; v668 < 12; ++v668)
            {
                const size_t v669 = (static_cast<size_t>(loop_v667) * static_cast<size_t>(2));
                const size_t v670 = (static_cast<size_t>(v669) + static_cast<size_t>(1));
                const bool v671 = (v670 < v485);
                bool v732;
                size_t v733;
                if (v671)
                {
                    const size_t v672 = (static_cast<size_t>(v670) + static_cast<size_t>(1));
                    const bool v673 = (v672 < v485);
                    bool v730;
                    size_t v731;
                    if (v673)
                    {
                        const float v675 = std::get<0>(state.m_extraction.m_peaks.m_entries[v670]);
                        const float v679 = std::get<0>(state.m_extraction.m_peaks.m_entries[v672]);
                        const bool v682 = (v675 < v679);
                        bool v683;
                        if (v682)
                        {
                            v683 = true;
                        }
                        else
                        {
                            v683 = false;
                        }

                        const bool v684 = (v683 == true);
                        size_t v685;
                        if (v684)
                        {
                            v685 = v672;
                        }
                        else
                        {
                            v685 = v670;
                        }

                        const float v687 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                        const float v691 = std::get<0>(state.m_extraction.m_peaks.m_entries[v685]);
                        const bool v694 = (v687 < v691);
                        bool v695;
                        if (v694)
                        {
                            v695 = true;
                        }
                        else
                        {
                            v695 = false;
                        }

                        const bool v696 = (v695 == true);
                        bool v706;
                        size_t v707;
                        if (v696)
                        {
                            const float v698 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                            const float v699 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                            const float v700 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                            const float v702 = std::get<0>(state.m_extraction.m_peaks.m_entries[v685]);
                            const float v703 = std::get<1>(state.m_extraction.m_peaks.m_entries[v685]);
                            const float v704 = std::get<2>(state.m_extraction.m_peaks.m_entries[v685]);
                            const size_t v705 = loop_v667;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v705]) = v702;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v705]) = v703;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v705]) = v704;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v685]) = v698;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v685]) = v699;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v685]) = v700;
                            v706 = false;
                            v707 = v685;
                        }
                        else
                        {
                            v706 = true;
                            v707 = loop_v667;
                        }

                        v730 = v706;
                        v731 = v707;
                    }
                    else
                    {
                        const float v709 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                        const float v713 = std::get<0>(state.m_extraction.m_peaks.m_entries[v670]);
                        const bool v716 = (v709 < v713);
                        bool v717;
                        if (v716)
                        {
                            v717 = true;
                        }
                        else
                        {
                            v717 = false;
                        }

                        const bool v718 = (v717 == true);
                        bool v728;
                        size_t v729;
                        if (v718)
                        {
                            const float v720 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                            const float v721 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                            const float v722 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v667]);
                            const float v724 = std::get<0>(state.m_extraction.m_peaks.m_entries[v670]);
                            const float v725 = std::get<1>(state.m_extraction.m_peaks.m_entries[v670]);
                            const float v726 = std::get<2>(state.m_extraction.m_peaks.m_entries[v670]);
                            const size_t v727 = loop_v667;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v727]) = v724;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v727]) = v725;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v727]) = v726;
                            std::get<0>(state.m_extraction.m_peaks.m_entries[v670]) = v720;
                            std::get<1>(state.m_extraction.m_peaks.m_entries[v670]) = v721;
                            std::get<2>(state.m_extraction.m_peaks.m_entries[v670]) = v722;
                            v728 = false;
                            v729 = v670;
                        }
                        else
                        {
                            v728 = true;
                            v729 = loop_v667;
                        }

                        v730 = v728;
                        v731 = v729;
                    }

                    v732 = v730;
                    v733 = v731;
                }
                else
                {
                    v732 = true;
                    v733 = loop_v667;
                }

                loop_v667 = v733;
                if (v732)
                {
                    break;
                }
            }

        }

        struct loop_v734_Type
        {
        };

        [[maybe_unused]] loop_v734_Type loop_v734;
        for (std::size_t v735 = 0; v735 < v485; ++v735)
        {
            const size_t v736 = (static_cast<size_t>(v735) + static_cast<size_t>(1));
            const size_t v737 = (static_cast<size_t>(v485) - static_cast<size_t>(v736));
            const bool v738 = (0 < v737);
            if (v738)
            {
                const float v740 = std::get<0>(state.m_extraction.m_peaks.m_entries[0]);
                const float v741 = std::get<1>(state.m_extraction.m_peaks.m_entries[0]);
                const float v742 = std::get<2>(state.m_extraction.m_peaks.m_entries[0]);
                const float v744 = std::get<0>(state.m_extraction.m_peaks.m_entries[v737]);
                const float v745 = std::get<1>(state.m_extraction.m_peaks.m_entries[v737]);
                const float v746 = std::get<2>(state.m_extraction.m_peaks.m_entries[v737]);
                const size_t v747 = 0;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v747]) = v744;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v747]) = v745;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v747]) = v746;
                std::get<0>(state.m_extraction.m_peaks.m_entries[v737]) = v740;
                std::get<1>(state.m_extraction.m_peaks.m_entries[v737]) = v741;
                std::get<2>(state.m_extraction.m_peaks.m_entries[v737]) = v742;
                [[maybe_unused]] size_t loop_v748;
                loop_v748 = 0;
                for (std::size_t v749 = 0; v749 < 12; ++v749)
                {
                    const size_t v750 = (static_cast<size_t>(loop_v748) * static_cast<size_t>(2));
                    const size_t v751 = (static_cast<size_t>(v750) + static_cast<size_t>(1));
                    const bool v752 = (v751 < v737);
                    bool v813;
                    size_t v814;
                    if (v752)
                    {
                        const size_t v753 = (static_cast<size_t>(v751) + static_cast<size_t>(1));
                        const bool v754 = (v753 < v737);
                        bool v811;
                        size_t v812;
                        if (v754)
                        {
                            const float v756 = std::get<0>(state.m_extraction.m_peaks.m_entries[v751]);
                            const float v760 = std::get<0>(state.m_extraction.m_peaks.m_entries[v753]);
                            const bool v763 = (v756 < v760);
                            bool v764;
                            if (v763)
                            {
                                v764 = true;
                            }
                            else
                            {
                                v764 = false;
                            }

                            const bool v765 = (v764 == true);
                            size_t v766;
                            if (v765)
                            {
                                v766 = v753;
                            }
                            else
                            {
                                v766 = v751;
                            }

                            const float v768 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                            const float v772 = std::get<0>(state.m_extraction.m_peaks.m_entries[v766]);
                            const bool v775 = (v768 < v772);
                            bool v776;
                            if (v775)
                            {
                                v776 = true;
                            }
                            else
                            {
                                v776 = false;
                            }

                            const bool v777 = (v776 == true);
                            bool v787;
                            size_t v788;
                            if (v777)
                            {
                                const float v779 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                                const float v780 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                                const float v781 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                                const float v783 = std::get<0>(state.m_extraction.m_peaks.m_entries[v766]);
                                const float v784 = std::get<1>(state.m_extraction.m_peaks.m_entries[v766]);
                                const float v785 = std::get<2>(state.m_extraction.m_peaks.m_entries[v766]);
                                const size_t v786 = loop_v748;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v786]) = v783;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v786]) = v784;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v786]) = v785;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v766]) = v779;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v766]) = v780;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v766]) = v781;
                                v787 = false;
                                v788 = v766;
                            }
                            else
                            {
                                v787 = true;
                                v788 = loop_v748;
                            }

                            v811 = v787;
                            v812 = v788;
                        }
                        else
                        {
                            const float v790 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                            const float v794 = std::get<0>(state.m_extraction.m_peaks.m_entries[v751]);
                            const bool v797 = (v790 < v794);
                            bool v798;
                            if (v797)
                            {
                                v798 = true;
                            }
                            else
                            {
                                v798 = false;
                            }

                            const bool v799 = (v798 == true);
                            bool v809;
                            size_t v810;
                            if (v799)
                            {
                                const float v801 = std::get<0>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                                const float v802 = std::get<1>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                                const float v803 = std::get<2>(state.m_extraction.m_peaks.m_entries[loop_v748]);
                                const float v805 = std::get<0>(state.m_extraction.m_peaks.m_entries[v751]);
                                const float v806 = std::get<1>(state.m_extraction.m_peaks.m_entries[v751]);
                                const float v807 = std::get<2>(state.m_extraction.m_peaks.m_entries[v751]);
                                const size_t v808 = loop_v748;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v808]) = v805;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v808]) = v806;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v808]) = v807;
                                std::get<0>(state.m_extraction.m_peaks.m_entries[v751]) = v801;
                                std::get<1>(state.m_extraction.m_peaks.m_entries[v751]) = v802;
                                std::get<2>(state.m_extraction.m_peaks.m_entries[v751]) = v803;
                                v809 = false;
                                v810 = v751;
                            }
                            else
                            {
                                v809 = true;
                                v810 = loop_v748;
                            }

                            v811 = v809;
                            v812 = v810;
                        }

                        v813 = v811;
                        v814 = v812;
                    }
                    else
                    {
                        v813 = true;
                        v814 = loop_v748;
                    }

                    loop_v748 = v814;
                    if (v813)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v815 = (static_cast<size_t>(v503) / static_cast<size_t>(2));
        struct loop_v816_Type
        {
        };

        [[maybe_unused]] loop_v816_Type loop_v816;
        for (std::size_t v817 = 0; v817 < v815; ++v817)
        {
            const size_t v818 = (static_cast<size_t>(v817) + static_cast<size_t>(1));
            const size_t v819 = (static_cast<size_t>(v815) - static_cast<size_t>(v818));
            [[maybe_unused]] size_t loop_v820;
            loop_v820 = v819;
            for (std::size_t v821 = 0; v821 < 12; ++v821)
            {
                const size_t v822 = (static_cast<size_t>(loop_v820) * static_cast<size_t>(2));
                const size_t v823 = (static_cast<size_t>(v822) + static_cast<size_t>(1));
                const bool v824 = (v823 < v503);
                bool v945;
                size_t v946;
                if (v824)
                {
                    const size_t v825 = (static_cast<size_t>(v823) + static_cast<size_t>(1));
                    const bool v826 = (v825 < v503);
                    bool v943;
                    size_t v944;
                    if (v826)
                    {
                        const float v829 = std::get<1>(state.m_atoms.m_entries[v823]);
                        const float v839 = std::get<1>(state.m_atoms.m_entries[v825]);
                        const bool v847 = (v829 < v839);
                        bool v848;
                        if (v847)
                        {
                            v848 = true;
                        }
                        else
                        {
                            v848 = false;
                        }

                        const bool v849 = (v848 == true);
                        size_t v850;
                        if (v849)
                        {
                            v850 = v825;
                        }
                        else
                        {
                            v850 = v823;
                        }

                        const float v853 = std::get<1>(state.m_atoms.m_entries[loop_v820]);
                        const float v863 = std::get<1>(state.m_atoms.m_entries[v850]);
                        const bool v871 = (v853 < v863);
                        bool v872;
                        if (v871)
                        {
                            v872 = true;
                        }
                        else
                        {
                            v872 = false;
                        }

                        const bool v873 = (v872 == true);
                        bool v895;
                        size_t v896;
                        if (v873)
                        {
                            const float v875 = std::get<0>(state.m_atoms.m_entries[loop_v820]);
                            const float v876 = std::get<1>(state.m_atoms.m_entries[loop_v820]);
                            const float v877 = std::get<2>(state.m_atoms.m_entries[loop_v820]);
                            const float v878 = std::get<3>(state.m_atoms.m_entries[loop_v820]);
                            const float v879 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v820]));
                            const size_t v880 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v820]));
                            const float v881 = std::get<5>(state.m_atoms.m_entries[loop_v820]);
                            const float v882 = std::get<6>(state.m_atoms.m_entries[loop_v820]);
                            const double v883 = std::get<7>(state.m_atoms.m_entries[loop_v820]);
                            const float v885 = std::get<0>(state.m_atoms.m_entries[v850]);
                            const float v886 = std::get<1>(state.m_atoms.m_entries[v850]);
                            const float v887 = std::get<2>(state.m_atoms.m_entries[v850]);
                            const float v888 = std::get<3>(state.m_atoms.m_entries[v850]);
                            const float v889 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v850]));
                            const size_t v890 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v850]));
                            const float v891 = std::get<5>(state.m_atoms.m_entries[v850]);
                            const float v892 = std::get<6>(state.m_atoms.m_entries[v850]);
                            const double v893 = std::get<7>(state.m_atoms.m_entries[v850]);
                            const size_t v894 = loop_v820;
                            std::get<0>(state.m_atoms.m_entries[v894]) = v885;
                            std::get<1>(state.m_atoms.m_entries[v894]) = v886;
                            std::get<2>(state.m_atoms.m_entries[v894]) = v887;
                            std::get<3>(state.m_atoms.m_entries[v894]) = v888;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v894])) = v889;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v894])) = v890;
                            std::get<5>(state.m_atoms.m_entries[v894]) = v891;
                            std::get<6>(state.m_atoms.m_entries[v894]) = v892;
                            std::get<7>(state.m_atoms.m_entries[v894]) = v893;
                            std::get<0>(state.m_atoms.m_entries[v850]) = v875;
                            std::get<1>(state.m_atoms.m_entries[v850]) = v876;
                            std::get<2>(state.m_atoms.m_entries[v850]) = v877;
                            std::get<3>(state.m_atoms.m_entries[v850]) = v878;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v850])) = v879;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v850])) = v880;
                            std::get<5>(state.m_atoms.m_entries[v850]) = v881;
                            std::get<6>(state.m_atoms.m_entries[v850]) = v882;
                            std::get<7>(state.m_atoms.m_entries[v850]) = v883;
                            v895 = false;
                            v896 = v850;
                        }
                        else
                        {
                            v895 = true;
                            v896 = loop_v820;
                        }

                        v943 = v895;
                        v944 = v896;
                    }
                    else
                    {
                        const float v899 = std::get<1>(state.m_atoms.m_entries[loop_v820]);
                        const float v909 = std::get<1>(state.m_atoms.m_entries[v823]);
                        const bool v917 = (v899 < v909);
                        bool v918;
                        if (v917)
                        {
                            v918 = true;
                        }
                        else
                        {
                            v918 = false;
                        }

                        const bool v919 = (v918 == true);
                        bool v941;
                        size_t v942;
                        if (v919)
                        {
                            const float v921 = std::get<0>(state.m_atoms.m_entries[loop_v820]);
                            const float v922 = std::get<1>(state.m_atoms.m_entries[loop_v820]);
                            const float v923 = std::get<2>(state.m_atoms.m_entries[loop_v820]);
                            const float v924 = std::get<3>(state.m_atoms.m_entries[loop_v820]);
                            const float v925 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v820]));
                            const size_t v926 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v820]));
                            const float v927 = std::get<5>(state.m_atoms.m_entries[loop_v820]);
                            const float v928 = std::get<6>(state.m_atoms.m_entries[loop_v820]);
                            const double v929 = std::get<7>(state.m_atoms.m_entries[loop_v820]);
                            const float v931 = std::get<0>(state.m_atoms.m_entries[v823]);
                            const float v932 = std::get<1>(state.m_atoms.m_entries[v823]);
                            const float v933 = std::get<2>(state.m_atoms.m_entries[v823]);
                            const float v934 = std::get<3>(state.m_atoms.m_entries[v823]);
                            const float v935 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v823]));
                            const size_t v936 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v823]));
                            const float v937 = std::get<5>(state.m_atoms.m_entries[v823]);
                            const float v938 = std::get<6>(state.m_atoms.m_entries[v823]);
                            const double v939 = std::get<7>(state.m_atoms.m_entries[v823]);
                            const size_t v940 = loop_v820;
                            std::get<0>(state.m_atoms.m_entries[v940]) = v931;
                            std::get<1>(state.m_atoms.m_entries[v940]) = v932;
                            std::get<2>(state.m_atoms.m_entries[v940]) = v933;
                            std::get<3>(state.m_atoms.m_entries[v940]) = v934;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v940])) = v935;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v940])) = v936;
                            std::get<5>(state.m_atoms.m_entries[v940]) = v937;
                            std::get<6>(state.m_atoms.m_entries[v940]) = v938;
                            std::get<7>(state.m_atoms.m_entries[v940]) = v939;
                            std::get<0>(state.m_atoms.m_entries[v823]) = v921;
                            std::get<1>(state.m_atoms.m_entries[v823]) = v922;
                            std::get<2>(state.m_atoms.m_entries[v823]) = v923;
                            std::get<3>(state.m_atoms.m_entries[v823]) = v924;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v823])) = v925;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v823])) = v926;
                            std::get<5>(state.m_atoms.m_entries[v823]) = v927;
                            std::get<6>(state.m_atoms.m_entries[v823]) = v928;
                            std::get<7>(state.m_atoms.m_entries[v823]) = v929;
                            v941 = false;
                            v942 = v823;
                        }
                        else
                        {
                            v941 = true;
                            v942 = loop_v820;
                        }

                        v943 = v941;
                        v944 = v942;
                    }

                    v945 = v943;
                    v946 = v944;
                }
                else
                {
                    v945 = true;
                    v946 = loop_v820;
                }

                loop_v820 = v946;
                if (v945)
                {
                    break;
                }
            }

        }

        struct loop_v947_Type
        {
        };

        [[maybe_unused]] loop_v947_Type loop_v947;
        for (std::size_t v948 = 0; v948 < v503; ++v948)
        {
            const size_t v949 = (static_cast<size_t>(v948) + static_cast<size_t>(1));
            const size_t v950 = (static_cast<size_t>(v503) - static_cast<size_t>(v949));
            const bool v951 = (0 < v950);
            if (v951)
            {
                const float v953 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v954 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v955 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v956 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v957 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v958 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v959 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v960 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v961 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v963 = std::get<0>(state.m_atoms.m_entries[v950]);
                const float v964 = std::get<1>(state.m_atoms.m_entries[v950]);
                const float v965 = std::get<2>(state.m_atoms.m_entries[v950]);
                const float v966 = std::get<3>(state.m_atoms.m_entries[v950]);
                const float v967 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v950]));
                const size_t v968 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v950]));
                const float v969 = std::get<5>(state.m_atoms.m_entries[v950]);
                const float v970 = std::get<6>(state.m_atoms.m_entries[v950]);
                const double v971 = std::get<7>(state.m_atoms.m_entries[v950]);
                const size_t v972 = 0;
                std::get<0>(state.m_atoms.m_entries[v972]) = v963;
                std::get<1>(state.m_atoms.m_entries[v972]) = v964;
                std::get<2>(state.m_atoms.m_entries[v972]) = v965;
                std::get<3>(state.m_atoms.m_entries[v972]) = v966;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v972])) = v967;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v972])) = v968;
                std::get<5>(state.m_atoms.m_entries[v972]) = v969;
                std::get<6>(state.m_atoms.m_entries[v972]) = v970;
                std::get<7>(state.m_atoms.m_entries[v972]) = v971;
                std::get<0>(state.m_atoms.m_entries[v950]) = v953;
                std::get<1>(state.m_atoms.m_entries[v950]) = v954;
                std::get<2>(state.m_atoms.m_entries[v950]) = v955;
                std::get<3>(state.m_atoms.m_entries[v950]) = v956;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v950])) = v957;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v950])) = v958;
                std::get<5>(state.m_atoms.m_entries[v950]) = v959;
                std::get<6>(state.m_atoms.m_entries[v950]) = v960;
                std::get<7>(state.m_atoms.m_entries[v950]) = v961;
                [[maybe_unused]] size_t loop_v973;
                loop_v973 = 0;
                for (std::size_t v974 = 0; v974 < 12; ++v974)
                {
                    const size_t v975 = (static_cast<size_t>(loop_v973) * static_cast<size_t>(2));
                    const size_t v976 = (static_cast<size_t>(v975) + static_cast<size_t>(1));
                    const bool v977 = (v976 < v950);
                    bool v1098;
                    size_t v1099;
                    if (v977)
                    {
                        const size_t v978 = (static_cast<size_t>(v976) + static_cast<size_t>(1));
                        const bool v979 = (v978 < v950);
                        bool v1096;
                        size_t v1097;
                        if (v979)
                        {
                            const float v982 = std::get<1>(state.m_atoms.m_entries[v976]);
                            const float v992 = std::get<1>(state.m_atoms.m_entries[v978]);
                            const bool v1000 = (v982 < v992);
                            bool v1001;
                            if (v1000)
                            {
                                v1001 = true;
                            }
                            else
                            {
                                v1001 = false;
                            }

                            const bool v1002 = (v1001 == true);
                            size_t v1003;
                            if (v1002)
                            {
                                v1003 = v978;
                            }
                            else
                            {
                                v1003 = v976;
                            }

                            const float v1006 = std::get<1>(state.m_atoms.m_entries[loop_v973]);
                            const float v1016 = std::get<1>(state.m_atoms.m_entries[v1003]);
                            const bool v1024 = (v1006 < v1016);
                            bool v1025;
                            if (v1024)
                            {
                                v1025 = true;
                            }
                            else
                            {
                                v1025 = false;
                            }

                            const bool v1026 = (v1025 == true);
                            bool v1048;
                            size_t v1049;
                            if (v1026)
                            {
                                const float v1028 = std::get<0>(state.m_atoms.m_entries[loop_v973]);
                                const float v1029 = std::get<1>(state.m_atoms.m_entries[loop_v973]);
                                const float v1030 = std::get<2>(state.m_atoms.m_entries[loop_v973]);
                                const float v1031 = std::get<3>(state.m_atoms.m_entries[loop_v973]);
                                const float v1032 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v973]));
                                const size_t v1033 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v973]));
                                const float v1034 = std::get<5>(state.m_atoms.m_entries[loop_v973]);
                                const float v1035 = std::get<6>(state.m_atoms.m_entries[loop_v973]);
                                const double v1036 = std::get<7>(state.m_atoms.m_entries[loop_v973]);
                                const float v1038 = std::get<0>(state.m_atoms.m_entries[v1003]);
                                const float v1039 = std::get<1>(state.m_atoms.m_entries[v1003]);
                                const float v1040 = std::get<2>(state.m_atoms.m_entries[v1003]);
                                const float v1041 = std::get<3>(state.m_atoms.m_entries[v1003]);
                                const float v1042 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1003]));
                                const size_t v1043 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1003]));
                                const float v1044 = std::get<5>(state.m_atoms.m_entries[v1003]);
                                const float v1045 = std::get<6>(state.m_atoms.m_entries[v1003]);
                                const double v1046 = std::get<7>(state.m_atoms.m_entries[v1003]);
                                const size_t v1047 = loop_v973;
                                std::get<0>(state.m_atoms.m_entries[v1047]) = v1038;
                                std::get<1>(state.m_atoms.m_entries[v1047]) = v1039;
                                std::get<2>(state.m_atoms.m_entries[v1047]) = v1040;
                                std::get<3>(state.m_atoms.m_entries[v1047]) = v1041;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1047])) = v1042;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1047])) = v1043;
                                std::get<5>(state.m_atoms.m_entries[v1047]) = v1044;
                                std::get<6>(state.m_atoms.m_entries[v1047]) = v1045;
                                std::get<7>(state.m_atoms.m_entries[v1047]) = v1046;
                                std::get<0>(state.m_atoms.m_entries[v1003]) = v1028;
                                std::get<1>(state.m_atoms.m_entries[v1003]) = v1029;
                                std::get<2>(state.m_atoms.m_entries[v1003]) = v1030;
                                std::get<3>(state.m_atoms.m_entries[v1003]) = v1031;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1003])) = v1032;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1003])) = v1033;
                                std::get<5>(state.m_atoms.m_entries[v1003]) = v1034;
                                std::get<6>(state.m_atoms.m_entries[v1003]) = v1035;
                                std::get<7>(state.m_atoms.m_entries[v1003]) = v1036;
                                v1048 = false;
                                v1049 = v1003;
                            }
                            else
                            {
                                v1048 = true;
                                v1049 = loop_v973;
                            }

                            v1096 = v1048;
                            v1097 = v1049;
                        }
                        else
                        {
                            const float v1052 = std::get<1>(state.m_atoms.m_entries[loop_v973]);
                            const float v1062 = std::get<1>(state.m_atoms.m_entries[v976]);
                            const bool v1070 = (v1052 < v1062);
                            bool v1071;
                            if (v1070)
                            {
                                v1071 = true;
                            }
                            else
                            {
                                v1071 = false;
                            }

                            const bool v1072 = (v1071 == true);
                            bool v1094;
                            size_t v1095;
                            if (v1072)
                            {
                                const float v1074 = std::get<0>(state.m_atoms.m_entries[loop_v973]);
                                const float v1075 = std::get<1>(state.m_atoms.m_entries[loop_v973]);
                                const float v1076 = std::get<2>(state.m_atoms.m_entries[loop_v973]);
                                const float v1077 = std::get<3>(state.m_atoms.m_entries[loop_v973]);
                                const float v1078 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v973]));
                                const size_t v1079 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v973]));
                                const float v1080 = std::get<5>(state.m_atoms.m_entries[loop_v973]);
                                const float v1081 = std::get<6>(state.m_atoms.m_entries[loop_v973]);
                                const double v1082 = std::get<7>(state.m_atoms.m_entries[loop_v973]);
                                const float v1084 = std::get<0>(state.m_atoms.m_entries[v976]);
                                const float v1085 = std::get<1>(state.m_atoms.m_entries[v976]);
                                const float v1086 = std::get<2>(state.m_atoms.m_entries[v976]);
                                const float v1087 = std::get<3>(state.m_atoms.m_entries[v976]);
                                const float v1088 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v976]));
                                const size_t v1089 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v976]));
                                const float v1090 = std::get<5>(state.m_atoms.m_entries[v976]);
                                const float v1091 = std::get<6>(state.m_atoms.m_entries[v976]);
                                const double v1092 = std::get<7>(state.m_atoms.m_entries[v976]);
                                const size_t v1093 = loop_v973;
                                std::get<0>(state.m_atoms.m_entries[v1093]) = v1084;
                                std::get<1>(state.m_atoms.m_entries[v1093]) = v1085;
                                std::get<2>(state.m_atoms.m_entries[v1093]) = v1086;
                                std::get<3>(state.m_atoms.m_entries[v1093]) = v1087;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1093])) = v1088;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1093])) = v1089;
                                std::get<5>(state.m_atoms.m_entries[v1093]) = v1090;
                                std::get<6>(state.m_atoms.m_entries[v1093]) = v1091;
                                std::get<7>(state.m_atoms.m_entries[v1093]) = v1092;
                                std::get<0>(state.m_atoms.m_entries[v976]) = v1074;
                                std::get<1>(state.m_atoms.m_entries[v976]) = v1075;
                                std::get<2>(state.m_atoms.m_entries[v976]) = v1076;
                                std::get<3>(state.m_atoms.m_entries[v976]) = v1077;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v976])) = v1078;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v976])) = v1079;
                                std::get<5>(state.m_atoms.m_entries[v976]) = v1080;
                                std::get<6>(state.m_atoms.m_entries[v976]) = v1081;
                                std::get<7>(state.m_atoms.m_entries[v976]) = v1082;
                                v1094 = false;
                                v1095 = v976;
                            }
                            else
                            {
                                v1094 = true;
                                v1095 = loop_v973;
                            }

                            v1096 = v1094;
                            v1097 = v1095;
                        }

                        v1098 = v1096;
                        v1099 = v1097;
                    }
                    else
                    {
                        v1098 = true;
                        v1099 = loop_v973;
                    }

                    loop_v973 = v1099;
                    if (v1098)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v1100_Type
        {
        };

        [[maybe_unused]] loop_v1100_Type loop_v1100;
        for (std::size_t v1101 = 0; v1101 < v503; ++v1101)
        {
            const float v1124 = std::get<1>(state.m_atoms.m_entries[v1101]);
            const float v1127 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1101]));
            const size_t v1128 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1101]));
            const float v1130 = std::get<6>(state.m_atoms.m_entries[v1101]);
            const double v1132 = static_cast<double>(input.m_tracking.m_density[v1128]);
            const bool v1133 = (0x119799812dea11p-92 <= v1132);
            double v1135;
            if (v1133)
            {
                const double v1134 = static_cast<double>(input.m_tracking.m_density[v1128]);
                v1135 = v1134;
            }
            else
            {
                v1135 = 0x119799812dea11p-92;
            }

            const bool v1136 = (v1128 < 3);
            size_t v1138;
            if (v1136)
            {
                const size_t v1137 = (static_cast<size_t>(v1128) + static_cast<size_t>(1));
                v1138 = v1137;
            }
            else
            {
                v1138 = 0;
            }

            const double v1139 = static_cast<double>(input.m_tracking.m_density[v1138]);
            const bool v1140 = (0x119799812dea11p-92 <= v1139);
            double v1145;
            if (v1140)
            {
                const bool v1141 = (v1128 < 3);
                size_t v1143;
                if (v1141)
                {
                    const size_t v1142 = (static_cast<size_t>(v1128) + static_cast<size_t>(1));
                    v1143 = v1142;
                }
                else
                {
                    v1143 = 0;
                }

                const double v1144 = static_cast<double>(input.m_tracking.m_density[v1143]);
                v1145 = v1144;
            }
            else
            {
                v1145 = 0x119799812dea11p-92;
            }

            const bool v1146 = (v1135 == v1145);
            const bool v1147 = (v1146 == true);
            float v1156;
            if (v1147)
            {
                const float v1148 = static_cast<float>(v1135);
                v1156 = v1148;
            }
            else
            {
                const double v1149 = static_cast<double>(v1127);
                const double v1150 = (v1145 / v1135);
                const double v1151 = std::log(v1150);
                const double v1152 = (v1149 * v1151);
                const double v1153 = std::exp(v1152);
                const double v1154 = (v1135 * v1153);
                const float v1155 = static_cast<float>(v1154);
                v1156 = v1155;
            }

            std::get<0>(state.m_matcher.m_atoms[v1101]) = v1124;
            std::get<1>(state.m_matcher.m_atoms[v1101]) = v1130;
            std::get<2>(state.m_matcher.m_atoms[v1101]) = v1156;
        }

        struct loop_v1157_Type
        {
        };

        [[maybe_unused]] loop_v1157_Type loop_v1157;
        for (std::size_t v1158 = 0; v1158 < v485; ++v1158)
        {
            const float v1180 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1158]);
            const float v1181 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1158]);
            const double v1183 = static_cast<double>(v1180);
            const double v1184 = std::log2(v1183);
            const float v1185 = static_cast<float>(v1184);
            std::get<0>(state.m_matcher.m_peaks[v1158]) = v1185;
            std::get<1>(state.m_matcher.m_peaks[v1158]) = v1181;
            const bool v1186 = false;
            state.m_claimed[v1158] = v1186;
        }

        SpectralMatcher32::Input v1187;
        v1187.m_atoms = v503;
        v1187.m_peaks = v485;
        SpectralMatcher32::Process(state.m_matcher, v1187);
        struct loop_v1188_Type
        {
        };

        [[maybe_unused]] loop_v1188_Type loop_v1188;
        for (std::size_t v1189 = 0; v1189 < v503; ++v1189)
        {
            const float v1211 = std::get<0>(state.m_atoms.m_entries[v1189]);
            const float v1212 = std::get<1>(state.m_atoms.m_entries[v1189]);
            const float v1214 = std::get<3>(state.m_atoms.m_entries[v1189]);
            const float v1215 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1189]));
            const size_t v1216 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1189]));
            const float v1217 = std::get<5>(state.m_atoms.m_entries[v1189]);
            const float v1218 = std::get<6>(state.m_atoms.m_entries[v1189]);
            const double v1219 = std::get<7>(state.m_atoms.m_entries[v1189]);
            const size_t v1241 = state.m_matcher.m_assignment[v1189];
            const bool v1242 = (v1241 < v485);
            if (v1242)
            {
                const float v1264 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1241]);
                const float v1265 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1241]);
                const float v1266 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1241]);
                const float v1288 = std::get<0>(state.m_matcher.m_peaks[v1241]);
                const bool v1290 = true;
                state.m_claimed[v1241] = v1290;
                const bool v1291 = (v1218 <= v1265);
                float v1358;
                float v1359;
                float v1360;
                float v1361;
                size_t v1362;
                if (v1291)
                {
                    const float v1292 = (v1288 + 0xa00000p-20f);
                    const bool v1293 = (v1292 <= 0.0f);
                    float v1348;
                    if (v1293)
                    {
                        const double v1294 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                        const bool v1295 = (0x119799812dea11p-92 <= v1294);
                        double v1297;
                        if (v1295)
                        {
                            const double v1296 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                            v1297 = v1296;
                        }
                        else
                        {
                            v1297 = 0x119799812dea11p-92;
                        }

                        const float v1298 = static_cast<float>(v1297);
                        v1348 = v1298;
                    }
                    else
                    {
                        const float v1299 = (v1288 + 0xa00000p-20f);
                        const bool v1300 = (0xc00000p-21f < v1299);
                        float v1347;
                        if (v1300)
                        {
                            const double v1301 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                            const bool v1302 = (0x119799812dea11p-92 <= v1301);
                            double v1304;
                            if (v1302)
                            {
                                const double v1303 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                                v1304 = v1303;
                            }
                            else
                            {
                                v1304 = 0x119799812dea11p-92;
                            }

                            const float v1305 = static_cast<float>(v1304);
                            v1347 = v1305;
                        }
                        else
                        {
                            const float v1306 = (v1288 + 0xa00000p-20f);
                            const bool v1307 = (v1306 <= 0x800000p-22f);
                            float v1320;
                            size_t v1321;
                            if (v1307)
                            {
                                const float v1308 = (v1288 + 0xa00000p-20f);
                                const float v1309 = (v1308 / 0x800000p-22f);
                                v1320 = v1309;
                                v1321 = 0;
                            }
                            else
                            {
                                const float v1310 = (v1288 + 0xa00000p-20f);
                                const bool v1311 = (v1310 <= 0x800000p-21f);
                                float v1318;
                                size_t v1319;
                                if (v1311)
                                {
                                    const float v1312 = (v1288 + 0xa00000p-20f);
                                    const float v1313 = (v1312 - 0x800000p-22f);
                                    const float v1314 = (v1313 / 0x800000p-22f);
                                    v1318 = v1314;
                                    v1319 = 1;
                                }
                                else
                                {
                                    const float v1315 = (v1288 + 0xa00000p-20f);
                                    const float v1316 = (v1315 - 0x800000p-21f);
                                    const float v1317 = (v1316 / 0x800000p-22f);
                                    v1318 = v1317;
                                    v1319 = 2;
                                }

                                v1320 = v1318;
                                v1321 = v1319;
                            }

                            const double v1322 = static_cast<double>(input.m_tracking.m_linearFrequency[v1321]);
                            const bool v1323 = (0x119799812dea11p-92 <= v1322);
                            double v1325;
                            if (v1323)
                            {
                                const double v1324 = static_cast<double>(input.m_tracking.m_linearFrequency[v1321]);
                                v1325 = v1324;
                            }
                            else
                            {
                                v1325 = 0x119799812dea11p-92;
                            }

                            const bool v1326 = (v1321 < 3);
                            size_t v1328;
                            if (v1326)
                            {
                                const size_t v1327 = (static_cast<size_t>(v1321) + static_cast<size_t>(1));
                                v1328 = v1327;
                            }
                            else
                            {
                                v1328 = 0;
                            }

                            const double v1329 = static_cast<double>(input.m_tracking.m_linearFrequency[v1328]);
                            const bool v1330 = (0x119799812dea11p-92 <= v1329);
                            double v1335;
                            if (v1330)
                            {
                                const bool v1331 = (v1321 < 3);
                                size_t v1333;
                                if (v1331)
                                {
                                    const size_t v1332 = (static_cast<size_t>(v1321) + static_cast<size_t>(1));
                                    v1333 = v1332;
                                }
                                else
                                {
                                    v1333 = 0;
                                }

                                const double v1334 = static_cast<double>(input.m_tracking.m_linearFrequency[v1333]);
                                v1335 = v1334;
                            }
                            else
                            {
                                v1335 = 0x119799812dea11p-92;
                            }

                            const bool v1336 = (v1325 == v1335);
                            const bool v1337 = (v1336 == true);
                            float v1346;
                            if (v1337)
                            {
                                const float v1338 = static_cast<float>(v1325);
                                v1346 = v1338;
                            }
                            else
                            {
                                const double v1339 = static_cast<double>(v1320);
                                const double v1340 = (v1335 / v1325);
                                const double v1341 = std::log(v1340);
                                const double v1342 = (v1339 * v1341);
                                const double v1343 = std::exp(v1342);
                                const double v1344 = (v1325 * v1343);
                                const float v1345 = static_cast<float>(v1344);
                                v1346 = v1345;
                            }

                            v1347 = v1346;
                        }

                        v1348 = v1347;
                    }

                    const float v1349 = (v1288 + 0xa00000p-20f);
                    const float v1350 = (v1349 * v1348);
                    const float v1351 = (v1350 * 0x800000p-21f);
                    const float v1352 = std::floor(v1351);
                    const double v1353 = static_cast<double>(v1352);
                    const std::int64_t v1354 = CodegenInteger::SaturatingFromFloat(v1353);
                    const std::int64_t v1355 = CodegenInteger::FloorMod(v1354, static_cast<std::int64_t>(4LL));
                    const float v1356 = (v1351 - v1352);
                    const size_t v1357 = static_cast<size_t>(v1355);
                    v1358 = v1264;
                    v1359 = v1288;
                    v1360 = v1266;
                    v1361 = v1356;
                    v1362 = v1357;
                }
                else
                {
                    v1358 = v1211;
                    v1359 = v1212;
                    v1360 = v1214;
                    v1361 = v1215;
                    v1362 = v1216;
                }

                const double v1363 = static_cast<double>(input.m_tracking.m_portamento[v1362]);
                const bool v1364 = (0x119799812dea11p-92 <= v1363);
                double v1366;
                if (v1364)
                {
                    const double v1365 = static_cast<double>(input.m_tracking.m_portamento[v1362]);
                    v1366 = v1365;
                }
                else
                {
                    v1366 = 0x119799812dea11p-92;
                }

                const bool v1367 = (v1362 < 3);
                size_t v1369;
                if (v1367)
                {
                    const size_t v1368 = (static_cast<size_t>(v1362) + static_cast<size_t>(1));
                    v1369 = v1368;
                }
                else
                {
                    v1369 = 0;
                }

                const double v1370 = static_cast<double>(input.m_tracking.m_portamento[v1369]);
                const bool v1371 = (0x119799812dea11p-92 <= v1370);
                double v1376;
                if (v1371)
                {
                    const bool v1372 = (v1362 < 3);
                    size_t v1374;
                    if (v1372)
                    {
                        const size_t v1373 = (static_cast<size_t>(v1362) + static_cast<size_t>(1));
                        v1374 = v1373;
                    }
                    else
                    {
                        v1374 = 0;
                    }

                    const double v1375 = static_cast<double>(input.m_tracking.m_portamento[v1374]);
                    v1376 = v1375;
                }
                else
                {
                    v1376 = 0x119799812dea11p-92;
                }

                const bool v1377 = (v1366 == v1376);
                const bool v1378 = (v1377 == true);
                float v1387;
                if (v1378)
                {
                    const float v1379 = static_cast<float>(v1366);
                    v1387 = v1379;
                }
                else
                {
                    const double v1380 = static_cast<double>(v1361);
                    const double v1381 = (v1376 / v1366);
                    const double v1382 = std::log(v1381);
                    const double v1383 = (v1380 * v1382);
                    const double v1384 = std::exp(v1383);
                    const double v1385 = (v1366 * v1384);
                    const float v1386 = static_cast<float>(v1385);
                    v1387 = v1386;
                }

                const float v1388 = (v1358 - v1217);
                const float v1389 = (v1387 * v1388);
                const float v1390 = (v1217 + v1389);
                const bool v1391 = (v1218 < v1265);
                float v1442;
                if (v1391)
                {
                    const double v1392 = static_cast<double>(input.m_tracking.m_attack[v1362]);
                    const bool v1393 = (0x119799812dea11p-92 <= v1392);
                    double v1395;
                    if (v1393)
                    {
                        const double v1394 = static_cast<double>(input.m_tracking.m_attack[v1362]);
                        v1395 = v1394;
                    }
                    else
                    {
                        v1395 = 0x119799812dea11p-92;
                    }

                    const bool v1396 = (v1362 < 3);
                    size_t v1398;
                    if (v1396)
                    {
                        const size_t v1397 = (static_cast<size_t>(v1362) + static_cast<size_t>(1));
                        v1398 = v1397;
                    }
                    else
                    {
                        v1398 = 0;
                    }

                    const double v1399 = static_cast<double>(input.m_tracking.m_attack[v1398]);
                    const bool v1400 = (0x119799812dea11p-92 <= v1399);
                    double v1405;
                    if (v1400)
                    {
                        const bool v1401 = (v1362 < 3);
                        size_t v1403;
                        if (v1401)
                        {
                            const size_t v1402 = (static_cast<size_t>(v1362) + static_cast<size_t>(1));
                            v1403 = v1402;
                        }
                        else
                        {
                            v1403 = 0;
                        }

                        const double v1404 = static_cast<double>(input.m_tracking.m_attack[v1403]);
                        v1405 = v1404;
                    }
                    else
                    {
                        v1405 = 0x119799812dea11p-92;
                    }

                    const bool v1406 = (v1395 == v1405);
                    const bool v1407 = (v1406 == true);
                    float v1416;
                    if (v1407)
                    {
                        const float v1408 = static_cast<float>(v1395);
                        v1416 = v1408;
                    }
                    else
                    {
                        const double v1409 = static_cast<double>(v1361);
                        const double v1410 = (v1405 / v1395);
                        const double v1411 = std::log(v1410);
                        const double v1412 = (v1409 * v1411);
                        const double v1413 = std::exp(v1412);
                        const double v1414 = (v1395 * v1413);
                        const float v1415 = static_cast<float>(v1414);
                        v1416 = v1415;
                    }

                    v1442 = v1416;
                }
                else
                {
                    const double v1417 = static_cast<double>(input.m_tracking.m_decay[v1362]);
                    const bool v1418 = (0x119799812dea11p-92 <= v1417);
                    double v1420;
                    if (v1418)
                    {
                        const double v1419 = static_cast<double>(input.m_tracking.m_decay[v1362]);
                        v1420 = v1419;
                    }
                    else
                    {
                        v1420 = 0x119799812dea11p-92;
                    }

                    const bool v1421 = (v1362 < 3);
                    size_t v1423;
                    if (v1421)
                    {
                        const size_t v1422 = (static_cast<size_t>(v1362) + static_cast<size_t>(1));
                        v1423 = v1422;
                    }
                    else
                    {
                        v1423 = 0;
                    }

                    const double v1424 = static_cast<double>(input.m_tracking.m_decay[v1423]);
                    const bool v1425 = (0x119799812dea11p-92 <= v1424);
                    double v1430;
                    if (v1425)
                    {
                        const bool v1426 = (v1362 < 3);
                        size_t v1428;
                        if (v1426)
                        {
                            const size_t v1427 = (static_cast<size_t>(v1362) + static_cast<size_t>(1));
                            v1428 = v1427;
                        }
                        else
                        {
                            v1428 = 0;
                        }

                        const double v1429 = static_cast<double>(input.m_tracking.m_decay[v1428]);
                        v1430 = v1429;
                    }
                    else
                    {
                        v1430 = 0x119799812dea11p-92;
                    }

                    const bool v1431 = (v1420 == v1430);
                    const bool v1432 = (v1431 == true);
                    float v1441;
                    if (v1432)
                    {
                        const float v1433 = static_cast<float>(v1420);
                        v1441 = v1433;
                    }
                    else
                    {
                        const double v1434 = static_cast<double>(v1361);
                        const double v1435 = (v1430 / v1420);
                        const double v1436 = std::log(v1435);
                        const double v1437 = (v1434 * v1436);
                        const double v1438 = std::exp(v1437);
                        const double v1439 = (v1420 * v1438);
                        const float v1440 = static_cast<float>(v1439);
                        v1441 = v1440;
                    }

                    v1442 = v1441;
                }

                const float v1443 = (v1265 - v1218);
                const float v1444 = (v1442 * v1443);
                const float v1445 = (v1218 + v1444);
                std::get<0>(state.m_atoms.m_entries[v1189]) = v1358;
                std::get<1>(state.m_atoms.m_entries[v1189]) = v1359;
                std::get<2>(state.m_atoms.m_entries[v1189]) = v1265;
                std::get<3>(state.m_atoms.m_entries[v1189]) = v1360;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1189])) = v1361;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1189])) = v1362;
                std::get<5>(state.m_atoms.m_entries[v1189]) = v1390;
                std::get<6>(state.m_atoms.m_entries[v1189]) = v1445;
                std::get<7>(state.m_atoms.m_entries[v1189]) = v1219;
            }
            else
            {
                const float v1469 = std::get<2>(state.m_matcher.m_atoms[v1189]);
                const float v1470 = (v1212 + v1469);
                struct loop_v1471_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1471_Type loop_v1471;
                loop_v1471.m_fst = false;
                loop_v1471.m_snd = 0;
                for (std::size_t v1472 = 0; v1472 < v485; ++v1472)
                {
                    const bool v1473 = (loop_v1471.m_snd < 256);
                    bool v1524;
                    bool v1525;
                    size_t v1526;
                    if (v1473)
                    {
                        const float v1495 = std::get<0>(state.m_matcher.m_peaks[loop_v1471.m_snd]);
                        const float v1496 = std::get<1>(state.m_matcher.m_peaks[loop_v1471.m_snd]);
                        const bool v1497 = (v1470 < v1495);
                        bool v1521;
                        bool v1522;
                        size_t v1523;
                        if (v1497)
                        {
                            v1521 = true;
                            v1522 = false;
                            v1523 = loop_v1471.m_snd;
                        }
                        else
                        {
                            const float v1498 = (v1495 - v1212);
                            const bool v1499 = (v1498 < 0.0f);
                            float v1501;
                            if (v1499)
                            {
                                const float v1500 = (-v1498);
                                v1501 = v1500;
                            }
                            else
                            {
                                v1501 = v1498;
                            }

                            const bool v1502 = (v1469 < v1501);
                            bool v1503;
                            if (v1502)
                            {
                                v1503 = true;
                            }
                            else
                            {
                                v1503 = false;
                            }

                            bool v1507;
                            if (v1503)
                            {
                                v1507 = true;
                            }
                            else
                            {
                                const float v1504 = (v1496 / v1218);
                                const bool v1505 = (v1504 < 0x83126fp-33f);
                                bool v1506;
                                if (v1505)
                                {
                                    v1506 = true;
                                }
                                else
                                {
                                    v1506 = false;
                                }

                                v1507 = v1506;
                            }

                            const bool v1508 = (v1507 == true);
                            float v1515;
                            if (v1508)
                            {
                                const float v1509 = (-1.0f);
                                v1515 = v1509;
                            }
                            else
                            {
                                const bool v1510 = (v1469 <= 0.0f);
                                float v1514;
                                if (v1510)
                                {
                                    v1514 = v1496;
                                }
                                else
                                {
                                    const float v1511 = (v1501 / v1469);
                                    const float v1512 = (1.0f - v1511);
                                    const float v1513 = (v1496 * v1512);
                                    v1514 = v1513;
                                }

                                v1515 = v1514;
                            }

                            const bool v1516 = (v1218 < v1515);
                            bool v1518;
                            bool v1519;
                            size_t v1520;
                            if (v1516)
                            {
                                v1518 = true;
                                v1519 = true;
                                v1520 = loop_v1471.m_snd;
                            }
                            else
                            {
                                const size_t v1517 = (static_cast<size_t>(loop_v1471.m_snd) + static_cast<size_t>(1));
                                v1518 = false;
                                v1519 = false;
                                v1520 = v1517;
                            }

                            v1521 = v1518;
                            v1522 = v1519;
                            v1523 = v1520;
                        }

                        v1524 = v1521;
                        v1525 = v1522;
                        v1526 = v1523;
                    }
                    else
                    {
                        v1524 = true;
                        v1525 = false;
                        v1526 = loop_v1471.m_snd;
                    }

                    loop_v1471.m_fst = v1525;
                    loop_v1471.m_snd = v1526;
                    if (v1524)
                    {
                        break;
                    }
                }

                const bool v1527 = (loop_v1471.m_fst == true);
                float v1584;
                float v1585;
                if (v1527)
                {
                    v1584 = v1217;
                    v1585 = 0.0f;
                }
                else
                {
                    const double v1528 = static_cast<double>(input.m_tracking.m_portamento[v1216]);
                    const bool v1529 = (0x119799812dea11p-92 <= v1528);
                    double v1531;
                    if (v1529)
                    {
                        const double v1530 = static_cast<double>(input.m_tracking.m_portamento[v1216]);
                        v1531 = v1530;
                    }
                    else
                    {
                        v1531 = 0x119799812dea11p-92;
                    }

                    const bool v1532 = (v1216 < 3);
                    size_t v1534;
                    if (v1532)
                    {
                        const size_t v1533 = (static_cast<size_t>(v1216) + static_cast<size_t>(1));
                        v1534 = v1533;
                    }
                    else
                    {
                        v1534 = 0;
                    }

                    const double v1535 = static_cast<double>(input.m_tracking.m_portamento[v1534]);
                    const bool v1536 = (0x119799812dea11p-92 <= v1535);
                    double v1541;
                    if (v1536)
                    {
                        const bool v1537 = (v1216 < 3);
                        size_t v1539;
                        if (v1537)
                        {
                            const size_t v1538 = (static_cast<size_t>(v1216) + static_cast<size_t>(1));
                            v1539 = v1538;
                        }
                        else
                        {
                            v1539 = 0;
                        }

                        const double v1540 = static_cast<double>(input.m_tracking.m_portamento[v1539]);
                        v1541 = v1540;
                    }
                    else
                    {
                        v1541 = 0x119799812dea11p-92;
                    }

                    const bool v1542 = (v1531 == v1541);
                    const bool v1543 = (v1542 == true);
                    float v1552;
                    if (v1543)
                    {
                        const float v1544 = static_cast<float>(v1531);
                        v1552 = v1544;
                    }
                    else
                    {
                        const double v1545 = static_cast<double>(v1215);
                        const double v1546 = (v1541 / v1531);
                        const double v1547 = std::log(v1546);
                        const double v1548 = (v1545 * v1547);
                        const double v1549 = std::exp(v1548);
                        const double v1550 = (v1531 * v1549);
                        const float v1551 = static_cast<float>(v1550);
                        v1552 = v1551;
                    }

                    const float v1553 = (v1211 - v1217);
                    const float v1554 = (v1552 * v1553);
                    const float v1555 = (v1217 + v1554);
                    const double v1556 = static_cast<double>(input.m_tracking.m_decay[v1216]);
                    const bool v1557 = (0x119799812dea11p-92 <= v1556);
                    double v1559;
                    if (v1557)
                    {
                        const double v1558 = static_cast<double>(input.m_tracking.m_decay[v1216]);
                        v1559 = v1558;
                    }
                    else
                    {
                        v1559 = 0x119799812dea11p-92;
                    }

                    const bool v1560 = (v1216 < 3);
                    size_t v1562;
                    if (v1560)
                    {
                        const size_t v1561 = (static_cast<size_t>(v1216) + static_cast<size_t>(1));
                        v1562 = v1561;
                    }
                    else
                    {
                        v1562 = 0;
                    }

                    const double v1563 = static_cast<double>(input.m_tracking.m_decay[v1562]);
                    const bool v1564 = (0x119799812dea11p-92 <= v1563);
                    double v1569;
                    if (v1564)
                    {
                        const bool v1565 = (v1216 < 3);
                        size_t v1567;
                        if (v1565)
                        {
                            const size_t v1566 = (static_cast<size_t>(v1216) + static_cast<size_t>(1));
                            v1567 = v1566;
                        }
                        else
                        {
                            v1567 = 0;
                        }

                        const double v1568 = static_cast<double>(input.m_tracking.m_decay[v1567]);
                        v1569 = v1568;
                    }
                    else
                    {
                        v1569 = 0x119799812dea11p-92;
                    }

                    const bool v1570 = (v1559 == v1569);
                    const bool v1571 = (v1570 == true);
                    float v1580;
                    if (v1571)
                    {
                        const float v1572 = static_cast<float>(v1559);
                        v1580 = v1572;
                    }
                    else
                    {
                        const double v1573 = static_cast<double>(v1215);
                        const double v1574 = (v1569 / v1559);
                        const double v1575 = std::log(v1574);
                        const double v1576 = (v1573 * v1575);
                        const double v1577 = std::exp(v1576);
                        const double v1578 = (v1559 * v1577);
                        const float v1579 = static_cast<float>(v1578);
                        v1580 = v1579;
                    }

                    const float v1581 = (0.0f - v1218);
                    const float v1582 = (v1580 * v1581);
                    const float v1583 = (v1218 + v1582);
                    v1584 = v1555;
                    v1585 = v1583;
                }

                const float v1586 = 0.0f;
                std::get<0>(state.m_atoms.m_entries[v1189]) = v1211;
                std::get<1>(state.m_atoms.m_entries[v1189]) = v1212;
                std::get<2>(state.m_atoms.m_entries[v1189]) = v1586;
                std::get<3>(state.m_atoms.m_entries[v1189]) = v1214;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1189])) = v1215;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1189])) = v1216;
                std::get<5>(state.m_atoms.m_entries[v1189]) = v1584;
                std::get<6>(state.m_atoms.m_entries[v1189]) = v1585;
                std::get<7>(state.m_atoms.m_entries[v1189]) = v1219;
            }

        }

        [[maybe_unused]] size_t loop_v1587;
        loop_v1587 = v503;
        for (std::size_t v1588 = 0; v1588 < v485; ++v1588)
        {
            const float v1610 = std::get<0>(state.m_extraction.m_peaks.m_entries[v1588]);
            const float v1611 = std::get<1>(state.m_extraction.m_peaks.m_entries[v1588]);
            const float v1612 = std::get<2>(state.m_extraction.m_peaks.m_entries[v1588]);
            const bool v1634 = state.m_claimed[v1588];
            const bool v1635 = !v1634;
            bool v1638;
            if (v1635)
            {
                const bool v1636 = (0xa7c5acp-40f <= v1611);
                bool v1637;
                if (v1636)
                {
                    v1637 = true;
                }
                else
                {
                    v1637 = false;
                }

                v1638 = v1637;
            }
            else
            {
                v1638 = false;
            }

            const bool v1639 = (v1638 == true);
            size_t v1792;
            if (v1639)
            {
                const bool v1640 = (loop_v1587 < 512);
                size_t v1791;
                if (v1640)
                {
                    const float v1662 = std::get<0>(state.m_matcher.m_peaks[v1588]);
                    const float v1664 = (v1662 + 0xa00000p-20f);
                    const bool v1665 = (v1664 <= 0.0f);
                    float v1720;
                    if (v1665)
                    {
                        const double v1666 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                        const bool v1667 = (0x119799812dea11p-92 <= v1666);
                        double v1669;
                        if (v1667)
                        {
                            const double v1668 = static_cast<double>(input.m_tracking.m_linearFrequency[0]);
                            v1669 = v1668;
                        }
                        else
                        {
                            v1669 = 0x119799812dea11p-92;
                        }

                        const float v1670 = static_cast<float>(v1669);
                        v1720 = v1670;
                    }
                    else
                    {
                        const float v1671 = (v1662 + 0xa00000p-20f);
                        const bool v1672 = (0xc00000p-21f < v1671);
                        float v1719;
                        if (v1672)
                        {
                            const double v1673 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                            const bool v1674 = (0x119799812dea11p-92 <= v1673);
                            double v1676;
                            if (v1674)
                            {
                                const double v1675 = static_cast<double>(input.m_tracking.m_linearFrequency[3]);
                                v1676 = v1675;
                            }
                            else
                            {
                                v1676 = 0x119799812dea11p-92;
                            }

                            const float v1677 = static_cast<float>(v1676);
                            v1719 = v1677;
                        }
                        else
                        {
                            const float v1678 = (v1662 + 0xa00000p-20f);
                            const bool v1679 = (v1678 <= 0x800000p-22f);
                            float v1692;
                            size_t v1693;
                            if (v1679)
                            {
                                const float v1680 = (v1662 + 0xa00000p-20f);
                                const float v1681 = (v1680 / 0x800000p-22f);
                                v1692 = v1681;
                                v1693 = 0;
                            }
                            else
                            {
                                const float v1682 = (v1662 + 0xa00000p-20f);
                                const bool v1683 = (v1682 <= 0x800000p-21f);
                                float v1690;
                                size_t v1691;
                                if (v1683)
                                {
                                    const float v1684 = (v1662 + 0xa00000p-20f);
                                    const float v1685 = (v1684 - 0x800000p-22f);
                                    const float v1686 = (v1685 / 0x800000p-22f);
                                    v1690 = v1686;
                                    v1691 = 1;
                                }
                                else
                                {
                                    const float v1687 = (v1662 + 0xa00000p-20f);
                                    const float v1688 = (v1687 - 0x800000p-21f);
                                    const float v1689 = (v1688 / 0x800000p-22f);
                                    v1690 = v1689;
                                    v1691 = 2;
                                }

                                v1692 = v1690;
                                v1693 = v1691;
                            }

                            const double v1694 = static_cast<double>(input.m_tracking.m_linearFrequency[v1693]);
                            const bool v1695 = (0x119799812dea11p-92 <= v1694);
                            double v1697;
                            if (v1695)
                            {
                                const double v1696 = static_cast<double>(input.m_tracking.m_linearFrequency[v1693]);
                                v1697 = v1696;
                            }
                            else
                            {
                                v1697 = 0x119799812dea11p-92;
                            }

                            const bool v1698 = (v1693 < 3);
                            size_t v1700;
                            if (v1698)
                            {
                                const size_t v1699 = (static_cast<size_t>(v1693) + static_cast<size_t>(1));
                                v1700 = v1699;
                            }
                            else
                            {
                                v1700 = 0;
                            }

                            const double v1701 = static_cast<double>(input.m_tracking.m_linearFrequency[v1700]);
                            const bool v1702 = (0x119799812dea11p-92 <= v1701);
                            double v1707;
                            if (v1702)
                            {
                                const bool v1703 = (v1693 < 3);
                                size_t v1705;
                                if (v1703)
                                {
                                    const size_t v1704 = (static_cast<size_t>(v1693) + static_cast<size_t>(1));
                                    v1705 = v1704;
                                }
                                else
                                {
                                    v1705 = 0;
                                }

                                const double v1706 = static_cast<double>(input.m_tracking.m_linearFrequency[v1705]);
                                v1707 = v1706;
                            }
                            else
                            {
                                v1707 = 0x119799812dea11p-92;
                            }

                            const bool v1708 = (v1697 == v1707);
                            const bool v1709 = (v1708 == true);
                            float v1718;
                            if (v1709)
                            {
                                const float v1710 = static_cast<float>(v1697);
                                v1718 = v1710;
                            }
                            else
                            {
                                const double v1711 = static_cast<double>(v1692);
                                const double v1712 = (v1707 / v1697);
                                const double v1713 = std::log(v1712);
                                const double v1714 = (v1711 * v1713);
                                const double v1715 = std::exp(v1714);
                                const double v1716 = (v1697 * v1715);
                                const float v1717 = static_cast<float>(v1716);
                                v1718 = v1717;
                            }

                            v1719 = v1718;
                        }

                        v1720 = v1719;
                    }

                    const float v1721 = (v1662 + 0xa00000p-20f);
                    const float v1722 = (v1721 * v1720);
                    const float v1723 = (v1722 * 0x800000p-21f);
                    const float v1724 = std::floor(v1723);
                    const double v1725 = static_cast<double>(v1724);
                    const std::int64_t v1726 = CodegenInteger::SaturatingFromFloat(v1725);
                    const std::int64_t v1727 = CodegenInteger::FloorMod(v1726, static_cast<std::int64_t>(4LL));
                    const float v1728 = (v1723 - v1724);
                    const size_t v1729 = static_cast<size_t>(v1727);
                    const double v1730 = static_cast<double>(input.m_tracking.m_attack[v1729]);
                    const bool v1731 = (0x119799812dea11p-92 <= v1730);
                    double v1733;
                    if (v1731)
                    {
                        const double v1732 = static_cast<double>(input.m_tracking.m_attack[v1729]);
                        v1733 = v1732;
                    }
                    else
                    {
                        v1733 = 0x119799812dea11p-92;
                    }

                    const bool v1734 = (v1729 < 3);
                    size_t v1736;
                    if (v1734)
                    {
                        const size_t v1735 = (static_cast<size_t>(v1729) + static_cast<size_t>(1));
                        v1736 = v1735;
                    }
                    else
                    {
                        v1736 = 0;
                    }

                    const double v1737 = static_cast<double>(input.m_tracking.m_attack[v1736]);
                    const bool v1738 = (0x119799812dea11p-92 <= v1737);
                    double v1743;
                    if (v1738)
                    {
                        const bool v1739 = (v1729 < 3);
                        size_t v1741;
                        if (v1739)
                        {
                            const size_t v1740 = (static_cast<size_t>(v1729) + static_cast<size_t>(1));
                            v1741 = v1740;
                        }
                        else
                        {
                            v1741 = 0;
                        }

                        const double v1742 = static_cast<double>(input.m_tracking.m_attack[v1741]);
                        v1743 = v1742;
                    }
                    else
                    {
                        v1743 = 0x119799812dea11p-92;
                    }

                    const bool v1744 = (v1733 == v1743);
                    const bool v1745 = (v1744 == true);
                    float v1754;
                    if (v1745)
                    {
                        const float v1746 = static_cast<float>(v1733);
                        v1754 = v1746;
                    }
                    else
                    {
                        const double v1747 = static_cast<double>(v1728);
                        const double v1748 = (v1743 / v1733);
                        const double v1749 = std::log(v1748);
                        const double v1750 = (v1747 * v1749);
                        const double v1751 = std::exp(v1750);
                        const double v1752 = (v1733 * v1751);
                        const float v1753 = static_cast<float>(v1752);
                        v1754 = v1753;
                    }

                    const float v1755 = (v1611 - 0.0f);
                    const float v1756 = (v1754 * v1755);
                    const float v1757 = (0.0f + v1756);
                    const bool v1758 = (0xa7c5acp-40f <= v1757);
                    float v1787;
                    if (v1758)
                    {
                        const double v1759 = static_cast<double>(input.m_tracking.m_attack[v1729]);
                        const bool v1760 = (0x119799812dea11p-92 <= v1759);
                        double v1762;
                        if (v1760)
                        {
                            const double v1761 = static_cast<double>(input.m_tracking.m_attack[v1729]);
                            v1762 = v1761;
                        }
                        else
                        {
                            v1762 = 0x119799812dea11p-92;
                        }

                        const bool v1763 = (v1729 < 3);
                        size_t v1765;
                        if (v1763)
                        {
                            const size_t v1764 = (static_cast<size_t>(v1729) + static_cast<size_t>(1));
                            v1765 = v1764;
                        }
                        else
                        {
                            v1765 = 0;
                        }

                        const double v1766 = static_cast<double>(input.m_tracking.m_attack[v1765]);
                        const bool v1767 = (0x119799812dea11p-92 <= v1766);
                        double v1772;
                        if (v1767)
                        {
                            const bool v1768 = (v1729 < 3);
                            size_t v1770;
                            if (v1768)
                            {
                                const size_t v1769 = (static_cast<size_t>(v1729) + static_cast<size_t>(1));
                                v1770 = v1769;
                            }
                            else
                            {
                                v1770 = 0;
                            }

                            const double v1771 = static_cast<double>(input.m_tracking.m_attack[v1770]);
                            v1772 = v1771;
                        }
                        else
                        {
                            v1772 = 0x119799812dea11p-92;
                        }

                        const bool v1773 = (v1762 == v1772);
                        const bool v1774 = (v1773 == true);
                        float v1783;
                        if (v1774)
                        {
                            const float v1775 = static_cast<float>(v1762);
                            v1783 = v1775;
                        }
                        else
                        {
                            const double v1776 = static_cast<double>(v1728);
                            const double v1777 = (v1772 / v1762);
                            const double v1778 = std::log(v1777);
                            const double v1779 = (v1776 * v1778);
                            const double v1780 = std::exp(v1779);
                            const double v1781 = (v1762 * v1780);
                            const float v1782 = static_cast<float>(v1781);
                            v1783 = v1782;
                        }

                        const float v1784 = (v1611 - 0.0f);
                        const float v1785 = (v1783 * v1784);
                        const float v1786 = (0.0f + v1785);
                        v1787 = v1786;
                    }
                    else
                    {
                        v1787 = 0xa7c5acp-40f;
                    }

                    const size_t v1788 = loop_v1587;
                    const double v1789 = 0.0;
                    std::get<0>(state.m_atoms.m_entries[v1788]) = v1610;
                    std::get<1>(state.m_atoms.m_entries[v1788]) = v1662;
                    std::get<2>(state.m_atoms.m_entries[v1788]) = v1611;
                    std::get<3>(state.m_atoms.m_entries[v1788]) = v1612;
                    std::get<0>(std::get<4>(state.m_atoms.m_entries[v1788])) = v1728;
                    std::get<1>(std::get<4>(state.m_atoms.m_entries[v1788])) = v1729;
                    std::get<5>(state.m_atoms.m_entries[v1788]) = v1610;
                    std::get<6>(state.m_atoms.m_entries[v1788]) = v1787;
                    std::get<7>(state.m_atoms.m_entries[v1788]) = v1789;
                    const size_t v1790 = (static_cast<size_t>(loop_v1587) + static_cast<size_t>(1));
                    v1791 = v1790;
                }
                else
                {
                    v1791 = loop_v1587;
                }

                v1792 = v1791;
            }
            else
            {
                v1792 = loop_v1587;
            }

            loop_v1587 = v1792;
        }

        const size_t v1793 = (static_cast<size_t>(loop_v1587) / static_cast<size_t>(2));
        struct loop_v1794_Type
        {
        };

        [[maybe_unused]] loop_v1794_Type loop_v1794;
        for (std::size_t v1795 = 0; v1795 < v1793; ++v1795)
        {
            const size_t v1796 = (static_cast<size_t>(v1795) + static_cast<size_t>(1));
            const size_t v1797 = (static_cast<size_t>(v1793) - static_cast<size_t>(v1796));
            [[maybe_unused]] size_t loop_v1798;
            loop_v1798 = v1797;
            for (std::size_t v1799 = 0; v1799 < 12; ++v1799)
            {
                const size_t v1800 = (static_cast<size_t>(loop_v1798) * static_cast<size_t>(2));
                const size_t v1801 = (static_cast<size_t>(v1800) + static_cast<size_t>(1));
                const bool v1802 = (v1801 < loop_v1587);
                bool v1947;
                size_t v1948;
                if (v1802)
                {
                    const size_t v1803 = (static_cast<size_t>(v1801) + static_cast<size_t>(1));
                    const bool v1804 = (v1803 < loop_v1587);
                    bool v1945;
                    size_t v1946;
                    if (v1804)
                    {
                        const float v1813 = std::get<6>(state.m_atoms.m_entries[v1801]);
                        const float v1823 = std::get<6>(state.m_atoms.m_entries[v1803]);
                        const double v1825 = static_cast<double>(v1813);
                        const bool v1826 = std::isfinite(v1825);
                        const bool v1827 = (v1826 == true);
                        bool v1834;
                        if (v1827)
                        {
                            const double v1828 = static_cast<double>(v1823);
                            const bool v1829 = std::isfinite(v1828);
                            const bool v1830 = !v1829;
                            bool v1833;
                            if (v1830)
                            {
                                v1833 = true;
                            }
                            else
                            {
                                const bool v1831 = (v1823 < v1813);
                                bool v1832;
                                if (v1831)
                                {
                                    v1832 = true;
                                }
                                else
                                {
                                    v1832 = false;
                                }

                                v1833 = v1832;
                            }

                            v1834 = v1833;
                        }
                        else
                        {
                            v1834 = false;
                        }

                        const bool v1835 = (v1834 == true);
                        size_t v1836;
                        if (v1835)
                        {
                            v1836 = v1803;
                        }
                        else
                        {
                            v1836 = v1801;
                        }

                        const float v1845 = std::get<6>(state.m_atoms.m_entries[loop_v1798]);
                        const float v1855 = std::get<6>(state.m_atoms.m_entries[v1836]);
                        const double v1857 = static_cast<double>(v1845);
                        const bool v1858 = std::isfinite(v1857);
                        const bool v1859 = (v1858 == true);
                        bool v1866;
                        if (v1859)
                        {
                            const double v1860 = static_cast<double>(v1855);
                            const bool v1861 = std::isfinite(v1860);
                            const bool v1862 = !v1861;
                            bool v1865;
                            if (v1862)
                            {
                                v1865 = true;
                            }
                            else
                            {
                                const bool v1863 = (v1855 < v1845);
                                bool v1864;
                                if (v1863)
                                {
                                    v1864 = true;
                                }
                                else
                                {
                                    v1864 = false;
                                }

                                v1865 = v1864;
                            }

                            v1866 = v1865;
                        }
                        else
                        {
                            v1866 = false;
                        }

                        const bool v1867 = (v1866 == true);
                        bool v1889;
                        size_t v1890;
                        if (v1867)
                        {
                            const float v1869 = std::get<0>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1870 = std::get<1>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1871 = std::get<2>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1872 = std::get<3>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1873 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1798]));
                            const size_t v1874 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1798]));
                            const float v1875 = std::get<5>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1876 = std::get<6>(state.m_atoms.m_entries[loop_v1798]);
                            const double v1877 = std::get<7>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1879 = std::get<0>(state.m_atoms.m_entries[v1836]);
                            const float v1880 = std::get<1>(state.m_atoms.m_entries[v1836]);
                            const float v1881 = std::get<2>(state.m_atoms.m_entries[v1836]);
                            const float v1882 = std::get<3>(state.m_atoms.m_entries[v1836]);
                            const float v1883 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1836]));
                            const size_t v1884 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1836]));
                            const float v1885 = std::get<5>(state.m_atoms.m_entries[v1836]);
                            const float v1886 = std::get<6>(state.m_atoms.m_entries[v1836]);
                            const double v1887 = std::get<7>(state.m_atoms.m_entries[v1836]);
                            const size_t v1888 = loop_v1798;
                            std::get<0>(state.m_atoms.m_entries[v1888]) = v1879;
                            std::get<1>(state.m_atoms.m_entries[v1888]) = v1880;
                            std::get<2>(state.m_atoms.m_entries[v1888]) = v1881;
                            std::get<3>(state.m_atoms.m_entries[v1888]) = v1882;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1888])) = v1883;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1888])) = v1884;
                            std::get<5>(state.m_atoms.m_entries[v1888]) = v1885;
                            std::get<6>(state.m_atoms.m_entries[v1888]) = v1886;
                            std::get<7>(state.m_atoms.m_entries[v1888]) = v1887;
                            std::get<0>(state.m_atoms.m_entries[v1836]) = v1869;
                            std::get<1>(state.m_atoms.m_entries[v1836]) = v1870;
                            std::get<2>(state.m_atoms.m_entries[v1836]) = v1871;
                            std::get<3>(state.m_atoms.m_entries[v1836]) = v1872;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1836])) = v1873;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1836])) = v1874;
                            std::get<5>(state.m_atoms.m_entries[v1836]) = v1875;
                            std::get<6>(state.m_atoms.m_entries[v1836]) = v1876;
                            std::get<7>(state.m_atoms.m_entries[v1836]) = v1877;
                            v1889 = false;
                            v1890 = v1836;
                        }
                        else
                        {
                            v1889 = true;
                            v1890 = loop_v1798;
                        }

                        v1945 = v1889;
                        v1946 = v1890;
                    }
                    else
                    {
                        const float v1899 = std::get<6>(state.m_atoms.m_entries[loop_v1798]);
                        const float v1909 = std::get<6>(state.m_atoms.m_entries[v1801]);
                        const double v1911 = static_cast<double>(v1899);
                        const bool v1912 = std::isfinite(v1911);
                        const bool v1913 = (v1912 == true);
                        bool v1920;
                        if (v1913)
                        {
                            const double v1914 = static_cast<double>(v1909);
                            const bool v1915 = std::isfinite(v1914);
                            const bool v1916 = !v1915;
                            bool v1919;
                            if (v1916)
                            {
                                v1919 = true;
                            }
                            else
                            {
                                const bool v1917 = (v1909 < v1899);
                                bool v1918;
                                if (v1917)
                                {
                                    v1918 = true;
                                }
                                else
                                {
                                    v1918 = false;
                                }

                                v1919 = v1918;
                            }

                            v1920 = v1919;
                        }
                        else
                        {
                            v1920 = false;
                        }

                        const bool v1921 = (v1920 == true);
                        bool v1943;
                        size_t v1944;
                        if (v1921)
                        {
                            const float v1923 = std::get<0>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1924 = std::get<1>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1925 = std::get<2>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1926 = std::get<3>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1927 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1798]));
                            const size_t v1928 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1798]));
                            const float v1929 = std::get<5>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1930 = std::get<6>(state.m_atoms.m_entries[loop_v1798]);
                            const double v1931 = std::get<7>(state.m_atoms.m_entries[loop_v1798]);
                            const float v1933 = std::get<0>(state.m_atoms.m_entries[v1801]);
                            const float v1934 = std::get<1>(state.m_atoms.m_entries[v1801]);
                            const float v1935 = std::get<2>(state.m_atoms.m_entries[v1801]);
                            const float v1936 = std::get<3>(state.m_atoms.m_entries[v1801]);
                            const float v1937 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1801]));
                            const size_t v1938 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1801]));
                            const float v1939 = std::get<5>(state.m_atoms.m_entries[v1801]);
                            const float v1940 = std::get<6>(state.m_atoms.m_entries[v1801]);
                            const double v1941 = std::get<7>(state.m_atoms.m_entries[v1801]);
                            const size_t v1942 = loop_v1798;
                            std::get<0>(state.m_atoms.m_entries[v1942]) = v1933;
                            std::get<1>(state.m_atoms.m_entries[v1942]) = v1934;
                            std::get<2>(state.m_atoms.m_entries[v1942]) = v1935;
                            std::get<3>(state.m_atoms.m_entries[v1942]) = v1936;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1942])) = v1937;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1942])) = v1938;
                            std::get<5>(state.m_atoms.m_entries[v1942]) = v1939;
                            std::get<6>(state.m_atoms.m_entries[v1942]) = v1940;
                            std::get<7>(state.m_atoms.m_entries[v1942]) = v1941;
                            std::get<0>(state.m_atoms.m_entries[v1801]) = v1923;
                            std::get<1>(state.m_atoms.m_entries[v1801]) = v1924;
                            std::get<2>(state.m_atoms.m_entries[v1801]) = v1925;
                            std::get<3>(state.m_atoms.m_entries[v1801]) = v1926;
                            std::get<0>(std::get<4>(state.m_atoms.m_entries[v1801])) = v1927;
                            std::get<1>(std::get<4>(state.m_atoms.m_entries[v1801])) = v1928;
                            std::get<5>(state.m_atoms.m_entries[v1801]) = v1929;
                            std::get<6>(state.m_atoms.m_entries[v1801]) = v1930;
                            std::get<7>(state.m_atoms.m_entries[v1801]) = v1931;
                            v1943 = false;
                            v1944 = v1801;
                        }
                        else
                        {
                            v1943 = true;
                            v1944 = loop_v1798;
                        }

                        v1945 = v1943;
                        v1946 = v1944;
                    }

                    v1947 = v1945;
                    v1948 = v1946;
                }
                else
                {
                    v1947 = true;
                    v1948 = loop_v1798;
                }

                loop_v1798 = v1948;
                if (v1947)
                {
                    break;
                }
            }

        }

        const size_t v1949 = loop_v1587;
        struct loop_v1950_Type
        {
        };

        [[maybe_unused]] loop_v1950_Type loop_v1950;
        for (std::size_t v1951 = 0; v1951 < v1949; ++v1951)
        {
            const size_t v1952 = (static_cast<size_t>(v1951) + static_cast<size_t>(1));
            const size_t v1953 = (static_cast<size_t>(loop_v1587) - static_cast<size_t>(v1952));
            const bool v1954 = (0 < v1953);
            if (v1954)
            {
                const float v1956 = std::get<0>(state.m_atoms.m_entries[0]);
                const float v1957 = std::get<1>(state.m_atoms.m_entries[0]);
                const float v1958 = std::get<2>(state.m_atoms.m_entries[0]);
                const float v1959 = std::get<3>(state.m_atoms.m_entries[0]);
                const float v1960 = std::get<0>(std::get<4>(state.m_atoms.m_entries[0]));
                const size_t v1961 = std::get<1>(std::get<4>(state.m_atoms.m_entries[0]));
                const float v1962 = std::get<5>(state.m_atoms.m_entries[0]);
                const float v1963 = std::get<6>(state.m_atoms.m_entries[0]);
                const double v1964 = std::get<7>(state.m_atoms.m_entries[0]);
                const float v1966 = std::get<0>(state.m_atoms.m_entries[v1953]);
                const float v1967 = std::get<1>(state.m_atoms.m_entries[v1953]);
                const float v1968 = std::get<2>(state.m_atoms.m_entries[v1953]);
                const float v1969 = std::get<3>(state.m_atoms.m_entries[v1953]);
                const float v1970 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1953]));
                const size_t v1971 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1953]));
                const float v1972 = std::get<5>(state.m_atoms.m_entries[v1953]);
                const float v1973 = std::get<6>(state.m_atoms.m_entries[v1953]);
                const double v1974 = std::get<7>(state.m_atoms.m_entries[v1953]);
                const size_t v1975 = 0;
                std::get<0>(state.m_atoms.m_entries[v1975]) = v1966;
                std::get<1>(state.m_atoms.m_entries[v1975]) = v1967;
                std::get<2>(state.m_atoms.m_entries[v1975]) = v1968;
                std::get<3>(state.m_atoms.m_entries[v1975]) = v1969;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1975])) = v1970;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1975])) = v1971;
                std::get<5>(state.m_atoms.m_entries[v1975]) = v1972;
                std::get<6>(state.m_atoms.m_entries[v1975]) = v1973;
                std::get<7>(state.m_atoms.m_entries[v1975]) = v1974;
                std::get<0>(state.m_atoms.m_entries[v1953]) = v1956;
                std::get<1>(state.m_atoms.m_entries[v1953]) = v1957;
                std::get<2>(state.m_atoms.m_entries[v1953]) = v1958;
                std::get<3>(state.m_atoms.m_entries[v1953]) = v1959;
                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1953])) = v1960;
                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1953])) = v1961;
                std::get<5>(state.m_atoms.m_entries[v1953]) = v1962;
                std::get<6>(state.m_atoms.m_entries[v1953]) = v1963;
                std::get<7>(state.m_atoms.m_entries[v1953]) = v1964;
                [[maybe_unused]] size_t loop_v1976;
                loop_v1976 = 0;
                for (std::size_t v1977 = 0; v1977 < 12; ++v1977)
                {
                    const size_t v1978 = (static_cast<size_t>(loop_v1976) * static_cast<size_t>(2));
                    const size_t v1979 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                    const bool v1980 = (v1979 < v1953);
                    bool v2125;
                    size_t v2126;
                    if (v1980)
                    {
                        const size_t v1981 = (static_cast<size_t>(v1979) + static_cast<size_t>(1));
                        const bool v1982 = (v1981 < v1953);
                        bool v2123;
                        size_t v2124;
                        if (v1982)
                        {
                            const float v1991 = std::get<6>(state.m_atoms.m_entries[v1979]);
                            const float v2001 = std::get<6>(state.m_atoms.m_entries[v1981]);
                            const double v2003 = static_cast<double>(v1991);
                            const bool v2004 = std::isfinite(v2003);
                            const bool v2005 = (v2004 == true);
                            bool v2012;
                            if (v2005)
                            {
                                const double v2006 = static_cast<double>(v2001);
                                const bool v2007 = std::isfinite(v2006);
                                const bool v2008 = !v2007;
                                bool v2011;
                                if (v2008)
                                {
                                    v2011 = true;
                                }
                                else
                                {
                                    const bool v2009 = (v2001 < v1991);
                                    bool v2010;
                                    if (v2009)
                                    {
                                        v2010 = true;
                                    }
                                    else
                                    {
                                        v2010 = false;
                                    }

                                    v2011 = v2010;
                                }

                                v2012 = v2011;
                            }
                            else
                            {
                                v2012 = false;
                            }

                            const bool v2013 = (v2012 == true);
                            size_t v2014;
                            if (v2013)
                            {
                                v2014 = v1981;
                            }
                            else
                            {
                                v2014 = v1979;
                            }

                            const float v2023 = std::get<6>(state.m_atoms.m_entries[loop_v1976]);
                            const float v2033 = std::get<6>(state.m_atoms.m_entries[v2014]);
                            const double v2035 = static_cast<double>(v2023);
                            const bool v2036 = std::isfinite(v2035);
                            const bool v2037 = (v2036 == true);
                            bool v2044;
                            if (v2037)
                            {
                                const double v2038 = static_cast<double>(v2033);
                                const bool v2039 = std::isfinite(v2038);
                                const bool v2040 = !v2039;
                                bool v2043;
                                if (v2040)
                                {
                                    v2043 = true;
                                }
                                else
                                {
                                    const bool v2041 = (v2033 < v2023);
                                    bool v2042;
                                    if (v2041)
                                    {
                                        v2042 = true;
                                    }
                                    else
                                    {
                                        v2042 = false;
                                    }

                                    v2043 = v2042;
                                }

                                v2044 = v2043;
                            }
                            else
                            {
                                v2044 = false;
                            }

                            const bool v2045 = (v2044 == true);
                            bool v2067;
                            size_t v2068;
                            if (v2045)
                            {
                                const float v2047 = std::get<0>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2048 = std::get<1>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2049 = std::get<2>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2050 = std::get<3>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2051 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1976]));
                                const size_t v2052 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1976]));
                                const float v2053 = std::get<5>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2054 = std::get<6>(state.m_atoms.m_entries[loop_v1976]);
                                const double v2055 = std::get<7>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2057 = std::get<0>(state.m_atoms.m_entries[v2014]);
                                const float v2058 = std::get<1>(state.m_atoms.m_entries[v2014]);
                                const float v2059 = std::get<2>(state.m_atoms.m_entries[v2014]);
                                const float v2060 = std::get<3>(state.m_atoms.m_entries[v2014]);
                                const float v2061 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v2014]));
                                const size_t v2062 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v2014]));
                                const float v2063 = std::get<5>(state.m_atoms.m_entries[v2014]);
                                const float v2064 = std::get<6>(state.m_atoms.m_entries[v2014]);
                                const double v2065 = std::get<7>(state.m_atoms.m_entries[v2014]);
                                const size_t v2066 = loop_v1976;
                                std::get<0>(state.m_atoms.m_entries[v2066]) = v2057;
                                std::get<1>(state.m_atoms.m_entries[v2066]) = v2058;
                                std::get<2>(state.m_atoms.m_entries[v2066]) = v2059;
                                std::get<3>(state.m_atoms.m_entries[v2066]) = v2060;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v2066])) = v2061;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v2066])) = v2062;
                                std::get<5>(state.m_atoms.m_entries[v2066]) = v2063;
                                std::get<6>(state.m_atoms.m_entries[v2066]) = v2064;
                                std::get<7>(state.m_atoms.m_entries[v2066]) = v2065;
                                std::get<0>(state.m_atoms.m_entries[v2014]) = v2047;
                                std::get<1>(state.m_atoms.m_entries[v2014]) = v2048;
                                std::get<2>(state.m_atoms.m_entries[v2014]) = v2049;
                                std::get<3>(state.m_atoms.m_entries[v2014]) = v2050;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v2014])) = v2051;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v2014])) = v2052;
                                std::get<5>(state.m_atoms.m_entries[v2014]) = v2053;
                                std::get<6>(state.m_atoms.m_entries[v2014]) = v2054;
                                std::get<7>(state.m_atoms.m_entries[v2014]) = v2055;
                                v2067 = false;
                                v2068 = v2014;
                            }
                            else
                            {
                                v2067 = true;
                                v2068 = loop_v1976;
                            }

                            v2123 = v2067;
                            v2124 = v2068;
                        }
                        else
                        {
                            const float v2077 = std::get<6>(state.m_atoms.m_entries[loop_v1976]);
                            const float v2087 = std::get<6>(state.m_atoms.m_entries[v1979]);
                            const double v2089 = static_cast<double>(v2077);
                            const bool v2090 = std::isfinite(v2089);
                            const bool v2091 = (v2090 == true);
                            bool v2098;
                            if (v2091)
                            {
                                const double v2092 = static_cast<double>(v2087);
                                const bool v2093 = std::isfinite(v2092);
                                const bool v2094 = !v2093;
                                bool v2097;
                                if (v2094)
                                {
                                    v2097 = true;
                                }
                                else
                                {
                                    const bool v2095 = (v2087 < v2077);
                                    bool v2096;
                                    if (v2095)
                                    {
                                        v2096 = true;
                                    }
                                    else
                                    {
                                        v2096 = false;
                                    }

                                    v2097 = v2096;
                                }

                                v2098 = v2097;
                            }
                            else
                            {
                                v2098 = false;
                            }

                            const bool v2099 = (v2098 == true);
                            bool v2121;
                            size_t v2122;
                            if (v2099)
                            {
                                const float v2101 = std::get<0>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2102 = std::get<1>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2103 = std::get<2>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2104 = std::get<3>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2105 = std::get<0>(std::get<4>(state.m_atoms.m_entries[loop_v1976]));
                                const size_t v2106 = std::get<1>(std::get<4>(state.m_atoms.m_entries[loop_v1976]));
                                const float v2107 = std::get<5>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2108 = std::get<6>(state.m_atoms.m_entries[loop_v1976]);
                                const double v2109 = std::get<7>(state.m_atoms.m_entries[loop_v1976]);
                                const float v2111 = std::get<0>(state.m_atoms.m_entries[v1979]);
                                const float v2112 = std::get<1>(state.m_atoms.m_entries[v1979]);
                                const float v2113 = std::get<2>(state.m_atoms.m_entries[v1979]);
                                const float v2114 = std::get<3>(state.m_atoms.m_entries[v1979]);
                                const float v2115 = std::get<0>(std::get<4>(state.m_atoms.m_entries[v1979]));
                                const size_t v2116 = std::get<1>(std::get<4>(state.m_atoms.m_entries[v1979]));
                                const float v2117 = std::get<5>(state.m_atoms.m_entries[v1979]);
                                const float v2118 = std::get<6>(state.m_atoms.m_entries[v1979]);
                                const double v2119 = std::get<7>(state.m_atoms.m_entries[v1979]);
                                const size_t v2120 = loop_v1976;
                                std::get<0>(state.m_atoms.m_entries[v2120]) = v2111;
                                std::get<1>(state.m_atoms.m_entries[v2120]) = v2112;
                                std::get<2>(state.m_atoms.m_entries[v2120]) = v2113;
                                std::get<3>(state.m_atoms.m_entries[v2120]) = v2114;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v2120])) = v2115;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v2120])) = v2116;
                                std::get<5>(state.m_atoms.m_entries[v2120]) = v2117;
                                std::get<6>(state.m_atoms.m_entries[v2120]) = v2118;
                                std::get<7>(state.m_atoms.m_entries[v2120]) = v2119;
                                std::get<0>(state.m_atoms.m_entries[v1979]) = v2101;
                                std::get<1>(state.m_atoms.m_entries[v1979]) = v2102;
                                std::get<2>(state.m_atoms.m_entries[v1979]) = v2103;
                                std::get<3>(state.m_atoms.m_entries[v1979]) = v2104;
                                std::get<0>(std::get<4>(state.m_atoms.m_entries[v1979])) = v2105;
                                std::get<1>(std::get<4>(state.m_atoms.m_entries[v1979])) = v2106;
                                std::get<5>(state.m_atoms.m_entries[v1979]) = v2107;
                                std::get<6>(state.m_atoms.m_entries[v1979]) = v2108;
                                std::get<7>(state.m_atoms.m_entries[v1979]) = v2109;
                                v2121 = false;
                                v2122 = v1979;
                            }
                            else
                            {
                                v2121 = true;
                                v2122 = loop_v1976;
                            }

                            v2123 = v2121;
                            v2124 = v2122;
                        }

                        v2125 = v2123;
                        v2126 = v2124;
                    }
                    else
                    {
                        v2125 = true;
                        v2126 = loop_v1976;
                    }

                    loop_v1976 = v2126;
                    if (v2125)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v2127 = (loop_v1587 < input.m_tracking.m_budget);
        size_t v2128;
        if (v2127)
        {
            v2128 = loop_v1587;
        }
        else
        {
            v2128 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v2129;
        loop_v2129 = 0;
        for (std::size_t v2130 = 0; v2130 < v2128; ++v2130)
        {
            const bool v2131 = (loop_v2129 < 256);
            bool v2171;
            size_t v2172;
            if (v2131)
            {
                const float v2160 = std::get<6>(state.m_atoms.m_entries[loop_v2129]);
                const double v2162 = static_cast<double>(v2160);
                const bool v2163 = std::isfinite(v2162);
                bool v2166;
                if (v2163)
                {
                    const bool v2164 = (0xa7c5acp-40f <= v2160);
                    bool v2165;
                    if (v2164)
                    {
                        v2165 = true;
                    }
                    else
                    {
                        v2165 = false;
                    }

                    v2166 = v2165;
                }
                else
                {
                    v2166 = false;
                }

                const bool v2167 = (v2166 == true);
                bool v2169;
                size_t v2170;
                if (v2167)
                {
                    const size_t v2168 = (static_cast<size_t>(loop_v2129) + static_cast<size_t>(1));
                    v2169 = false;
                    v2170 = v2168;
                }
                else
                {
                    v2169 = true;
                    v2170 = loop_v2129;
                }

                v2171 = v2169;
                v2172 = v2170;
            }
            else
            {
                v2171 = true;
                v2172 = loop_v2129;
            }

            loop_v2129 = v2172;
            if (v2171)
            {
                break;
            }
        }

        const size_t v2173 = loop_v2129;
        state.m_count = v2173;
    }

};
