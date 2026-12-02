#pragma once

// Generated from DSP.SpectralModel.DeepVocoder.track. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "SpectralMatcher32.hpp"
struct DeepVocoderTracking32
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
                    std::array<std::tuple<float, float, float, float, std::tuple<float, size_t>, float, float, size_t>, 512> m_entries;
                } m_atoms;

                size_t m_count;
                std::array<float, 2048> m_residual;
                std::array<float, 2048> m_binLogFrequencies;
                std::array<bool, 256> m_claimed;
            } m_model;

            std::array<size_t, 256> m_previousToCurrent;
        } m_tracker;

        std::array<std::tuple<std::tuple<float, float, float, float, float, float>, size_t>, 9> m_voices;
    };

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
        const size_t v45 = state.m_tracker.m_model.m_count;
        struct loop_v49_Type
        {
        };

        [[maybe_unused]] loop_v49_Type loop_v49;
        for (std::size_t v50 = 0; v50 < v45; ++v50)
        {
            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v50]) = v50;
        }

        const size_t v90 = state.m_tracker.m_model.m_extraction.m_count;
        const bool v102 = (v90 < input.m_tracking.m_budget);
        size_t v103;
        if (v102)
        {
            v103 = v90;
        }
        else
        {
            v103 = input.m_tracking.m_budget;
        }

        const size_t v121 = state.m_tracker.m_model.m_count;
        const bool v125 = (input.m_tracking.m_budget < v90);
        size_t v126;
        if (v125)
        {
            v126 = v90;
        }
        else
        {
            v126 = 0;
        }

        const size_t v127 = (static_cast<size_t>(v126) / static_cast<size_t>(2));
        struct loop_v128_Type
        {
        };

        [[maybe_unused]] loop_v128_Type loop_v128;
        for (std::size_t v129 = 0; v129 < v127; ++v129)
        {
            const size_t v130 = (static_cast<size_t>(v129) + static_cast<size_t>(1));
            const size_t v131 = (static_cast<size_t>(v127) - static_cast<size_t>(v130));
            [[maybe_unused]] size_t loop_v132;
            loop_v132 = v131;
            for (std::size_t v133 = 0; v133 < 12; ++v133)
            {
                const size_t v134 = (static_cast<size_t>(loop_v132) * static_cast<size_t>(2));
                const size_t v135 = (static_cast<size_t>(v134) + static_cast<size_t>(1));
                const bool v136 = (v135 < v126);
                bool v197;
                size_t v198;
                if (v136)
                {
                    const size_t v137 = (static_cast<size_t>(v135) + static_cast<size_t>(1));
                    const bool v138 = (v137 < v126);
                    bool v195;
                    size_t v196;
                    if (v138)
                    {
                        const float v141 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                        const float v145 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v137]);
                        const bool v147 = (v145 < v141);
                        bool v148;
                        if (v147)
                        {
                            v148 = true;
                        }
                        else
                        {
                            v148 = false;
                        }

                        const bool v149 = (v148 == true);
                        size_t v150;
                        if (v149)
                        {
                            v150 = v137;
                        }
                        else
                        {
                            v150 = v135;
                        }

                        const float v153 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                        const float v157 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                        const bool v159 = (v157 < v153);
                        bool v160;
                        if (v159)
                        {
                            v160 = true;
                        }
                        else
                        {
                            v160 = false;
                        }

                        const bool v161 = (v160 == true);
                        bool v171;
                        size_t v172;
                        if (v161)
                        {
                            const float v163 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v164 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v165 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v167 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                            const float v168 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                            const float v169 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]);
                            const size_t v170 = loop_v132;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v170]) = v167;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v170]) = v168;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v170]) = v169;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]) = v163;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]) = v164;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v150]) = v165;
                            v171 = false;
                            v172 = v150;
                        }
                        else
                        {
                            v171 = true;
                            v172 = loop_v132;
                        }

                        v195 = v171;
                        v196 = v172;
                    }
                    else
                    {
                        const float v175 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                        const float v179 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                        const bool v181 = (v179 < v175);
                        bool v182;
                        if (v181)
                        {
                            v182 = true;
                        }
                        else
                        {
                            v182 = false;
                        }

                        const bool v183 = (v182 == true);
                        bool v193;
                        size_t v194;
                        if (v183)
                        {
                            const float v185 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v186 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v187 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v132]);
                            const float v189 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                            const float v190 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                            const float v191 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]);
                            const size_t v192 = loop_v132;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v192]) = v189;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v192]) = v190;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v192]) = v191;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]) = v185;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]) = v186;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v135]) = v187;
                            v193 = false;
                            v194 = v135;
                        }
                        else
                        {
                            v193 = true;
                            v194 = loop_v132;
                        }

                        v195 = v193;
                        v196 = v194;
                    }

                    v197 = v195;
                    v198 = v196;
                }
                else
                {
                    v197 = true;
                    v198 = loop_v132;
                }

                loop_v132 = v198;
                if (v197)
                {
                    break;
                }
            }

        }

        struct loop_v199_Type
        {
        };

        [[maybe_unused]] loop_v199_Type loop_v199;
        for (std::size_t v200 = 0; v200 < v126; ++v200)
        {
            const size_t v201 = (static_cast<size_t>(v200) + static_cast<size_t>(1));
            const size_t v202 = (static_cast<size_t>(v126) - static_cast<size_t>(v201));
            const bool v203 = (0 < v202);
            if (v203)
            {
                const float v205 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v206 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v207 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v209 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v202]);
                const float v210 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v202]);
                const float v211 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v202]);
                const size_t v212 = 0;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v212]) = v209;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v212]) = v210;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v212]) = v211;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v202]) = v205;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v202]) = v206;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v202]) = v207;
                [[maybe_unused]] size_t loop_v213;
                loop_v213 = 0;
                for (std::size_t v214 = 0; v214 < 12; ++v214)
                {
                    const size_t v215 = (static_cast<size_t>(loop_v213) * static_cast<size_t>(2));
                    const size_t v216 = (static_cast<size_t>(v215) + static_cast<size_t>(1));
                    const bool v217 = (v216 < v202);
                    bool v278;
                    size_t v279;
                    if (v217)
                    {
                        const size_t v218 = (static_cast<size_t>(v216) + static_cast<size_t>(1));
                        const bool v219 = (v218 < v202);
                        bool v276;
                        size_t v277;
                        if (v219)
                        {
                            const float v222 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]);
                            const float v226 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v218]);
                            const bool v228 = (v226 < v222);
                            bool v229;
                            if (v228)
                            {
                                v229 = true;
                            }
                            else
                            {
                                v229 = false;
                            }

                            const bool v230 = (v229 == true);
                            size_t v231;
                            if (v230)
                            {
                                v231 = v218;
                            }
                            else
                            {
                                v231 = v216;
                            }

                            const float v234 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                            const float v238 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]);
                            const bool v240 = (v238 < v234);
                            bool v241;
                            if (v240)
                            {
                                v241 = true;
                            }
                            else
                            {
                                v241 = false;
                            }

                            const bool v242 = (v241 == true);
                            bool v252;
                            size_t v253;
                            if (v242)
                            {
                                const float v244 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                                const float v245 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                                const float v246 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                                const float v248 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]);
                                const float v249 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]);
                                const float v250 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]);
                                const size_t v251 = loop_v213;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v251]) = v248;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v251]) = v249;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v251]) = v250;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]) = v244;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]) = v245;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v231]) = v246;
                                v252 = false;
                                v253 = v231;
                            }
                            else
                            {
                                v252 = true;
                                v253 = loop_v213;
                            }

                            v276 = v252;
                            v277 = v253;
                        }
                        else
                        {
                            const float v256 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                            const float v260 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]);
                            const bool v262 = (v260 < v256);
                            bool v263;
                            if (v262)
                            {
                                v263 = true;
                            }
                            else
                            {
                                v263 = false;
                            }

                            const bool v264 = (v263 == true);
                            bool v274;
                            size_t v275;
                            if (v264)
                            {
                                const float v266 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                                const float v267 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                                const float v268 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v213]);
                                const float v270 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]);
                                const float v271 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]);
                                const float v272 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]);
                                const size_t v273 = loop_v213;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v273]) = v270;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v273]) = v271;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v273]) = v272;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]) = v266;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]) = v267;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v216]) = v268;
                                v274 = false;
                                v275 = v216;
                            }
                            else
                            {
                                v274 = true;
                                v275 = loop_v213;
                            }

                            v276 = v274;
                            v277 = v275;
                        }

                        v278 = v276;
                        v279 = v277;
                    }
                    else
                    {
                        v278 = true;
                        v279 = loop_v213;
                    }

                    loop_v213 = v279;
                    if (v278)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const size_t v280 = (static_cast<size_t>(v103) / static_cast<size_t>(2));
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
                const bool v289 = (v288 < v103);
                bool v350;
                size_t v351;
                if (v289)
                {
                    const size_t v290 = (static_cast<size_t>(v288) + static_cast<size_t>(1));
                    const bool v291 = (v290 < v103);
                    bool v348;
                    size_t v349;
                    if (v291)
                    {
                        const float v293 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                        const float v297 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v290]);
                        const bool v300 = (v293 < v297);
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

                        const float v305 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                        const float v309 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                        const bool v312 = (v305 < v309);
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
                            const float v316 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v317 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v318 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v320 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const float v321 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const float v322 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]);
                            const size_t v323 = loop_v285;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v320;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v321;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v323]) = v322;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v316;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v317;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v303]) = v318;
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
                        const float v327 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                        const float v331 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                        const bool v334 = (v327 < v331);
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
                            const float v338 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v339 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v340 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v285]);
                            const float v342 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const float v343 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const float v344 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]);
                            const size_t v345 = loop_v285;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v342;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v343;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v345]) = v344;
                            std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v338;
                            std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v339;
                            std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v288]) = v340;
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
        for (std::size_t v353 = 0; v353 < v103; ++v353)
        {
            const size_t v354 = (static_cast<size_t>(v353) + static_cast<size_t>(1));
            const size_t v355 = (static_cast<size_t>(v103) - static_cast<size_t>(v354));
            const bool v356 = (0 < v355);
            if (v356)
            {
                const float v358 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v359 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v360 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[0]);
                const float v362 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                const float v363 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                const float v364 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]);
                const size_t v365 = 0;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v365]) = v362;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v365]) = v363;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v365]) = v364;
                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v358;
                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v359;
                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v355]) = v360;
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
                            const float v374 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                            const float v378 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v371]);
                            const bool v381 = (v374 < v378);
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

                            const float v386 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                            const float v390 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                            const bool v393 = (v386 < v390);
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
                                const float v397 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v398 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v399 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v401 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                                const float v402 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                                const float v403 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]);
                                const size_t v404 = loop_v366;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v404]) = v401;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v404]) = v402;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v404]) = v403;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]) = v397;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]) = v398;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v384]) = v399;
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
                            const float v408 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                            const float v412 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                            const bool v415 = (v408 < v412);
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
                                const float v419 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v420 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v421 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[loop_v366]);
                                const float v423 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                                const float v424 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                                const float v425 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]);
                                const size_t v426 = loop_v366;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v426]) = v423;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v426]) = v424;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v426]) = v425;
                                std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]) = v419;
                                std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]) = v420;
                                std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v369]) = v421;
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

        const size_t v433 = (static_cast<size_t>(v121) / static_cast<size_t>(2));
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
                const bool v442 = (v441 < v121);
                bool v563;
                size_t v564;
                if (v442)
                {
                    const size_t v443 = (static_cast<size_t>(v441) + static_cast<size_t>(1));
                    const bool v444 = (v443 < v121);
                    bool v561;
                    size_t v562;
                    if (v444)
                    {
                        const float v447 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                        const float v457 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v443]);
                        const bool v465 = (v447 < v457);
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
                        size_t v468;
                        if (v467)
                        {
                            v468 = v443;
                        }
                        else
                        {
                            v468 = v441;
                        }

                        const float v471 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                        const float v481 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                        const bool v489 = (v471 < v481);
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
                        bool v513;
                        size_t v514;
                        if (v491)
                        {
                            const float v493 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v494 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v495 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v496 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v497 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]));
                            const size_t v498 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]));
                            const float v499 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v500 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const size_t v501 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v503 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const float v504 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const float v505 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const float v506 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const float v507 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v468]));
                            const size_t v508 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v468]));
                            const float v509 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const float v510 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const size_t v511 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v468]);
                            const size_t v512 = loop_v438;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v503;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v504;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v505;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v506;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v512])) = v507;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v512])) = v508;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v509;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v510;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v512]) = v511;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v493;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v494;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v495;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v496;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v468])) = v497;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v468])) = v498;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v499;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v500;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v468]) = v501;
                            v513 = false;
                            v514 = v468;
                        }
                        else
                        {
                            v513 = true;
                            v514 = loop_v438;
                        }

                        v561 = v513;
                        v562 = v514;
                    }
                    else
                    {
                        const float v517 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                        const float v527 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                        const bool v535 = (v517 < v527);
                        bool v536;
                        if (v535)
                        {
                            v536 = true;
                        }
                        else
                        {
                            v536 = false;
                        }

                        const bool v537 = (v536 == true);
                        bool v559;
                        size_t v560;
                        if (v537)
                        {
                            const float v539 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v540 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v541 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v542 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v543 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]));
                            const size_t v544 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]));
                            const float v545 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v546 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const size_t v547 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v438]);
                            const float v549 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const float v550 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const float v551 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const float v552 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const float v553 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v441]));
                            const size_t v554 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v441]));
                            const float v555 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const float v556 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const size_t v557 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v441]);
                            const size_t v558 = loop_v438;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v549;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v550;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v551;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v552;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v558])) = v553;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v558])) = v554;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v555;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v556;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v558]) = v557;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v539;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v540;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v541;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v542;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v441])) = v543;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v441])) = v544;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v545;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v546;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v441]) = v547;
                            v559 = false;
                            v560 = v441;
                        }
                        else
                        {
                            v559 = true;
                            v560 = loop_v438;
                        }

                        v561 = v559;
                        v562 = v560;
                    }

                    v563 = v561;
                    v564 = v562;
                }
                else
                {
                    v563 = true;
                    v564 = loop_v438;
                }

                loop_v438 = v564;
                if (v563)
                {
                    break;
                }
            }

        }

        struct loop_v565_Type
        {
        };

        [[maybe_unused]] loop_v565_Type loop_v565;
        for (std::size_t v566 = 0; v566 < v121; ++v566)
        {
            const size_t v567 = (static_cast<size_t>(v566) + static_cast<size_t>(1));
            const size_t v568 = (static_cast<size_t>(v121) - static_cast<size_t>(v567));
            const bool v569 = (0 < v568);
            if (v569)
            {
                const float v571 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v572 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v573 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v574 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v575 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v576 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v577 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v578 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v579 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v581 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const float v582 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const float v583 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const float v584 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const float v585 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v568]));
                const size_t v586 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v568]));
                const float v587 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const float v588 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const size_t v589 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v568]);
                const size_t v590 = 0;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v581;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v582;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v583;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v584;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v590])) = v585;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v590])) = v586;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v587;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v588;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v590]) = v589;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v571;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v572;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v573;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v574;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v568])) = v575;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v568])) = v576;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v577;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v578;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v568]) = v579;
                [[maybe_unused]] size_t loop_v591;
                loop_v591 = 0;
                for (std::size_t v592 = 0; v592 < 12; ++v592)
                {
                    const size_t v593 = (static_cast<size_t>(loop_v591) * static_cast<size_t>(2));
                    const size_t v594 = (static_cast<size_t>(v593) + static_cast<size_t>(1));
                    const bool v595 = (v594 < v568);
                    bool v716;
                    size_t v717;
                    if (v595)
                    {
                        const size_t v596 = (static_cast<size_t>(v594) + static_cast<size_t>(1));
                        const bool v597 = (v596 < v568);
                        bool v714;
                        size_t v715;
                        if (v597)
                        {
                            const float v600 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                            const float v610 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v596]);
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

                            const float v624 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v634 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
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
                                const float v646 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v647 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v648 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v649 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v650 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                                const size_t v651 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                                const float v652 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v653 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const size_t v654 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v656 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const float v657 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const float v658 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const float v659 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const float v660 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v621]));
                                const size_t v661 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v621]));
                                const float v662 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const float v663 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const size_t v664 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v621]);
                                const size_t v665 = loop_v591;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v656;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v657;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v658;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v659;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v665])) = v660;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v665])) = v661;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v662;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v663;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v665]) = v664;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v646;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v647;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v648;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v649;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v621])) = v650;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v621])) = v651;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v652;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v653;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v621]) = v654;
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
                            const float v670 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                            const float v680 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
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
                                const float v692 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v693 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v694 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v695 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v696 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                                const size_t v697 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]));
                                const float v698 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v699 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const size_t v700 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v591]);
                                const float v702 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const float v703 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const float v704 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const float v705 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const float v706 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v594]));
                                const size_t v707 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v594]));
                                const float v708 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const float v709 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const size_t v710 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v594]);
                                const size_t v711 = loop_v591;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v702;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v703;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v704;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v705;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v711])) = v706;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v711])) = v707;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v708;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v709;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v711]) = v710;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v692;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v693;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v694;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v695;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v594])) = v696;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v594])) = v697;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v698;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v699;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v594]) = v700;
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
            else
            {
            }

        }

        struct loop_v718_Type
        {
        };

        [[maybe_unused]] loop_v718_Type loop_v718;
        for (std::size_t v719 = 0; v719 < v121; ++v719)
        {
            const float v742 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v719]);
            const float v748 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v719]);
            const float v750 = (1.0f / 0xc00000p-20f);
            std::get<0>(state.m_tracker.m_model.m_matcher.m_atoms[v719]) = v742;
            std::get<1>(state.m_tracker.m_model.m_matcher.m_atoms[v719]) = v748;
            std::get<2>(state.m_tracker.m_model.m_matcher.m_atoms[v719]) = v750;
        }

        struct loop_v751_Type
        {
        };

        [[maybe_unused]] loop_v751_Type loop_v751;
        for (std::size_t v752 = 0; v752 < v103; ++v752)
        {
            const float v774 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v752]);
            const float v775 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v752]);
            const double v777 = static_cast<double>(v774);
            const double v778 = std::log2(v777);
            const float v779 = static_cast<float>(v778);
            std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v752]) = v779;
            std::get<1>(state.m_tracker.m_model.m_matcher.m_peaks[v752]) = v775;
            const bool v780 = false;
            state.m_tracker.m_model.m_claimed[v752] = v780;
        }

        SpectralMatcher32::Input v781;
        v781.m_atoms = v121;
        v781.m_peaks = v103;
        SpectralMatcher32::Process(state.m_tracker.m_model.m_matcher, v781);
        struct loop_v782_Type
        {
        };

        [[maybe_unused]] loop_v782_Type loop_v782;
        for (std::size_t v783 = 0; v783 < v121; ++v783)
        {
            const float v805 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v783]);
            const float v806 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v783]);
            const float v808 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v783]);
            const float v809 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v783]));
            const size_t v810 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v783]));
            const float v811 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v783]);
            const float v812 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v783]);
            const size_t v813 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v783]);
            const size_t v835 = state.m_tracker.m_model.m_matcher.m_assignment[v783];
            const bool v836 = (v835 < v103);
            if (v836)
            {
                const float v858 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v835]);
                const float v859 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v835]);
                const float v860 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v835]);
                const float v882 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v835]);
                const bool v884 = true;
                state.m_tracker.m_model.m_claimed[v835] = v884;
                const bool v885 = (v812 <= v859);
                float v886;
                float v887;
                float v888;
                float v889;
                size_t v890;
                if (v885)
                {
                    v886 = v858;
                    v887 = v882;
                    v888 = v860;
                    v889 = 0.0f;
                    v890 = 0;
                }
                else
                {
                    v886 = v805;
                    v887 = v806;
                    v888 = v808;
                    v889 = v809;
                    v890 = v810;
                }

                const float v891 = (v886 - v811);
                const float v892 = (1.0f * v891);
                const float v893 = (v811 + v892);
                const bool v894 = (v812 < v859);
                float v895;
                if (v894)
                {
                    v895 = v13;
                }
                else
                {
                    v895 = v27;
                }

                const float v896 = (v859 - v812);
                const float v897 = (v895 * v896);
                const float v898 = (v812 + v897);
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v886;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v887;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v859;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v888;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v783])) = v889;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v783])) = v890;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v893;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v898;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v813;
            }
            else
            {
                const float v922 = std::get<2>(state.m_tracker.m_model.m_matcher.m_atoms[v783]);
                const float v923 = (v806 + v922);
                struct loop_v924_Type
                {
                    bool m_fst;
                    size_t m_snd;
                };

                [[maybe_unused]] loop_v924_Type loop_v924;
                loop_v924.m_fst = false;
                loop_v924.m_snd = 0;
                for (std::size_t v925 = 0; v925 < v103; ++v925)
                {
                    const bool v926 = (loop_v924.m_snd < 256);
                    bool v977;
                    bool v978;
                    size_t v979;
                    if (v926)
                    {
                        const float v948 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[loop_v924.m_snd]);
                        const float v949 = std::get<1>(state.m_tracker.m_model.m_matcher.m_peaks[loop_v924.m_snd]);
                        const bool v950 = (v923 < v948);
                        bool v974;
                        bool v975;
                        size_t v976;
                        if (v950)
                        {
                            v974 = true;
                            v975 = false;
                            v976 = loop_v924.m_snd;
                        }
                        else
                        {
                            const float v951 = (v948 - v806);
                            const bool v952 = (v951 < 0.0f);
                            float v954;
                            if (v952)
                            {
                                const float v953 = (-v951);
                                v954 = v953;
                            }
                            else
                            {
                                v954 = v951;
                            }

                            const bool v955 = (v922 < v954);
                            bool v956;
                            if (v955)
                            {
                                v956 = true;
                            }
                            else
                            {
                                v956 = false;
                            }

                            bool v960;
                            if (v956)
                            {
                                v960 = true;
                            }
                            else
                            {
                                const float v957 = (v949 / v812);
                                const bool v958 = (v957 < 0x83126fp-33f);
                                bool v959;
                                if (v958)
                                {
                                    v959 = true;
                                }
                                else
                                {
                                    v959 = false;
                                }

                                v960 = v959;
                            }

                            const bool v961 = (v960 == true);
                            float v968;
                            if (v961)
                            {
                                const float v962 = (-1.0f);
                                v968 = v962;
                            }
                            else
                            {
                                const bool v963 = (v922 <= 0.0f);
                                float v967;
                                if (v963)
                                {
                                    v967 = v949;
                                }
                                else
                                {
                                    const float v964 = (v954 / v922);
                                    const float v965 = (1.0f - v964);
                                    const float v966 = (v949 * v965);
                                    v967 = v966;
                                }

                                v968 = v967;
                            }

                            const bool v969 = (v812 < v968);
                            bool v971;
                            bool v972;
                            size_t v973;
                            if (v969)
                            {
                                v971 = true;
                                v972 = true;
                                v973 = loop_v924.m_snd;
                            }
                            else
                            {
                                const size_t v970 = (static_cast<size_t>(loop_v924.m_snd) + static_cast<size_t>(1));
                                v971 = false;
                                v972 = false;
                                v973 = v970;
                            }

                            v974 = v971;
                            v975 = v972;
                            v976 = v973;
                        }

                        v977 = v974;
                        v978 = v975;
                        v979 = v976;
                    }
                    else
                    {
                        v977 = true;
                        v978 = false;
                        v979 = loop_v924.m_snd;
                    }

                    loop_v924.m_fst = v978;
                    loop_v924.m_snd = v979;
                    if (v977)
                    {
                        break;
                    }
                }

                const bool v980 = (loop_v924.m_fst == true);
                float v987;
                float v988;
                if (v980)
                {
                    v987 = v811;
                    v988 = 0.0f;
                }
                else
                {
                    const float v981 = (v805 - v811);
                    const float v982 = (1.0f * v981);
                    const float v983 = (v811 + v982);
                    const float v984 = (0.0f - v812);
                    const float v985 = (v27 * v984);
                    const float v986 = (v812 + v985);
                    v987 = v983;
                    v988 = v986;
                }

                const float v989 = 0.0f;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v805;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v806;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v989;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v808;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v783])) = v809;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v783])) = v810;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v987;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v988;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v783]) = v813;
            }

        }

        [[maybe_unused]] size_t loop_v990;
        loop_v990 = v121;
        for (std::size_t v991 = 0; v991 < v103; ++v991)
        {
            const float v1013 = std::get<0>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v991]);
            const float v1014 = std::get<1>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v991]);
            const float v1015 = std::get<2>(state.m_tracker.m_model.m_extraction.m_peaks.m_entries[v991]);
            const bool v1037 = state.m_tracker.m_model.m_claimed[v991];
            const bool v1038 = !v1037;
            bool v1041;
            if (v1038)
            {
                const bool v1039 = (0xa7c5acp-40f <= v1014);
                bool v1040;
                if (v1039)
                {
                    v1040 = true;
                }
                else
                {
                    v1040 = false;
                }

                v1041 = v1040;
            }
            else
            {
                v1041 = false;
            }

            const bool v1042 = (v1041 == true);
            size_t v1081;
            if (v1042)
            {
                const bool v1043 = (loop_v990 < 512);
                size_t v1080;
                if (v1043)
                {
                    const float v1065 = std::get<0>(state.m_tracker.m_model.m_matcher.m_peaks[v991]);
                    const float v1067 = (v1014 - 0.0f);
                    const float v1068 = (v13 * v1067);
                    const float v1069 = (0.0f + v1068);
                    const bool v1070 = (0xa7c5acp-40f <= v1069);
                    float v1074;
                    if (v1070)
                    {
                        const float v1071 = (v1014 - 0.0f);
                        const float v1072 = (v13 * v1071);
                        const float v1073 = (0.0f + v1072);
                        v1074 = v1073;
                    }
                    else
                    {
                        v1074 = 0xa7c5acp-40f;
                    }

                    const size_t v1075 = loop_v990;
                    const float v1076 = 0.0f;
                    const size_t v1077 = 0;
                    const size_t v1078 = 256;
                    std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1013;
                    std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1065;
                    std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1014;
                    std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1015;
                    std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1075])) = v1076;
                    std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1075])) = v1077;
                    std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1013;
                    std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1074;
                    std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1075]) = v1078;
                    const size_t v1079 = (static_cast<size_t>(loop_v990) + static_cast<size_t>(1));
                    v1080 = v1079;
                }
                else
                {
                    v1080 = loop_v990;
                }

                v1081 = v1080;
            }
            else
            {
                v1081 = loop_v990;
            }

            loop_v990 = v1081;
        }

        const size_t v1082 = (static_cast<size_t>(loop_v990) / static_cast<size_t>(2));
        struct loop_v1083_Type
        {
        };

        [[maybe_unused]] loop_v1083_Type loop_v1083;
        for (std::size_t v1084 = 0; v1084 < v1082; ++v1084)
        {
            const size_t v1085 = (static_cast<size_t>(v1084) + static_cast<size_t>(1));
            const size_t v1086 = (static_cast<size_t>(v1082) - static_cast<size_t>(v1085));
            [[maybe_unused]] size_t loop_v1087;
            loop_v1087 = v1086;
            for (std::size_t v1088 = 0; v1088 < 12; ++v1088)
            {
                const size_t v1089 = (static_cast<size_t>(loop_v1087) * static_cast<size_t>(2));
                const size_t v1090 = (static_cast<size_t>(v1089) + static_cast<size_t>(1));
                const bool v1091 = (v1090 < loop_v990);
                bool v1236;
                size_t v1237;
                if (v1091)
                {
                    const size_t v1092 = (static_cast<size_t>(v1090) + static_cast<size_t>(1));
                    const bool v1093 = (v1092 < loop_v990);
                    bool v1234;
                    size_t v1235;
                    if (v1093)
                    {
                        const float v1102 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                        const float v1112 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1092]);
                        const double v1114 = static_cast<double>(v1102);
                        const bool v1115 = std::isfinite(v1114);
                        const bool v1116 = (v1115 == true);
                        bool v1123;
                        if (v1116)
                        {
                            const double v1117 = static_cast<double>(v1112);
                            const bool v1118 = std::isfinite(v1117);
                            const bool v1119 = !v1118;
                            bool v1122;
                            if (v1119)
                            {
                                v1122 = true;
                            }
                            else
                            {
                                const bool v1120 = (v1112 < v1102);
                                bool v1121;
                                if (v1120)
                                {
                                    v1121 = true;
                                }
                                else
                                {
                                    v1121 = false;
                                }

                                v1122 = v1121;
                            }

                            v1123 = v1122;
                        }
                        else
                        {
                            v1123 = false;
                        }

                        const bool v1124 = (v1123 == true);
                        size_t v1125;
                        if (v1124)
                        {
                            v1125 = v1092;
                        }
                        else
                        {
                            v1125 = v1090;
                        }

                        const float v1134 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                        const float v1144 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                        const double v1146 = static_cast<double>(v1134);
                        const bool v1147 = std::isfinite(v1146);
                        const bool v1148 = (v1147 == true);
                        bool v1155;
                        if (v1148)
                        {
                            const double v1149 = static_cast<double>(v1144);
                            const bool v1150 = std::isfinite(v1149);
                            const bool v1151 = !v1150;
                            bool v1154;
                            if (v1151)
                            {
                                v1154 = true;
                            }
                            else
                            {
                                const bool v1152 = (v1144 < v1134);
                                bool v1153;
                                if (v1152)
                                {
                                    v1153 = true;
                                }
                                else
                                {
                                    v1153 = false;
                                }

                                v1154 = v1153;
                            }

                            v1155 = v1154;
                        }
                        else
                        {
                            v1155 = false;
                        }

                        const bool v1156 = (v1155 == true);
                        bool v1178;
                        size_t v1179;
                        if (v1156)
                        {
                            const float v1158 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1159 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1160 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1161 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1162 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]));
                            const size_t v1163 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]));
                            const float v1164 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1165 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const size_t v1166 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1168 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const float v1169 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const float v1170 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const float v1171 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const float v1172 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1125]));
                            const size_t v1173 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1125]));
                            const float v1174 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const float v1175 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const size_t v1176 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1125]);
                            const size_t v1177 = loop_v1087;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1168;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1169;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1170;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1171;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1177])) = v1172;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1177])) = v1173;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1174;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1175;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1177]) = v1176;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1158;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1159;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1160;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1161;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1125])) = v1162;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1125])) = v1163;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1164;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1165;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1125]) = v1166;
                            v1178 = false;
                            v1179 = v1125;
                        }
                        else
                        {
                            v1178 = true;
                            v1179 = loop_v1087;
                        }

                        v1234 = v1178;
                        v1235 = v1179;
                    }
                    else
                    {
                        const float v1188 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                        const float v1198 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                        const double v1200 = static_cast<double>(v1188);
                        const bool v1201 = std::isfinite(v1200);
                        const bool v1202 = (v1201 == true);
                        bool v1209;
                        if (v1202)
                        {
                            const double v1203 = static_cast<double>(v1198);
                            const bool v1204 = std::isfinite(v1203);
                            const bool v1205 = !v1204;
                            bool v1208;
                            if (v1205)
                            {
                                v1208 = true;
                            }
                            else
                            {
                                const bool v1206 = (v1198 < v1188);
                                bool v1207;
                                if (v1206)
                                {
                                    v1207 = true;
                                }
                                else
                                {
                                    v1207 = false;
                                }

                                v1208 = v1207;
                            }

                            v1209 = v1208;
                        }
                        else
                        {
                            v1209 = false;
                        }

                        const bool v1210 = (v1209 == true);
                        bool v1232;
                        size_t v1233;
                        if (v1210)
                        {
                            const float v1212 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1213 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1214 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1215 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1216 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]));
                            const size_t v1217 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]));
                            const float v1218 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1219 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const size_t v1220 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1087]);
                            const float v1222 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const float v1223 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const float v1224 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const float v1225 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const float v1226 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1090]));
                            const size_t v1227 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1090]));
                            const float v1228 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const float v1229 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const size_t v1230 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1090]);
                            const size_t v1231 = loop_v1087;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1222;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1223;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1224;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1225;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1231])) = v1226;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1231])) = v1227;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1228;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1229;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1231]) = v1230;
                            std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1212;
                            std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1213;
                            std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1214;
                            std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1215;
                            std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1090])) = v1216;
                            std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1090])) = v1217;
                            std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1218;
                            std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1219;
                            std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1090]) = v1220;
                            v1232 = false;
                            v1233 = v1090;
                        }
                        else
                        {
                            v1232 = true;
                            v1233 = loop_v1087;
                        }

                        v1234 = v1232;
                        v1235 = v1233;
                    }

                    v1236 = v1234;
                    v1237 = v1235;
                }
                else
                {
                    v1236 = true;
                    v1237 = loop_v1087;
                }

                loop_v1087 = v1237;
                if (v1236)
                {
                    break;
                }
            }

        }

        const size_t v1238 = loop_v990;
        struct loop_v1239_Type
        {
        };

        [[maybe_unused]] loop_v1239_Type loop_v1239;
        for (std::size_t v1240 = 0; v1240 < v1238; ++v1240)
        {
            const size_t v1241 = (static_cast<size_t>(v1240) + static_cast<size_t>(1));
            const size_t v1242 = (static_cast<size_t>(loop_v990) - static_cast<size_t>(v1241));
            const bool v1243 = (0 < v1242);
            if (v1243)
            {
                const float v1245 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1246 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1247 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1248 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1249 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const size_t v1250 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[0]));
                const float v1251 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1252 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const size_t v1253 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[0]);
                const float v1255 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const float v1256 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const float v1257 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const float v1258 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const float v1259 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1242]));
                const size_t v1260 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1242]));
                const float v1261 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const float v1262 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const size_t v1263 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1242]);
                const size_t v1264 = 0;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1255;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1256;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1257;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1258;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1264])) = v1259;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1264])) = v1260;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1261;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1262;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1264]) = v1263;
                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1245;
                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1246;
                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1247;
                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1248;
                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1242])) = v1249;
                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1242])) = v1250;
                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1251;
                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1252;
                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1242]) = v1253;
                [[maybe_unused]] size_t loop_v1265;
                loop_v1265 = 0;
                for (std::size_t v1266 = 0; v1266 < 12; ++v1266)
                {
                    const size_t v1267 = (static_cast<size_t>(loop_v1265) * static_cast<size_t>(2));
                    const size_t v1268 = (static_cast<size_t>(v1267) + static_cast<size_t>(1));
                    const bool v1269 = (v1268 < v1242);
                    bool v1414;
                    size_t v1415;
                    if (v1269)
                    {
                        const size_t v1270 = (static_cast<size_t>(v1268) + static_cast<size_t>(1));
                        const bool v1271 = (v1270 < v1242);
                        bool v1412;
                        size_t v1413;
                        if (v1271)
                        {
                            const float v1280 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                            const float v1290 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1270]);
                            const double v1292 = static_cast<double>(v1280);
                            const bool v1293 = std::isfinite(v1292);
                            const bool v1294 = (v1293 == true);
                            bool v1301;
                            if (v1294)
                            {
                                const double v1295 = static_cast<double>(v1290);
                                const bool v1296 = std::isfinite(v1295);
                                const bool v1297 = !v1296;
                                bool v1300;
                                if (v1297)
                                {
                                    v1300 = true;
                                }
                                else
                                {
                                    const bool v1298 = (v1290 < v1280);
                                    bool v1299;
                                    if (v1298)
                                    {
                                        v1299 = true;
                                    }
                                    else
                                    {
                                        v1299 = false;
                                    }

                                    v1300 = v1299;
                                }

                                v1301 = v1300;
                            }
                            else
                            {
                                v1301 = false;
                            }

                            const bool v1302 = (v1301 == true);
                            size_t v1303;
                            if (v1302)
                            {
                                v1303 = v1270;
                            }
                            else
                            {
                                v1303 = v1268;
                            }

                            const float v1312 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                            const float v1322 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                            const double v1324 = static_cast<double>(v1312);
                            const bool v1325 = std::isfinite(v1324);
                            const bool v1326 = (v1325 == true);
                            bool v1333;
                            if (v1326)
                            {
                                const double v1327 = static_cast<double>(v1322);
                                const bool v1328 = std::isfinite(v1327);
                                const bool v1329 = !v1328;
                                bool v1332;
                                if (v1329)
                                {
                                    v1332 = true;
                                }
                                else
                                {
                                    const bool v1330 = (v1322 < v1312);
                                    bool v1331;
                                    if (v1330)
                                    {
                                        v1331 = true;
                                    }
                                    else
                                    {
                                        v1331 = false;
                                    }

                                    v1332 = v1331;
                                }

                                v1333 = v1332;
                            }
                            else
                            {
                                v1333 = false;
                            }

                            const bool v1334 = (v1333 == true);
                            bool v1356;
                            size_t v1357;
                            if (v1334)
                            {
                                const float v1336 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1337 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1338 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1339 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1340 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]));
                                const size_t v1341 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]));
                                const float v1342 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1343 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const size_t v1344 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1346 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const float v1347 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const float v1348 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const float v1349 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const float v1350 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1303]));
                                const size_t v1351 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1303]));
                                const float v1352 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const float v1353 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const size_t v1354 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1303]);
                                const size_t v1355 = loop_v1265;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1346;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1347;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1348;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1349;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1355])) = v1350;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1355])) = v1351;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1352;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1353;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1355]) = v1354;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1336;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1337;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1338;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1339;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1303])) = v1340;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1303])) = v1341;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1342;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1343;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1303]) = v1344;
                                v1356 = false;
                                v1357 = v1303;
                            }
                            else
                            {
                                v1356 = true;
                                v1357 = loop_v1265;
                            }

                            v1412 = v1356;
                            v1413 = v1357;
                        }
                        else
                        {
                            const float v1366 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                            const float v1376 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                            const double v1378 = static_cast<double>(v1366);
                            const bool v1379 = std::isfinite(v1378);
                            const bool v1380 = (v1379 == true);
                            bool v1387;
                            if (v1380)
                            {
                                const double v1381 = static_cast<double>(v1376);
                                const bool v1382 = std::isfinite(v1381);
                                const bool v1383 = !v1382;
                                bool v1386;
                                if (v1383)
                                {
                                    v1386 = true;
                                }
                                else
                                {
                                    const bool v1384 = (v1376 < v1366);
                                    bool v1385;
                                    if (v1384)
                                    {
                                        v1385 = true;
                                    }
                                    else
                                    {
                                        v1385 = false;
                                    }

                                    v1386 = v1385;
                                }

                                v1387 = v1386;
                            }
                            else
                            {
                                v1387 = false;
                            }

                            const bool v1388 = (v1387 == true);
                            bool v1410;
                            size_t v1411;
                            if (v1388)
                            {
                                const float v1390 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1391 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1392 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1393 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1394 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]));
                                const size_t v1395 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]));
                                const float v1396 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1397 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const size_t v1398 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1265]);
                                const float v1400 = std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const float v1401 = std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const float v1402 = std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const float v1403 = std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const float v1404 = std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1268]));
                                const size_t v1405 = std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1268]));
                                const float v1406 = std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const float v1407 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const size_t v1408 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1268]);
                                const size_t v1409 = loop_v1265;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1400;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1401;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1402;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1403;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1409])) = v1404;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1409])) = v1405;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1406;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1407;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1409]) = v1408;
                                std::get<0>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1390;
                                std::get<1>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1391;
                                std::get<2>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1392;
                                std::get<3>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1393;
                                std::get<0>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1268])) = v1394;
                                std::get<1>(std::get<4>(state.m_tracker.m_model.m_atoms.m_entries[v1268])) = v1395;
                                std::get<5>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1396;
                                std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1397;
                                std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1268]) = v1398;
                                v1410 = false;
                                v1411 = v1268;
                            }
                            else
                            {
                                v1410 = true;
                                v1411 = loop_v1265;
                            }

                            v1412 = v1410;
                            v1413 = v1411;
                        }

                        v1414 = v1412;
                        v1415 = v1413;
                    }
                    else
                    {
                        v1414 = true;
                        v1415 = loop_v1265;
                    }

                    loop_v1265 = v1415;
                    if (v1414)
                    {
                        break;
                    }
                }

            }
            else
            {
            }

        }

        const bool v1416 = (loop_v990 < input.m_tracking.m_budget);
        size_t v1417;
        if (v1416)
        {
            v1417 = loop_v990;
        }
        else
        {
            v1417 = input.m_tracking.m_budget;
        }

        [[maybe_unused]] size_t loop_v1418;
        loop_v1418 = 0;
        for (std::size_t v1419 = 0; v1419 < v1417; ++v1419)
        {
            const bool v1420 = (loop_v1418 < 256);
            bool v1460;
            size_t v1461;
            if (v1420)
            {
                const float v1449 = std::get<6>(state.m_tracker.m_model.m_atoms.m_entries[loop_v1418]);
                const double v1451 = static_cast<double>(v1449);
                const bool v1452 = std::isfinite(v1451);
                bool v1455;
                if (v1452)
                {
                    const bool v1453 = (0xa7c5acp-40f <= v1449);
                    bool v1454;
                    if (v1453)
                    {
                        v1454 = true;
                    }
                    else
                    {
                        v1454 = false;
                    }

                    v1455 = v1454;
                }
                else
                {
                    v1455 = false;
                }

                const bool v1456 = (v1455 == true);
                bool v1458;
                size_t v1459;
                if (v1456)
                {
                    const size_t v1457 = (static_cast<size_t>(loop_v1418) + static_cast<size_t>(1));
                    v1458 = false;
                    v1459 = v1457;
                }
                else
                {
                    v1458 = true;
                    v1459 = loop_v1418;
                }

                v1460 = v1458;
                v1461 = v1459;
            }
            else
            {
                v1460 = true;
                v1461 = loop_v1418;
            }

            loop_v1418 = v1461;
            if (v1460)
            {
                break;
            }
        }

        const size_t v1462 = loop_v1418;
        state.m_tracker.m_model.m_count = v1462;
        struct loop_v1463_Type
        {
        };

        [[maybe_unused]] loop_v1463_Type loop_v1463;
        for (std::size_t v1464 = 0; v1464 < 256; ++v1464)
        {
            const size_t v1465 = 256;
            state.m_tracker.m_previousToCurrent[v1464] = v1465;
        }

        const size_t v1483 = state.m_tracker.m_model.m_count;
        struct loop_v1488_Type
        {
        };

        [[maybe_unused]] loop_v1488_Type loop_v1488;
        for (std::size_t v1489 = 0; v1489 < v1483; ++v1489)
        {
            const size_t v1520 = std::get<7>(state.m_tracker.m_model.m_atoms.m_entries[v1489]);
            const bool v1521 = (v1520 < 256);
            if (v1521)
            {
                state.m_tracker.m_previousToCurrent[v1520] = v1489;
            }
            else
            {
            }

        }

        struct loop_v1522_Type
        {
        };

        [[maybe_unused]] loop_v1522_Type loop_v1522;
        for (std::size_t v1523 = 0; v1523 < 9; ++v1523)
        {
            const size_t v1553 = std::get<1>(state.m_voices[v1523]);
            const bool v1554 = (v1553 < 256);
            size_t v1556;
            if (v1554)
            {
                const size_t v1555 = state.m_tracker.m_previousToCurrent[v1553];
                v1556 = v1555;
            }
            else
            {
                v1556 = 256;
            }

            const float v1557 = std::get<0>(input.m_controls[v1523]);
            const float v1558 = std::get<1>(input.m_controls[v1523]);
            const float v1559 = std::get<2>(input.m_controls[v1523]);
            const float v1560 = std::get<3>(input.m_controls[v1523]);
            const float v1561 = std::get<4>(input.m_controls[v1523]);
            const float v1562 = std::get<5>(input.m_controls[v1523]);
            std::get<0>(std::get<0>(state.m_voices[v1523])) = v1557;
            std::get<1>(std::get<0>(state.m_voices[v1523])) = v1558;
            std::get<2>(std::get<0>(state.m_voices[v1523])) = v1559;
            std::get<3>(std::get<0>(state.m_voices[v1523])) = v1560;
            std::get<4>(std::get<0>(state.m_voices[v1523])) = v1561;
            std::get<5>(std::get<0>(state.m_voices[v1523])) = v1562;
            std::get<1>(state.m_voices[v1523]) = v1556;
        }

    }

};
