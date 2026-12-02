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

            const float v88 = state.m_capture.m_history[v60];
            const float v89 = state.m_hann[v56];
            const float v90 = (v88 * v89);
            state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_input.m_table[v56] = v90;
        }

        state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.FFT();
        const size_t v91 = 0;
        state.m_vocoder.m_tracker.m_model.m_extraction.m_count = v91;
        const size_t v102 = 2048;
        std::array<float, 2048> v103;
        for (std::size_t v104 = 0; v104 < v102; ++v104)
        {
            const float v105 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v104];
            const float v106 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v104];
            const float v107 = (v105 * v106);
            const float v108 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v104];
            const float v109 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v104];
            const float v110 = (v108 * v109);
            const float v111 = (v107 + v110);
            const float v112 = std::sqrt(v111);
            v103[v104] = v112;
        }

        struct loop_v113_Type
        {
        };

        [[maybe_unused]] loop_v113_Type loop_v113;
        for (std::size_t v114 = 0; v114 < 2045; ++v114)
        {
            const size_t v115 = (static_cast<size_t>(2046) - static_cast<size_t>(v114));
            const size_t v116 = (static_cast<size_t>(v115) - static_cast<size_t>(1));
            const size_t v117 = (static_cast<size_t>(v115) + static_cast<size_t>(1));
            const bool v118 = (v103[v116] < v103[v115]);
            bool v119;
            if (v118)
            {
                v119 = true;
            }
            else
            {
                v119 = false;
            }

            bool v122;
            if (v119)
            {
                const bool v120 = (v103[v117] <= v103[v115]);
                bool v121;
                if (v120)
                {
                    v121 = true;
                }
                else
                {
                    v121 = false;
                }

                v122 = v121;
            }
            else
            {
                v122 = false;
            }

            bool v125;
            if (v122)
            {
                const bool v123 = (0xd1b717p-37f <= v103[v115]);
                bool v124;
                if (v123)
                {
                    v124 = true;
                }
                else
                {
                    v124 = false;
                }

                v125 = v124;
            }
            else
            {
                v125 = false;
            }

            const bool v126 = (v125 == true);
            if (v126)
            {
                const float v127 = static_cast<float>(v115);
                const bool v128 = (v103[v116] <= 0xbce508p-90f);
                float v129;
                if (v128)
                {
                    v129 = 0xbce508p-90f;
                }
                else
                {
                    v129 = v103[v116];
                }

                const double v130 = static_cast<double>(v129);
                const double v131 = std::log(v130);
                const float v132 = static_cast<float>(v131);
                const bool v133 = (v103[v115] <= 0xbce508p-90f);
                float v134;
                if (v133)
                {
                    v134 = 0xbce508p-90f;
                }
                else
                {
                    v134 = v103[v115];
                }

                const double v135 = static_cast<double>(v134);
                const double v136 = std::log(v135);
                const float v137 = static_cast<float>(v136);
                const bool v138 = (v103[v117] <= 0xbce508p-90f);
                float v139;
                if (v138)
                {
                    v139 = 0xbce508p-90f;
                }
                else
                {
                    v139 = v103[v117];
                }

                const double v140 = static_cast<double>(v139);
                const double v141 = std::log(v140);
                const float v142 = static_cast<float>(v141);
                const float v143 = (0x800000p-22f * v137);
                const float v144 = (v132 - v143);
                const float v145 = (v144 + v142);
                const bool v146 = (v145 < 0.0f);
                float v148;
                if (v146)
                {
                    const float v147 = (-v145);
                    v148 = v147;
                }
                else
                {
                    v148 = v145;
                }

                const bool v149 = (0xdbe6ffp-57f < v148);
                float v153;
                if (v149)
                {
                    const float v150 = (v132 - v142);
                    const float v151 = (0x800000p-24f * v150);
                    const float v152 = (v151 / v145);
                    v153 = v152;
                }
                else
                {
                    v153 = 0.0f;
                }

                const float v154 = (v127 + v153);
                const float v155 = std::floor(v154);
                const double v156 = static_cast<double>(v155);
                const std::int64_t v157 = CodegenInteger::SaturatingFromFloat(v156);
                struct loop_v158_Type
                {
                    struct
                    {
                        float m_real;
                        float m_imag;
                    } m_fst;

                    float m_snd;
                };

                [[maybe_unused]] loop_v158_Type loop_v158;
                loop_v158.m_fst.m_real = 0.0f;
                loop_v158.m_fst.m_imag = 0.0f;
                loop_v158.m_snd = 0.0f;
                for (std::size_t v159 = 0; v159 < 17; ++v159)
                {
                    const bool v160 = (static_cast<std::int64_t>(-8LL) <= v157);
                    bool v161;
                    if (v160)
                    {
                        v161 = true;
                    }
                    else
                    {
                        v161 = false;
                    }

                    bool v176;
                    size_t v177;
                    if (v161)
                    {
                        const bool v162 = (v157 <= static_cast<std::int64_t>(2055LL));
                        bool v163;
                        if (v162)
                        {
                            v163 = true;
                        }
                        else
                        {
                            v163 = false;
                        }

                        bool v174;
                        size_t v175;
                        if (v163)
                        {
                            const std::int64_t v164 = static_cast<std::int64_t>(v159);
                            const std::int64_t v165 = (static_cast<std::int64_t>(v157) + static_cast<std::int64_t>(v164));
                            const std::int64_t v166 = (static_cast<std::int64_t>(v165) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                            const bool v167 = (static_cast<std::int64_t>(0LL) < v166);
                            bool v172;
                            size_t v173;
                            if (v167)
                            {
                                const bool v168 = (v166 < static_cast<std::int64_t>(2048LL));
                                bool v170;
                                size_t v171;
                                if (v168)
                                {
                                    const size_t v169 = static_cast<size_t>(v166);
                                    v170 = true;
                                    v171 = v169;
                                }
                                else
                                {
                                    v170 = false;
                                    v171 = size_t{};
                                }

                                v172 = v170;
                                v173 = v171;
                            }
                            else
                            {
                                v172 = false;
                                v173 = size_t{};
                            }

                            v174 = v172;
                            v175 = v173;
                        }
                        else
                        {
                            v174 = false;
                            v175 = size_t{};
                        }

                        v176 = v174;
                        v177 = v175;
                    }
                    else
                    {
                        v176 = false;
                        v177 = size_t{};
                    }

                    float v252;
                    float v253;
                    float v254;
                    if (v176)
                    {
                        const float v188 = static_cast<float>(v177);
                        const float v189 = (v154 - v188);
                        const float v190 = (v189 + 0x800000p-20f);
                        const float v191 = (v190 * 0x800000p-11f);
                        const float v192 = (v191 / 0x880000p-19f);
                        const double v193 = static_cast<double>(v192);
                        const std::int64_t v194 = CodegenInteger::SaturatingFromFloat(v193);
                        const bool v195 = (v192 <= 0.0f);
                        float v224;
                        float v225;
                        if (v195)
                        {
                            const float v196 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                            const float v197 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                            v224 = v196;
                            v225 = v197;
                        }
                        else
                        {
                            const bool v198 = (static_cast<std::int64_t>(0LL) <= v194);
                            float v222;
                            float v223;
                            if (v198)
                            {
                                const size_t v199 = static_cast<size_t>(v194);
                                const bool v200 = (v199 < 4096);
                                float v218;
                                float v219;
                                if (v200)
                                {
                                    const size_t v201 = (static_cast<size_t>(v199) + static_cast<size_t>(1));
                                    const float v202 = static_cast<float>(v199);
                                    const float v203 = (v192 - v202);
                                    const float v204 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v199];
                                    const float v205 = (1.0f - v203);
                                    const float v206 = (v204 * v205);
                                    const float v207 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v201];
                                    const float v208 = (v207 * v203);
                                    const float v209 = (v206 + v208);
                                    const float v210 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v199];
                                    const float v211 = (1.0f - v203);
                                    const float v212 = (v210 * v211);
                                    const float v213 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v201];
                                    const float v214 = (v213 * v203);
                                    const float v215 = (v212 + v214);
                                    v218 = v209;
                                    v219 = v215;
                                }
                                else
                                {
                                    const float v216 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[4096];
                                    const float v217 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[4096];
                                    v218 = v216;
                                    v219 = v217;
                                }

                                v222 = v218;
                                v223 = v219;
                            }
                            else
                            {
                                const float v220 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                                const float v221 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                                v222 = v220;
                                v223 = v221;
                            }

                            v224 = v222;
                            v225 = v223;
                        }

                        const float v236 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v177];
                        const float v237 = state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v177];
                        const float v238 = (v224 * v236);
                        const float v239 = (-v225);
                        const float v240 = (v239 * v237);
                        const float v241 = (v238 - v240);
                        const float v242 = (v224 * v237);
                        const float v243 = (-v225);
                        const float v244 = (v243 * v236);
                        const float v245 = (v242 + v244);
                        const float v246 = (loop_v158.m_fst.m_real + v241);
                        const float v247 = (loop_v158.m_fst.m_imag + v245);
                        const float v248 = (v224 * v224);
                        const float v249 = (v225 * v225);
                        const float v250 = (v248 + v249);
                        const float v251 = (loop_v158.m_snd + v250);
                        v252 = v246;
                        v253 = v247;
                        v254 = v251;
                    }
                    else
                    {
                        v252 = loop_v158.m_fst.m_real;
                        v253 = loop_v158.m_fst.m_imag;
                        v254 = loop_v158.m_snd;
                    }

                    loop_v158.m_fst.m_real = v252;
                    loop_v158.m_fst.m_imag = v253;
                    loop_v158.m_snd = v254;
                }

                const bool v255 = (0.0f < loop_v158.m_snd);
                if (v255)
                {
                    const float v256 = (loop_v158.m_fst.m_real / loop_v158.m_snd);
                    const float v257 = (loop_v158.m_fst.m_imag / loop_v158.m_snd);
                    const float v258 = (v154 / 0x800000p-11f);
                    const float v259 = (v256 * v256);
                    const float v260 = (v257 * v257);
                    const float v261 = (v259 + v260);
                    const float v262 = std::sqrt(v261);
                    const float v263 = (0x800000p-24f * v262);
                    const float v264 = (Math::ATan2(v257, v256) / 0xC90FDBp-21f);
                    const float v265 = std::floor(v154);
                    const double v266 = static_cast<double>(v265);
                    const std::int64_t v267 = CodegenInteger::SaturatingFromFloat(v266);
                    const float v268 = (0x800000p-22f * v263);
                    const float v269 = (v264 + 0x800000p-24f);
                    const float v270 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v269))[0];
                    const float v271 = (v268 * v270);
                    const float v272 = (0x800000p-22f * v263);
                    const float v273 = (v264 + 0x800000p-24f);
                    const float v274 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v273))[0];
                    const float v275 = (v272 * v274);
                    struct loop_v276_Type
                    {
                    };

                    [[maybe_unused]] loop_v276_Type loop_v276;
                    for (std::size_t v277 = 0; v277 < 17; ++v277)
                    {
                        const bool v278 = (static_cast<std::int64_t>(-8LL) <= v267);
                        bool v279;
                        if (v278)
                        {
                            v279 = true;
                        }
                        else
                        {
                            v279 = false;
                        }

                        bool v294;
                        size_t v295;
                        if (v279)
                        {
                            const bool v280 = (v267 <= static_cast<std::int64_t>(2055LL));
                            bool v281;
                            if (v280)
                            {
                                v281 = true;
                            }
                            else
                            {
                                v281 = false;
                            }

                            bool v292;
                            size_t v293;
                            if (v281)
                            {
                                const std::int64_t v282 = static_cast<std::int64_t>(v277);
                                const std::int64_t v283 = (static_cast<std::int64_t>(v267) + static_cast<std::int64_t>(v282));
                                const std::int64_t v284 = (static_cast<std::int64_t>(v283) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v285 = (static_cast<std::int64_t>(0LL) < v284);
                                bool v290;
                                size_t v291;
                                if (v285)
                                {
                                    const bool v286 = (v284 < static_cast<std::int64_t>(2048LL));
                                    bool v288;
                                    size_t v289;
                                    if (v286)
                                    {
                                        const size_t v287 = static_cast<size_t>(v284);
                                        v288 = true;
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

                                v292 = v290;
                                v293 = v291;
                            }
                            else
                            {
                                v292 = false;
                                v293 = size_t{};
                            }

                            v294 = v292;
                            v295 = v293;
                        }
                        else
                        {
                            v294 = false;
                            v295 = size_t{};
                        }

                        if (v294)
                        {
                            const float v306 = static_cast<float>(v295);
                            const float v307 = (v154 - v306);
                            const float v308 = (v307 + 0x800000p-20f);
                            const float v309 = (v308 * 0x800000p-11f);
                            const float v310 = (v309 / 0x880000p-19f);
                            const double v311 = static_cast<double>(v310);
                            const std::int64_t v312 = CodegenInteger::SaturatingFromFloat(v311);
                            const bool v313 = (v310 <= 0.0f);
                            float v342;
                            float v343;
                            if (v313)
                            {
                                const float v314 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                                const float v315 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                                v342 = v314;
                                v343 = v315;
                            }
                            else
                            {
                                const bool v316 = (static_cast<std::int64_t>(0LL) <= v312);
                                float v340;
                                float v341;
                                if (v316)
                                {
                                    const size_t v317 = static_cast<size_t>(v312);
                                    const bool v318 = (v317 < 4096);
                                    float v336;
                                    float v337;
                                    if (v318)
                                    {
                                        const size_t v319 = (static_cast<size_t>(v317) + static_cast<size_t>(1));
                                        const float v320 = static_cast<float>(v317);
                                        const float v321 = (v310 - v320);
                                        const float v322 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v317];
                                        const float v323 = (1.0f - v321);
                                        const float v324 = (v322 * v323);
                                        const float v325 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[v319];
                                        const float v326 = (v325 * v321);
                                        const float v327 = (v324 + v326);
                                        const float v328 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v317];
                                        const float v329 = (1.0f - v321);
                                        const float v330 = (v328 * v329);
                                        const float v331 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[v319];
                                        const float v332 = (v331 * v321);
                                        const float v333 = (v330 + v332);
                                        v336 = v327;
                                        v337 = v333;
                                    }
                                    else
                                    {
                                        const float v334 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[4096];
                                        const float v335 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[4096];
                                        v336 = v334;
                                        v337 = v335;
                                    }

                                    v340 = v336;
                                    v341 = v337;
                                }
                                else
                                {
                                    const float v338 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_real[0];
                                    const float v339 = state.m_vocoder.m_tracker.m_model.m_extraction.m_hann.m_imag[0];
                                    v340 = v338;
                                    v341 = v339;
                                }

                                v342 = v340;
                                v343 = v341;
                            }

                            const float v344 = (v271 * v342);
                            const float v345 = (v275 * v343);
                            const float v346 = (v344 - v345);
                            const float v347 = (v271 * v343);
                            const float v348 = (v275 * v342);
                            const float v349 = (v347 + v348);
                            const float v350 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v295] + v346);
                            state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_real[v295] = v350;
                            const float v351 = (state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v295] + v349);
                            state.m_vocoder.m_tracker.m_model.m_extraction.m_transform.m_analysis.m_imag[v295] = v351;
                        }
                        else
                        {
                        }

                    }

                    const size_t v361 = state.m_vocoder.m_tracker.m_model.m_extraction.m_count;
                    const bool v362 = (v361 < 1023);
                    if (v362)
                    {
                        std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v361]) = v258;
                        std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v361]) = v263;
                        std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v361]) = v264;
                        const size_t v363 = (static_cast<size_t>(v361) + static_cast<size_t>(1));
                        state.m_vocoder.m_tracker.m_model.m_extraction.m_count = v363;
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

        const size_t v381 = state.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v385_Type
        {
        };

        [[maybe_unused]] loop_v385_Type loop_v385;
        for (std::size_t v386 = 0; v386 < v381; ++v386)
        {
            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v386]) = v386;
        }

        const size_t v426 = state.m_vocoder.m_tracker.m_model.m_extraction.m_count;
        const bool v438 = (v426 < input.m_tracking.m_budget);
        size_t v439;
        if (v438)
        {
            v439 = v426;
        }
        else
        {
            v439 = input.m_tracking.m_budget;
        }

        const size_t v457 = state.m_vocoder.m_tracker.m_model.m_count;
        const bool v461 = (input.m_tracking.m_budget < v426);
        size_t v462;
        if (v461)
        {
            v462 = v426;
        }
        else
        {
            v462 = 0;
        }

        const size_t v463 = (static_cast<size_t>(v462) / static_cast<size_t>(2));
        struct loop_v464_Type
        {
        };

        [[maybe_unused]] loop_v464_Type loop_v464;
        for (std::size_t v465 = 0; v465 < v463; ++v465)
        {
            const size_t v466 = (static_cast<size_t>(v465) + static_cast<size_t>(1));
            const size_t v467 = (static_cast<size_t>(v463) - static_cast<size_t>(v466));
            [[maybe_unused]] size_t loop_v468;
            loop_v468 = v467;
            for (std::size_t v469 = 0; v469 < 12; ++v469)
            {
                const size_t v470 = (static_cast<size_t>(loop_v468) * static_cast<size_t>(2));
                const size_t v471 = (static_cast<size_t>(v470) + static_cast<size_t>(1));
                const bool v472 = (v471 < v462);
                bool v533;
                size_t v534;
                if (v472)
                {
                    const size_t v473 = (static_cast<size_t>(v471) + static_cast<size_t>(1));
                    const bool v474 = (v473 < v462);
                    bool v531;
                    size_t v532;
                    if (v474)
                    {
                        const float v477 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]);
                        const float v481 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v473]);
                        const bool v483 = (v481 < v477);
                        bool v484;
                        if (v483)
                        {
                            v484 = true;
                        }
                        else
                        {
                            v484 = false;
                        }

                        const bool v485 = (v484 == true);
                        size_t v486;
                        if (v485)
                        {
                            v486 = v473;
                        }
                        else
                        {
                            v486 = v471;
                        }

                        const float v489 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                        const float v493 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]);
                        const bool v495 = (v493 < v489);
                        bool v496;
                        if (v495)
                        {
                            v496 = true;
                        }
                        else
                        {
                            v496 = false;
                        }

                        const bool v497 = (v496 == true);
                        bool v507;
                        size_t v508;
                        if (v497)
                        {
                            const float v499 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                            const float v500 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                            const float v501 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                            const float v503 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]);
                            const float v504 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]);
                            const float v505 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]);
                            const size_t v506 = loop_v468;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v506]) = v503;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v506]) = v504;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v506]) = v505;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]) = v499;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]) = v500;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v486]) = v501;
                            v507 = false;
                            v508 = v486;
                        }
                        else
                        {
                            v507 = true;
                            v508 = loop_v468;
                        }

                        v531 = v507;
                        v532 = v508;
                    }
                    else
                    {
                        const float v511 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                        const float v515 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]);
                        const bool v517 = (v515 < v511);
                        bool v518;
                        if (v517)
                        {
                            v518 = true;
                        }
                        else
                        {
                            v518 = false;
                        }

                        const bool v519 = (v518 == true);
                        bool v529;
                        size_t v530;
                        if (v519)
                        {
                            const float v521 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                            const float v522 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                            const float v523 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v468]);
                            const float v525 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]);
                            const float v526 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]);
                            const float v527 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]);
                            const size_t v528 = loop_v468;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v528]) = v525;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v528]) = v526;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v528]) = v527;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]) = v521;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]) = v522;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v471]) = v523;
                            v529 = false;
                            v530 = v471;
                        }
                        else
                        {
                            v529 = true;
                            v530 = loop_v468;
                        }

                        v531 = v529;
                        v532 = v530;
                    }

                    v533 = v531;
                    v534 = v532;
                }
                else
                {
                    v533 = true;
                    v534 = loop_v468;
                }

                loop_v468 = v534;
                if (v533)
                {
                    break;
                }
            }

        }

        struct loop_v535_Type
        {
        };

        [[maybe_unused]] loop_v535_Type loop_v535;
        for (std::size_t v536 = 0; v536 < v462; ++v536)
        {
            const size_t v537 = (static_cast<size_t>(v536) + static_cast<size_t>(1));
            const size_t v538 = (static_cast<size_t>(v462) - static_cast<size_t>(v537));
            const bool v539 = (0 < v538);
            if (v539)
            {
                const float v541 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v542 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v543 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v545 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v538]);
                const float v546 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v538]);
                const float v547 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v538]);
                const size_t v548 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v548]) = v545;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v548]) = v546;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v548]) = v547;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v538]) = v541;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v538]) = v542;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v538]) = v543;
                [[maybe_unused]] size_t loop_v549;
                loop_v549 = 0;
                for (std::size_t v550 = 0; v550 < 12; ++v550)
                {
                    const size_t v551 = (static_cast<size_t>(loop_v549) * static_cast<size_t>(2));
                    const size_t v552 = (static_cast<size_t>(v551) + static_cast<size_t>(1));
                    const bool v553 = (v552 < v538);
                    bool v614;
                    size_t v615;
                    if (v553)
                    {
                        const size_t v554 = (static_cast<size_t>(v552) + static_cast<size_t>(1));
                        const bool v555 = (v554 < v538);
                        bool v612;
                        size_t v613;
                        if (v555)
                        {
                            const float v558 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]);
                            const float v562 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v554]);
                            const bool v564 = (v562 < v558);
                            bool v565;
                            if (v564)
                            {
                                v565 = true;
                            }
                            else
                            {
                                v565 = false;
                            }

                            const bool v566 = (v565 == true);
                            size_t v567;
                            if (v566)
                            {
                                v567 = v554;
                            }
                            else
                            {
                                v567 = v552;
                            }

                            const float v570 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                            const float v574 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]);
                            const bool v576 = (v574 < v570);
                            bool v577;
                            if (v576)
                            {
                                v577 = true;
                            }
                            else
                            {
                                v577 = false;
                            }

                            const bool v578 = (v577 == true);
                            bool v588;
                            size_t v589;
                            if (v578)
                            {
                                const float v580 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                                const float v581 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                                const float v582 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                                const float v584 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]);
                                const float v585 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]);
                                const float v586 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]);
                                const size_t v587 = loop_v549;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v587]) = v584;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v587]) = v585;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v587]) = v586;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]) = v580;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]) = v581;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v567]) = v582;
                                v588 = false;
                                v589 = v567;
                            }
                            else
                            {
                                v588 = true;
                                v589 = loop_v549;
                            }

                            v612 = v588;
                            v613 = v589;
                        }
                        else
                        {
                            const float v592 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                            const float v596 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]);
                            const bool v598 = (v596 < v592);
                            bool v599;
                            if (v598)
                            {
                                v599 = true;
                            }
                            else
                            {
                                v599 = false;
                            }

                            const bool v600 = (v599 == true);
                            bool v610;
                            size_t v611;
                            if (v600)
                            {
                                const float v602 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                                const float v603 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                                const float v604 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v549]);
                                const float v606 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]);
                                const float v607 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]);
                                const float v608 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]);
                                const size_t v609 = loop_v549;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v609]) = v606;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v609]) = v607;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v609]) = v608;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]) = v602;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]) = v603;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v552]) = v604;
                                v610 = false;
                                v611 = v552;
                            }
                            else
                            {
                                v610 = true;
                                v611 = loop_v549;
                            }

                            v612 = v610;
                            v613 = v611;
                        }

                        v614 = v612;
                        v615 = v613;
                    }
                    else
                    {
                        v614 = true;
                        v615 = loop_v549;
                    }

                    loop_v549 = v615;
                    if (v614)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v616 = (static_cast<size_t>(v439) / static_cast<size_t>(2));
        struct loop_v617_Type
        {
        };

        [[maybe_unused]] loop_v617_Type loop_v617;
        for (std::size_t v618 = 0; v618 < v616; ++v618)
        {
            const size_t v619 = (static_cast<size_t>(v618) + static_cast<size_t>(1));
            const size_t v620 = (static_cast<size_t>(v616) - static_cast<size_t>(v619));
            [[maybe_unused]] size_t loop_v621;
            loop_v621 = v620;
            for (std::size_t v622 = 0; v622 < 12; ++v622)
            {
                const size_t v623 = (static_cast<size_t>(loop_v621) * static_cast<size_t>(2));
                const size_t v624 = (static_cast<size_t>(v623) + static_cast<size_t>(1));
                const bool v625 = (v624 < v439);
                bool v686;
                size_t v687;
                if (v625)
                {
                    const size_t v626 = (static_cast<size_t>(v624) + static_cast<size_t>(1));
                    const bool v627 = (v626 < v439);
                    bool v684;
                    size_t v685;
                    if (v627)
                    {
                        const float v629 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]);
                        const float v633 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v626]);
                        const bool v636 = (v629 < v633);
                        bool v637;
                        if (v636)
                        {
                            v637 = true;
                        }
                        else
                        {
                            v637 = false;
                        }

                        const bool v638 = (v637 == true);
                        size_t v639;
                        if (v638)
                        {
                            v639 = v626;
                        }
                        else
                        {
                            v639 = v624;
                        }

                        const float v641 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                        const float v645 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]);
                        const bool v648 = (v641 < v645);
                        bool v649;
                        if (v648)
                        {
                            v649 = true;
                        }
                        else
                        {
                            v649 = false;
                        }

                        const bool v650 = (v649 == true);
                        bool v660;
                        size_t v661;
                        if (v650)
                        {
                            const float v652 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                            const float v653 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                            const float v654 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                            const float v656 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]);
                            const float v657 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]);
                            const float v658 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]);
                            const size_t v659 = loop_v621;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v659]) = v656;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v659]) = v657;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v659]) = v658;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]) = v652;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]) = v653;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v639]) = v654;
                            v660 = false;
                            v661 = v639;
                        }
                        else
                        {
                            v660 = true;
                            v661 = loop_v621;
                        }

                        v684 = v660;
                        v685 = v661;
                    }
                    else
                    {
                        const float v663 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                        const float v667 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]);
                        const bool v670 = (v663 < v667);
                        bool v671;
                        if (v670)
                        {
                            v671 = true;
                        }
                        else
                        {
                            v671 = false;
                        }

                        const bool v672 = (v671 == true);
                        bool v682;
                        size_t v683;
                        if (v672)
                        {
                            const float v674 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                            const float v675 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                            const float v676 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v621]);
                            const float v678 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]);
                            const float v679 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]);
                            const float v680 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]);
                            const size_t v681 = loop_v621;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v681]) = v678;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v681]) = v679;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v681]) = v680;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]) = v674;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]) = v675;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v624]) = v676;
                            v682 = false;
                            v683 = v624;
                        }
                        else
                        {
                            v682 = true;
                            v683 = loop_v621;
                        }

                        v684 = v682;
                        v685 = v683;
                    }

                    v686 = v684;
                    v687 = v685;
                }
                else
                {
                    v686 = true;
                    v687 = loop_v621;
                }

                loop_v621 = v687;
                if (v686)
                {
                    break;
                }
            }

        }

        struct loop_v688_Type
        {
        };

        [[maybe_unused]] loop_v688_Type loop_v688;
        for (std::size_t v689 = 0; v689 < v439; ++v689)
        {
            const size_t v690 = (static_cast<size_t>(v689) + static_cast<size_t>(1));
            const size_t v691 = (static_cast<size_t>(v439) - static_cast<size_t>(v690));
            const bool v692 = (0 < v691);
            if (v692)
            {
                const float v694 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v695 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v696 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v698 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v691]);
                const float v699 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v691]);
                const float v700 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v691]);
                const size_t v701 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v701]) = v698;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v701]) = v699;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v701]) = v700;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v691]) = v694;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v691]) = v695;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v691]) = v696;
                [[maybe_unused]] size_t loop_v702;
                loop_v702 = 0;
                for (std::size_t v703 = 0; v703 < 12; ++v703)
                {
                    const size_t v704 = (static_cast<size_t>(loop_v702) * static_cast<size_t>(2));
                    const size_t v705 = (static_cast<size_t>(v704) + static_cast<size_t>(1));
                    const bool v706 = (v705 < v691);
                    bool v767;
                    size_t v768;
                    if (v706)
                    {
                        const size_t v707 = (static_cast<size_t>(v705) + static_cast<size_t>(1));
                        const bool v708 = (v707 < v691);
                        bool v765;
                        size_t v766;
                        if (v708)
                        {
                            const float v710 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]);
                            const float v714 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v707]);
                            const bool v717 = (v710 < v714);
                            bool v718;
                            if (v717)
                            {
                                v718 = true;
                            }
                            else
                            {
                                v718 = false;
                            }

                            const bool v719 = (v718 == true);
                            size_t v720;
                            if (v719)
                            {
                                v720 = v707;
                            }
                            else
                            {
                                v720 = v705;
                            }

                            const float v722 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                            const float v726 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]);
                            const bool v729 = (v722 < v726);
                            bool v730;
                            if (v729)
                            {
                                v730 = true;
                            }
                            else
                            {
                                v730 = false;
                            }

                            const bool v731 = (v730 == true);
                            bool v741;
                            size_t v742;
                            if (v731)
                            {
                                const float v733 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                                const float v734 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                                const float v735 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                                const float v737 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]);
                                const float v738 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]);
                                const float v739 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]);
                                const size_t v740 = loop_v702;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v740]) = v737;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v740]) = v738;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v740]) = v739;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]) = v733;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]) = v734;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v720]) = v735;
                                v741 = false;
                                v742 = v720;
                            }
                            else
                            {
                                v741 = true;
                                v742 = loop_v702;
                            }

                            v765 = v741;
                            v766 = v742;
                        }
                        else
                        {
                            const float v744 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                            const float v748 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]);
                            const bool v751 = (v744 < v748);
                            bool v752;
                            if (v751)
                            {
                                v752 = true;
                            }
                            else
                            {
                                v752 = false;
                            }

                            const bool v753 = (v752 == true);
                            bool v763;
                            size_t v764;
                            if (v753)
                            {
                                const float v755 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                                const float v756 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                                const float v757 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v702]);
                                const float v759 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]);
                                const float v760 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]);
                                const float v761 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]);
                                const size_t v762 = loop_v702;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v762]) = v759;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v762]) = v760;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v762]) = v761;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]) = v755;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]) = v756;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v705]) = v757;
                                v763 = false;
                                v764 = v705;
                            }
                            else
                            {
                                v763 = true;
                                v764 = loop_v702;
                            }

                            v765 = v763;
                            v766 = v764;
                        }

                        v767 = v765;
                        v768 = v766;
                    }
                    else
                    {
                        v767 = true;
                        v768 = loop_v702;
                    }

                    loop_v702 = v768;
                    if (v767)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v769 = (static_cast<size_t>(v457) / static_cast<size_t>(2));
        struct loop_v770_Type
        {
        };

        [[maybe_unused]] loop_v770_Type loop_v770;
        for (std::size_t v771 = 0; v771 < v769; ++v771)
        {
            const size_t v772 = (static_cast<size_t>(v771) + static_cast<size_t>(1));
            const size_t v773 = (static_cast<size_t>(v769) - static_cast<size_t>(v772));
            [[maybe_unused]] size_t loop_v774;
            loop_v774 = v773;
            for (std::size_t v775 = 0; v775 < 12; ++v775)
            {
                const size_t v776 = (static_cast<size_t>(loop_v774) * static_cast<size_t>(2));
                const size_t v777 = (static_cast<size_t>(v776) + static_cast<size_t>(1));
                const bool v778 = (v777 < v457);
                bool v899;
                size_t v900;
                if (v778)
                {
                    const size_t v779 = (static_cast<size_t>(v777) + static_cast<size_t>(1));
                    const bool v780 = (v779 < v457);
                    bool v897;
                    size_t v898;
                    if (v780)
                    {
                        const float v783 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                        const float v793 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v779]);
                        const bool v801 = (v783 < v793);
                        bool v802;
                        if (v801)
                        {
                            v802 = true;
                        }
                        else
                        {
                            v802 = false;
                        }

                        const bool v803 = (v802 == true);
                        size_t v804;
                        if (v803)
                        {
                            v804 = v779;
                        }
                        else
                        {
                            v804 = v777;
                        }

                        const float v807 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                        const float v817 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                        const bool v825 = (v807 < v817);
                        bool v826;
                        if (v825)
                        {
                            v826 = true;
                        }
                        else
                        {
                            v826 = false;
                        }

                        const bool v827 = (v826 == true);
                        bool v849;
                        size_t v850;
                        if (v827)
                        {
                            const float v829 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v830 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v831 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v832 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v833 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]));
                            const size_t v834 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]));
                            const float v835 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v836 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const size_t v837 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v839 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const float v840 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const float v841 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const float v842 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const float v843 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]));
                            const size_t v844 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]));
                            const float v845 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const float v846 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const size_t v847 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]);
                            const size_t v848 = loop_v774;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v839;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v840;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v841;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v842;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848])) = v843;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848])) = v844;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v845;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v846;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v848]) = v847;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v829;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v830;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v831;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v832;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804])) = v833;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804])) = v834;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v835;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v836;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v804]) = v837;
                            v849 = false;
                            v850 = v804;
                        }
                        else
                        {
                            v849 = true;
                            v850 = loop_v774;
                        }

                        v897 = v849;
                        v898 = v850;
                    }
                    else
                    {
                        const float v853 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                        const float v863 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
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
                            const float v875 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v876 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v877 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v878 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v879 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]));
                            const size_t v880 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]));
                            const float v881 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v882 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const size_t v883 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v774]);
                            const float v885 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const float v886 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const float v887 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const float v888 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const float v889 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]));
                            const size_t v890 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]));
                            const float v891 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const float v892 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const size_t v893 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]);
                            const size_t v894 = loop_v774;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v885;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v886;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v887;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v888;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894])) = v889;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894])) = v890;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v891;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v892;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v894]) = v893;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v875;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v876;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v877;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v878;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777])) = v879;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777])) = v880;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v881;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v882;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v777]) = v883;
                            v895 = false;
                            v896 = v777;
                        }
                        else
                        {
                            v895 = true;
                            v896 = loop_v774;
                        }

                        v897 = v895;
                        v898 = v896;
                    }

                    v899 = v897;
                    v900 = v898;
                }
                else
                {
                    v899 = true;
                    v900 = loop_v774;
                }

                loop_v774 = v900;
                if (v899)
                {
                    break;
                }
            }

        }

        struct loop_v901_Type
        {
        };

        [[maybe_unused]] loop_v901_Type loop_v901;
        for (std::size_t v902 = 0; v902 < v457; ++v902)
        {
            const size_t v903 = (static_cast<size_t>(v902) + static_cast<size_t>(1));
            const size_t v904 = (static_cast<size_t>(v457) - static_cast<size_t>(v903));
            const bool v905 = (0 < v904);
            if (v905)
            {
                const float v907 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v908 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v909 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v910 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v911 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v912 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v913 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v914 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v915 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v917 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const float v918 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const float v919 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const float v920 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const float v921 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]));
                const size_t v922 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]));
                const float v923 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const float v924 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const size_t v925 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]);
                const size_t v926 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v917;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v918;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v919;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v920;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926])) = v921;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926])) = v922;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v923;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v924;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v926]) = v925;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v907;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v908;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v909;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v910;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904])) = v911;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904])) = v912;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v913;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v914;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v904]) = v915;
                [[maybe_unused]] size_t loop_v927;
                loop_v927 = 0;
                for (std::size_t v928 = 0; v928 < 12; ++v928)
                {
                    const size_t v929 = (static_cast<size_t>(loop_v927) * static_cast<size_t>(2));
                    const size_t v930 = (static_cast<size_t>(v929) + static_cast<size_t>(1));
                    const bool v931 = (v930 < v904);
                    bool v1052;
                    size_t v1053;
                    if (v931)
                    {
                        const size_t v932 = (static_cast<size_t>(v930) + static_cast<size_t>(1));
                        const bool v933 = (v932 < v904);
                        bool v1050;
                        size_t v1051;
                        if (v933)
                        {
                            const float v936 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                            const float v946 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v932]);
                            const bool v954 = (v936 < v946);
                            bool v955;
                            if (v954)
                            {
                                v955 = true;
                            }
                            else
                            {
                                v955 = false;
                            }

                            const bool v956 = (v955 == true);
                            size_t v957;
                            if (v956)
                            {
                                v957 = v932;
                            }
                            else
                            {
                                v957 = v930;
                            }

                            const float v960 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                            const float v970 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                            const bool v978 = (v960 < v970);
                            bool v979;
                            if (v978)
                            {
                                v979 = true;
                            }
                            else
                            {
                                v979 = false;
                            }

                            const bool v980 = (v979 == true);
                            bool v1002;
                            size_t v1003;
                            if (v980)
                            {
                                const float v982 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v983 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v984 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v985 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v986 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]));
                                const size_t v987 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]));
                                const float v988 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v989 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const size_t v990 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v992 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const float v993 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const float v994 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const float v995 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const float v996 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]));
                                const size_t v997 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]));
                                const float v998 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const float v999 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const size_t v1000 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]);
                                const size_t v1001 = loop_v927;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v992;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v993;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v994;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v995;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001])) = v996;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001])) = v997;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v998;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v999;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1001]) = v1000;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v982;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v983;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v984;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v985;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957])) = v986;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957])) = v987;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v988;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v989;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v957]) = v990;
                                v1002 = false;
                                v1003 = v957;
                            }
                            else
                            {
                                v1002 = true;
                                v1003 = loop_v927;
                            }

                            v1050 = v1002;
                            v1051 = v1003;
                        }
                        else
                        {
                            const float v1006 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                            const float v1016 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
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
                                const float v1028 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v1029 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v1030 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v1031 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v1032 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]));
                                const size_t v1033 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]));
                                const float v1034 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v1035 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const size_t v1036 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v927]);
                                const float v1038 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const float v1039 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const float v1040 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const float v1041 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const float v1042 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]));
                                const size_t v1043 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]));
                                const float v1044 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const float v1045 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const size_t v1046 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]);
                                const size_t v1047 = loop_v927;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1038;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1039;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1040;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1041;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047])) = v1042;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047])) = v1043;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1044;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1045;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1047]) = v1046;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1028;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1029;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1030;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1031;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930])) = v1032;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930])) = v1033;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1034;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1035;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v930]) = v1036;
                                v1048 = false;
                                v1049 = v930;
                            }
                            else
                            {
                                v1048 = true;
                                v1049 = loop_v927;
                            }

                            v1050 = v1048;
                            v1051 = v1049;
                        }

                        v1052 = v1050;
                        v1053 = v1051;
                    }
                    else
                    {
                        v1052 = true;
                        v1053 = loop_v927;
                    }

                    loop_v927 = v1053;
                    if (v1052)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        struct loop_v1054_Type
        {
        };

        [[maybe_unused]] loop_v1054_Type loop_v1054;
        for (std::size_t v1055 = 0; v1055 < v457; ++v1055)
        {
            const float v1078 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1055]);
            const float v1084 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1055]);
            const float v1086 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v1055]) = v1078;
            std::get<1>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v1055]) = v1084;
            std::get<2>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v1055]) = v1086;
        }

        struct loop_v1087_Type
        {
        };

        [[maybe_unused]] loop_v1087_Type loop_v1087;
        for (std::size_t v1088 = 0; v1088 < v439; ++v1088)
        {
            const float v1110 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1088]);
            const float v1111 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1088]);
            const double v1113 = static_cast<double>(v1110);
            const double v1114 = std::log2(v1113);
            const float v1115 = static_cast<float>(v1114);
            std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v1088]) = v1115;
            std::get<1>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v1088]) = v1111;
            const bool v1116 = false;
            state.m_vocoder.m_tracker.m_model.m_claimed[v1088] = v1116;
        }

        SpectralMatcher32::Input v1117;
        v1117.m_atoms = v457;
        v1117.m_peaks = v439;
        SpectralMatcher32::Process(state.m_vocoder.m_tracker.m_model.m_matcher, v1117);
        struct loop_v1118_Type
        {
        };

        [[maybe_unused]] loop_v1118_Type loop_v1118;
        for (std::size_t v1119 = 0; v1119 < v457; ++v1119)
        {
            const float v1141 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]);
            const float v1142 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]);
            const float v1144 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]);
            const float v1145 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]));
            const size_t v1146 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]));
            const float v1147 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]);
            const float v1148 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]);
            const size_t v1149 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]);
            const size_t v1171 = state.m_vocoder.m_tracker.m_model.m_matcher.m_assignment[v1119];
            const bool v1172 = (v1171 < v439);
            if (v1172)
            {
                const float v1194 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1171]);
                const float v1195 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1171]);
                const float v1196 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1171]);
                const float v1218 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v1171]);
                const bool v1220 = true;
                state.m_vocoder.m_tracker.m_model.m_claimed[v1171] = v1220;
                const bool v1221 = (v1148 <= v1195);
                float v1222;
                float v1223;
                float v1224;
                float v1225;
                size_t v1226;
                if (v1221)
                {
                    v1222 = v1194;
                    v1223 = v1218;
                    v1224 = v1196;
                    v1225 = 0.0f;
                    v1226 = 0;
                }
                else
                {
                    v1222 = v1141;
                    v1223 = v1142;
                    v1224 = v1144;
                    v1225 = v1145;
                    v1226 = v1146;
                }

                const float v1227 = (v1222 - v1147);
                const float v1228 = (1.0f * v1227);
                const float v1229 = (v1147 + v1228);
                const bool v1230 = (v1148 < v1195);
                float v1231;
                if (v1230)
                {
                    v1231 = v13;
                }
                else
                {
                    v1231 = v27;
                }

                const float v1232 = (v1195 - v1148);
                const float v1233 = (v1231 * v1232);
                const float v1234 = (v1148 + v1233);
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1222;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1223;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1195;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1224;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119])) = v1225;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119])) = v1226;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1229;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1234;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1149;
            }
            else
            {
                const float v1258 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_matcher.m_atoms[v1119]);
                const float v1259 = (v1142 + v1258);
                struct loop_v1260_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v1260_Type loop_v1260;
                loop_v1260.m_fst = false;
                loop_v1260.m_snd = 0;
                for (std::size_t v1261 = 0; v1261 < v439; ++v1261)
                {
                    const bool v1262 = (loop_v1260.m_snd < 256);
                    bool v1313;
                    bool v1314;
                    size_t v1315;
                    if (v1262)
                    {
                        const float v1284 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v1260.m_snd]);
                        const float v1285 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[loop_v1260.m_snd]);
                        const bool v1286 = (v1259 < v1284);
                        bool v1310;
                        bool v1311;
                        size_t v1312;
                        if (v1286)
                        {
                            v1310 = true;
                            v1311 = false;
                            v1312 = loop_v1260.m_snd;
                        }
                        else
                        {
                            const float v1287 = (v1284 - v1142);
                            const bool v1288 = (v1287 < 0.0f);
                            float v1290;
                            if (v1288)
                            {
                                const float v1289 = (-v1287);
                                v1290 = v1289;
                            }
                            else
                            {
                                v1290 = v1287;
                            }

                            const bool v1291 = (v1258 < v1290);
                            bool v1292;
                            if (v1291)
                            {
                                v1292 = true;
                            }
                            else
                            {
                                v1292 = false;
                            }

                            bool v1296;
                            if (v1292)
                            {
                                v1296 = true;
                            }
                            else
                            {
                                const float v1293 = (v1285 / v1148);
                                const bool v1294 = (v1293 < 0x83126fp-33f);
                                bool v1295;
                                if (v1294)
                                {
                                    v1295 = true;
                                }
                                else
                                {
                                    v1295 = false;
                                }

                                v1296 = v1295;
                            }

                            const bool v1297 = (v1296 == true);
                            float v1304;
                            if (v1297)
                            {
                                const float v1298 = (-1.0f);
                                v1304 = v1298;
                            }
                            else
                            {
                                const bool v1299 = (v1258 <= 0.0f);
                                float v1303;
                                if (v1299)
                                {
                                    v1303 = v1285;
                                }
                                else
                                {
                                    const float v1300 = (v1290 / v1258);
                                    const float v1301 = (1.0f - v1300);
                                    const float v1302 = (v1285 * v1301);
                                    v1303 = v1302;
                                }

                                v1304 = v1303;
                            }

                            const bool v1305 = (v1148 < v1304);
                            bool v1307;
                            bool v1308;
                            size_t v1309;
                            if (v1305)
                            {
                                v1307 = true;
                                v1308 = true;
                                v1309 = loop_v1260.m_snd;
                            }
                            else
                            {
                                const size_t v1306 = (static_cast<size_t>(loop_v1260.m_snd) + static_cast<size_t>(1));
                                v1307 = false;
                                v1308 = false;
                                v1309 = v1306;
                            }

                            v1310 = v1307;
                            v1311 = v1308;
                            v1312 = v1309;
                        }

                        v1313 = v1310;
                        v1314 = v1311;
                        v1315 = v1312;
                    }
                    else
                    {
                        v1313 = true;
                        v1314 = false;
                        v1315 = loop_v1260.m_snd;
                    }

                    loop_v1260.m_fst = v1314;
                    loop_v1260.m_snd = v1315;
                    if (v1313)
                    {
                        break;
                    }
                }

                const bool v1316 = (loop_v1260.m_fst == true);
                float v1323;
                float v1324;
                if (v1316)
                {
                    v1323 = v1147;
                    v1324 = 0.0f;
                }
                else
                {
                    const float v1317 = (v1141 - v1147);
                    const float v1318 = (1.0f * v1317);
                    const float v1319 = (v1147 + v1318);
                    const float v1320 = (0.0f - v1148);
                    const float v1321 = (v27 * v1320);
                    const float v1322 = (v1148 + v1321);
                    v1323 = v1319;
                    v1324 = v1322;
                }

                const float v1325 = 0.0f;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1141;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1142;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1325;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1144;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119])) = v1145;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119])) = v1146;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1323;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1324;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1119]) = v1149;
            }

        }

        [[maybe_unused]] size_t loop_v1326;
        loop_v1326 = v457;
        for (std::size_t v1327 = 0; v1327 < v439; ++v1327)
        {
            const float v1349 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1327]);
            const float v1350 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1327]);
            const float v1351 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_extraction.m_peaks.m_entries[v1327]);
            const bool v1373 = state.m_vocoder.m_tracker.m_model.m_claimed[v1327];
            const bool v1374 = !v1373;
            bool v1377;
            if (v1374)
            {
                const bool v1375 = (0xa7c5acp-40f <= v1350);
                bool v1376;
                if (v1375)
                {
                    v1376 = true;
                }
                else
                {
                    v1376 = false;
                }

                v1377 = v1376;
            }
            else
            {
                v1377 = false;
            }

            const bool v1378 = (v1377 == true);
            size_t v1417;
            if (v1378)
            {
                const bool v1379 = (loop_v1326 < 512);
                size_t v1416;
                if (v1379)
                {
                    const float v1401 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_matcher.m_peaks[v1327]);
                    const float v1403 = (v1350 - 0.0f);
                    const float v1404 = (v13 * v1403);
                    const float v1405 = (0.0f + v1404);
                    const bool v1406 = (0xa7c5acp-40f <= v1405);
                    float v1410;
                    if (v1406)
                    {
                        const float v1407 = (v1350 - 0.0f);
                        const float v1408 = (v13 * v1407);
                        const float v1409 = (0.0f + v1408);
                        v1410 = v1409;
                    }
                    else
                    {
                        v1410 = 0xa7c5acp-40f;
                    }

                    const size_t v1411 = loop_v1326;
                    const float v1412 = 0.0f;
                    const size_t v1413 = 0;
                    const size_t v1414 = 256;
                    std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1349;
                    std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1401;
                    std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1350;
                    std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1351;
                    std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411])) = v1412;
                    std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411])) = v1413;
                    std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1349;
                    std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1410;
                    std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1411]) = v1414;
                    const size_t v1415 = (static_cast<size_t>(loop_v1326) + static_cast<size_t>(1));
                    v1416 = v1415;
                }
                else
                {
                    v1416 = loop_v1326;
                }

                v1417 = v1416;
            }
            else
            {
                v1417 = loop_v1326;
            }

            loop_v1326 = v1417;
        }

        const size_t v1418 = (static_cast<size_t>(loop_v1326) / static_cast<size_t>(2));
        struct loop_v1419_Type
        {
        };

        [[maybe_unused]] loop_v1419_Type loop_v1419;
        for (std::size_t v1420 = 0; v1420 < v1418; ++v1420)
        {
            const size_t v1421 = (static_cast<size_t>(v1420) + static_cast<size_t>(1));
            const size_t v1422 = (static_cast<size_t>(v1418) - static_cast<size_t>(v1421));
            [[maybe_unused]] size_t loop_v1423;
            loop_v1423 = v1422;
            for (std::size_t v1424 = 0; v1424 < 12; ++v1424)
            {
                const size_t v1425 = (static_cast<size_t>(loop_v1423) * static_cast<size_t>(2));
                const size_t v1426 = (static_cast<size_t>(v1425) + static_cast<size_t>(1));
                const bool v1427 = (v1426 < loop_v1326);
                bool v1572;
                size_t v1573;
                if (v1427)
                {
                    const size_t v1428 = (static_cast<size_t>(v1426) + static_cast<size_t>(1));
                    const bool v1429 = (v1428 < loop_v1326);
                    bool v1570;
                    size_t v1571;
                    if (v1429)
                    {
                        const float v1438 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                        const float v1448 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1428]);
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
                        size_t v1461;
                        if (v1460)
                        {
                            v1461 = v1428;
                        }
                        else
                        {
                            v1461 = v1426;
                        }

                        const float v1470 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                        const float v1480 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                        const double v1482 = static_cast<double>(v1470);
                        const bool v1483 = std::isfinite(v1482);
                        const bool v1484 = (v1483 == true);
                        bool v1491;
                        if (v1484)
                        {
                            const double v1485 = static_cast<double>(v1480);
                            const bool v1486 = std::isfinite(v1485);
                            const bool v1487 = !v1486;
                            bool v1490;
                            if (v1487)
                            {
                                v1490 = true;
                            }
                            else
                            {
                                const bool v1488 = (v1480 < v1470);
                                bool v1489;
                                if (v1488)
                                {
                                    v1489 = true;
                                }
                                else
                                {
                                    v1489 = false;
                                }

                                v1490 = v1489;
                            }

                            v1491 = v1490;
                        }
                        else
                        {
                            v1491 = false;
                        }

                        const bool v1492 = (v1491 == true);
                        bool v1514;
                        size_t v1515;
                        if (v1492)
                        {
                            const float v1494 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1495 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1496 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1497 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1498 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]));
                            const size_t v1499 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]));
                            const float v1500 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1501 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const size_t v1502 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1504 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const float v1505 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const float v1506 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const float v1507 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const float v1508 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]));
                            const size_t v1509 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]));
                            const float v1510 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const float v1511 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const size_t v1512 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]);
                            const size_t v1513 = loop_v1423;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1504;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1505;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1506;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1507;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513])) = v1508;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513])) = v1509;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1510;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1511;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1513]) = v1512;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1494;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1495;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1496;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1497;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461])) = v1498;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461])) = v1499;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1500;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1501;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1461]) = v1502;
                            v1514 = false;
                            v1515 = v1461;
                        }
                        else
                        {
                            v1514 = true;
                            v1515 = loop_v1423;
                        }

                        v1570 = v1514;
                        v1571 = v1515;
                    }
                    else
                    {
                        const float v1524 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                        const float v1534 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                        const double v1536 = static_cast<double>(v1524);
                        const bool v1537 = std::isfinite(v1536);
                        const bool v1538 = (v1537 == true);
                        bool v1545;
                        if (v1538)
                        {
                            const double v1539 = static_cast<double>(v1534);
                            const bool v1540 = std::isfinite(v1539);
                            const bool v1541 = !v1540;
                            bool v1544;
                            if (v1541)
                            {
                                v1544 = true;
                            }
                            else
                            {
                                const bool v1542 = (v1534 < v1524);
                                bool v1543;
                                if (v1542)
                                {
                                    v1543 = true;
                                }
                                else
                                {
                                    v1543 = false;
                                }

                                v1544 = v1543;
                            }

                            v1545 = v1544;
                        }
                        else
                        {
                            v1545 = false;
                        }

                        const bool v1546 = (v1545 == true);
                        bool v1568;
                        size_t v1569;
                        if (v1546)
                        {
                            const float v1548 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1549 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1550 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1551 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1552 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]));
                            const size_t v1553 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]));
                            const float v1554 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1555 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const size_t v1556 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1423]);
                            const float v1558 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const float v1559 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const float v1560 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const float v1561 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const float v1562 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]));
                            const size_t v1563 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]));
                            const float v1564 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const float v1565 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const size_t v1566 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]);
                            const size_t v1567 = loop_v1423;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1558;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1559;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1560;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1561;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567])) = v1562;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567])) = v1563;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1564;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1565;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1567]) = v1566;
                            std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1548;
                            std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1549;
                            std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1550;
                            std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1551;
                            std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426])) = v1552;
                            std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426])) = v1553;
                            std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1554;
                            std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1555;
                            std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1426]) = v1556;
                            v1568 = false;
                            v1569 = v1426;
                        }
                        else
                        {
                            v1568 = true;
                            v1569 = loop_v1423;
                        }

                        v1570 = v1568;
                        v1571 = v1569;
                    }

                    v1572 = v1570;
                    v1573 = v1571;
                }
                else
                {
                    v1572 = true;
                    v1573 = loop_v1423;
                }

                loop_v1423 = v1573;
                if (v1572)
                {
                    break;
                }
            }

        }

        const size_t v1574 = loop_v1326;
        struct loop_v1575_Type
        {
        };

        [[maybe_unused]] loop_v1575_Type loop_v1575;
        for (std::size_t v1576 = 0; v1576 < v1574; ++v1576)
        {
            const size_t v1577 = (static_cast<size_t>(v1576) + static_cast<size_t>(1));
            const size_t v1578 = (static_cast<size_t>(loop_v1326) - static_cast<size_t>(v1577));
            const bool v1579 = (0 < v1578);
            if (v1579)
            {
                const float v1581 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1582 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1583 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1584 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1585 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v1586 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v1587 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1588 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v1589 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1591 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const float v1592 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const float v1593 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const float v1594 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const float v1595 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]));
                const size_t v1596 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]));
                const float v1597 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const float v1598 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const size_t v1599 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]);
                const size_t v1600 = 0;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1591;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1592;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1593;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1594;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600])) = v1595;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600])) = v1596;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1597;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1598;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1600]) = v1599;
                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1581;
                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1582;
                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1583;
                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1584;
                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578])) = v1585;
                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578])) = v1586;
                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1587;
                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1588;
                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1578]) = v1589;
                [[maybe_unused]] size_t loop_v1601;
                loop_v1601 = 0;
                for (std::size_t v1602 = 0; v1602 < 12; ++v1602)
                {
                    const size_t v1603 = (static_cast<size_t>(loop_v1601) * static_cast<size_t>(2));
                    const size_t v1604 = (static_cast<size_t>(v1603) + static_cast<size_t>(1));
                    const bool v1605 = (v1604 < v1578);
                    bool v1750;
                    size_t v1751;
                    if (v1605)
                    {
                        const size_t v1606 = (static_cast<size_t>(v1604) + static_cast<size_t>(1));
                        const bool v1607 = (v1606 < v1578);
                        bool v1748;
                        size_t v1749;
                        if (v1607)
                        {
                            const float v1616 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                            const float v1626 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1606]);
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
                            size_t v1639;
                            if (v1638)
                            {
                                v1639 = v1606;
                            }
                            else
                            {
                                v1639 = v1604;
                            }

                            const float v1648 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                            const float v1658 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                            const double v1660 = static_cast<double>(v1648);
                            const bool v1661 = std::isfinite(v1660);
                            const bool v1662 = (v1661 == true);
                            bool v1669;
                            if (v1662)
                            {
                                const double v1663 = static_cast<double>(v1658);
                                const bool v1664 = std::isfinite(v1663);
                                const bool v1665 = !v1664;
                                bool v1668;
                                if (v1665)
                                {
                                    v1668 = true;
                                }
                                else
                                {
                                    const bool v1666 = (v1658 < v1648);
                                    bool v1667;
                                    if (v1666)
                                    {
                                        v1667 = true;
                                    }
                                    else
                                    {
                                        v1667 = false;
                                    }

                                    v1668 = v1667;
                                }

                                v1669 = v1668;
                            }
                            else
                            {
                                v1669 = false;
                            }

                            const bool v1670 = (v1669 == true);
                            bool v1692;
                            size_t v1693;
                            if (v1670)
                            {
                                const float v1672 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1673 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1674 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1675 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1676 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]));
                                const size_t v1677 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]));
                                const float v1678 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1679 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const size_t v1680 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1682 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const float v1683 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const float v1684 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const float v1685 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const float v1686 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]));
                                const size_t v1687 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]));
                                const float v1688 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const float v1689 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const size_t v1690 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]);
                                const size_t v1691 = loop_v1601;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1682;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1683;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1684;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1685;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691])) = v1686;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691])) = v1687;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1688;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1689;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1691]) = v1690;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1672;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1673;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1674;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1675;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639])) = v1676;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639])) = v1677;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1678;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1679;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1639]) = v1680;
                                v1692 = false;
                                v1693 = v1639;
                            }
                            else
                            {
                                v1692 = true;
                                v1693 = loop_v1601;
                            }

                            v1748 = v1692;
                            v1749 = v1693;
                        }
                        else
                        {
                            const float v1702 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                            const float v1712 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                            const double v1714 = static_cast<double>(v1702);
                            const bool v1715 = std::isfinite(v1714);
                            const bool v1716 = (v1715 == true);
                            bool v1723;
                            if (v1716)
                            {
                                const double v1717 = static_cast<double>(v1712);
                                const bool v1718 = std::isfinite(v1717);
                                const bool v1719 = !v1718;
                                bool v1722;
                                if (v1719)
                                {
                                    v1722 = true;
                                }
                                else
                                {
                                    const bool v1720 = (v1712 < v1702);
                                    bool v1721;
                                    if (v1720)
                                    {
                                        v1721 = true;
                                    }
                                    else
                                    {
                                        v1721 = false;
                                    }

                                    v1722 = v1721;
                                }

                                v1723 = v1722;
                            }
                            else
                            {
                                v1723 = false;
                            }

                            const bool v1724 = (v1723 == true);
                            bool v1746;
                            size_t v1747;
                            if (v1724)
                            {
                                const float v1726 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1727 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1728 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1729 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1730 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]));
                                const size_t v1731 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]));
                                const float v1732 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1733 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const size_t v1734 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1601]);
                                const float v1736 = std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const float v1737 = std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const float v1738 = std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const float v1739 = std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const float v1740 = std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]));
                                const size_t v1741 = std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]));
                                const float v1742 = std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const float v1743 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const size_t v1744 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]);
                                const size_t v1745 = loop_v1601;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1736;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1737;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1738;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1739;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745])) = v1740;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745])) = v1741;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1742;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1743;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1745]) = v1744;
                                std::get<0>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1726;
                                std::get<1>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1727;
                                std::get<2>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1728;
                                std::get<3>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1729;
                                std::get<0>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604])) = v1730;
                                std::get<1>(std::get<4>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604])) = v1731;
                                std::get<5>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1732;
                                std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1733;
                                std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1604]) = v1734;
                                v1746 = false;
                                v1747 = v1604;
                            }
                            else
                            {
                                v1746 = true;
                                v1747 = loop_v1601;
                            }

                            v1748 = v1746;
                            v1749 = v1747;
                        }

                        v1750 = v1748;
                        v1751 = v1749;
                    }
                    else
                    {
                        v1750 = true;
                        v1751 = loop_v1601;
                    }

                    loop_v1601 = v1751;
                    if (v1750)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1752 = (loop_v1326 < input.m_tracking.m_budget);
        size_t v1753;
        if (v1752)
        {
            v1753 = loop_v1326;
        }
        else
        {
            v1753 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1754;
        loop_v1754 = 0;
        for (std::size_t v1755 = 0; v1755 < v1753; ++v1755)
        {
            const bool v1756 = (loop_v1754 < 256);
            bool v1796;
            size_t v1797;
            if (v1756)
            {
                const float v1785 = std::get<6>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[loop_v1754]);
                const double v1787 = static_cast<double>(v1785);
                const bool v1788 = std::isfinite(v1787);
                bool v1791;
                if (v1788)
                {
                    const bool v1789 = (0xa7c5acp-40f <= v1785);
                    bool v1790;
                    if (v1789)
                    {
                        v1790 = true;
                    }
                    else
                    {
                        v1790 = false;
                    }

                    v1791 = v1790;
                }
                else
                {
                    v1791 = false;
                }

                const bool v1792 = (v1791 == true);
                bool v1794;
                size_t v1795;
                if (v1792)
                {
                    const size_t v1793 = (static_cast<size_t>(loop_v1754) + static_cast<size_t>(1));
                    v1794 = false;
                    v1795 = v1793;
                }
                else
                {
                    v1794 = true;
                    v1795 = loop_v1754;
                }

                v1796 = v1794;
                v1797 = v1795;
            }
            else
            {
                v1796 = true;
                v1797 = loop_v1754;
            }

            loop_v1754 = v1797;
            if (v1796)
            {
                break;
            }
        }

        const size_t v1798 = loop_v1754;
        state.m_vocoder.m_tracker.m_model.m_count = v1798;
        struct loop_v1799_Type
        {
        };

        [[maybe_unused]] loop_v1799_Type loop_v1799;
        for (std::size_t v1800 = 0; v1800 < 256; ++v1800)
        {
            const size_t v1801 = 256;
            state.m_vocoder.m_tracker.m_previousToCurrent[v1800] = v1801;
        }

        const size_t v1819 = state.m_vocoder.m_tracker.m_model.m_count;
        struct loop_v1824_Type
        {
        };

        [[maybe_unused]] loop_v1824_Type loop_v1824;
        for (std::size_t v1825 = 0; v1825 < v1819; ++v1825)
        {
            const size_t v1856 = std::get<7>(state.m_vocoder.m_tracker.m_model.m_atoms.m_entries[v1825]);
            const bool v1857 = (v1856 < 256);
            if (v1857)
            {
                state.m_vocoder.m_tracker.m_previousToCurrent[v1856] = v1825;
            }
            else
            {
            }

        }

        struct loop_v1858_Type
        {
        };

        [[maybe_unused]] loop_v1858_Type loop_v1858;
        for (std::size_t v1859 = 0; v1859 < 9; ++v1859)
        {
            const size_t v1889 = std::get<1>(state.m_vocoder.m_voices[v1859]);
            const bool v1890 = (v1889 < 256);
            size_t v1892;
            if (v1890)
            {
                const size_t v1891 = state.m_vocoder.m_tracker.m_previousToCurrent[v1889];
                v1892 = v1891;
            }
            else
            {
                v1892 = 256;
            }

            const float v1893 = std::get<0>(input.m_controls[v1859]);
            const float v1894 = std::get<1>(input.m_controls[v1859]);
            const float v1895 = std::get<2>(input.m_controls[v1859]);
            const float v1896 = std::get<3>(input.m_controls[v1859]);
            const float v1897 = std::get<4>(input.m_controls[v1859]);
            const float v1898 = std::get<5>(input.m_controls[v1859]);
            std::get<0>(std::get<0>(state.m_vocoder.m_voices[v1859])) = v1893;
            std::get<1>(std::get<0>(state.m_vocoder.m_voices[v1859])) = v1894;
            std::get<2>(std::get<0>(state.m_vocoder.m_voices[v1859])) = v1895;
            std::get<3>(std::get<0>(state.m_vocoder.m_voices[v1859])) = v1896;
            std::get<4>(std::get<0>(state.m_vocoder.m_voices[v1859])) = v1897;
            std::get<5>(std::get<0>(state.m_vocoder.m_voices[v1859])) = v1898;
            std::get<1>(state.m_vocoder.m_voices[v1859]) = v1892;
        }

    }

};
