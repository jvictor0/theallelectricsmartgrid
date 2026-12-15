#pragma once

// Generated from DSP.SpectralModel.DeepVocoder.analyze1. Do not edit.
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

#include "SpectralMatcher32.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct DeepVocoderFrameHost32
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        std::array<std::tuple<float, float, float, float, float, float>, 9> m_controls;
        struct
        {
            size_t m_budget;
            float m_attackHops;
            float m_decayHops;
        } m_tracking;

    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const double v0 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v1 = (v0 * 0x1fef9db22d0e56p-54);
        const double v2 = static_cast<double>(input.m_tracking.m_attackHops);
        const double v3 = (1.0 / v2);
        const bool v4 = (v1 <= v3);
        double v9;
        if (v4)
        {
            const double v5 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v6 = (v5 * 0x1fef9db22d0e56p-54);
            v9 = v6;
        }
        else
        {
            const double v7 = static_cast<double>(input.m_tracking.m_attackHops);
            const double v8 = (1.0 / v7);
            v9 = v8;
        }

        const double v10 = (-v9);
        const double v11 = std::exp(v10);
        const double v12 = (1.0 - v11);
        const float v13 = static_cast<float>(v12);
        const double v14 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
        const double v15 = (v14 * 0x1fef9db22d0e56p-54);
        const double v16 = static_cast<double>(input.m_tracking.m_decayHops);
        const double v17 = (1.0 / v16);
        const bool v18 = (v15 <= v17);
        double v23;
        if (v18)
        {
            const double v19 = (0x10000000000000p-51 * 0x1921fb54442d18p-51);
            const double v20 = (v19 * 0x1fef9db22d0e56p-54);
            v23 = v20;
        }
        else
        {
            const double v21 = static_cast<double>(input.m_tracking.m_decayHops);
            const double v22 = (1.0 / v21);
            v23 = v22;
        }

        const double v24 = (-v23);
        const double v25 = std::exp(v24);
        const double v26 = (1.0 - v25);
        const float v27 = static_cast<float>(v26);
        const size_t v28 = state.m_capture.m_clock.m_hostIndex;
        struct loop_v55_Type
        {
        };

        [[maybe_unused]] loop_v55_Type loop_v55;
        for (std::size_t v56 = 0; v56 < 4096; ++v56)
        {
            const size_t v57 = (static_cast<size_t>(v28) + static_cast<size_t>(v56));
            const bool v58 = (v57 < 4096);
            size_t v60;
            if (v58)
            {
                v60 = v57;
            }
            else
            {
                const size_t v59 = (static_cast<size_t>(v57) - static_cast<size_t>(4096));
                v60 = v59;
            }

            const float v61 = (state.m_capture.m_history[v60] * state.m_hann[v56]);
            state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_input.m_table[v56] = v61;
        }

        state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.FFT();
        const size_t v62 = 0;
        state.m_vocoder.m_tracker.m_model.m_extraction.m_count = v62;
        const size_t v63 = 2048;
        std::array<float, 2048> v64;
        for (std::size_t v65 = 0; v65 < v63; ++v65)
        {
            const float v66 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v65] * state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v65]);
            const float v67 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v65] * state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v65]);
            const float v68 = (v66 + v67);
            const float v69 = std::sqrt(v68);
            v64[v65] = v69;
        }

        struct loop_v70_Type
        {
        };

        [[maybe_unused]] loop_v70_Type loop_v70;
        for (std::size_t v71 = 0; v71 < 2045; ++v71)
        {
            const size_t v72 = (static_cast<size_t>(2046) - static_cast<size_t>(v71));
            const size_t v73 = (static_cast<size_t>(v72) - static_cast<size_t>(1));
            const size_t v74 = (static_cast<size_t>(v72) + static_cast<size_t>(1));
            const bool v75 = (v64[v73] < v64[v72]);
            bool v76;
            if (v75)
            {
                v76 = true;
            }
            else
            {
                v76 = false;
            }

            bool v79;
            if (v76)
            {
                const bool v77 = (v64[v74] <= v64[v72]);
                bool v78;
                if (v77)
                {
                    v78 = true;
                }
                else
                {
                    v78 = false;
                }

                v79 = v78;
            }
            else
            {
                v79 = false;
            }

            bool v82;
            if (v79)
            {
                const bool v80 = (0xd1b717p-37f <= v64[v72]);
                bool v81;
                if (v80)
                {
                    v81 = true;
                }
                else
                {
                    v81 = false;
                }

                v82 = v81;
            }
            else
            {
                v82 = false;
            }

            const bool v83 = (v82 == true);
            if (v83)
            {
                const float v84 = static_cast<float>(v72);
                const bool v85 = (v64[v73] <= 0xbce508p-90f);
                float v86;
                if (v85)
                {
                    v86 = 0xbce508p-90f;
                }
                else
                {
                    v86 = v64[v73];
                }

                const double v87 = static_cast<double>(v86);
                const double v88 = std::log(v87);
                const float v89 = static_cast<float>(v88);
                const bool v90 = (v64[v72] <= 0xbce508p-90f);
                float v91;
                if (v90)
                {
                    v91 = 0xbce508p-90f;
                }
                else
                {
                    v91 = v64[v72];
                }

                const double v92 = static_cast<double>(v91);
                const double v93 = std::log(v92);
                const float v94 = static_cast<float>(v93);
                const bool v95 = (v64[v74] <= 0xbce508p-90f);
                float v96;
                if (v95)
                {
                    v96 = 0xbce508p-90f;
                }
                else
                {
                    v96 = v64[v74];
                }

                const double v97 = static_cast<double>(v96);
                const double v98 = std::log(v97);
                const float v99 = static_cast<float>(v98);
                const float v100 = (0x800000p-22f * v94);
                const float v101 = (v89 - v100);
                const float v102 = (v101 + v99);
                const bool v103 = (v102 < 0.0f);
                float v105;
                if (v103)
                {
                    const float v104 = (-v102);
                    v105 = v104;
                }
                else
                {
                    v105 = v102;
                }

                const bool v106 = (0xdbe6ffp-57f < v105);
                float v110;
                if (v106)
                {
                    const float v107 = (v89 - v99);
                    const float v108 = (0x800000p-24f * v107);
                    const float v109 = (v108 / v102);
                    v110 = v109;
                }
                else
                {
                    v110 = 0.0f;
                }

                const float v111 = (v84 + v110);
                const float v112 = std::floor(v111);
                const double v113 = static_cast<double>(v112);
                const std::int64_t v114 = CodegenInteger::SaturatingFromFloat(v113);
                struct loop_v115_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v115_Type loop_v115;
                loop_v115.m_fst.m_real = 0.0f;
                loop_v115.m_fst.m_imag = 0.0f;
                loop_v115.m_snd = 0.0f;
                for (std::size_t v116 = 0; v116 < 17; ++v116)
                {
                    const bool v117 = (static_cast<std::int64_t>(-8LL) <= v114);
                    bool v118;
                    if (v117)
                    {
                        v118 = true;
                    }
                    else
                    {
                        v118 = false;
                    }

                    bool v133;
                    size_t v134;
                    if (v118)
                    {
                        const bool v119 = (v114 <= static_cast<std::int64_t>(2055LL));
                        bool v120;
                        if (v119)
                        {
                            v120 = true;
                        }
                        else
                        {
                            v120 = false;
                        }

                        bool v131;
                        size_t v132;
                        if (v120)
                        {
                            const std::int64_t v121 = static_cast<std::int64_t>(v116);
                            const std::int64_t v122 = (static_cast<std::int64_t>(v114) + static_cast<std::int64_t>(v121));
                            const std::int64_t v123 = (static_cast<std::int64_t>(v122) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v124 = (static_cast<std::int64_t>(0LL) < v123);
                            bool v129;
                            size_t v130;
                            if (v124)
                            {
                                const bool v125 = (v123 < static_cast<std::int64_t>(2048LL));
                                bool v127;
                                size_t v128;
                                if (v125)
                                {
                                    const size_t v126 = static_cast<size_t>(v123);
                                    v127 = true;
                                    v128 = v126;
                                }
                                else
                                {
                                    v127 = false;
                                    v128 = size_t{};
                                }

                                v129 = v127;
                                v130 = v128;
                            }
                            else
                            {
                                v129 = false;
                                v130 = size_t{};
                            }

                            v131 = v129;
                            v132 = v130;
                        }
                        else
                        {
                            v131 = false;
                            v132 = size_t{};
                        }

                        v133 = v131;
                        v134 = v132;
                    }
                    else
                    {
                        v133 = false;
                        v134 = size_t{};
                    }

                    float v179;
                    float v180;
                    float v181;
                    if (v133)
                    {
                        const float v135 = static_cast<float>(v134);
                        const float v136 = (v111 - v135);
                        const float v137 = (v136 + 0x800000p-20f);
                        const float v138 = (v137 * 0x800000p-11f);
                        const float v139 = (v138 / 0x880000p-19f);
                        const double v140 = static_cast<double>(v139);
                        const std::int64_t v141 = CodegenInteger::SaturatingFromFloat(v140);
                        const bool v142 = (v139 <= 0.0f);
                        float v161;
                        float v162;
                        if (v142)
                        {
                            v161 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                            v162 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                        }
                        else
                        {
                            const bool v143 = (static_cast<std::int64_t>(0LL) <= v141);
                            float v159;
                            float v160;
                            if (v143)
                            {
                                const size_t v144 = static_cast<size_t>(v141);
                                const bool v145 = (v144 < 4096);
                                float v157;
                                float v158;
                                if (v145)
                                {
                                    const size_t v146 = (static_cast<size_t>(v144) + static_cast<size_t>(1));
                                    const float v147 = static_cast<float>(v144);
                                    const float v148 = (v139 - v147);
                                    const float v149 = (1.0f - v148);
                                    const float v150 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v144] * v149);
                                    const float v151 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v146] * v148);
                                    const float v152 = (v150 + v151);
                                    const float v153 = (1.0f - v148);
                                    const float v154 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v144] * v153);
                                    const float v155 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v146] * v148);
                                    const float v156 = (v154 + v155);
                                    v157 = v152;
                                    v158 = v156;
                                }
                                else
                                {
                                    v157 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[4096];
                                    v158 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[4096];
                                }

                                v159 = v157;
                                v160 = v158;
                            }
                            else
                            {
                                v159 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                                v160 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                            }

                            v161 = v159;
                            v162 = v160;
                        }

                        const float v163 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v134];
                        const float v164 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v134];
                        const float v165 = (v161 * v163);
                        const float v166 = (-v162);
                        const float v167 = (v166 * v164);
                        const float v168 = (v165 - v167);
                        const float v169 = (v161 * v164);
                        const float v170 = (-v162);
                        const float v171 = (v170 * v163);
                        const float v172 = (v169 + v171);
                        const float v173 = (loop_v115.m_fst.m_real + v168);
                        const float v174 = (loop_v115.m_fst.m_imag + v172);
                        const float v175 = (v161 * v161);
                        const float v176 = (v162 * v162);
                        const float v177 = (v175 + v176);
                        const float v178 = (loop_v115.m_snd + v177);
                        v179 = v173;
                        v180 = v174;
                        v181 = v178;
                    }
                    else
                    {
                        v179 = loop_v115.m_fst.m_real;
                        v180 = loop_v115.m_fst.m_imag;
                        v181 = loop_v115.m_snd;
                    }

                    loop_v115.m_fst.m_real = v179;
                    loop_v115.m_fst.m_imag = v180;
                    loop_v115.m_snd = v181;
                }

                const bool v182 = (0.0f < loop_v115.m_snd);
                if (v182)
                {
                    const float v183 = (loop_v115.m_fst.m_real / loop_v115.m_snd);
                    const float v184 = (loop_v115.m_fst.m_imag / loop_v115.m_snd);
                    const float v185 = (v111 / 0x800000p-11f);
                    const float v186 = (v183 * v183);
                    const float v187 = (v184 * v184);
                    const float v188 = (v186 + v187);
                    const float v189 = std::sqrt(v188);
                    const float v190 = (0x800000p-24f * v189);
                    const float v191 = (Math::ATan2(v184, v183) / 0xC90FDBp-21f);
                    const float v192 = std::floor(v111);
                    const double v193 = static_cast<double>(v192);
                    const std::int64_t v194 = CodegenInteger::SaturatingFromFloat(v193);
                    const float v195 = (0x800000p-22f * v190);
                    const float v196 = (v191 + 0x800000p-24f);
                    const float v197 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v196))[0];
                    const float v198 = (v195 * v197);
                    const float v199 = (0x800000p-22f * v190);
                    const float v200 = (v191 + 0x800000p-24f);
                    const float v201 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v200))[0];
                    const float v202 = (v199 * v201);
                    struct loop_v203_Type
                    {
                    };

                    [[maybe_unused]] loop_v203_Type loop_v203;
                    for (std::size_t v204 = 0; v204 < 17; ++v204)
                    {
                        const bool v205 = (static_cast<std::int64_t>(-8LL) <= v194);
                        bool v206;
                        if (v205)
                        {
                            v206 = true;
                        }
                        else
                        {
                            v206 = false;
                        }

                        bool v221;
                        size_t v222;
                        if (v206)
                        {
                            const bool v207 = (v194 <= static_cast<std::int64_t>(2055LL));
                            bool v208;
                            if (v207)
                            {
                                v208 = true;
                            }
                            else
                            {
                                v208 = false;
                            }

                            bool v219;
                            size_t v220;
                            if (v208)
                            {
                                const std::int64_t v209 = static_cast<std::int64_t>(v204);
                                const std::int64_t v210 = (static_cast<std::int64_t>(v194) + static_cast<std::int64_t>(v209));
                                const std::int64_t v211 = (static_cast<std::int64_t>(v210) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v212 = (static_cast<std::int64_t>(0LL) < v211);
                                bool v217;
                                size_t v218;
                                if (v212)
                                {
                                    const bool v213 = (v211 < static_cast<std::int64_t>(2048LL));
                                    bool v215;
                                    size_t v216;
                                    if (v213)
                                    {
                                        const size_t v214 = static_cast<size_t>(v211);
                                        v215 = true;
                                        v216 = v214;
                                    }
                                    else
                                    {
                                        v215 = false;
                                        v216 = size_t{};
                                    }

                                    v217 = v215;
                                    v218 = v216;
                                }
                                else
                                {
                                    v217 = false;
                                    v218 = size_t{};
                                }

                                v219 = v217;
                                v220 = v218;
                            }
                            else
                            {
                                v219 = false;
                                v220 = size_t{};
                            }

                            v221 = v219;
                            v222 = v220;
                        }
                        else
                        {
                            v221 = false;
                            v222 = size_t{};
                        }

                        if (v221)
                        {
                            const float v223 = static_cast<float>(v222);
                            const float v224 = (v111 - v223);
                            const float v225 = (v224 + 0x800000p-20f);
                            const float v226 = (v225 * 0x800000p-11f);
                            const float v227 = (v226 / 0x880000p-19f);
                            const double v228 = static_cast<double>(v227);
                            const std::int64_t v229 = CodegenInteger::SaturatingFromFloat(v228);
                            const bool v230 = (v227 <= 0.0f);
                            float v249;
                            float v250;
                            if (v230)
                            {
                                v249 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                                v250 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                            }
                            else
                            {
                                const bool v231 = (static_cast<std::int64_t>(0LL) <= v229);
                                float v247;
                                float v248;
                                if (v231)
                                {
                                    const size_t v232 = static_cast<size_t>(v229);
                                    const bool v233 = (v232 < 4096);
                                    float v245;
                                    float v246;
                                    if (v233)
                                    {
                                        const size_t v234 = (static_cast<size_t>(v232) + static_cast<size_t>(1));
                                        const float v235 = static_cast<float>(v232);
                                        const float v236 = (v227 - v235);
                                        const float v237 = (1.0f - v236);
                                        const float v238 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v232] * v237);
                                        const float v239 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v234] * v236);
                                        const float v240 = (v238 + v239);
                                        const float v241 = (1.0f - v236);
                                        const float v242 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v232] * v241);
                                        const float v243 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v234] * v236);
                                        const float v244 = (v242 + v243);
                                        v245 = v240;
                                        v246 = v244;
                                    }
                                    else
                                    {
                                        v245 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[4096];
                                        v246 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[4096];
                                    }

                                    v247 = v245;
                                    v248 = v246;
                                }
                                else
                                {
                                    v247 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                                    v248 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                                }

                                v249 = v247;
                                v250 = v248;
                            }

                            const float v251 = (v198 * v249);
                            const float v252 = (v202 * v250);
                            const float v253 = (v251 - v252);
                            const float v254 = (v198 * v250);
                            const float v255 = (v202 * v249);
                            const float v256 = (v254 + v255);
                            const float v257 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v222] + v253);
                            state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v222] = v257;
                            const float v258 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v222] + v256);
                            state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v222] = v258;
                        }
                        else
                        {
                        }

                    }

                    const size_t v259 = state.m_vocoder.m_tracker.m_model.m_extraction.m_count;
                    const bool v260 = (v259 < 1023);
                    if (v260)
                    {
                        std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v259]) = v185;
                        std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v259]) = v190;
                        std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v259]) = v191;
                        const size_t v261 = (static_cast<size_t>(v259) + static_cast<size_t>(1));
                        state.m_vocoder.m_tracker.m_model.m_extraction.m_count = v261;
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

        const size_t v262 = state.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v263_Type
        {
        };

        [[maybe_unused]] loop_v263_Type loop_v263;
        for (std::size_t v264 = 0; v264 < v262; ++v264)
        {
            const float v265 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]);
            const float v266 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]);
            const float v267 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]);
            const float v268 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]);
            const float v269 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]));
            const size_t v270 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]));
            const float v271 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]);
            const float v272 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]);
            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v265;
            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v266;
            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v267;
            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v268;
            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264])) = v269;
            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264])) = v270;
            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v271;
            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v272;
            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v264]) = v264;
        }

        const size_t v274 = state.m_vocoder.m_tracker.m_model.m_extraction.m_count;
        const bool v275 = (v274 < input.m_tracking.m_budget);
        size_t v276;
        if (v275)
        {
            v276 = v274;
        }
        else
        {
            v276 = input.m_tracking.m_budget;
        }

        const size_t v277 = state.m_vocoder.m_tracker.m_model.m_count;
        const bool v278 = (input.m_tracking.m_budget < v274);
        size_t v279;
        if (v278)
        {
            v279 = v274;
        }
        else
        {
            v279 = 0;
        }

        const size_t v280 = (static_cast<size_t>(v279) / static_cast<size_t>(2));
        struct loop_v281_Type
        {
        };

        [[maybe_unused]] loop_v281_Type loop_v281;
        for (std::size_t v282 = 0; v282 < v280; ++v282)
        {
            const size_t v283 = (static_cast<size_t>(v282) + static_cast<size_t>(1));
            const size_t v284 = (static_cast<size_t>(v280) - static_cast<size_t>(v283));
            [[maybe_unused]] size_t loop_v285;
            loop_v285 = v284;
            for (std::size_t v286 = 0; v286 < 12; ++v286)
            {
                const size_t v287 = (static_cast<size_t>(loop_v285) * static_cast<size_t>(2));
                const size_t v288 = (static_cast<size_t>(v287) + static_cast<size_t>(1));
                const bool v289 = (v288 < v279);
                bool v350;
                size_t v351;
                if (v289)
                {
                    const size_t v290 = (static_cast<size_t>(v288) + static_cast<size_t>(1));
                    const bool v291 = (v290 < v279);
                    bool v348;
                    size_t v349;
                    if (v291)
                    {
                        const float v294 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                        const float v298 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v290]);
                        const bool v300 = (v298 < v294);
                        bool v301;
                        if (v300)
                        {
                            v301 = true;
                        }
                        else
                        {
                            v301 = false;
                        }

                        const bool v302 = (v301 == true);
                        size_t v303;
                        if (v302)
                        {
                            v303 = v290;
                        }
                        else
                        {
                            v303 = v288;
                        }

                        const float v306 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                        const float v310 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                        const bool v312 = (v310 < v306);
                        bool v313;
                        if (v312)
                        {
                            v313 = true;
                        }
                        else
                        {
                            v313 = false;
                        }

                        const bool v314 = (v313 == true);
                        bool v324;
                        size_t v325;
                        if (v314)
                        {
                            const float v316 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v317 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v318 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v320 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const float v321 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const float v322 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const size_t v323 = loop_v285;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v320;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v321;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v322;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v316;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v317;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v318;
                            v324 = false;
                            v325 = v303;
                        }
                        else
                        {
                            v324 = true;
                            v325 = loop_v285;
                        }

                        v348 = v324;
                        v349 = v325;
                    }
                    else
                    {
                        const float v328 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                        const float v332 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                        const bool v334 = (v332 < v328);
                        bool v335;
                        if (v334)
                        {
                            v335 = true;
                        }
                        else
                        {
                            v335 = false;
                        }

                        const bool v336 = (v335 == true);
                        bool v346;
                        size_t v347;
                        if (v336)
                        {
                            const float v338 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v339 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v340 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v342 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const float v343 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const float v344 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const size_t v345 = loop_v285;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v342;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v343;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v344;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v338;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v339;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v340;
                            v346 = false;
                            v347 = v288;
                        }
                        else
                        {
                            v346 = true;
                            v347 = loop_v285;
                        }

                        v348 = v346;
                        v349 = v347;
                    }

                    v350 = v348;
                    v351 = v349;
                }
                else
                {
                    v350 = true;
                    v351 = loop_v285;
                }

                loop_v285 = v351;
                if (v350)
                {
                    break;
                }
            }

        }

        struct loop_v352_Type
        {
        };

        [[maybe_unused]] loop_v352_Type loop_v352;
        for (std::size_t v353 = 0; v353 < v279; ++v353)
        {
            const size_t v354 = (static_cast<size_t>(v353) + static_cast<size_t>(1));
            const size_t v355 = (static_cast<size_t>(v279) - static_cast<size_t>(v354));
            const bool v356 = (0 < v355);
            if (v356)
            {
                const float v358 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v359 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v360 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v362 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                const float v363 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                const float v364 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                const size_t v365 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v365]) = v362;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v365]) = v363;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v365]) = v364;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v358;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v359;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v360;
                [[maybe_unused]] size_t loop_v366;
                loop_v366 = 0;
                for (std::size_t v367 = 0; v367 < 12; ++v367)
                {
                    const size_t v368 = (static_cast<size_t>(loop_v366) * static_cast<size_t>(2));
                    const size_t v369 = (static_cast<size_t>(v368) + static_cast<size_t>(1));
                    const bool v370 = (v369 < v355);
                    bool v431;
                    size_t v432;
                    if (v370)
                    {
                        const size_t v371 = (static_cast<size_t>(v369) + static_cast<size_t>(1));
                        const bool v372 = (v371 < v355);
                        bool v429;
                        size_t v430;
                        if (v372)
                        {
                            const float v375 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                            const float v379 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v371]);
                            const bool v381 = (v379 < v375);
                            bool v382;
                            if (v381)
                            {
                                v382 = true;
                            }
                            else
                            {
                                v382 = false;
                            }

                            const bool v383 = (v382 == true);
                            size_t v384;
                            if (v383)
                            {
                                v384 = v371;
                            }
                            else
                            {
                                v384 = v369;
                            }

                            const float v387 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                            const float v391 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                            const bool v393 = (v391 < v387);
                            bool v394;
                            if (v393)
                            {
                                v394 = true;
                            }
                            else
                            {
                                v394 = false;
                            }

                            const bool v395 = (v394 == true);
                            bool v405;
                            size_t v406;
                            if (v395)
                            {
                                const float v397 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v398 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v399 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v401 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                                const float v402 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                                const float v403 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                                const size_t v404 = loop_v366;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v404]) = v401;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v404]) = v402;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v404]) = v403;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]) = v397;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]) = v398;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]) = v399;
                                v405 = false;
                                v406 = v384;
                            }
                            else
                            {
                                v405 = true;
                                v406 = loop_v366;
                            }

                            v429 = v405;
                            v430 = v406;
                        }
                        else
                        {
                            const float v409 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                            const float v413 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                            const bool v415 = (v413 < v409);
                            bool v416;
                            if (v415)
                            {
                                v416 = true;
                            }
                            else
                            {
                                v416 = false;
                            }

                            const bool v417 = (v416 == true);
                            bool v427;
                            size_t v428;
                            if (v417)
                            {
                                const float v419 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v420 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v421 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v423 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                                const float v424 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                                const float v425 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                                const size_t v426 = loop_v366;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v426]) = v423;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v426]) = v424;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v426]) = v425;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]) = v419;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]) = v420;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]) = v421;
                                v427 = false;
                                v428 = v369;
                            }
                            else
                            {
                                v427 = true;
                                v428 = loop_v366;
                            }

                            v429 = v427;
                            v430 = v428;
                        }

                        v431 = v429;
                        v432 = v430;
                    }
                    else
                    {
                        v431 = true;
                        v432 = loop_v366;
                    }

                    loop_v366 = v432;
                    if (v431)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v433 = (static_cast<size_t>(v276) / static_cast<size_t>(2));
        struct loop_v434_Type
        {
        };

        [[maybe_unused]] loop_v434_Type loop_v434;
        for (std::size_t v435 = 0; v435 < v433; ++v435)
        {
            const size_t v436 = (static_cast<size_t>(v435) + static_cast<size_t>(1));
            const size_t v437 = (static_cast<size_t>(v433) - static_cast<size_t>(v436));
            [[maybe_unused]] size_t loop_v438;
            loop_v438 = v437;
            for (std::size_t v439 = 0; v439 < 12; ++v439)
            {
                const size_t v440 = (static_cast<size_t>(loop_v438) * static_cast<size_t>(2));
                const size_t v441 = (static_cast<size_t>(v440) + static_cast<size_t>(1));
                const bool v442 = (v441 < v276);
                bool v503;
                size_t v504;
                if (v442)
                {
                    const size_t v443 = (static_cast<size_t>(v441) + static_cast<size_t>(1));
                    const bool v444 = (v443 < v276);
                    bool v501;
                    size_t v502;
                    if (v444)
                    {
                        const float v446 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]);
                        const float v450 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v443]);
                        const bool v453 = (v446 < v450);
                        bool v454;
                        if (v453)
                        {
                            v454 = true;
                        }
                        else
                        {
                            v454 = false;
                        }

                        const bool v455 = (v454 == true);
                        size_t v456;
                        if (v455)
                        {
                            v456 = v443;
                        }
                        else
                        {
                            v456 = v441;
                        }

                        const float v458 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                        const float v462 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]);
                        const bool v465 = (v458 < v462);
                        bool v466;
                        if (v465)
                        {
                            v466 = true;
                        }
                        else
                        {
                            v466 = false;
                        }

                        const bool v467 = (v466 == true);
                        bool v477;
                        size_t v478;
                        if (v467)
                        {
                            const float v469 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                            const float v470 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                            const float v471 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                            const float v473 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]);
                            const float v474 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]);
                            const float v475 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]);
                            const size_t v476 = loop_v438;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v476]) = v473;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v476]) = v474;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v476]) = v475;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]) = v469;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]) = v470;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v456]) = v471;
                            v477 = false;
                            v478 = v456;
                        }
                        else
                        {
                            v477 = true;
                            v478 = loop_v438;
                        }

                        v501 = v477;
                        v502 = v478;
                    }
                    else
                    {
                        const float v480 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                        const float v484 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]);
                        const bool v487 = (v480 < v484);
                        bool v488;
                        if (v487)
                        {
                            v488 = true;
                        }
                        else
                        {
                            v488 = false;
                        }

                        const bool v489 = (v488 == true);
                        bool v499;
                        size_t v500;
                        if (v489)
                        {
                            const float v491 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                            const float v492 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                            const float v493 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v438]);
                            const float v495 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]);
                            const float v496 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]);
                            const float v497 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]);
                            const size_t v498 = loop_v438;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]) = v495;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]) = v496;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v498]) = v497;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]) = v491;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]) = v492;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v441]) = v493;
                            v499 = false;
                            v500 = v441;
                        }
                        else
                        {
                            v499 = true;
                            v500 = loop_v438;
                        }

                        v501 = v499;
                        v502 = v500;
                    }

                    v503 = v501;
                    v504 = v502;
                }
                else
                {
                    v503 = true;
                    v504 = loop_v438;
                }

                loop_v438 = v504;
                if (v503)
                {
                    break;
                }
            }

        }

        struct loop_v505_Type
        {
        };

        [[maybe_unused]] loop_v505_Type loop_v505;
        for (std::size_t v506 = 0; v506 < v276; ++v506)
        {
            const size_t v507 = (static_cast<size_t>(v506) + static_cast<size_t>(1));
            const size_t v508 = (static_cast<size_t>(v276) - static_cast<size_t>(v507));
            const bool v509 = (0 < v508);
            if (v509)
            {
                const float v511 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v512 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v513 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v515 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                const float v516 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                const float v517 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]);
                const size_t v518 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v518]) = v515;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v518]) = v516;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v518]) = v517;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v511;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v512;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v508]) = v513;
                [[maybe_unused]] size_t loop_v519;
                loop_v519 = 0;
                for (std::size_t v520 = 0; v520 < 12; ++v520)
                {
                    const size_t v521 = (static_cast<size_t>(loop_v519) * static_cast<size_t>(2));
                    const size_t v522 = (static_cast<size_t>(v521) + static_cast<size_t>(1));
                    const bool v523 = (v522 < v508);
                    bool v584;
                    size_t v585;
                    if (v523)
                    {
                        const size_t v524 = (static_cast<size_t>(v522) + static_cast<size_t>(1));
                        const bool v525 = (v524 < v508);
                        bool v582;
                        size_t v583;
                        if (v525)
                        {
                            const float v527 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]);
                            const float v531 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v524]);
                            const bool v534 = (v527 < v531);
                            bool v535;
                            if (v534)
                            {
                                v535 = true;
                            }
                            else
                            {
                                v535 = false;
                            }

                            const bool v536 = (v535 == true);
                            size_t v537;
                            if (v536)
                            {
                                v537 = v524;
                            }
                            else
                            {
                                v537 = v522;
                            }

                            const float v539 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                            const float v543 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]);
                            const bool v546 = (v539 < v543);
                            bool v547;
                            if (v546)
                            {
                                v547 = true;
                            }
                            else
                            {
                                v547 = false;
                            }

                            const bool v548 = (v547 == true);
                            bool v558;
                            size_t v559;
                            if (v548)
                            {
                                const float v550 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                                const float v551 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                                const float v552 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                                const float v554 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]);
                                const float v555 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]);
                                const float v556 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]);
                                const size_t v557 = loop_v519;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v557]) = v554;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v557]) = v555;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v557]) = v556;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]) = v550;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]) = v551;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v537]) = v552;
                                v558 = false;
                                v559 = v537;
                            }
                            else
                            {
                                v558 = true;
                                v559 = loop_v519;
                            }

                            v582 = v558;
                            v583 = v559;
                        }
                        else
                        {
                            const float v561 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                            const float v565 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]);
                            const bool v568 = (v561 < v565);
                            bool v569;
                            if (v568)
                            {
                                v569 = true;
                            }
                            else
                            {
                                v569 = false;
                            }

                            const bool v570 = (v569 == true);
                            bool v580;
                            size_t v581;
                            if (v570)
                            {
                                const float v572 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                                const float v573 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                                const float v574 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v519]);
                                const float v576 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]);
                                const float v577 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]);
                                const float v578 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]);
                                const size_t v579 = loop_v519;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v579]) = v576;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v579]) = v577;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v579]) = v578;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]) = v572;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]) = v573;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v522]) = v574;
                                v580 = false;
                                v581 = v522;
                            }
                            else
                            {
                                v580 = true;
                                v581 = loop_v519;
                            }

                            v582 = v580;
                            v583 = v581;
                        }

                        v584 = v582;
                        v585 = v583;
                    }
                    else
                    {
                        v584 = true;
                        v585 = loop_v519;
                    }

                    loop_v519 = v585;
                    if (v584)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v586 = (static_cast<size_t>(v277) / static_cast<size_t>(2));
        struct loop_v587_Type
        {
        };

        [[maybe_unused]] loop_v587_Type loop_v587;
        for (std::size_t v588 = 0; v588 < v586; ++v588)
        {
            const size_t v589 = (static_cast<size_t>(v588) + static_cast<size_t>(1));
            const size_t v590 = (static_cast<size_t>(v586) - static_cast<size_t>(v589));
            [[maybe_unused]] size_t loop_v591;
            loop_v591 = v590;
            for (std::size_t v592 = 0; v592 < 12; ++v592)
            {
                const size_t v593 = (static_cast<size_t>(loop_v591) * static_cast<size_t>(2));
                const size_t v594 = (static_cast<size_t>(v593) + static_cast<size_t>(1));
                const bool v595 = (v594 < v277);
                bool v716;
                size_t v717;
                if (v595)
                {
                    const size_t v596 = (static_cast<size_t>(v594) + static_cast<size_t>(1));
                    const bool v597 = (v596 < v277);
                    bool v714;
                    size_t v715;
                    if (v597)
                    {
                        const float v600 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                        const float v610 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v596]);
                        const bool v618 = (v600 < v610);
                        bool v619;
                        if (v618)
                        {
                            v619 = true;
                        }
                        else
                        {
                            v619 = false;
                        }

                        const bool v620 = (v619 == true);
                        size_t v621;
                        if (v620)
                        {
                            v621 = v596;
                        }
                        else
                        {
                            v621 = v594;
                        }

                        const float v624 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                        const float v634 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                        const bool v642 = (v624 < v634);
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
                        bool v666;
                        size_t v667;
                        if (v644)
                        {
                            const float v646 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v647 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v648 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v649 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v650 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                            const size_t v651 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                            const float v652 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v653 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const size_t v654 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v656 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const float v657 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const float v658 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const float v659 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const float v660 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]));
                            const size_t v661 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]));
                            const float v662 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const float v663 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const size_t v664 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]);
                            const size_t v665 = loop_v591;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v656;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v657;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v658;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v659;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665])) = v660;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665])) = v661;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v662;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v663;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v665]) = v664;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v646;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v647;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v648;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v649;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621])) = v650;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621])) = v651;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v652;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v653;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v621]) = v654;
                            v666 = false;
                            v667 = v621;
                        }
                        else
                        {
                            v666 = true;
                            v667 = loop_v591;
                        }

                        v714 = v666;
                        v715 = v667;
                    }
                    else
                    {
                        const float v670 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                        const float v680 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                        const bool v688 = (v670 < v680);
                        bool v689;
                        if (v688)
                        {
                            v689 = true;
                        }
                        else
                        {
                            v689 = false;
                        }

                        const bool v690 = (v689 == true);
                        bool v712;
                        size_t v713;
                        if (v690)
                        {
                            const float v692 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v693 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v694 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v695 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v696 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                            const size_t v697 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                            const float v698 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v699 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const size_t v700 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v702 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const float v703 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const float v704 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const float v705 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const float v706 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]));
                            const size_t v707 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]));
                            const float v708 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const float v709 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const size_t v710 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const size_t v711 = loop_v591;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v702;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v703;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v704;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v705;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711])) = v706;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711])) = v707;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v708;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v709;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v711]) = v710;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v692;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v693;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v694;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v695;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594])) = v696;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594])) = v697;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v698;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v699;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v594]) = v700;
                            v712 = false;
                            v713 = v594;
                        }
                        else
                        {
                            v712 = true;
                            v713 = loop_v591;
                        }

                        v714 = v712;
                        v715 = v713;
                    }

                    v716 = v714;
                    v717 = v715;
                }
                else
                {
                    v716 = true;
                    v717 = loop_v591;
                }

                loop_v591 = v717;
                if (v716)
                {
                    break;
                }
            }

        }

        struct loop_v718_Type
        {
        };

        [[maybe_unused]] loop_v718_Type loop_v718;
        for (std::size_t v719 = 0; v719 < v277; ++v719)
        {
            const size_t v720 = (static_cast<size_t>(v719) + static_cast<size_t>(1));
            const size_t v721 = (static_cast<size_t>(v277) - static_cast<size_t>(v720));
            const bool v722 = (0 < v721);
            if (v722)
            {
                const float v724 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v725 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v726 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v727 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v728 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v729 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v730 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v731 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v732 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v734 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const float v735 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const float v736 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const float v737 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const float v738 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]));
                const size_t v739 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]));
                const float v740 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const float v741 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const size_t v742 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]);
                const size_t v743 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v734;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v735;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v736;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v737;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743])) = v738;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743])) = v739;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v740;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v741;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v743]) = v742;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v724;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v725;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v726;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v727;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721])) = v728;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721])) = v729;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v730;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v731;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v721]) = v732;
                [[maybe_unused]] size_t loop_v744;
                loop_v744 = 0;
                for (std::size_t v745 = 0; v745 < 12; ++v745)
                {
                    const size_t v746 = (static_cast<size_t>(loop_v744) * static_cast<size_t>(2));
                    const size_t v747 = (static_cast<size_t>(v746) + static_cast<size_t>(1));
                    const bool v748 = (v747 < v721);
                    bool v869;
                    size_t v870;
                    if (v748)
                    {
                        const size_t v749 = (static_cast<size_t>(v747) + static_cast<size_t>(1));
                        const bool v750 = (v749 < v721);
                        bool v867;
                        size_t v868;
                        if (v750)
                        {
                            const float v753 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                            const float v763 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v749]);
                            const bool v771 = (v753 < v763);
                            bool v772;
                            if (v771)
                            {
                                v772 = true;
                            }
                            else
                            {
                                v772 = false;
                            }

                            const bool v773 = (v772 == true);
                            size_t v774;
                            if (v773)
                            {
                                v774 = v749;
                            }
                            else
                            {
                                v774 = v747;
                            }

                            const float v777 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                            const float v787 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                            const bool v795 = (v777 < v787);
                            bool v796;
                            if (v795)
                            {
                                v796 = true;
                            }
                            else
                            {
                                v796 = false;
                            }

                            const bool v797 = (v796 == true);
                            bool v819;
                            size_t v820;
                            if (v797)
                            {
                                const float v799 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v800 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v801 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v802 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v803 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]));
                                const size_t v804 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]));
                                const float v805 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v806 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const size_t v807 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v809 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const float v810 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const float v811 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const float v812 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const float v813 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]));
                                const size_t v814 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]));
                                const float v815 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const float v816 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const size_t v817 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]);
                                const size_t v818 = loop_v744;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v809;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v810;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v811;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v812;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818])) = v813;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818])) = v814;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v815;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v816;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v818]) = v817;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v799;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v800;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v801;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v802;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774])) = v803;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774])) = v804;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v805;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v806;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v774]) = v807;
                                v819 = false;
                                v820 = v774;
                            }
                            else
                            {
                                v819 = true;
                                v820 = loop_v744;
                            }

                            v867 = v819;
                            v868 = v820;
                        }
                        else
                        {
                            const float v823 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                            const float v833 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                            const bool v841 = (v823 < v833);
                            bool v842;
                            if (v841)
                            {
                                v842 = true;
                            }
                            else
                            {
                                v842 = false;
                            }

                            const bool v843 = (v842 == true);
                            bool v865;
                            size_t v866;
                            if (v843)
                            {
                                const float v845 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v846 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v847 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v848 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v849 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]));
                                const size_t v850 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]));
                                const float v851 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v852 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const size_t v853 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v744]);
                                const float v855 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const float v856 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const float v857 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const float v858 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const float v859 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]));
                                const size_t v860 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]));
                                const float v861 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const float v862 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const size_t v863 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]);
                                const size_t v864 = loop_v744;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v855;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v856;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v857;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v858;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864])) = v859;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864])) = v860;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v861;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v862;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v864]) = v863;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v845;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v846;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v847;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v848;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747])) = v849;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747])) = v850;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v851;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v852;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v747]) = v853;
                                v865 = false;
                                v866 = v747;
                            }
                            else
                            {
                                v865 = true;
                                v866 = loop_v744;
                            }

                            v867 = v865;
                            v868 = v866;
                        }

                        v869 = v867;
                        v870 = v868;
                    }
                    else
                    {
                        v869 = true;
                        v870 = loop_v744;
                    }

                    loop_v744 = v870;
                    if (v869)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v871_Type
        {
        };

        [[maybe_unused]] loop_v871_Type loop_v871;
        for (std::size_t v872 = 0; v872 < v277; ++v872)
        {
            const float v874 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v872]);
            const float v880 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v872]);
            const float v882 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v872]) = v874;
            std::get<1>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v872]) = v880;
            std::get<2>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v872]) = v882;
        }

        struct loop_v883_Type
        {
        };

        [[maybe_unused]] loop_v883_Type loop_v883;
        for (std::size_t v884 = 0; v884 < v276; ++v884)
        {
            const float v885 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v884]);
            const float v886 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v884]);
            const double v888 = static_cast<double>(v885);
            const double v889 = std::log2(v888);
            const float v890 = static_cast<float>(v889);
            std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v884]) = v890;
            std::get<1>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v884]) = v886;
            const bool v891 = false;
            state.m_vocoder.m_tracker.m_model.m_claimed[v884] = v891;
        }

        SpectralMatcher32::Input v892;
        v892.m_atoms = v277;
        v892.m_peaks = v276;
        SpectralMatcher32::Process(state.m_vocoder.m_tracker.m_model.m_matcher, v892);
        struct loop_v893_Type
        {
        };

        [[maybe_unused]] loop_v893_Type loop_v893;
        for (std::size_t v894 = 0; v894 < v277; ++v894)
        {
            const float v895 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]);
            const float v896 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]);
            const float v898 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]);
            const float v899 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]));
            const size_t v900 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]));
            const float v901 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]);
            const float v902 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]);
            const size_t v903 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]);
            const size_t v904 = state.m_vocoder.m_tracker.m_model.m_matcher.m_assignment[v894];
            const bool v905 = (v904 < v276);
            if (v905)
            {
                const float v906 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v904]);
                const float v907 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v904]);
                const float v908 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v904]);
                const float v909 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v904]);
                const bool v910 = true;
                state.m_vocoder.m_tracker.m_model.m_claimed[v904] = v910;
                const bool v911 = (v902 <= v907);
                float v912;
                float v913;
                float v914;
                float v915;
                size_t v916;
                if (v911)
                {
                    v912 = v906;
                    v913 = v909;
                    v914 = v908;
                    v915 = 0.0f;
                    v916 = 0;
                }
                else
                {
                    v912 = v895;
                    v913 = v896;
                    v914 = v898;
                    v915 = v899;
                    v916 = v900;
                }

                const float v917 = (v912 - v901);
                const float v918 = (1.0f * v917);
                const float v919 = (v901 + v918);
                const bool v920 = (v902 < v907);
                float v921;
                if (v920)
                {
                    v921 = v13;
                }
                else
                {
                    v921 = v27;
                }

                const float v922 = (v907 - v902);
                const float v923 = (v921 * v922);
                const float v924 = (v902 + v923);
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v912;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v913;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v907;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v914;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894])) = v915;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894])) = v916;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v919;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v924;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v903;
            }
            else
            {
                const float v925 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v894]);
                const float v926 = (v896 + v925);
                struct loop_v927_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v927_Type loop_v927;
                loop_v927.m_fst = false;
                loop_v927.m_snd = 0;
                for (std::size_t v928 = 0; v928 < v276; ++v928)
                {
                    const bool v929 = (loop_v927.m_snd < 256);
                    bool v959;
                    bool v960;
                    size_t v961;
                    if (v929)
                    {
                        const float v930 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v927.m_snd]);
                        const float v931 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v927.m_snd]);
                        const bool v932 = (v926 < v930);
                        bool v956;
                        bool v957;
                        size_t v958;
                        if (v932)
                        {
                            v956 = true;
                            v957 = false;
                            v958 = loop_v927.m_snd;
                        }
                        else
                        {
                            const float v933 = (v930 - v896);
                            const bool v934 = (v933 < 0.0f);
                            float v936;
                            if (v934)
                            {
                                const float v935 = (-v933);
                                v936 = v935;
                            }
                            else
                            {
                                v936 = v933;
                            }

                            const bool v937 = (v925 < v936);
                            bool v938;
                            if (v937)
                            {
                                v938 = true;
                            }
                            else
                            {
                                v938 = false;
                            }

                            bool v942;
                            if (v938)
                            {
                                v942 = true;
                            }
                            else
                            {
                                const float v939 = (v931 / v902);
                                const bool v940 = (v939 < 0x83126fp-33f);
                                bool v941;
                                if (v940)
                                {
                                    v941 = true;
                                }
                                else
                                {
                                    v941 = false;
                                }

                                v942 = v941;
                            }

                            const bool v943 = (v942 == true);
                            float v950;
                            if (v943)
                            {
                                const float v944 = (-1.0f);
                                v950 = v944;
                            }
                            else
                            {
                                const bool v945 = (v925 <= 0.0f);
                                float v949;
                                if (v945)
                                {
                                    v949 = v931;
                                }
                                else
                                {
                                    const float v946 = (v936 / v925);
                                    const float v947 = (1.0f - v946);
                                    const float v948 = (v931 * v947);
                                    v949 = v948;
                                }

                                v950 = v949;
                            }

                            const bool v951 = (v902 < v950);
                            bool v953;
                            bool v954;
                            size_t v955;
                            if (v951)
                            {
                                v953 = true;
                                v954 = true;
                                v955 = loop_v927.m_snd;
                            }
                            else
                            {
                                const size_t v952 = (static_cast<size_t>(loop_v927.m_snd) + static_cast<size_t>(1));
                                v953 = false;
                                v954 = false;
                                v955 = v952;
                            }

                            v956 = v953;
                            v957 = v954;
                            v958 = v955;
                        }

                        v959 = v956;
                        v960 = v957;
                        v961 = v958;
                    }
                    else
                    {
                        v959 = true;
                        v960 = false;
                        v961 = loop_v927.m_snd;
                    }

                    loop_v927.m_fst = v960;
                    loop_v927.m_snd = v961;
                    if (v959)
                    {
                        break;
                    }
                }

                const bool v962 = (loop_v927.m_fst == true);
                float v969;
                float v970;
                if (v962)
                {
                    v969 = v901;
                    v970 = 0.0f;
                }
                else
                {
                    const float v963 = (v895 - v901);
                    const float v964 = (1.0f * v963);
                    const float v965 = (v901 + v964);
                    const float v966 = (0.0f - v902);
                    const float v967 = (v27 * v966);
                    const float v968 = (v902 + v967);
                    v969 = v965;
                    v970 = v968;
                }

                const float v971 = 0.0f;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v895;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v896;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v971;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v898;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894])) = v899;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894])) = v900;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v969;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v970;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v903;
            }

        }

        [[maybe_unused]] size_t loop_v972;
        loop_v972 = v277;
        for (std::size_t v973 = 0; v973 < v276; ++v973)
        {
            const float v974 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v973]);
            const float v975 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v973]);
            const float v976 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v973]);
            const bool v977 = state.m_vocoder.m_tracker.m_model.m_claimed[v973];
            const bool v978 = !v977;
            bool v981;
            if (v978)
            {
                const bool v979 = (0xa7c5acp-40f <= v975);
                bool v980;
                if (v979)
                {
                    v980 = true;
                }
                else
                {
                    v980 = false;
                }

                v981 = v980;
            }
            else
            {
                v981 = false;
            }

            const bool v982 = (v981 == true);
            size_t v999;
            if (v982)
            {
                const bool v983 = (loop_v972 < 512);
                size_t v998;
                if (v983)
                {
                    const float v984 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v973]);
                    const float v985 = (v975 - 0.0f);
                    const float v986 = (v13 * v985);
                    const float v987 = (0.0f + v986);
                    const bool v988 = (0xa7c5acp-40f <= v987);
                    float v992;
                    if (v988)
                    {
                        const float v989 = (v975 - 0.0f);
                        const float v990 = (v13 * v989);
                        const float v991 = (0.0f + v990);
                        v992 = v991;
                    }
                    else
                    {
                        v992 = 0xa7c5acp-40f;
                    }

                    const size_t v993 = loop_v972;
                    const float v994 = 0.0f;
                    const size_t v995 = 0;
                    const size_t v996 = 256;
                    std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v974;
                    std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v984;
                    std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v975;
                    std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v976;
                    std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993])) = v994;
                    std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993])) = v995;
                    std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v974;
                    std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v992;
                    std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v993]) = v996;
                    const size_t v997 = (static_cast<size_t>(loop_v972) + static_cast<size_t>(1));
                    v998 = v997;
                }
                else
                {
                    v998 = loop_v972;
                }

                v999 = v998;
            }
            else
            {
                v999 = loop_v972;
            }

            loop_v972 = v999;
        }

        const size_t v1000 = (static_cast<size_t>(loop_v972) / static_cast<size_t>(2));
        struct loop_v1001_Type
        {
        };

        [[maybe_unused]] loop_v1001_Type loop_v1001;
        for (std::size_t v1002 = 0; v1002 < v1000; ++v1002)
        {
            const size_t v1003 = (static_cast<size_t>(v1002) + static_cast<size_t>(1));
            const size_t v1004 = (static_cast<size_t>(v1000) - static_cast<size_t>(v1003));
            [[maybe_unused]] size_t loop_v1005;
            loop_v1005 = v1004;
            for (std::size_t v1006 = 0; v1006 < 12; ++v1006)
            {
                const size_t v1007 = (static_cast<size_t>(loop_v1005) * static_cast<size_t>(2));
                const size_t v1008 = (static_cast<size_t>(v1007) + static_cast<size_t>(1));
                const bool v1009 = (v1008 < loop_v972);
                bool v1154;
                size_t v1155;
                if (v1009)
                {
                    const size_t v1010 = (static_cast<size_t>(v1008) + static_cast<size_t>(1));
                    const bool v1011 = (v1010 < loop_v972);
                    bool v1152;
                    size_t v1153;
                    if (v1011)
                    {
                        const float v1020 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                        const float v1030 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1010]);
                        const double v1032 = static_cast<double>(v1020);
                        const bool v1033 = std::isfinite(v1032);
                        const bool v1034 = (v1033 == true);
                        bool v1041;
                        if (v1034)
                        {
                            const double v1035 = static_cast<double>(v1030);
                            const bool v1036 = std::isfinite(v1035);
                            const bool v1037 = !v1036;
                            bool v1040;
                            if (v1037)
                            {
                                v1040 = true;
                            }
                            else
                            {
                                const bool v1038 = (v1030 < v1020);
                                bool v1039;
                                if (v1038)
                                {
                                    v1039 = true;
                                }
                                else
                                {
                                    v1039 = false;
                                }

                                v1040 = v1039;
                            }

                            v1041 = v1040;
                        }
                        else
                        {
                            v1041 = false;
                        }

                        const bool v1042 = (v1041 == true);
                        size_t v1043;
                        if (v1042)
                        {
                            v1043 = v1010;
                        }
                        else
                        {
                            v1043 = v1008;
                        }

                        const float v1052 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                        const float v1062 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                        const double v1064 = static_cast<double>(v1052);
                        const bool v1065 = std::isfinite(v1064);
                        const bool v1066 = (v1065 == true);
                        bool v1073;
                        if (v1066)
                        {
                            const double v1067 = static_cast<double>(v1062);
                            const bool v1068 = std::isfinite(v1067);
                            const bool v1069 = !v1068;
                            bool v1072;
                            if (v1069)
                            {
                                v1072 = true;
                            }
                            else
                            {
                                const bool v1070 = (v1062 < v1052);
                                bool v1071;
                                if (v1070)
                                {
                                    v1071 = true;
                                }
                                else
                                {
                                    v1071 = false;
                                }

                                v1072 = v1071;
                            }

                            v1073 = v1072;
                        }
                        else
                        {
                            v1073 = false;
                        }

                        const bool v1074 = (v1073 == true);
                        bool v1096;
                        size_t v1097;
                        if (v1074)
                        {
                            const float v1076 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1077 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1078 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1079 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1080 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]));
                            const size_t v1081 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]));
                            const float v1082 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1083 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const size_t v1084 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1086 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const float v1087 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const float v1088 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const float v1089 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const float v1090 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]));
                            const size_t v1091 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]));
                            const float v1092 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const float v1093 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const size_t v1094 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]);
                            const size_t v1095 = loop_v1005;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1086;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1087;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1088;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1089;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095])) = v1090;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095])) = v1091;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1092;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1093;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1095]) = v1094;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1076;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1077;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1078;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1079;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043])) = v1080;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043])) = v1081;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1082;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1083;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1043]) = v1084;
                            v1096 = false;
                            v1097 = v1043;
                        }
                        else
                        {
                            v1096 = true;
                            v1097 = loop_v1005;
                        }

                        v1152 = v1096;
                        v1153 = v1097;
                    }
                    else
                    {
                        const float v1106 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                        const float v1116 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                        const double v1118 = static_cast<double>(v1106);
                        const bool v1119 = std::isfinite(v1118);
                        const bool v1120 = (v1119 == true);
                        bool v1127;
                        if (v1120)
                        {
                            const double v1121 = static_cast<double>(v1116);
                            const bool v1122 = std::isfinite(v1121);
                            const bool v1123 = !v1122;
                            bool v1126;
                            if (v1123)
                            {
                                v1126 = true;
                            }
                            else
                            {
                                const bool v1124 = (v1116 < v1106);
                                bool v1125;
                                if (v1124)
                                {
                                    v1125 = true;
                                }
                                else
                                {
                                    v1125 = false;
                                }

                                v1126 = v1125;
                            }

                            v1127 = v1126;
                        }
                        else
                        {
                            v1127 = false;
                        }

                        const bool v1128 = (v1127 == true);
                        bool v1150;
                        size_t v1151;
                        if (v1128)
                        {
                            const float v1130 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1131 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1132 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1133 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1134 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]));
                            const size_t v1135 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]));
                            const float v1136 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1137 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const size_t v1138 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1005]);
                            const float v1140 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const float v1141 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const float v1142 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const float v1143 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const float v1144 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]));
                            const size_t v1145 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]));
                            const float v1146 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const float v1147 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const size_t v1148 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]);
                            const size_t v1149 = loop_v1005;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1140;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1141;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1142;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1143;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149])) = v1144;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149])) = v1145;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1146;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1147;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1149]) = v1148;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1130;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1131;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1132;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1133;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008])) = v1134;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008])) = v1135;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1136;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1137;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1008]) = v1138;
                            v1150 = false;
                            v1151 = v1008;
                        }
                        else
                        {
                            v1150 = true;
                            v1151 = loop_v1005;
                        }

                        v1152 = v1150;
                        v1153 = v1151;
                    }

                    v1154 = v1152;
                    v1155 = v1153;
                }
                else
                {
                    v1154 = true;
                    v1155 = loop_v1005;
                }

                loop_v1005 = v1155;
                if (v1154)
                {
                    break;
                }
            }

        }

        const size_t v1156 = loop_v972;
        struct loop_v1157_Type
        {
        };

        [[maybe_unused]] loop_v1157_Type loop_v1157;
        for (std::size_t v1158 = 0; v1158 < v1156; ++v1158)
        {
            const size_t v1159 = (static_cast<size_t>(v1158) + static_cast<size_t>(1));
            const size_t v1160 = (static_cast<size_t>(loop_v972) - static_cast<size_t>(v1159));
            const bool v1161 = (0 < v1160);
            if (v1161)
            {
                const float v1163 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1164 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1165 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1166 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1167 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v1168 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v1169 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1170 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v1171 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1173 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const float v1174 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const float v1175 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const float v1176 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const float v1177 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]));
                const size_t v1178 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]));
                const float v1179 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const float v1180 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const size_t v1181 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]);
                const size_t v1182 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1173;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1174;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1175;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1176;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182])) = v1177;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182])) = v1178;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1179;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1180;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1182]) = v1181;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1163;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1164;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1165;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1166;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160])) = v1167;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160])) = v1168;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1169;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1170;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1160]) = v1171;
                [[maybe_unused]] size_t loop_v1183;
                loop_v1183 = 0;
                for (std::size_t v1184 = 0; v1184 < 12; ++v1184)
                {
                    const size_t v1185 = (static_cast<size_t>(loop_v1183) * static_cast<size_t>(2));
                    const size_t v1186 = (static_cast<size_t>(v1185) + static_cast<size_t>(1));
                    const bool v1187 = (v1186 < v1160);
                    bool v1332;
                    size_t v1333;
                    if (v1187)
                    {
                        const size_t v1188 = (static_cast<size_t>(v1186) + static_cast<size_t>(1));
                        const bool v1189 = (v1188 < v1160);
                        bool v1330;
                        size_t v1331;
                        if (v1189)
                        {
                            const float v1198 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                            const float v1208 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1188]);
                            const double v1210 = static_cast<double>(v1198);
                            const bool v1211 = std::isfinite(v1210);
                            const bool v1212 = (v1211 == true);
                            bool v1219;
                            if (v1212)
                            {
                                const double v1213 = static_cast<double>(v1208);
                                const bool v1214 = std::isfinite(v1213);
                                const bool v1215 = !v1214;
                                bool v1218;
                                if (v1215)
                                {
                                    v1218 = true;
                                }
                                else
                                {
                                    const bool v1216 = (v1208 < v1198);
                                    bool v1217;
                                    if (v1216)
                                    {
                                        v1217 = true;
                                    }
                                    else
                                    {
                                        v1217 = false;
                                    }

                                    v1218 = v1217;
                                }

                                v1219 = v1218;
                            }
                            else
                            {
                                v1219 = false;
                            }

                            const bool v1220 = (v1219 == true);
                            size_t v1221;
                            if (v1220)
                            {
                                v1221 = v1188;
                            }
                            else
                            {
                                v1221 = v1186;
                            }

                            const float v1230 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                            const float v1240 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                            const double v1242 = static_cast<double>(v1230);
                            const bool v1243 = std::isfinite(v1242);
                            const bool v1244 = (v1243 == true);
                            bool v1251;
                            if (v1244)
                            {
                                const double v1245 = static_cast<double>(v1240);
                                const bool v1246 = std::isfinite(v1245);
                                const bool v1247 = !v1246;
                                bool v1250;
                                if (v1247)
                                {
                                    v1250 = true;
                                }
                                else
                                {
                                    const bool v1248 = (v1240 < v1230);
                                    bool v1249;
                                    if (v1248)
                                    {
                                        v1249 = true;
                                    }
                                    else
                                    {
                                        v1249 = false;
                                    }

                                    v1250 = v1249;
                                }

                                v1251 = v1250;
                            }
                            else
                            {
                                v1251 = false;
                            }

                            const bool v1252 = (v1251 == true);
                            bool v1274;
                            size_t v1275;
                            if (v1252)
                            {
                                const float v1254 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1255 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1256 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1257 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1258 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]));
                                const size_t v1259 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]));
                                const float v1260 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1261 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const size_t v1262 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1264 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const float v1265 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const float v1266 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const float v1267 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const float v1268 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]));
                                const size_t v1269 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]));
                                const float v1270 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const float v1271 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const size_t v1272 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]);
                                const size_t v1273 = loop_v1183;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1264;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1265;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1266;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1267;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273])) = v1268;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273])) = v1269;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1270;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1271;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1273]) = v1272;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1254;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1255;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1256;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1257;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221])) = v1258;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221])) = v1259;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1260;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1261;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1221]) = v1262;
                                v1274 = false;
                                v1275 = v1221;
                            }
                            else
                            {
                                v1274 = true;
                                v1275 = loop_v1183;
                            }

                            v1330 = v1274;
                            v1331 = v1275;
                        }
                        else
                        {
                            const float v1284 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                            const float v1294 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                            const double v1296 = static_cast<double>(v1284);
                            const bool v1297 = std::isfinite(v1296);
                            const bool v1298 = (v1297 == true);
                            bool v1305;
                            if (v1298)
                            {
                                const double v1299 = static_cast<double>(v1294);
                                const bool v1300 = std::isfinite(v1299);
                                const bool v1301 = !v1300;
                                bool v1304;
                                if (v1301)
                                {
                                    v1304 = true;
                                }
                                else
                                {
                                    const bool v1302 = (v1294 < v1284);
                                    bool v1303;
                                    if (v1302)
                                    {
                                        v1303 = true;
                                    }
                                    else
                                    {
                                        v1303 = false;
                                    }

                                    v1304 = v1303;
                                }

                                v1305 = v1304;
                            }
                            else
                            {
                                v1305 = false;
                            }

                            const bool v1306 = (v1305 == true);
                            bool v1328;
                            size_t v1329;
                            if (v1306)
                            {
                                const float v1308 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1309 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1310 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1311 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1312 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]));
                                const size_t v1313 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]));
                                const float v1314 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1315 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const size_t v1316 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1183]);
                                const float v1318 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const float v1319 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const float v1320 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const float v1321 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const float v1322 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]));
                                const size_t v1323 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]));
                                const float v1324 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const float v1325 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const size_t v1326 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]);
                                const size_t v1327 = loop_v1183;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1318;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1319;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1320;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1321;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327])) = v1322;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327])) = v1323;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1324;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1325;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1327]) = v1326;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1308;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1309;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1310;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1311;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186])) = v1312;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186])) = v1313;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1314;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1315;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1186]) = v1316;
                                v1328 = false;
                                v1329 = v1186;
                            }
                            else
                            {
                                v1328 = true;
                                v1329 = loop_v1183;
                            }

                            v1330 = v1328;
                            v1331 = v1329;
                        }

                        v1332 = v1330;
                        v1333 = v1331;
                    }
                    else
                    {
                        v1332 = true;
                        v1333 = loop_v1183;
                    }

                    loop_v1183 = v1333;
                    if (v1332)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1334 = (loop_v972 < input.m_tracking.m_budget);
        size_t v1335;
        if (v1334)
        {
            v1335 = loop_v972;
        }
        else
        {
            v1335 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1336;
        loop_v1336 = 0;
        for (std::size_t v1337 = 0; v1337 < v1335; ++v1337)
        {
            const bool v1338 = (loop_v1336 < 256);
            bool v1357;
            size_t v1358;
            if (v1338)
            {
                const float v1346 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1336]);
                const double v1348 = static_cast<double>(v1346);
                const bool v1349 = std::isfinite(v1348);
                bool v1352;
                if (v1349)
                {
                    const bool v1350 = (0xa7c5acp-40f <= v1346);
                    bool v1351;
                    if (v1350)
                    {
                        v1351 = true;
                    }
                    else
                    {
                        v1351 = false;
                    }

                    v1352 = v1351;
                }
                else
                {
                    v1352 = false;
                }

                const bool v1353 = (v1352 == true);
                bool v1355;
                size_t v1356;
                if (v1353)
                {
                    const size_t v1354 = (static_cast<size_t>(loop_v1336) + static_cast<size_t>(1));
                    v1355 = false;
                    v1356 = v1354;
                }
                else
                {
                    v1355 = true;
                    v1356 = loop_v1336;
                }

                v1357 = v1355;
                v1358 = v1356;
            }
            else
            {
                v1357 = true;
                v1358 = loop_v1336;
            }

            loop_v1336 = v1358;
            if (v1357)
            {
                break;
            }
        }

        const size_t v1359 = loop_v1336;
        state.m_vocoder.m_tracker.m_model.m_count = v1359;
        struct loop_v1360_Type
        {
        };

        [[maybe_unused]] loop_v1360_Type loop_v1360;
        for (std::size_t v1361 = 0; v1361 < 256; ++v1361)
        {
            const size_t v1362 = 256;
            state.m_vocoder.m_tracker.m_previousToCurrent[v1361] = v1362;
        }

        const size_t v1363 = state.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v1364_Type
        {
        };

        [[maybe_unused]] loop_v1364_Type loop_v1364;
        for (std::size_t v1365 = 0; v1365 < v1363; ++v1365)
        {
            const size_t v1366 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1365]);
            const bool v1367 = (v1366 < 256);
            if (v1367)
            {
                state.m_vocoder.m_tracker.m_previousToCurrent[v1366] = v1365;
            }
            else
            {
            }

        }

        struct loop_v1368_Type
        {
        };

        [[maybe_unused]] loop_v1368_Type loop_v1368;
        for (std::size_t v1369 = 0; v1369 < 9; ++v1369)
        {
            const size_t v1370 = std::get<1>(state.m_vocoder.m_voices[v1369]);
            const bool v1371 = (v1370 < 256);
            if (v1371)
            {
                const size_t v1372 = state.m_vocoder.m_tracker.m_previousToCurrent[v1370];
                const float v1373 = std::get<0>(input.m_controls[v1369]);
                const float v1374 = std::get<1>(input.m_controls[v1369]);
                const float v1375 = std::get<2>(input.m_controls[v1369]);
                const float v1376 = std::get<3>(input.m_controls[v1369]);
                const float v1377 = std::get<4>(input.m_controls[v1369]);
                const float v1378 = std::get<5>(input.m_controls[v1369]);
                std::get<0>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1373;
                std::get<1>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1374;
                std::get<2>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1375;
                std::get<3>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1376;
                std::get<4>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1377;
                std::get<5>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1378;
                std::get<1>(state.m_vocoder.m_voices[v1369]) = v1372;
            }
            else
            {
                const float v1379 = std::get<0>(input.m_controls[v1369]);
                const float v1380 = std::get<1>(input.m_controls[v1369]);
                const float v1381 = std::get<2>(input.m_controls[v1369]);
                const float v1382 = std::get<3>(input.m_controls[v1369]);
                const float v1383 = std::get<4>(input.m_controls[v1369]);
                const float v1384 = std::get<5>(input.m_controls[v1369]);
                const size_t v1385 = 256;
                std::get<0>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1379;
                std::get<1>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1380;
                std::get<2>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1381;
                std::get<3>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1382;
                std::get<4>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1383;
                std::get<5>(std::get<0>(state.m_vocoder.m_voices[v1369])) = v1384;
                std::get<1>(state.m_vocoder.m_voices[v1369]) = v1385;
            }

        }

    }

};
