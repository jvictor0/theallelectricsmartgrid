#pragma once

// Generated from DSP.Resynthesis.FrameRuntime.run64. Do not edit.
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

struct ResynthesisFrame64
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

        std::array<double, 4> m_slewUp;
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
                const double v3 = input.m_slewUp[v2];
                state.m_slew[v2] = v3;
            }

            state.m_previousTransform.FFT();
            const size_t v4 = input.m_frame.m_count;
            struct loop_v5_Type
            {
            };

            [[maybe_unused]] loop_v5_Type loop_v5;
            for (std::size_t v6 = 0; v6 < v4; ++v6)
            {
                struct loop_v7_Type
                {
                };

                [[maybe_unused]] loop_v7_Type loop_v7;
                for (std::size_t v8 = 0; v8 < 2047; ++v8)
                {
                    const size_t v11 = (static_cast<size_t>(v8) + static_cast<size_t>(1));
                    const double v13 = state.m_previousTransform.m_analysis.m_real[v11][v6];
                    const size_t v14 = (static_cast<size_t>(v8) + static_cast<size_t>(1));
                    const double v16 = state.m_previousTransform.m_analysis.m_imag[v14][v6];
                    const double v17 = (v13 * v13);
                    const double v18 = (v16 * v16);
                    const double v19 = (v17 + v18);
                    const double v20 = std::sqrt(v19);
                    const double v21 = (Math::ATan2(v16, v13) / 0x1921FB54442D18p-50);
                    const size_t v22 = (static_cast<size_t>(v8) + static_cast<size_t>(1));
                    const size_t v23 = (static_cast<size_t>(v8) + static_cast<size_t>(1));
                    state.m_previousMagnitude[v22][v6] = v20;
                    state.m_previousPhase[v23][v6] = v21;
                }

            }

            state.m_transform.FFT();
            const size_t v24 = input.m_frame.m_count;
            struct loop_v25_Type
            {
            };

            [[maybe_unused]] loop_v25_Type loop_v25;
            for (std::size_t v26 = 0; v26 < v24; ++v26)
            {
                const double v60 = state.m_slew[v26];
                const bool v61 = (0x10000000000000p-53 <= v60);
                if (v61)
                {
                    struct loop_v62_Type
                    {
                    };

                    [[maybe_unused]] loop_v62_Type loop_v62;
                    for (std::size_t v63 = 0; v63 < 2047; ++v63)
                    {
                        const size_t v66 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const double v68 = state.m_transform.m_analysis.m_real[v66][v26];
                        const size_t v69 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const double v71 = state.m_transform.m_analysis.m_imag[v69][v26];
                        const double v72 = (v68 * v68);
                        const double v73 = (v71 * v71);
                        const double v74 = (v72 + v73);
                        const double v75 = std::sqrt(v74);
                        const double v76 = (Math::ATan2(v71, v68) / 0x1921FB54442D18p-50);
                        const size_t v110 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const double v112 = state.m_previousPhase[v110][v26];
                        const size_t v113 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const size_t v114 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const size_t v115 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const size_t v116 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const double v117 = static_cast<double>(v116);
                        const double v118 = (v117 / 0x10000000000000p-40);
                        const double v119 = (v76 - v112);
                        const double v120 = (v118 * 0x10000000000000p-42);
                        const double v121 = (v119 - v120);
                        const double v122 = std::floor(v121);
                        const double v123 = (v121 - v122);
                        const bool v124 = (0x10000000000000p-53 < v123);
                        double v126;
                        if (v124)
                        {
                            const double v125 = (v123 - 1.0);
                            v126 = v125;
                        }
                        else
                        {
                            v126 = v123;
                        }

                        const double v127 = (v126 / 0x10000000000000p-42);
                        const double v128 = (v127 + v118);
                        state.m_analysisMagnitude[v113][v26] = v75;
                        state.m_analysisPhase[v114][v26] = v76;
                        state.m_omega[v115][v26] = v128;
                        const size_t v162 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const double v164 = state.m_synthesisMagnitude[v162][v26];
                        const size_t v165 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const bool v166 = (v164 < v75);
                        double v170;
                        if (v166)
                        {
                            const double v167 = (v75 - v164);
                            const double v168 = (v167 * 1.0);
                            const double v169 = (v164 + v168);
                            v170 = v169;
                        }
                        else
                        {
                            v170 = v75;
                        }

                        state.m_synthesisMagnitude[v165][v26] = v170;
                    }

                }
                else
                {
                    const bool v171 = (v60 < 0x1fef9db22d0e56p-54);
                    double v172;
                    if (v171)
                    {
                        v172 = v60;
                    }
                    else
                    {
                        v172 = 0x1fef9db22d0e56p-54;
                    }

                    const double v173 = (v172 * 0x1921fb54442d18p-50);
                    const bool v174 = (v173 <= 0x1999999999999ap-57);
                    double v216;
                    if (v174)
                    {
                        const double v175 = (-1.0);
                        const double v176 = (v175 / 0x18000000000000p-48);
                        const double v177 = (v176 * v173);
                        const double v178 = (1.0 / 0x18000000000000p-50);
                        const double v179 = (v177 + v178);
                        const double v180 = (v179 * v173);
                        const double v181 = (v180 - 0x10000000000000p-53);
                        const double v182 = (v181 * v173);
                        const double v183 = (v182 + 1.0);
                        const double v184 = (v173 * v183);
                        v216 = v184;
                    }
                    else
                    {
                        const double v185 = (v173 * 0x10000000000000p-55);
                        const double v186 = (-1.0);
                        const double v187 = (v186 / 0x16800000000000p-43);
                        const double v188 = (v187 * v185);
                        const double v189 = (1.0 / 0x1e000000000000p-46);
                        const double v190 = (v188 + v189);
                        const double v191 = (v190 * v185);
                        const double v192 = (1.0 / 0x18000000000000p-48);
                        const double v193 = (v191 - v192);
                        const double v194 = (v193 * v185);
                        const double v195 = (1.0 / 0x18000000000000p-50);
                        const double v196 = (v194 + v195);
                        const double v197 = (v196 * v185);
                        const double v198 = (v197 - 0x10000000000000p-53);
                        const double v199 = (v198 * v185);
                        const double v200 = (v199 + 1.0);
                        const double v201 = (v185 * v200);
                        const double v202 = (0x10000000000000p-51 - v201);
                        const double v203 = (v201 * v202);
                        const double v204 = (0x10000000000000p-51 - v201);
                        const double v205 = (v201 * v204);
                        const double v206 = (0x10000000000000p-51 - v205);
                        const double v207 = (v203 * v206);
                        const double v208 = (0x10000000000000p-51 - v201);
                        const double v209 = (v201 * v208);
                        const double v210 = (0x10000000000000p-51 - v201);
                        const double v211 = (v201 * v210);
                        const double v212 = (0x10000000000000p-51 - v211);
                        const double v213 = (v209 * v212);
                        const double v214 = (0x10000000000000p-51 - v213);
                        const double v215 = (v207 * v214);
                        v216 = v215;
                    }

                    struct loop_v217_Type
                    {
                    };

                    [[maybe_unused]] loop_v217_Type loop_v217;
                    for (std::size_t v218 = 0; v218 < 2047; ++v218)
                    {
                        const size_t v221 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const double v223 = state.m_transform.m_analysis.m_real[v221][v26];
                        const size_t v224 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const double v226 = state.m_transform.m_analysis.m_imag[v224][v26];
                        const double v227 = (v223 * v223);
                        const double v228 = (v226 * v226);
                        const double v229 = (v227 + v228);
                        const double v230 = std::sqrt(v229);
                        const double v231 = (Math::ATan2(v226, v223) / 0x1921FB54442D18p-50);
                        const size_t v265 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const double v267 = state.m_previousPhase[v265][v26];
                        const size_t v268 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const size_t v269 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const size_t v270 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const size_t v271 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const double v272 = static_cast<double>(v271);
                        const double v273 = (v272 / 0x10000000000000p-40);
                        const double v274 = (v231 - v267);
                        const double v275 = (v273 * 0x10000000000000p-42);
                        const double v276 = (v274 - v275);
                        const double v277 = std::floor(v276);
                        const double v278 = (v276 - v277);
                        const bool v279 = (0x10000000000000p-53 < v278);
                        double v281;
                        if (v279)
                        {
                            const double v280 = (v278 - 1.0);
                            v281 = v280;
                        }
                        else
                        {
                            v281 = v278;
                        }

                        const double v282 = (v281 / 0x10000000000000p-42);
                        const double v283 = (v282 + v273);
                        state.m_analysisMagnitude[v268][v26] = v230;
                        state.m_analysisPhase[v269][v26] = v231;
                        state.m_omega[v270][v26] = v283;
                        const size_t v317 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const double v319 = state.m_synthesisMagnitude[v317][v26];
                        const size_t v320 = (static_cast<size_t>(v218) + static_cast<size_t>(1));
                        const bool v321 = (v319 < v230);
                        double v325;
                        if (v321)
                        {
                            const double v322 = (v230 - v319);
                            const double v323 = (v322 * v216);
                            const double v324 = (v319 + v323);
                            v325 = v324;
                        }
                        else
                        {
                            v325 = v230;
                        }

                        state.m_synthesisMagnitude[v320][v26] = v325;
                    }

                }

            }

            const size_t v326 = input.m_frame.m_count;
            struct loop_v327_Type
            {
            };

            [[maybe_unused]] loop_v327_Type loop_v327;
            for (std::size_t v328 = 0; v328 < v326; ++v328)
            {
                const size_t v329 = 0;
                state.m_graph.m_size[v328] = v329;
                [[maybe_unused]] double loop_v330;
                loop_v330 = 0.0;
                for (std::size_t v331 = 0; v331 < 2047; ++v331)
                {
                    const size_t v365 = (static_cast<size_t>(v331) + static_cast<size_t>(1));
                    const double v367 = state.m_analysisMagnitude[v365][v328];
                    const size_t v401 = (static_cast<size_t>(v331) + static_cast<size_t>(1));
                    const double v403 = state.m_previousMagnitude[v401][v328];
                    const bool v404 = (loop_v330 <= v367);
                    double v405;
                    if (v404)
                    {
                        v405 = v367;
                    }
                    else
                    {
                        v405 = loop_v330;
                    }

                    const bool v406 = (v405 <= v403);
                    double v409;
                    if (v406)
                    {
                        v409 = v403;
                    }
                    else
                    {
                        const bool v407 = (loop_v330 <= v367);
                        double v408;
                        if (v407)
                        {
                            v408 = v367;
                        }
                        else
                        {
                            v408 = loop_v330;
                        }

                        v409 = v408;
                    }

                    loop_v330 = v409;
                }

                const bool v410 = (input.m_schmitt == true);
                double v411;
                if (v410)
                {
                    v411 = 0x10763f01e8e5aep-64;
                }
                else
                {
                    v411 = input.m_fixedFloor;
                }

                const double v412 = (loop_v330 * v411);
                const double v413 = (loop_v330 * 0x10624dd2f1a9fcp-62);
                struct loop_v414_Type
                {
                };

                [[maybe_unused]] loop_v414_Type loop_v414;
                for (std::size_t v415 = 0; v415 < 2047; ++v415)
                {
                    const size_t v449 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                    const double v451 = state.m_analysisMagnitude[v449][v328];
                    const size_t v460 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                    const unsigned v461 = state.m_graph.m_gates[v328][v460];
                    const size_t v462 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                    const bool v463 = (input.m_schmitt == true);
                    unsigned v473;
                    if (v463)
                    {
                        const bool v464 = (v451 <= 0.0);
                        unsigned v470;
                        if (v464)
                        {
                            v470 = 0u;
                        }
                        else
                        {
                            const bool v465 = (v451 < v412);
                            unsigned v469;
                            if (v465)
                            {
                                v469 = 0u;
                            }
                            else
                            {
                                unsigned v468;
                                if (v461 == 0u)
                                {
                                    const bool v466 = (v413 < v451);
                                    unsigned v467;
                                    if (v466)
                                    {
                                        v467 = 1u;
                                    }
                                    else
                                    {
                                        v467 = 0u;
                                    }

                                    v468 = v467;
                                }
                                else
                                {
                                    if (v461 == 1u)
                                    {
                                    }
                                    else
                                    {
                                    }

                                    v468 = 2u;
                                }

                                v469 = v468;
                            }

                            v470 = v469;
                        }

                        v473 = v470;
                    }
                    else
                    {
                        const bool v471 = (v451 < v412);
                        unsigned v472;
                        if (v471)
                        {
                            v472 = 0u;
                        }
                        else
                        {
                            v472 = 2u;
                        }

                        v473 = v472;
                    }

                    state.m_graph.m_gates[v328][v462] = v473;
                    const bool v474 = (input.m_schmitt == true);
                    unsigned v484;
                    if (v474)
                    {
                        const bool v475 = (v451 <= 0.0);
                        unsigned v481;
                        if (v475)
                        {
                            v481 = 0u;
                        }
                        else
                        {
                            const bool v476 = (v451 < v412);
                            unsigned v480;
                            if (v476)
                            {
                                v480 = 0u;
                            }
                            else
                            {
                                unsigned v479;
                                if (v461 == 0u)
                                {
                                    const bool v477 = (v413 < v451);
                                    unsigned v478;
                                    if (v477)
                                    {
                                        v478 = 1u;
                                    }
                                    else
                                    {
                                        v478 = 0u;
                                    }

                                    v479 = v478;
                                }
                                else
                                {
                                    if (v461 == 1u)
                                    {
                                    }
                                    else
                                    {
                                    }

                                    v479 = 2u;
                                }

                                v480 = v479;
                            }

                            v481 = v480;
                        }

                        v484 = v481;
                    }
                    else
                    {
                        const bool v482 = (v451 < v412);
                        unsigned v483;
                        if (v482)
                        {
                            v483 = 0u;
                        }
                        else
                        {
                            v483 = 2u;
                        }

                        v484 = v483;
                    }

                    if (v484 == 0u)
                    {
                        const std::uint64_t v485 = (state.m_rng[v328] + static_cast<std::uint64_t>(11400714819323198485ULL));
                        const std::uint64_t v486 = (v485 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                        const std::uint64_t v487 = (v485 ^ v486);
                        const std::uint64_t v488 = (v487 * static_cast<std::uint64_t>(13787848793156543929ULL));
                        const std::uint64_t v489 = (v488 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                        const std::uint64_t v490 = (v488 ^ v489);
                        const std::uint64_t v491 = (v490 * static_cast<std::uint64_t>(10723151780598845931ULL));
                        const std::uint64_t v492 = (v491 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                        const std::uint64_t v493 = (v491 ^ v492);
                        const std::uint64_t v494 = (v493 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                        const double v495 = static_cast<double>(v494);
                        const float v496 = static_cast<float>(v495);
                        const float v497 = (1.0f / 0x800000p1f);
                        const float v498 = (v496 * v497);
                        const float v499 = (v498 - 0x800000p-24f);
                        const double v500 = static_cast<double>(v499);
                        state.m_rng[v328] = v485;
                        const size_t v508 = state.m_graph.m_size[v328];
                        const bool v509 = (v508 < 2047);
                        if (v509)
                        {
                            const size_t v510 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                            const size_t v511 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                            const size_t v512 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                            const bool v513 = true;
                            const size_t v514 = (static_cast<size_t>(v508) + static_cast<size_t>(1));
                            state.m_graph.m_size[v328] = v514;
                            state.m_graph.m_lookup[v328][v510] = v508;
                            state.m_graph.m_bins[v328][v508] = v511;
                            state.m_graph.m_roots[v328][v508] = v512;
                            state.m_graph.m_deltas[v328][v508] = v500;
                            state.m_graph.m_small[v328][v508] = v513;
                        }
                        else
                        {
                        }

                    }
                    else
                    {
                        if (v484 == 1u)
                        {
                            const size_t v548 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                            const double v550 = state.m_previousMagnitude[v548][v328];
                            const size_t v551 = (static_cast<size_t>(v415) + static_cast<size_t>(2047));
                            const size_t v552 = state.m_queue.m_size;
                            const bool v553 = (v552 < 4096);
                            if (v553)
                            {
                                state.m_queue.Push(v550, v551);
                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v587 = (static_cast<size_t>(v415) + static_cast<size_t>(1));
                            const double v589 = state.m_previousMagnitude[v587][v328];
                            const size_t v590 = (static_cast<size_t>(v415) + static_cast<size_t>(2047));
                            const size_t v591 = state.m_queue.m_size;
                            const bool v592 = (v591 < 4096);
                            if (v592)
                            {
                                state.m_queue.Push(v589, v590);
                            }
                            else
                            {
                            }

                        }

                    }

                }

                struct loop_v593_Type
                {
                };

                [[maybe_unused]] loop_v593_Type loop_v593;
                for (std::size_t v594 = 0; v594 < 4094; ++v594)
                {
                    [[maybe_unused]] const auto v595 = state.m_queue.TryPop();
                    bool v600;
                    size_t v601;
                    bool v602;
                    if (v595.m_present)
                    {
                        const bool v596 = (2047 <= v595.m_value.m_payload);
                        size_t v598;
                        bool v599;
                        if (v596)
                        {
                            const size_t v597 = (static_cast<size_t>(v595.m_value.m_payload) - static_cast<size_t>(2047));
                            v598 = v597;
                            v599 = true;
                        }
                        else
                        {
                            v598 = v595.m_value.m_payload;
                            v599 = false;
                        }

                        v600 = true;
                        v601 = v598;
                        v602 = v599;
                    }
                    else
                    {
                        v600 = false;
                        v601 = size_t{};
                        v602 = bool{};
                    }

                    bool v1080;
                    if (v600)
                    {
                        const bool v604 = (v602 == true);
                        if (v604)
                        {
                            const size_t v613 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                            const size_t v614 = state.m_graph.m_lookup[v328][v613];
                            const size_t v615 = state.m_graph.m_size[v328];
                            const bool v616 = (v614 < v615);
                            bool v617;
                            if (v616)
                            {
                                v617 = true;
                            }
                            else
                            {
                                v617 = false;
                            }

                            bool v623;
                            if (v617)
                            {
                                const size_t v619 = state.m_graph.m_bins[v328][v614];
                                const size_t v620 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                const bool v621 = (v619 == v620);
                                bool v622;
                                if (v621)
                                {
                                    v622 = true;
                                }
                                else
                                {
                                    v622 = false;
                                }

                                v623 = v622;
                            }
                            else
                            {
                                v623 = false;
                            }

                            const bool v624 = (v623 == true);
                            if (v624)
                            {
                            }
                            else
                            {
                                const size_t v658 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                const double v660 = state.m_omega[v658][v328];
                                const size_t v668 = state.m_graph.m_size[v328];
                                const bool v669 = (v668 < 2047);
                                if (v669)
                                {
                                    const size_t v670 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const size_t v671 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const size_t v672 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const double v673 = (v660 * 0x10000000000000p-42);
                                    const bool v674 = false;
                                    const size_t v675 = (static_cast<size_t>(v668) + static_cast<size_t>(1));
                                    state.m_graph.m_size[v328] = v675;
                                    state.m_graph.m_lookup[v328][v670] = v668;
                                    state.m_graph.m_bins[v328][v668] = v671;
                                    state.m_graph.m_roots[v328][v668] = v672;
                                    state.m_graph.m_deltas[v328][v668] = v673;
                                    state.m_graph.m_small[v328][v668] = v674;
                                }
                                else
                                {
                                }

                                const size_t v709 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                const double v711 = state.m_analysisMagnitude[v709][v328];
                                const size_t v712 = state.m_queue.m_size;
                                const bool v713 = (v712 < 4096);
                                if (v713)
                                {
                                    state.m_queue.Push(v711, v601);
                                }
                                else
                                {
                                }

                            }

                        }
                        else
                        {
                            const size_t v714 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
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
                                const size_t v726 = (static_cast<size_t>(v717) + static_cast<size_t>(1));
                                const size_t v727 = state.m_graph.m_lookup[v328][v726];
                                const size_t v728 = state.m_graph.m_size[v328];
                                const bool v729 = (v727 < v728);
                                bool v730;
                                if (v729)
                                {
                                    v730 = true;
                                }
                                else
                                {
                                    v730 = false;
                                }

                                bool v736;
                                if (v730)
                                {
                                    const size_t v732 = state.m_graph.m_bins[v328][v727];
                                    const size_t v733 = (static_cast<size_t>(v717) + static_cast<size_t>(1));
                                    const bool v734 = (v732 == v733);
                                    bool v735;
                                    if (v734)
                                    {
                                        v735 = true;
                                    }
                                    else
                                    {
                                        v735 = false;
                                    }

                                    v736 = v735;
                                }
                                else
                                {
                                    v736 = false;
                                }

                                const bool v737 = (v736 == true);
                                if (v737)
                                {
                                }
                                else
                                {
                                    const size_t v747 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const size_t v748 = state.m_graph.m_lookup[v328][v747];
                                    const size_t v749 = state.m_graph.m_roots[v328][v748];
                                    const bool v750 = (0 < v749);
                                    size_t v757;
                                    if (v750)
                                    {
                                        const size_t v753 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                        const size_t v754 = state.m_graph.m_lookup[v328][v753];
                                        const size_t v755 = state.m_graph.m_roots[v328][v754];
                                        const size_t v756 = (static_cast<size_t>(v755) - static_cast<size_t>(1));
                                        v757 = v756;
                                    }
                                    else
                                    {
                                        v757 = 0;
                                    }

                                    const size_t v760 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const size_t v761 = state.m_graph.m_lookup[v328][v760];
                                    const double v762 = state.m_graph.m_deltas[v328][v761];
                                    const size_t v801 = (static_cast<size_t>(v717) + static_cast<size_t>(1));
                                    const double v803 = state.m_analysisPhase[v801][v328];
                                    const size_t v837 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const double v839 = state.m_analysisPhase[v837][v328];
                                    const double v840 = (v803 - v839);
                                    const bool v841 = (v757 == v601);
                                    const bool v842 = (v841 == true);
                                    double v844;
                                    if (v842)
                                    {
                                        v844 = v840;
                                    }
                                    else
                                    {
                                        const double v843 = (v840 + v762);
                                        v844 = v843;
                                    }

                                    const size_t v852 = state.m_graph.m_size[v328];
                                    const bool v853 = (v852 < 2047);
                                    if (v853)
                                    {
                                        const size_t v854 = (static_cast<size_t>(v717) + static_cast<size_t>(1));
                                        const size_t v855 = (static_cast<size_t>(v717) + static_cast<size_t>(1));
                                        const size_t v856 = (static_cast<size_t>(v757) + static_cast<size_t>(1));
                                        const bool v857 = false;
                                        const size_t v858 = (static_cast<size_t>(v852) + static_cast<size_t>(1));
                                        state.m_graph.m_size[v328] = v858;
                                        state.m_graph.m_lookup[v328][v854] = v852;
                                        state.m_graph.m_bins[v328][v852] = v855;
                                        state.m_graph.m_roots[v328][v852] = v856;
                                        state.m_graph.m_deltas[v328][v852] = v844;
                                        state.m_graph.m_small[v328][v852] = v857;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v892 = (static_cast<size_t>(v717) + static_cast<size_t>(1));
                                    const double v894 = state.m_analysisMagnitude[v892][v328];
                                    const size_t v895 = state.m_queue.m_size;
                                    const bool v896 = (v895 < 4096);
                                    if (v896)
                                    {
                                        state.m_queue.Push(v894, v717);
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            const bool v897 = (0 < v601);
                            bool v899;
                            size_t v900;
                            if (v897)
                            {
                                const size_t v898 = (static_cast<size_t>(v601) - static_cast<size_t>(1));
                                v899 = true;
                                v900 = v898;
                            }
                            else
                            {
                                v899 = false;
                                v900 = size_t{};
                            }

                            if (v899)
                            {
                                const size_t v909 = (static_cast<size_t>(v900) + static_cast<size_t>(1));
                                const size_t v910 = state.m_graph.m_lookup[v328][v909];
                                const size_t v911 = state.m_graph.m_size[v328];
                                const bool v912 = (v910 < v911);
                                bool v913;
                                if (v912)
                                {
                                    v913 = true;
                                }
                                else
                                {
                                    v913 = false;
                                }

                                bool v919;
                                if (v913)
                                {
                                    const size_t v915 = state.m_graph.m_bins[v328][v910];
                                    const size_t v916 = (static_cast<size_t>(v900) + static_cast<size_t>(1));
                                    const bool v917 = (v915 == v916);
                                    bool v918;
                                    if (v917)
                                    {
                                        v918 = true;
                                    }
                                    else
                                    {
                                        v918 = false;
                                    }

                                    v919 = v918;
                                }
                                else
                                {
                                    v919 = false;
                                }

                                const bool v920 = (v919 == true);
                                if (v920)
                                {
                                }
                                else
                                {
                                    const size_t v930 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const size_t v931 = state.m_graph.m_lookup[v328][v930];
                                    const size_t v932 = state.m_graph.m_roots[v328][v931];
                                    const bool v933 = (0 < v932);
                                    size_t v940;
                                    if (v933)
                                    {
                                        const size_t v936 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                        const size_t v937 = state.m_graph.m_lookup[v328][v936];
                                        const size_t v938 = state.m_graph.m_roots[v328][v937];
                                        const size_t v939 = (static_cast<size_t>(v938) - static_cast<size_t>(1));
                                        v940 = v939;
                                    }
                                    else
                                    {
                                        v940 = 0;
                                    }

                                    const size_t v943 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const size_t v944 = state.m_graph.m_lookup[v328][v943];
                                    const double v945 = state.m_graph.m_deltas[v328][v944];
                                    const size_t v984 = (static_cast<size_t>(v900) + static_cast<size_t>(1));
                                    const double v986 = state.m_analysisPhase[v984][v328];
                                    const size_t v1020 = (static_cast<size_t>(v601) + static_cast<size_t>(1));
                                    const double v1022 = state.m_analysisPhase[v1020][v328];
                                    const double v1023 = (v986 - v1022);
                                    const bool v1024 = (v940 == v601);
                                    const bool v1025 = (v1024 == true);
                                    double v1027;
                                    if (v1025)
                                    {
                                        v1027 = v1023;
                                    }
                                    else
                                    {
                                        const double v1026 = (v1023 + v945);
                                        v1027 = v1026;
                                    }

                                    const size_t v1035 = state.m_graph.m_size[v328];
                                    const bool v1036 = (v1035 < 2047);
                                    if (v1036)
                                    {
                                        const size_t v1037 = (static_cast<size_t>(v900) + static_cast<size_t>(1));
                                        const size_t v1038 = (static_cast<size_t>(v900) + static_cast<size_t>(1));
                                        const size_t v1039 = (static_cast<size_t>(v940) + static_cast<size_t>(1));
                                        const bool v1040 = false;
                                        const size_t v1041 = (static_cast<size_t>(v1035) + static_cast<size_t>(1));
                                        state.m_graph.m_size[v328] = v1041;
                                        state.m_graph.m_lookup[v328][v1037] = v1035;
                                        state.m_graph.m_bins[v328][v1035] = v1038;
                                        state.m_graph.m_roots[v328][v1035] = v1039;
                                        state.m_graph.m_deltas[v328][v1035] = v1027;
                                        state.m_graph.m_small[v328][v1035] = v1040;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v1075 = (static_cast<size_t>(v900) + static_cast<size_t>(1));
                                    const double v1077 = state.m_analysisMagnitude[v1075][v328];
                                    const size_t v1078 = state.m_queue.m_size;
                                    const bool v1079 = (v1078 < 4096);
                                    if (v1079)
                                    {
                                        state.m_queue.Push(v1077, v900);
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                        }

                        v1080 = false;
                    }
                    else
                    {
                        v1080 = true;
                    }

                    if (v1080)
                    {
                        break;
                    }
                }

            }

            std::array<double, 4> v1081;
            for (std::size_t v1082 = 0; v1082 < 4; ++v1082)
            {
                v1081[v1082] = 0.0;
            }

            struct loop_v1083_Type
            {
            };

            [[maybe_unused]] loop_v1083_Type loop_v1083;
            for (std::size_t v1084 = 0; v1084 < 2048; ++v1084)
            {
                state.m_transform.m_synthesis.m_real[v1084] = v1081;
                state.m_transform.m_synthesis.m_imag[v1084] = v1081;
            }

            const size_t v1085 = input.m_frame.m_count;
            struct loop_v1086_Type
            {
            };

            [[maybe_unused]] loop_v1086_Type loop_v1086;
            for (std::size_t v1087 = 0; v1087 < v1085; ++v1087)
            {
                const std::int64_t v1121 = std::get<0>(std::get<0>(state.m_controls[v1087]));
                const std::int64_t v1122 = std::get<1>(std::get<0>(state.m_controls[v1087]));
                const double v1123 = std::get<1>(state.m_controls[v1087]);
                const double v1124 = std::get<2>(state.m_controls[v1087]);
                const double v1125 = std::get<3>(state.m_controls[v1087]);
                struct loop_v1127_Type
                {
                };

                [[maybe_unused]] loop_v1127_Type loop_v1127;
                for (std::size_t v1128 = 0; v1128 < 3; ++v1128)
                {
                    const size_t v1136 = state.m_graph.m_size[v1087];
                    struct loop_v1137_Type
                    {
                    };

                    [[maybe_unused]] loop_v1137_Type loop_v1137;
                    for (std::size_t v1138 = 0; v1138 < v1136; ++v1138)
                    {
                        const size_t v1147 = state.m_graph.m_bins[v1087][v1138];
                        const bool v1148 = (0 < v1147);
                        size_t v1152;
                        if (v1148)
                        {
                            const size_t v1150 = state.m_graph.m_bins[v1087][v1138];
                            const size_t v1151 = (static_cast<size_t>(v1150) - static_cast<size_t>(1));
                            v1152 = v1151;
                        }
                        else
                        {
                            v1152 = 0;
                        }

                        const size_t v1154 = state.m_graph.m_roots[v1087][v1138];
                        const bool v1155 = (0 < v1154);
                        size_t v1159;
                        if (v1155)
                        {
                            const size_t v1157 = state.m_graph.m_roots[v1087][v1138];
                            const size_t v1158 = (static_cast<size_t>(v1157) - static_cast<size_t>(1));
                            v1159 = v1158;
                        }
                        else
                        {
                            v1159 = 0;
                        }

                        const double v1161 = state.m_graph.m_deltas[v1087][v1138];
                        const bool v1164 = (v1159 == v1152);
                        const bool v1165 = (v1164 == true);
                        if (v1165)
                        {
                            const size_t v1200 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
                            const double v1202 = state.m_oscillatorPhase[v1128][v1200][v1087];
                            const size_t v1236 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
                            const double v1238 = state.m_analysisPhase[v1236][v1087];
                            const size_t v1247 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
                            const unsigned v1248 = state.m_graph.m_gates[v1087][v1247];
                            bool v1250;
                            if (v1248 == 0u)
                            {
                                v1250 = false;
                            }
                            else
                            {
                                bool v1249;
                                if (v1248 == 1u)
                                {
                                    v1249 = true;
                                }
                                else
                                {
                                    v1249 = false;
                                }

                                v1250 = v1249;
                            }

                            const size_t v1251 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
                            const bool v1252 = (v1250 == true);
                            double v1260;
                            if (v1252)
                            {
                                v1260 = v1238;
                            }
                            else
                            {
                                const bool v1253 = (v1128 == 0);
                                double v1257;
                                if (v1253)
                                {
                                    v1257 = 1.0;
                                }
                                else
                                {
                                    const bool v1254 = (v1128 == 1);
                                    double v1256;
                                    if (v1254)
                                    {
                                        v1256 = v1125;
                                    }
                                    else
                                    {
                                        const double v1255 = (1.0 / v1125);
                                        v1256 = v1255;
                                    }

                                    v1257 = v1256;
                                }

                                const double v1258 = (v1161 * v1257);
                                const double v1259 = (v1202 + v1258);
                                v1260 = v1259;
                            }

                            state.m_oscillatorPhase[v1128][v1251][v1087] = v1260;
                        }
                        else
                        {
                            const size_t v1295 = (static_cast<size_t>(v1159) + static_cast<size_t>(1));
                            const double v1297 = state.m_oscillatorPhase[v1128][v1295][v1087];
                            const size_t v1331 = (static_cast<size_t>(v1159) + static_cast<size_t>(1));
                            const double v1333 = state.m_omega[v1331][v1087];
                            const size_t v1334 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
                            state.m_omega[v1334][v1087] = v1333;
                            const size_t v1335 = (static_cast<size_t>(v1152) + static_cast<size_t>(1));
                            const double v1336 = (v1297 + v1161);
                            state.m_oscillatorPhase[v1128][v1335][v1087] = v1336;
                        }

                    }

                }

                const double v1337 = (v1123 * v1123);
                const double v1338 = (v1337 * v1123);
                const double v1339 = (v1338 * v1123);
                struct loop_v1340_Type
                {
                };

                [[maybe_unused]] loop_v1340_Type loop_v1340;
                for (std::size_t v1341 = 0; v1341 < 3; ++v1341)
                {
                    const bool v1342 = (v1341 == 0);
                    double v1350;
                    if (v1342)
                    {
                        const double v1343 = (0x10000000000000p-51 * v1124);
                        const double v1344 = (v1343 * v1124);
                        const double v1345 = (v1344 / 0x18000000000000p-51);
                        const double v1346 = (1.0 - v1345);
                        const double v1347 = std::sqrt(v1346);
                        v1350 = v1347;
                    }
                    else
                    {
                        const double v1348 = std::sqrt(0x18000000000000p-51);
                        const double v1349 = (v1124 / v1348);
                        v1350 = v1349;
                    }

                    const double v1351 = (1.0 - v1339);
                    const bool v1352 = (0.0 <= v1351);
                    double v1354;
                    if (v1352)
                    {
                        const double v1353 = (1.0 - v1339);
                        v1354 = v1353;
                    }
                    else
                    {
                        v1354 = 0.0;
                    }

                    const double v1355 = (v1354 * v1350);
                    const bool v1356 = (0.0 <= v1339);
                    double v1357;
                    if (v1356)
                    {
                        v1357 = v1339;
                    }
                    else
                    {
                        v1357 = 0.0;
                    }

                    const double v1358 = (v1357 * v1350);
                    const bool v1359 = (v1355 == 0.0);
                    const bool v1360 = (v1359 == true);
                    if (v1360)
                    {
                        const bool v1361 = (v1358 == 0.0);
                        const bool v1362 = (v1361 == true);
                        if (v1362)
                        {
                        }
                        else
                        {
                            const bool v1363 = (v1121 == static_cast<std::int64_t>(1LL));
                            if (v1363)
                            {
                                const bool v1364 = (v1122 == static_cast<std::int64_t>(1LL));
                                if (v1364)
                                {
                                    struct loop_v1365_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v1365_Type loop_v1365;
                                    for (std::size_t v1366 = 0; v1366 < 2047; ++v1366)
                                    {
                                        const size_t v1400 = (static_cast<size_t>(v1366) + static_cast<size_t>(1));
                                        const double v1402 = state.m_synthesisMagnitude[v1400][v1087];
                                        const size_t v1437 = (static_cast<size_t>(v1366) + static_cast<size_t>(1));
                                        const double v1439 = state.m_oscillatorPhase[v1341][v1437][v1087];
                                        const size_t v1442 = (static_cast<size_t>(v1366) + static_cast<size_t>(1));
                                        const double v1444 = state.m_transform.m_synthesis.m_real[v1442][v1087];
                                        const size_t v1445 = (static_cast<size_t>(v1366) + static_cast<size_t>(1));
                                        const double v1447 = state.m_transform.m_synthesis.m_imag[v1445][v1087];
                                        const double v1448 = std::floor(v1439);
                                        const double v1449 = (v1439 - v1448);
                                        const float v1450 = static_cast<float>(v1449);
                                        const double v1451 = (v1358 * v1402);
                                        const float v1452 = static_cast<float>(v1451);
                                        const bool v1453 = (0.0f <= v1450);
                                        bool v1454;
                                        if (v1453)
                                        {
                                            v1454 = true;
                                        }
                                        else
                                        {
                                            v1454 = false;
                                        }

                                        const bool v1455 = (v1450 <= 1.0f);
                                        bool v1456;
                                        if (v1455)
                                        {
                                            v1456 = true;
                                        }
                                        else
                                        {
                                            v1456 = false;
                                        }

                                        bool v1457;
                                        if (v1454)
                                        {
                                            v1457 = v1456;
                                        }
                                        else
                                        {
                                            v1457 = false;
                                        }

                                        const bool v1458 = (v1457 == true);
                                        double v1468;
                                        double v1469;
                                        if (v1458)
                                        {
                                            const float v1459 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1450))[0];
                                            const float v1460 = (v1452 * v1459);
                                            const double v1461 = static_cast<double>(v1460);
                                            const float v1462 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1450))[0];
                                            const float v1463 = (v1452 * v1462);
                                            const double v1464 = static_cast<double>(v1463);
                                            v1468 = v1461;
                                            v1469 = v1464;
                                        }
                                        else
                                        {
                                            const double v1465 = static_cast<double>(v1452);
                                            const float v1466 = (v1452 * 0.0f);
                                            const double v1467 = static_cast<double>(v1466);
                                            v1468 = v1465;
                                            v1469 = v1467;
                                        }

                                        const size_t v1470 = (static_cast<size_t>(v1366) + static_cast<size_t>(1));
                                        const double v1471 = (v1447 + v1469);
                                        const size_t v1472 = (static_cast<size_t>(v1366) + static_cast<size_t>(1));
                                        const double v1473 = (v1444 + v1468);
                                        state.m_transform.m_synthesis.m_real[v1472][v1087] = v1473;
                                        state.m_transform.m_synthesis.m_imag[v1470][v1087] = v1471;
                                    }

                                }
                                else
                                {
                                    const double v1474 = static_cast<double>(v1121);
                                    const double v1475 = static_cast<double>(v1122);
                                    const double v1476 = (v1474 / v1475);
                                    const size_t v1484 = state.m_graph.m_size[v1087];
                                    struct loop_v1485_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v1485_Type loop_v1485;
                                    for (std::size_t v1486 = 0; v1486 < v1484; ++v1486)
                                    {
                                        const size_t v1495 = state.m_graph.m_bins[v1087][v1486];
                                        const bool v1496 = (0 < v1495);
                                        size_t v1500;
                                        if (v1496)
                                        {
                                            const size_t v1498 = state.m_graph.m_bins[v1087][v1486];
                                            const size_t v1499 = (static_cast<size_t>(v1498) - static_cast<size_t>(1));
                                            v1500 = v1499;
                                        }
                                        else
                                        {
                                            v1500 = 0;
                                        }

                                        const size_t v1502 = state.m_graph.m_roots[v1087][v1486];
                                        const bool v1503 = (0 < v1502);
                                        size_t v1507;
                                        if (v1503)
                                        {
                                            const size_t v1505 = state.m_graph.m_roots[v1087][v1486];
                                            const size_t v1506 = (static_cast<size_t>(v1505) - static_cast<size_t>(1));
                                            v1507 = v1506;
                                        }
                                        else
                                        {
                                            v1507 = 0;
                                        }

                                        const double v1509 = state.m_graph.m_deltas[v1087][v1486];
                                        const bool v1511 = state.m_graph.m_small[v1087][v1486];
                                        const bool v1512 = (v1511 == true);
                                        if (v1512)
                                        {
                                        }
                                        else
                                        {
                                            const size_t v1546 = (static_cast<size_t>(v1507) + static_cast<size_t>(1));
                                            const double v1548 = state.m_omega[v1546][v1087];
                                            const double v1549 = (v1548 * v1476);
                                            const double v1550 = (v1549 * 0x10000000000000p-40);
                                            const double v1551 = (-0x10000000000000p-40);
                                            const bool v1552 = (v1550 < v1551);
                                            double v1555;
                                            if (v1552)
                                            {
                                                const double v1553 = (-0x10000000000000p-40);
                                                v1555 = v1553;
                                            }
                                            else
                                            {
                                                const double v1554 = (v1549 * 0x10000000000000p-40);
                                                v1555 = v1554;
                                            }

                                            const bool v1556 = (0x10000000000000p-40 < v1555);
                                            double v1563;
                                            if (v1556)
                                            {
                                                v1563 = 0x10000000000000p-40;
                                            }
                                            else
                                            {
                                                const double v1557 = (v1549 * 0x10000000000000p-40);
                                                const double v1558 = (-0x10000000000000p-40);
                                                const bool v1559 = (v1557 < v1558);
                                                double v1562;
                                                if (v1559)
                                                {
                                                    const double v1560 = (-0x10000000000000p-40);
                                                    v1562 = v1560;
                                                }
                                                else
                                                {
                                                    const double v1561 = (v1549 * 0x10000000000000p-40);
                                                    v1562 = v1561;
                                                }

                                                v1563 = v1562;
                                            }

                                            const bool v1564 = (v1563 < 0.0);
                                            double v1566;
                                            if (v1564)
                                            {
                                                const double v1565 = (-v1563);
                                                v1566 = v1565;
                                            }
                                            else
                                            {
                                                v1566 = v1563;
                                            }

                                            const double v1567 = std::floor(v1566);
                                            const double v1568 = (v1566 - v1567);
                                            const bool v1569 = (0x10000000000000p-53 <= v1568);
                                            double v1571;
                                            if (v1569)
                                            {
                                                const double v1570 = (v1567 + 1.0);
                                                v1571 = v1570;
                                            }
                                            else
                                            {
                                                v1571 = v1567;
                                            }

                                            const bool v1572 = (v1563 < 0.0);
                                            double v1574;
                                            if (v1572)
                                            {
                                                const double v1573 = (-v1571);
                                                v1574 = v1573;
                                            }
                                            else
                                            {
                                                v1574 = v1571;
                                            }

                                            const std::int64_t v1575 = CodegenInteger::SaturatingFromFloat(v1574);
                                            const bool v1576 = (static_cast<std::int64_t>(1LL) <= v1575);
                                            std::int64_t v1577;
                                            if (v1576)
                                            {
                                                v1577 = v1575;
                                            }
                                            else
                                            {
                                                v1577 = static_cast<std::int64_t>(1LL);
                                            }

                                            const bool v1578 = (v1577 <= static_cast<std::int64_t>(4095LL));
                                            std::int64_t v1581;
                                            if (v1578)
                                            {
                                                const bool v1579 = (static_cast<std::int64_t>(1LL) <= v1575);
                                                std::int64_t v1580;
                                                if (v1579)
                                                {
                                                    v1580 = v1575;
                                                }
                                                else
                                                {
                                                    v1580 = static_cast<std::int64_t>(1LL);
                                                }

                                                v1581 = v1580;
                                            }
                                            else
                                            {
                                                v1581 = static_cast<std::int64_t>(4095LL);
                                            }

                                            const size_t v1616 = (static_cast<size_t>(v1507) + static_cast<size_t>(1));
                                            const double v1618 = state.m_oscillatorPhase[v1341][v1616][v1087];
                                            const double v1619 = (v1618 * v1476);
                                            const bool v1620 = (v1507 == v1500);
                                            const bool v1621 = (v1620 == true);
                                            std::int64_t v1628;
                                            if (v1621)
                                            {
                                                v1628 = v1581;
                                            }
                                            else
                                            {
                                                const size_t v1622 = (static_cast<size_t>(v1507) + static_cast<size_t>(1));
                                                const std::int64_t v1623 = static_cast<std::int64_t>(v1622);
                                                const size_t v1624 = (static_cast<size_t>(v1500) + static_cast<size_t>(1));
                                                const std::int64_t v1625 = static_cast<std::int64_t>(v1624);
                                                const std::int64_t v1626 = (static_cast<std::int64_t>(v1581) - static_cast<std::int64_t>(v1623));
                                                const std::int64_t v1627 = (static_cast<std::int64_t>(v1626) + static_cast<std::int64_t>(v1625));
                                                v1628 = v1627;
                                            }

                                            const bool v1629 = (v1507 == v1500);
                                            const bool v1630 = (v1629 == true);
                                            double v1632;
                                            if (v1630)
                                            {
                                                v1632 = v1619;
                                            }
                                            else
                                            {
                                                const double v1631 = (v1619 + v1509);
                                                v1632 = v1631;
                                            }

                                            const bool v1633 = (static_cast<std::int64_t>(0LL) < v1628);
                                            bool v1634;
                                            if (v1633)
                                            {
                                                v1634 = true;
                                            }
                                            else
                                            {
                                                v1634 = false;
                                            }

                                            bool v1653;
                                            size_t v1654;
                                            if (v1634)
                                            {
                                                const bool v1635 = (v1628 < static_cast<std::int64_t>(2048LL));
                                                bool v1636;
                                                if (v1635)
                                                {
                                                    v1636 = true;
                                                }
                                                else
                                                {
                                                    v1636 = false;
                                                }

                                                bool v1651;
                                                size_t v1652;
                                                if (v1636)
                                                {
                                                    const size_t v1637 = static_cast<size_t>(v1628);
                                                    const size_t v1638 = (static_cast<size_t>(v1637) - static_cast<size_t>(1));
                                                    const size_t v1639 = (static_cast<size_t>(v1638) + static_cast<size_t>(1));
                                                    const double v1640 = static_cast<double>(v1639);
                                                    const double v1641 = (v1640 / 0x10000000000000p-40);
                                                    const double v1642 = (v1549 - v1641);
                                                    const double v1643 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                    const bool v1644 = (v1643 < v1642);
                                                    bool v1649;
                                                    size_t v1650;
                                                    if (v1644)
                                                    {
                                                        v1649 = false;
                                                        v1650 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        const double v1645 = (-v1642);
                                                        const bool v1646 = (v1643 < v1645);
                                                        bool v1647;
                                                        size_t v1648;
                                                        if (v1646)
                                                        {
                                                            v1647 = false;
                                                            v1648 = size_t{};
                                                        }
                                                        else
                                                        {
                                                            v1647 = true;
                                                            v1648 = v1638;
                                                        }

                                                        v1649 = v1647;
                                                        v1650 = v1648;
                                                    }

                                                    v1651 = v1649;
                                                    v1652 = v1650;
                                                }
                                                else
                                                {
                                                    v1651 = false;
                                                    v1652 = size_t{};
                                                }

                                                v1653 = v1651;
                                                v1654 = v1652;
                                            }
                                            else
                                            {
                                                v1653 = false;
                                                v1654 = size_t{};
                                            }

                                            if (v1653)
                                            {
                                                const size_t v1688 = (static_cast<size_t>(v1500) + static_cast<size_t>(1));
                                                const double v1690 = state.m_synthesisMagnitude[v1688][v1087];
                                                const size_t v1693 = (static_cast<size_t>(v1654) + static_cast<size_t>(1));
                                                const double v1695 = state.m_transform.m_synthesis.m_real[v1693][v1087];
                                                const size_t v1696 = (static_cast<size_t>(v1654) + static_cast<size_t>(1));
                                                const double v1698 = state.m_transform.m_synthesis.m_imag[v1696][v1087];
                                                const double v1699 = std::floor(v1632);
                                                const double v1700 = (v1632 - v1699);
                                                const float v1701 = static_cast<float>(v1700);
                                                const double v1702 = (v1358 * v1690);
                                                const float v1703 = static_cast<float>(v1702);
                                                const bool v1704 = (0.0f <= v1701);
                                                bool v1705;
                                                if (v1704)
                                                {
                                                    v1705 = true;
                                                }
                                                else
                                                {
                                                    v1705 = false;
                                                }

                                                const bool v1706 = (v1701 <= 1.0f);
                                                bool v1707;
                                                if (v1706)
                                                {
                                                    v1707 = true;
                                                }
                                                else
                                                {
                                                    v1707 = false;
                                                }

                                                bool v1708;
                                                if (v1705)
                                                {
                                                    v1708 = v1707;
                                                }
                                                else
                                                {
                                                    v1708 = false;
                                                }

                                                const bool v1709 = (v1708 == true);
                                                double v1719;
                                                double v1720;
                                                if (v1709)
                                                {
                                                    const float v1710 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1701))[0];
                                                    const float v1711 = (v1703 * v1710);
                                                    const double v1712 = static_cast<double>(v1711);
                                                    const float v1713 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1701))[0];
                                                    const float v1714 = (v1703 * v1713);
                                                    const double v1715 = static_cast<double>(v1714);
                                                    v1719 = v1712;
                                                    v1720 = v1715;
                                                }
                                                else
                                                {
                                                    const double v1716 = static_cast<double>(v1703);
                                                    const float v1717 = (v1703 * 0.0f);
                                                    const double v1718 = static_cast<double>(v1717);
                                                    v1719 = v1716;
                                                    v1720 = v1718;
                                                }

                                                const size_t v1721 = (static_cast<size_t>(v1654) + static_cast<size_t>(1));
                                                const double v1722 = (v1698 + v1720);
                                                const size_t v1723 = (static_cast<size_t>(v1654) + static_cast<size_t>(1));
                                                const double v1724 = (v1695 + v1719);
                                                state.m_transform.m_synthesis.m_real[v1723][v1087] = v1724;
                                                state.m_transform.m_synthesis.m_imag[v1721][v1087] = v1722;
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
                                const double v1725 = static_cast<double>(v1121);
                                const double v1726 = static_cast<double>(v1122);
                                const double v1727 = (v1725 / v1726);
                                const size_t v1735 = state.m_graph.m_size[v1087];
                                struct loop_v1736_Type
                                {
                                };

                                [[maybe_unused]] loop_v1736_Type loop_v1736;
                                for (std::size_t v1737 = 0; v1737 < v1735; ++v1737)
                                {
                                    const size_t v1746 = state.m_graph.m_bins[v1087][v1737];
                                    const bool v1747 = (0 < v1746);
                                    size_t v1751;
                                    if (v1747)
                                    {
                                        const size_t v1749 = state.m_graph.m_bins[v1087][v1737];
                                        const size_t v1750 = (static_cast<size_t>(v1749) - static_cast<size_t>(1));
                                        v1751 = v1750;
                                    }
                                    else
                                    {
                                        v1751 = 0;
                                    }

                                    const size_t v1753 = state.m_graph.m_roots[v1087][v1737];
                                    const bool v1754 = (0 < v1753);
                                    size_t v1758;
                                    if (v1754)
                                    {
                                        const size_t v1756 = state.m_graph.m_roots[v1087][v1737];
                                        const size_t v1757 = (static_cast<size_t>(v1756) - static_cast<size_t>(1));
                                        v1758 = v1757;
                                    }
                                    else
                                    {
                                        v1758 = 0;
                                    }

                                    const double v1760 = state.m_graph.m_deltas[v1087][v1737];
                                    const bool v1762 = state.m_graph.m_small[v1087][v1737];
                                    const bool v1763 = (v1762 == true);
                                    if (v1763)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v1797 = (static_cast<size_t>(v1758) + static_cast<size_t>(1));
                                        const double v1799 = state.m_omega[v1797][v1087];
                                        const double v1800 = (v1799 * v1727);
                                        const double v1801 = (v1800 * 0x10000000000000p-40);
                                        const double v1802 = (-0x10000000000000p-40);
                                        const bool v1803 = (v1801 < v1802);
                                        double v1806;
                                        if (v1803)
                                        {
                                            const double v1804 = (-0x10000000000000p-40);
                                            v1806 = v1804;
                                        }
                                        else
                                        {
                                            const double v1805 = (v1800 * 0x10000000000000p-40);
                                            v1806 = v1805;
                                        }

                                        const bool v1807 = (0x10000000000000p-40 < v1806);
                                        double v1814;
                                        if (v1807)
                                        {
                                            v1814 = 0x10000000000000p-40;
                                        }
                                        else
                                        {
                                            const double v1808 = (v1800 * 0x10000000000000p-40);
                                            const double v1809 = (-0x10000000000000p-40);
                                            const bool v1810 = (v1808 < v1809);
                                            double v1813;
                                            if (v1810)
                                            {
                                                const double v1811 = (-0x10000000000000p-40);
                                                v1813 = v1811;
                                            }
                                            else
                                            {
                                                const double v1812 = (v1800 * 0x10000000000000p-40);
                                                v1813 = v1812;
                                            }

                                            v1814 = v1813;
                                        }

                                        const bool v1815 = (v1814 < 0.0);
                                        double v1817;
                                        if (v1815)
                                        {
                                            const double v1816 = (-v1814);
                                            v1817 = v1816;
                                        }
                                        else
                                        {
                                            v1817 = v1814;
                                        }

                                        const double v1818 = std::floor(v1817);
                                        const double v1819 = (v1817 - v1818);
                                        const bool v1820 = (0x10000000000000p-53 <= v1819);
                                        double v1822;
                                        if (v1820)
                                        {
                                            const double v1821 = (v1818 + 1.0);
                                            v1822 = v1821;
                                        }
                                        else
                                        {
                                            v1822 = v1818;
                                        }

                                        const bool v1823 = (v1814 < 0.0);
                                        double v1825;
                                        if (v1823)
                                        {
                                            const double v1824 = (-v1822);
                                            v1825 = v1824;
                                        }
                                        else
                                        {
                                            v1825 = v1822;
                                        }

                                        const std::int64_t v1826 = CodegenInteger::SaturatingFromFloat(v1825);
                                        const bool v1827 = (static_cast<std::int64_t>(1LL) <= v1826);
                                        std::int64_t v1828;
                                        if (v1827)
                                        {
                                            v1828 = v1826;
                                        }
                                        else
                                        {
                                            v1828 = static_cast<std::int64_t>(1LL);
                                        }

                                        const bool v1829 = (v1828 <= static_cast<std::int64_t>(4095LL));
                                        std::int64_t v1832;
                                        if (v1829)
                                        {
                                            const bool v1830 = (static_cast<std::int64_t>(1LL) <= v1826);
                                            std::int64_t v1831;
                                            if (v1830)
                                            {
                                                v1831 = v1826;
                                            }
                                            else
                                            {
                                                v1831 = static_cast<std::int64_t>(1LL);
                                            }

                                            v1832 = v1831;
                                        }
                                        else
                                        {
                                            v1832 = static_cast<std::int64_t>(4095LL);
                                        }

                                        const size_t v1867 = (static_cast<size_t>(v1758) + static_cast<size_t>(1));
                                        const double v1869 = state.m_oscillatorPhase[v1341][v1867][v1087];
                                        const double v1870 = (v1869 * v1727);
                                        const bool v1871 = (v1758 == v1751);
                                        const bool v1872 = (v1871 == true);
                                        std::int64_t v1879;
                                        if (v1872)
                                        {
                                            v1879 = v1832;
                                        }
                                        else
                                        {
                                            const size_t v1873 = (static_cast<size_t>(v1758) + static_cast<size_t>(1));
                                            const std::int64_t v1874 = static_cast<std::int64_t>(v1873);
                                            const size_t v1875 = (static_cast<size_t>(v1751) + static_cast<size_t>(1));
                                            const std::int64_t v1876 = static_cast<std::int64_t>(v1875);
                                            const std::int64_t v1877 = (static_cast<std::int64_t>(v1832) - static_cast<std::int64_t>(v1874));
                                            const std::int64_t v1878 = (static_cast<std::int64_t>(v1877) + static_cast<std::int64_t>(v1876));
                                            v1879 = v1878;
                                        }

                                        const bool v1880 = (v1758 == v1751);
                                        const bool v1881 = (v1880 == true);
                                        double v1883;
                                        if (v1881)
                                        {
                                            v1883 = v1870;
                                        }
                                        else
                                        {
                                            const double v1882 = (v1870 + v1760);
                                            v1883 = v1882;
                                        }

                                        const bool v1884 = (static_cast<std::int64_t>(0LL) < v1879);
                                        bool v1885;
                                        if (v1884)
                                        {
                                            v1885 = true;
                                        }
                                        else
                                        {
                                            v1885 = false;
                                        }

                                        bool v1904;
                                        size_t v1905;
                                        if (v1885)
                                        {
                                            const bool v1886 = (v1879 < static_cast<std::int64_t>(2048LL));
                                            bool v1887;
                                            if (v1886)
                                            {
                                                v1887 = true;
                                            }
                                            else
                                            {
                                                v1887 = false;
                                            }

                                            bool v1902;
                                            size_t v1903;
                                            if (v1887)
                                            {
                                                const size_t v1888 = static_cast<size_t>(v1879);
                                                const size_t v1889 = (static_cast<size_t>(v1888) - static_cast<size_t>(1));
                                                const size_t v1890 = (static_cast<size_t>(v1889) + static_cast<size_t>(1));
                                                const double v1891 = static_cast<double>(v1890);
                                                const double v1892 = (v1891 / 0x10000000000000p-40);
                                                const double v1893 = (v1800 - v1892);
                                                const double v1894 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                const bool v1895 = (v1894 < v1893);
                                                bool v1900;
                                                size_t v1901;
                                                if (v1895)
                                                {
                                                    v1900 = false;
                                                    v1901 = size_t{};
                                                }
                                                else
                                                {
                                                    const double v1896 = (-v1893);
                                                    const bool v1897 = (v1894 < v1896);
                                                    bool v1898;
                                                    size_t v1899;
                                                    if (v1897)
                                                    {
                                                        v1898 = false;
                                                        v1899 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        v1898 = true;
                                                        v1899 = v1889;
                                                    }

                                                    v1900 = v1898;
                                                    v1901 = v1899;
                                                }

                                                v1902 = v1900;
                                                v1903 = v1901;
                                            }
                                            else
                                            {
                                                v1902 = false;
                                                v1903 = size_t{};
                                            }

                                            v1904 = v1902;
                                            v1905 = v1903;
                                        }
                                        else
                                        {
                                            v1904 = false;
                                            v1905 = size_t{};
                                        }

                                        if (v1904)
                                        {
                                            const size_t v1939 = (static_cast<size_t>(v1751) + static_cast<size_t>(1));
                                            const double v1941 = state.m_synthesisMagnitude[v1939][v1087];
                                            const size_t v1944 = (static_cast<size_t>(v1905) + static_cast<size_t>(1));
                                            const double v1946 = state.m_transform.m_synthesis.m_real[v1944][v1087];
                                            const size_t v1947 = (static_cast<size_t>(v1905) + static_cast<size_t>(1));
                                            const double v1949 = state.m_transform.m_synthesis.m_imag[v1947][v1087];
                                            const double v1950 = std::floor(v1883);
                                            const double v1951 = (v1883 - v1950);
                                            const float v1952 = static_cast<float>(v1951);
                                            const double v1953 = (v1358 * v1941);
                                            const float v1954 = static_cast<float>(v1953);
                                            const bool v1955 = (0.0f <= v1952);
                                            bool v1956;
                                            if (v1955)
                                            {
                                                v1956 = true;
                                            }
                                            else
                                            {
                                                v1956 = false;
                                            }

                                            const bool v1957 = (v1952 <= 1.0f);
                                            bool v1958;
                                            if (v1957)
                                            {
                                                v1958 = true;
                                            }
                                            else
                                            {
                                                v1958 = false;
                                            }

                                            bool v1959;
                                            if (v1956)
                                            {
                                                v1959 = v1958;
                                            }
                                            else
                                            {
                                                v1959 = false;
                                            }

                                            const bool v1960 = (v1959 == true);
                                            double v1970;
                                            double v1971;
                                            if (v1960)
                                            {
                                                const float v1961 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1952))[0];
                                                const float v1962 = (v1954 * v1961);
                                                const double v1963 = static_cast<double>(v1962);
                                                const float v1964 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1952))[0];
                                                const float v1965 = (v1954 * v1964);
                                                const double v1966 = static_cast<double>(v1965);
                                                v1970 = v1963;
                                                v1971 = v1966;
                                            }
                                            else
                                            {
                                                const double v1967 = static_cast<double>(v1954);
                                                const float v1968 = (v1954 * 0.0f);
                                                const double v1969 = static_cast<double>(v1968);
                                                v1970 = v1967;
                                                v1971 = v1969;
                                            }

                                            const size_t v1972 = (static_cast<size_t>(v1905) + static_cast<size_t>(1));
                                            const double v1973 = (v1949 + v1971);
                                            const size_t v1974 = (static_cast<size_t>(v1905) + static_cast<size_t>(1));
                                            const double v1975 = (v1946 + v1970);
                                            state.m_transform.m_synthesis.m_real[v1974][v1087] = v1975;
                                            state.m_transform.m_synthesis.m_imag[v1972][v1087] = v1973;
                                        }
                                        else
                                        {
                                        }

                                    }

                                }

                            }

                        }

                    }
                    else
                    {
                        struct loop_v1976_Type
                        {
                        };

                        [[maybe_unused]] loop_v1976_Type loop_v1976;
                        for (std::size_t v1977 = 0; v1977 < 2047; ++v1977)
                        {
                            const size_t v2011 = (static_cast<size_t>(v1977) + static_cast<size_t>(1));
                            const double v2013 = state.m_synthesisMagnitude[v2011][v1087];
                            const size_t v2048 = (static_cast<size_t>(v1977) + static_cast<size_t>(1));
                            const double v2050 = state.m_oscillatorPhase[v1341][v2048][v1087];
                            const size_t v2053 = (static_cast<size_t>(v1977) + static_cast<size_t>(1));
                            const double v2055 = state.m_transform.m_synthesis.m_real[v2053][v1087];
                            const size_t v2056 = (static_cast<size_t>(v1977) + static_cast<size_t>(1));
                            const double v2058 = state.m_transform.m_synthesis.m_imag[v2056][v1087];
                            const double v2059 = std::floor(v2050);
                            const double v2060 = (v2050 - v2059);
                            const float v2061 = static_cast<float>(v2060);
                            const double v2062 = (v1355 * v2013);
                            const float v2063 = static_cast<float>(v2062);
                            const bool v2064 = (0.0f <= v2061);
                            bool v2065;
                            if (v2064)
                            {
                                v2065 = true;
                            }
                            else
                            {
                                v2065 = false;
                            }

                            const bool v2066 = (v2061 <= 1.0f);
                            bool v2067;
                            if (v2066)
                            {
                                v2067 = true;
                            }
                            else
                            {
                                v2067 = false;
                            }

                            bool v2068;
                            if (v2065)
                            {
                                v2068 = v2067;
                            }
                            else
                            {
                                v2068 = false;
                            }

                            const bool v2069 = (v2068 == true);
                            double v2079;
                            double v2080;
                            if (v2069)
                            {
                                const float v2070 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2061))[0];
                                const float v2071 = (v2063 * v2070);
                                const double v2072 = static_cast<double>(v2071);
                                const float v2073 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2061))[0];
                                const float v2074 = (v2063 * v2073);
                                const double v2075 = static_cast<double>(v2074);
                                v2079 = v2072;
                                v2080 = v2075;
                            }
                            else
                            {
                                const double v2076 = static_cast<double>(v2063);
                                const float v2077 = (v2063 * 0.0f);
                                const double v2078 = static_cast<double>(v2077);
                                v2079 = v2076;
                                v2080 = v2078;
                            }

                            const size_t v2081 = (static_cast<size_t>(v1977) + static_cast<size_t>(1));
                            const double v2082 = (v2058 + v2080);
                            const size_t v2083 = (static_cast<size_t>(v1977) + static_cast<size_t>(1));
                            const double v2084 = (v2055 + v2079);
                            state.m_transform.m_synthesis.m_real[v2083][v1087] = v2084;
                            state.m_transform.m_synthesis.m_imag[v2081][v1087] = v2082;
                        }

                        const bool v2085 = (v1358 == 0.0);
                        const bool v2086 = (v2085 == true);
                        if (v2086)
                        {
                        }
                        else
                        {
                            const bool v2087 = (v1121 == static_cast<std::int64_t>(1LL));
                            if (v2087)
                            {
                                const bool v2088 = (v1122 == static_cast<std::int64_t>(1LL));
                                if (v2088)
                                {
                                    struct loop_v2089_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v2089_Type loop_v2089;
                                    for (std::size_t v2090 = 0; v2090 < 2047; ++v2090)
                                    {
                                        const size_t v2124 = (static_cast<size_t>(v2090) + static_cast<size_t>(1));
                                        const double v2126 = state.m_synthesisMagnitude[v2124][v1087];
                                        const size_t v2161 = (static_cast<size_t>(v2090) + static_cast<size_t>(1));
                                        const double v2163 = state.m_oscillatorPhase[v1341][v2161][v1087];
                                        const size_t v2166 = (static_cast<size_t>(v2090) + static_cast<size_t>(1));
                                        const double v2168 = state.m_transform.m_synthesis.m_real[v2166][v1087];
                                        const size_t v2169 = (static_cast<size_t>(v2090) + static_cast<size_t>(1));
                                        const double v2171 = state.m_transform.m_synthesis.m_imag[v2169][v1087];
                                        const double v2172 = std::floor(v2163);
                                        const double v2173 = (v2163 - v2172);
                                        const float v2174 = static_cast<float>(v2173);
                                        const double v2175 = (v1358 * v2126);
                                        const float v2176 = static_cast<float>(v2175);
                                        const bool v2177 = (0.0f <= v2174);
                                        bool v2178;
                                        if (v2177)
                                        {
                                            v2178 = true;
                                        }
                                        else
                                        {
                                            v2178 = false;
                                        }

                                        const bool v2179 = (v2174 <= 1.0f);
                                        bool v2180;
                                        if (v2179)
                                        {
                                            v2180 = true;
                                        }
                                        else
                                        {
                                            v2180 = false;
                                        }

                                        bool v2181;
                                        if (v2178)
                                        {
                                            v2181 = v2180;
                                        }
                                        else
                                        {
                                            v2181 = false;
                                        }

                                        const bool v2182 = (v2181 == true);
                                        double v2192;
                                        double v2193;
                                        if (v2182)
                                        {
                                            const float v2183 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2174))[0];
                                            const float v2184 = (v2176 * v2183);
                                            const double v2185 = static_cast<double>(v2184);
                                            const float v2186 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2174))[0];
                                            const float v2187 = (v2176 * v2186);
                                            const double v2188 = static_cast<double>(v2187);
                                            v2192 = v2185;
                                            v2193 = v2188;
                                        }
                                        else
                                        {
                                            const double v2189 = static_cast<double>(v2176);
                                            const float v2190 = (v2176 * 0.0f);
                                            const double v2191 = static_cast<double>(v2190);
                                            v2192 = v2189;
                                            v2193 = v2191;
                                        }

                                        const size_t v2194 = (static_cast<size_t>(v2090) + static_cast<size_t>(1));
                                        const double v2195 = (v2171 + v2193);
                                        const size_t v2196 = (static_cast<size_t>(v2090) + static_cast<size_t>(1));
                                        const double v2197 = (v2168 + v2192);
                                        state.m_transform.m_synthesis.m_real[v2196][v1087] = v2197;
                                        state.m_transform.m_synthesis.m_imag[v2194][v1087] = v2195;
                                    }

                                }
                                else
                                {
                                    const double v2198 = static_cast<double>(v1121);
                                    const double v2199 = static_cast<double>(v1122);
                                    const double v2200 = (v2198 / v2199);
                                    const size_t v2208 = state.m_graph.m_size[v1087];
                                    struct loop_v2209_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v2209_Type loop_v2209;
                                    for (std::size_t v2210 = 0; v2210 < v2208; ++v2210)
                                    {
                                        const size_t v2219 = state.m_graph.m_bins[v1087][v2210];
                                        const bool v2220 = (0 < v2219);
                                        size_t v2224;
                                        if (v2220)
                                        {
                                            const size_t v2222 = state.m_graph.m_bins[v1087][v2210];
                                            const size_t v2223 = (static_cast<size_t>(v2222) - static_cast<size_t>(1));
                                            v2224 = v2223;
                                        }
                                        else
                                        {
                                            v2224 = 0;
                                        }

                                        const size_t v2226 = state.m_graph.m_roots[v1087][v2210];
                                        const bool v2227 = (0 < v2226);
                                        size_t v2231;
                                        if (v2227)
                                        {
                                            const size_t v2229 = state.m_graph.m_roots[v1087][v2210];
                                            const size_t v2230 = (static_cast<size_t>(v2229) - static_cast<size_t>(1));
                                            v2231 = v2230;
                                        }
                                        else
                                        {
                                            v2231 = 0;
                                        }

                                        const double v2233 = state.m_graph.m_deltas[v1087][v2210];
                                        const bool v2235 = state.m_graph.m_small[v1087][v2210];
                                        const bool v2236 = (v2235 == true);
                                        if (v2236)
                                        {
                                        }
                                        else
                                        {
                                            const size_t v2270 = (static_cast<size_t>(v2231) + static_cast<size_t>(1));
                                            const double v2272 = state.m_omega[v2270][v1087];
                                            const double v2273 = (v2272 * v2200);
                                            const double v2274 = (v2273 * 0x10000000000000p-40);
                                            const double v2275 = (-0x10000000000000p-40);
                                            const bool v2276 = (v2274 < v2275);
                                            double v2279;
                                            if (v2276)
                                            {
                                                const double v2277 = (-0x10000000000000p-40);
                                                v2279 = v2277;
                                            }
                                            else
                                            {
                                                const double v2278 = (v2273 * 0x10000000000000p-40);
                                                v2279 = v2278;
                                            }

                                            const bool v2280 = (0x10000000000000p-40 < v2279);
                                            double v2287;
                                            if (v2280)
                                            {
                                                v2287 = 0x10000000000000p-40;
                                            }
                                            else
                                            {
                                                const double v2281 = (v2273 * 0x10000000000000p-40);
                                                const double v2282 = (-0x10000000000000p-40);
                                                const bool v2283 = (v2281 < v2282);
                                                double v2286;
                                                if (v2283)
                                                {
                                                    const double v2284 = (-0x10000000000000p-40);
                                                    v2286 = v2284;
                                                }
                                                else
                                                {
                                                    const double v2285 = (v2273 * 0x10000000000000p-40);
                                                    v2286 = v2285;
                                                }

                                                v2287 = v2286;
                                            }

                                            const bool v2288 = (v2287 < 0.0);
                                            double v2290;
                                            if (v2288)
                                            {
                                                const double v2289 = (-v2287);
                                                v2290 = v2289;
                                            }
                                            else
                                            {
                                                v2290 = v2287;
                                            }

                                            const double v2291 = std::floor(v2290);
                                            const double v2292 = (v2290 - v2291);
                                            const bool v2293 = (0x10000000000000p-53 <= v2292);
                                            double v2295;
                                            if (v2293)
                                            {
                                                const double v2294 = (v2291 + 1.0);
                                                v2295 = v2294;
                                            }
                                            else
                                            {
                                                v2295 = v2291;
                                            }

                                            const bool v2296 = (v2287 < 0.0);
                                            double v2298;
                                            if (v2296)
                                            {
                                                const double v2297 = (-v2295);
                                                v2298 = v2297;
                                            }
                                            else
                                            {
                                                v2298 = v2295;
                                            }

                                            const std::int64_t v2299 = CodegenInteger::SaturatingFromFloat(v2298);
                                            const bool v2300 = (static_cast<std::int64_t>(1LL) <= v2299);
                                            std::int64_t v2301;
                                            if (v2300)
                                            {
                                                v2301 = v2299;
                                            }
                                            else
                                            {
                                                v2301 = static_cast<std::int64_t>(1LL);
                                            }

                                            const bool v2302 = (v2301 <= static_cast<std::int64_t>(4095LL));
                                            std::int64_t v2305;
                                            if (v2302)
                                            {
                                                const bool v2303 = (static_cast<std::int64_t>(1LL) <= v2299);
                                                std::int64_t v2304;
                                                if (v2303)
                                                {
                                                    v2304 = v2299;
                                                }
                                                else
                                                {
                                                    v2304 = static_cast<std::int64_t>(1LL);
                                                }

                                                v2305 = v2304;
                                            }
                                            else
                                            {
                                                v2305 = static_cast<std::int64_t>(4095LL);
                                            }

                                            const size_t v2340 = (static_cast<size_t>(v2231) + static_cast<size_t>(1));
                                            const double v2342 = state.m_oscillatorPhase[v1341][v2340][v1087];
                                            const double v2343 = (v2342 * v2200);
                                            const bool v2344 = (v2231 == v2224);
                                            const bool v2345 = (v2344 == true);
                                            std::int64_t v2352;
                                            if (v2345)
                                            {
                                                v2352 = v2305;
                                            }
                                            else
                                            {
                                                const size_t v2346 = (static_cast<size_t>(v2231) + static_cast<size_t>(1));
                                                const std::int64_t v2347 = static_cast<std::int64_t>(v2346);
                                                const size_t v2348 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                                                const std::int64_t v2349 = static_cast<std::int64_t>(v2348);
                                                const std::int64_t v2350 = (static_cast<std::int64_t>(v2305) - static_cast<std::int64_t>(v2347));
                                                const std::int64_t v2351 = (static_cast<std::int64_t>(v2350) + static_cast<std::int64_t>(v2349));
                                                v2352 = v2351;
                                            }

                                            const bool v2353 = (v2231 == v2224);
                                            const bool v2354 = (v2353 == true);
                                            double v2356;
                                            if (v2354)
                                            {
                                                v2356 = v2343;
                                            }
                                            else
                                            {
                                                const double v2355 = (v2343 + v2233);
                                                v2356 = v2355;
                                            }

                                            const bool v2357 = (static_cast<std::int64_t>(0LL) < v2352);
                                            bool v2358;
                                            if (v2357)
                                            {
                                                v2358 = true;
                                            }
                                            else
                                            {
                                                v2358 = false;
                                            }

                                            bool v2377;
                                            size_t v2378;
                                            if (v2358)
                                            {
                                                const bool v2359 = (v2352 < static_cast<std::int64_t>(2048LL));
                                                bool v2360;
                                                if (v2359)
                                                {
                                                    v2360 = true;
                                                }
                                                else
                                                {
                                                    v2360 = false;
                                                }

                                                bool v2375;
                                                size_t v2376;
                                                if (v2360)
                                                {
                                                    const size_t v2361 = static_cast<size_t>(v2352);
                                                    const size_t v2362 = (static_cast<size_t>(v2361) - static_cast<size_t>(1));
                                                    const size_t v2363 = (static_cast<size_t>(v2362) + static_cast<size_t>(1));
                                                    const double v2364 = static_cast<double>(v2363);
                                                    const double v2365 = (v2364 / 0x10000000000000p-40);
                                                    const double v2366 = (v2273 - v2365);
                                                    const double v2367 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                    const bool v2368 = (v2367 < v2366);
                                                    bool v2373;
                                                    size_t v2374;
                                                    if (v2368)
                                                    {
                                                        v2373 = false;
                                                        v2374 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        const double v2369 = (-v2366);
                                                        const bool v2370 = (v2367 < v2369);
                                                        bool v2371;
                                                        size_t v2372;
                                                        if (v2370)
                                                        {
                                                            v2371 = false;
                                                            v2372 = size_t{};
                                                        }
                                                        else
                                                        {
                                                            v2371 = true;
                                                            v2372 = v2362;
                                                        }

                                                        v2373 = v2371;
                                                        v2374 = v2372;
                                                    }

                                                    v2375 = v2373;
                                                    v2376 = v2374;
                                                }
                                                else
                                                {
                                                    v2375 = false;
                                                    v2376 = size_t{};
                                                }

                                                v2377 = v2375;
                                                v2378 = v2376;
                                            }
                                            else
                                            {
                                                v2377 = false;
                                                v2378 = size_t{};
                                            }

                                            if (v2377)
                                            {
                                                const size_t v2412 = (static_cast<size_t>(v2224) + static_cast<size_t>(1));
                                                const double v2414 = state.m_synthesisMagnitude[v2412][v1087];
                                                const size_t v2417 = (static_cast<size_t>(v2378) + static_cast<size_t>(1));
                                                const double v2419 = state.m_transform.m_synthesis.m_real[v2417][v1087];
                                                const size_t v2420 = (static_cast<size_t>(v2378) + static_cast<size_t>(1));
                                                const double v2422 = state.m_transform.m_synthesis.m_imag[v2420][v1087];
                                                const double v2423 = std::floor(v2356);
                                                const double v2424 = (v2356 - v2423);
                                                const float v2425 = static_cast<float>(v2424);
                                                const double v2426 = (v1358 * v2414);
                                                const float v2427 = static_cast<float>(v2426);
                                                const bool v2428 = (0.0f <= v2425);
                                                bool v2429;
                                                if (v2428)
                                                {
                                                    v2429 = true;
                                                }
                                                else
                                                {
                                                    v2429 = false;
                                                }

                                                const bool v2430 = (v2425 <= 1.0f);
                                                bool v2431;
                                                if (v2430)
                                                {
                                                    v2431 = true;
                                                }
                                                else
                                                {
                                                    v2431 = false;
                                                }

                                                bool v2432;
                                                if (v2429)
                                                {
                                                    v2432 = v2431;
                                                }
                                                else
                                                {
                                                    v2432 = false;
                                                }

                                                const bool v2433 = (v2432 == true);
                                                double v2443;
                                                double v2444;
                                                if (v2433)
                                                {
                                                    const float v2434 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2425))[0];
                                                    const float v2435 = (v2427 * v2434);
                                                    const double v2436 = static_cast<double>(v2435);
                                                    const float v2437 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2425))[0];
                                                    const float v2438 = (v2427 * v2437);
                                                    const double v2439 = static_cast<double>(v2438);
                                                    v2443 = v2436;
                                                    v2444 = v2439;
                                                }
                                                else
                                                {
                                                    const double v2440 = static_cast<double>(v2427);
                                                    const float v2441 = (v2427 * 0.0f);
                                                    const double v2442 = static_cast<double>(v2441);
                                                    v2443 = v2440;
                                                    v2444 = v2442;
                                                }

                                                const size_t v2445 = (static_cast<size_t>(v2378) + static_cast<size_t>(1));
                                                const double v2446 = (v2422 + v2444);
                                                const size_t v2447 = (static_cast<size_t>(v2378) + static_cast<size_t>(1));
                                                const double v2448 = (v2419 + v2443);
                                                state.m_transform.m_synthesis.m_real[v2447][v1087] = v2448;
                                                state.m_transform.m_synthesis.m_imag[v2445][v1087] = v2446;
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
                                const double v2449 = static_cast<double>(v1121);
                                const double v2450 = static_cast<double>(v1122);
                                const double v2451 = (v2449 / v2450);
                                const size_t v2459 = state.m_graph.m_size[v1087];
                                struct loop_v2460_Type
                                {
                                };

                                [[maybe_unused]] loop_v2460_Type loop_v2460;
                                for (std::size_t v2461 = 0; v2461 < v2459; ++v2461)
                                {
                                    const size_t v2470 = state.m_graph.m_bins[v1087][v2461];
                                    const bool v2471 = (0 < v2470);
                                    size_t v2475;
                                    if (v2471)
                                    {
                                        const size_t v2473 = state.m_graph.m_bins[v1087][v2461];
                                        const size_t v2474 = (static_cast<size_t>(v2473) - static_cast<size_t>(1));
                                        v2475 = v2474;
                                    }
                                    else
                                    {
                                        v2475 = 0;
                                    }

                                    const size_t v2477 = state.m_graph.m_roots[v1087][v2461];
                                    const bool v2478 = (0 < v2477);
                                    size_t v2482;
                                    if (v2478)
                                    {
                                        const size_t v2480 = state.m_graph.m_roots[v1087][v2461];
                                        const size_t v2481 = (static_cast<size_t>(v2480) - static_cast<size_t>(1));
                                        v2482 = v2481;
                                    }
                                    else
                                    {
                                        v2482 = 0;
                                    }

                                    const double v2484 = state.m_graph.m_deltas[v1087][v2461];
                                    const bool v2486 = state.m_graph.m_small[v1087][v2461];
                                    const bool v2487 = (v2486 == true);
                                    if (v2487)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v2521 = (static_cast<size_t>(v2482) + static_cast<size_t>(1));
                                        const double v2523 = state.m_omega[v2521][v1087];
                                        const double v2524 = (v2523 * v2451);
                                        const double v2525 = (v2524 * 0x10000000000000p-40);
                                        const double v2526 = (-0x10000000000000p-40);
                                        const bool v2527 = (v2525 < v2526);
                                        double v2530;
                                        if (v2527)
                                        {
                                            const double v2528 = (-0x10000000000000p-40);
                                            v2530 = v2528;
                                        }
                                        else
                                        {
                                            const double v2529 = (v2524 * 0x10000000000000p-40);
                                            v2530 = v2529;
                                        }

                                        const bool v2531 = (0x10000000000000p-40 < v2530);
                                        double v2538;
                                        if (v2531)
                                        {
                                            v2538 = 0x10000000000000p-40;
                                        }
                                        else
                                        {
                                            const double v2532 = (v2524 * 0x10000000000000p-40);
                                            const double v2533 = (-0x10000000000000p-40);
                                            const bool v2534 = (v2532 < v2533);
                                            double v2537;
                                            if (v2534)
                                            {
                                                const double v2535 = (-0x10000000000000p-40);
                                                v2537 = v2535;
                                            }
                                            else
                                            {
                                                const double v2536 = (v2524 * 0x10000000000000p-40);
                                                v2537 = v2536;
                                            }

                                            v2538 = v2537;
                                        }

                                        const bool v2539 = (v2538 < 0.0);
                                        double v2541;
                                        if (v2539)
                                        {
                                            const double v2540 = (-v2538);
                                            v2541 = v2540;
                                        }
                                        else
                                        {
                                            v2541 = v2538;
                                        }

                                        const double v2542 = std::floor(v2541);
                                        const double v2543 = (v2541 - v2542);
                                        const bool v2544 = (0x10000000000000p-53 <= v2543);
                                        double v2546;
                                        if (v2544)
                                        {
                                            const double v2545 = (v2542 + 1.0);
                                            v2546 = v2545;
                                        }
                                        else
                                        {
                                            v2546 = v2542;
                                        }

                                        const bool v2547 = (v2538 < 0.0);
                                        double v2549;
                                        if (v2547)
                                        {
                                            const double v2548 = (-v2546);
                                            v2549 = v2548;
                                        }
                                        else
                                        {
                                            v2549 = v2546;
                                        }

                                        const std::int64_t v2550 = CodegenInteger::SaturatingFromFloat(v2549);
                                        const bool v2551 = (static_cast<std::int64_t>(1LL) <= v2550);
                                        std::int64_t v2552;
                                        if (v2551)
                                        {
                                            v2552 = v2550;
                                        }
                                        else
                                        {
                                            v2552 = static_cast<std::int64_t>(1LL);
                                        }

                                        const bool v2553 = (v2552 <= static_cast<std::int64_t>(4095LL));
                                        std::int64_t v2556;
                                        if (v2553)
                                        {
                                            const bool v2554 = (static_cast<std::int64_t>(1LL) <= v2550);
                                            std::int64_t v2555;
                                            if (v2554)
                                            {
                                                v2555 = v2550;
                                            }
                                            else
                                            {
                                                v2555 = static_cast<std::int64_t>(1LL);
                                            }

                                            v2556 = v2555;
                                        }
                                        else
                                        {
                                            v2556 = static_cast<std::int64_t>(4095LL);
                                        }

                                        const size_t v2591 = (static_cast<size_t>(v2482) + static_cast<size_t>(1));
                                        const double v2593 = state.m_oscillatorPhase[v1341][v2591][v1087];
                                        const double v2594 = (v2593 * v2451);
                                        const bool v2595 = (v2482 == v2475);
                                        const bool v2596 = (v2595 == true);
                                        std::int64_t v2603;
                                        if (v2596)
                                        {
                                            v2603 = v2556;
                                        }
                                        else
                                        {
                                            const size_t v2597 = (static_cast<size_t>(v2482) + static_cast<size_t>(1));
                                            const std::int64_t v2598 = static_cast<std::int64_t>(v2597);
                                            const size_t v2599 = (static_cast<size_t>(v2475) + static_cast<size_t>(1));
                                            const std::int64_t v2600 = static_cast<std::int64_t>(v2599);
                                            const std::int64_t v2601 = (static_cast<std::int64_t>(v2556) - static_cast<std::int64_t>(v2598));
                                            const std::int64_t v2602 = (static_cast<std::int64_t>(v2601) + static_cast<std::int64_t>(v2600));
                                            v2603 = v2602;
                                        }

                                        const bool v2604 = (v2482 == v2475);
                                        const bool v2605 = (v2604 == true);
                                        double v2607;
                                        if (v2605)
                                        {
                                            v2607 = v2594;
                                        }
                                        else
                                        {
                                            const double v2606 = (v2594 + v2484);
                                            v2607 = v2606;
                                        }

                                        const bool v2608 = (static_cast<std::int64_t>(0LL) < v2603);
                                        bool v2609;
                                        if (v2608)
                                        {
                                            v2609 = true;
                                        }
                                        else
                                        {
                                            v2609 = false;
                                        }

                                        bool v2628;
                                        size_t v2629;
                                        if (v2609)
                                        {
                                            const bool v2610 = (v2603 < static_cast<std::int64_t>(2048LL));
                                            bool v2611;
                                            if (v2610)
                                            {
                                                v2611 = true;
                                            }
                                            else
                                            {
                                                v2611 = false;
                                            }

                                            bool v2626;
                                            size_t v2627;
                                            if (v2611)
                                            {
                                                const size_t v2612 = static_cast<size_t>(v2603);
                                                const size_t v2613 = (static_cast<size_t>(v2612) - static_cast<size_t>(1));
                                                const size_t v2614 = (static_cast<size_t>(v2613) + static_cast<size_t>(1));
                                                const double v2615 = static_cast<double>(v2614);
                                                const double v2616 = (v2615 / 0x10000000000000p-40);
                                                const double v2617 = (v2524 - v2616);
                                                const double v2618 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                const bool v2619 = (v2618 < v2617);
                                                bool v2624;
                                                size_t v2625;
                                                if (v2619)
                                                {
                                                    v2624 = false;
                                                    v2625 = size_t{};
                                                }
                                                else
                                                {
                                                    const double v2620 = (-v2617);
                                                    const bool v2621 = (v2618 < v2620);
                                                    bool v2622;
                                                    size_t v2623;
                                                    if (v2621)
                                                    {
                                                        v2622 = false;
                                                        v2623 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        v2622 = true;
                                                        v2623 = v2613;
                                                    }

                                                    v2624 = v2622;
                                                    v2625 = v2623;
                                                }

                                                v2626 = v2624;
                                                v2627 = v2625;
                                            }
                                            else
                                            {
                                                v2626 = false;
                                                v2627 = size_t{};
                                            }

                                            v2628 = v2626;
                                            v2629 = v2627;
                                        }
                                        else
                                        {
                                            v2628 = false;
                                            v2629 = size_t{};
                                        }

                                        if (v2628)
                                        {
                                            const size_t v2663 = (static_cast<size_t>(v2475) + static_cast<size_t>(1));
                                            const double v2665 = state.m_synthesisMagnitude[v2663][v1087];
                                            const size_t v2668 = (static_cast<size_t>(v2629) + static_cast<size_t>(1));
                                            const double v2670 = state.m_transform.m_synthesis.m_real[v2668][v1087];
                                            const size_t v2671 = (static_cast<size_t>(v2629) + static_cast<size_t>(1));
                                            const double v2673 = state.m_transform.m_synthesis.m_imag[v2671][v1087];
                                            const double v2674 = std::floor(v2607);
                                            const double v2675 = (v2607 - v2674);
                                            const float v2676 = static_cast<float>(v2675);
                                            const double v2677 = (v1358 * v2665);
                                            const float v2678 = static_cast<float>(v2677);
                                            const bool v2679 = (0.0f <= v2676);
                                            bool v2680;
                                            if (v2679)
                                            {
                                                v2680 = true;
                                            }
                                            else
                                            {
                                                v2680 = false;
                                            }

                                            const bool v2681 = (v2676 <= 1.0f);
                                            bool v2682;
                                            if (v2681)
                                            {
                                                v2682 = true;
                                            }
                                            else
                                            {
                                                v2682 = false;
                                            }

                                            bool v2683;
                                            if (v2680)
                                            {
                                                v2683 = v2682;
                                            }
                                            else
                                            {
                                                v2683 = false;
                                            }

                                            const bool v2684 = (v2683 == true);
                                            double v2694;
                                            double v2695;
                                            if (v2684)
                                            {
                                                const float v2685 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2676))[0];
                                                const float v2686 = (v2678 * v2685);
                                                const double v2687 = static_cast<double>(v2686);
                                                const float v2688 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2676))[0];
                                                const float v2689 = (v2678 * v2688);
                                                const double v2690 = static_cast<double>(v2689);
                                                v2694 = v2687;
                                                v2695 = v2690;
                                            }
                                            else
                                            {
                                                const double v2691 = static_cast<double>(v2678);
                                                const float v2692 = (v2678 * 0.0f);
                                                const double v2693 = static_cast<double>(v2692);
                                                v2694 = v2691;
                                                v2695 = v2693;
                                            }

                                            const size_t v2696 = (static_cast<size_t>(v2629) + static_cast<size_t>(1));
                                            const double v2697 = (v2673 + v2695);
                                            const size_t v2698 = (static_cast<size_t>(v2629) + static_cast<size_t>(1));
                                            const double v2699 = (v2670 + v2694);
                                            state.m_transform.m_synthesis.m_real[v2698][v1087] = v2699;
                                            state.m_transform.m_synthesis.m_imag[v2696][v1087] = v2697;
                                        }
                                        else
                                        {
                                        }

                                    }

                                }

                            }

                        }

                    }

                }

            }

            state.m_transform.IFFT();
            const size_t v2700 = input.m_frame.m_frameSize;
            struct loop_v2701_Type
            {
            };

            [[maybe_unused]] loop_v2701_Type loop_v2701;
            for (std::size_t v2702 = 0; v2702 < v2700; ++v2702)
            {
                const float v2736 = state.m_windowCosine[v2702];
                const float v2737 = (1.0f - v2736);
                const float v2738 = (0x800000p-24f * v2737);
                const double v2739 = static_cast<double>(v2738);
                const size_t v2740 = input.m_frame.m_count;
                struct loop_v2741_Type
                {
                };

                [[maybe_unused]] loop_v2741_Type loop_v2741;
                for (std::size_t v2742 = 0; v2742 < v2740; ++v2742)
                {
                    const double v2745 = state.m_transform.m_output.m_table[v2702][v2742];
                    const double v2746 = (v2745 * v2739);
                    state.m_transform.m_output.m_table[v2702][v2742] = v2746;
                }

            }

        }
        else
        {
            if (input.m_frame.m_stage == 1u)
            {
                state.m_transform.FFT();
                const size_t v2747 = input.m_frame.m_count;
                struct loop_v2748_Type
                {
                };

                [[maybe_unused]] loop_v2748_Type loop_v2748;
                for (std::size_t v2749 = 0; v2749 < v2747; ++v2749)
                {
                    const double v2783 = state.m_slew[v2749];
                    const bool v2784 = (0x10000000000000p-53 <= v2783);
                    if (v2784)
                    {
                        struct loop_v2785_Type
                        {
                        };

                        [[maybe_unused]] loop_v2785_Type loop_v2785;
                        for (std::size_t v2786 = 0; v2786 < 2047; ++v2786)
                        {
                            const size_t v2789 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const double v2791 = state.m_transform.m_analysis.m_real[v2789][v2749];
                            const size_t v2792 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const double v2794 = state.m_transform.m_analysis.m_imag[v2792][v2749];
                            const double v2795 = (v2791 * v2791);
                            const double v2796 = (v2794 * v2794);
                            const double v2797 = (v2795 + v2796);
                            const double v2798 = std::sqrt(v2797);
                            const double v2799 = (Math::ATan2(v2794, v2791) / 0x1921FB54442D18p-50);
                            const size_t v2833 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const double v2835 = state.m_previousPhase[v2833][v2749];
                            const size_t v2836 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const size_t v2837 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const size_t v2838 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const size_t v2839 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const double v2840 = static_cast<double>(v2839);
                            const double v2841 = (v2840 / 0x10000000000000p-40);
                            const double v2842 = (v2799 - v2835);
                            const double v2843 = (v2841 * 0x10000000000000p-42);
                            const double v2844 = (v2842 - v2843);
                            const double v2845 = std::floor(v2844);
                            const double v2846 = (v2844 - v2845);
                            const bool v2847 = (0x10000000000000p-53 < v2846);
                            double v2849;
                            if (v2847)
                            {
                                const double v2848 = (v2846 - 1.0);
                                v2849 = v2848;
                            }
                            else
                            {
                                v2849 = v2846;
                            }

                            const double v2850 = (v2849 / 0x10000000000000p-42);
                            const double v2851 = (v2850 + v2841);
                            state.m_analysisMagnitude[v2836][v2749] = v2798;
                            state.m_analysisPhase[v2837][v2749] = v2799;
                            state.m_omega[v2838][v2749] = v2851;
                            const size_t v2885 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const double v2887 = state.m_synthesisMagnitude[v2885][v2749];
                            const size_t v2888 = (static_cast<size_t>(v2786) + static_cast<size_t>(1));
                            const bool v2889 = (v2887 < v2798);
                            double v2893;
                            if (v2889)
                            {
                                const double v2890 = (v2798 - v2887);
                                const double v2891 = (v2890 * 1.0);
                                const double v2892 = (v2887 + v2891);
                                v2893 = v2892;
                            }
                            else
                            {
                                v2893 = v2798;
                            }

                            state.m_synthesisMagnitude[v2888][v2749] = v2893;
                        }

                    }
                    else
                    {
                        const bool v2894 = (v2783 < 0x1fef9db22d0e56p-54);
                        double v2895;
                        if (v2894)
                        {
                            v2895 = v2783;
                        }
                        else
                        {
                            v2895 = 0x1fef9db22d0e56p-54;
                        }

                        const double v2896 = (v2895 * 0x1921fb54442d18p-50);
                        const bool v2897 = (v2896 <= 0x1999999999999ap-57);
                        double v2939;
                        if (v2897)
                        {
                            const double v2898 = (-1.0);
                            const double v2899 = (v2898 / 0x18000000000000p-48);
                            const double v2900 = (v2899 * v2896);
                            const double v2901 = (1.0 / 0x18000000000000p-50);
                            const double v2902 = (v2900 + v2901);
                            const double v2903 = (v2902 * v2896);
                            const double v2904 = (v2903 - 0x10000000000000p-53);
                            const double v2905 = (v2904 * v2896);
                            const double v2906 = (v2905 + 1.0);
                            const double v2907 = (v2896 * v2906);
                            v2939 = v2907;
                        }
                        else
                        {
                            const double v2908 = (v2896 * 0x10000000000000p-55);
                            const double v2909 = (-1.0);
                            const double v2910 = (v2909 / 0x16800000000000p-43);
                            const double v2911 = (v2910 * v2908);
                            const double v2912 = (1.0 / 0x1e000000000000p-46);
                            const double v2913 = (v2911 + v2912);
                            const double v2914 = (v2913 * v2908);
                            const double v2915 = (1.0 / 0x18000000000000p-48);
                            const double v2916 = (v2914 - v2915);
                            const double v2917 = (v2916 * v2908);
                            const double v2918 = (1.0 / 0x18000000000000p-50);
                            const double v2919 = (v2917 + v2918);
                            const double v2920 = (v2919 * v2908);
                            const double v2921 = (v2920 - 0x10000000000000p-53);
                            const double v2922 = (v2921 * v2908);
                            const double v2923 = (v2922 + 1.0);
                            const double v2924 = (v2908 * v2923);
                            const double v2925 = (0x10000000000000p-51 - v2924);
                            const double v2926 = (v2924 * v2925);
                            const double v2927 = (0x10000000000000p-51 - v2924);
                            const double v2928 = (v2924 * v2927);
                            const double v2929 = (0x10000000000000p-51 - v2928);
                            const double v2930 = (v2926 * v2929);
                            const double v2931 = (0x10000000000000p-51 - v2924);
                            const double v2932 = (v2924 * v2931);
                            const double v2933 = (0x10000000000000p-51 - v2924);
                            const double v2934 = (v2924 * v2933);
                            const double v2935 = (0x10000000000000p-51 - v2934);
                            const double v2936 = (v2932 * v2935);
                            const double v2937 = (0x10000000000000p-51 - v2936);
                            const double v2938 = (v2930 * v2937);
                            v2939 = v2938;
                        }

                        struct loop_v2940_Type
                        {
                        };

                        [[maybe_unused]] loop_v2940_Type loop_v2940;
                        for (std::size_t v2941 = 0; v2941 < 2047; ++v2941)
                        {
                            const size_t v2944 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const double v2946 = state.m_transform.m_analysis.m_real[v2944][v2749];
                            const size_t v2947 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const double v2949 = state.m_transform.m_analysis.m_imag[v2947][v2749];
                            const double v2950 = (v2946 * v2946);
                            const double v2951 = (v2949 * v2949);
                            const double v2952 = (v2950 + v2951);
                            const double v2953 = std::sqrt(v2952);
                            const double v2954 = (Math::ATan2(v2949, v2946) / 0x1921FB54442D18p-50);
                            const size_t v2988 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const double v2990 = state.m_previousPhase[v2988][v2749];
                            const size_t v2991 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const size_t v2992 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const size_t v2993 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const size_t v2994 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const double v2995 = static_cast<double>(v2994);
                            const double v2996 = (v2995 / 0x10000000000000p-40);
                            const double v2997 = (v2954 - v2990);
                            const double v2998 = (v2996 * 0x10000000000000p-42);
                            const double v2999 = (v2997 - v2998);
                            const double v3000 = std::floor(v2999);
                            const double v3001 = (v2999 - v3000);
                            const bool v3002 = (0x10000000000000p-53 < v3001);
                            double v3004;
                            if (v3002)
                            {
                                const double v3003 = (v3001 - 1.0);
                                v3004 = v3003;
                            }
                            else
                            {
                                v3004 = v3001;
                            }

                            const double v3005 = (v3004 / 0x10000000000000p-42);
                            const double v3006 = (v3005 + v2996);
                            state.m_analysisMagnitude[v2991][v2749] = v2953;
                            state.m_analysisPhase[v2992][v2749] = v2954;
                            state.m_omega[v2993][v2749] = v3006;
                            const size_t v3040 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const double v3042 = state.m_synthesisMagnitude[v3040][v2749];
                            const size_t v3043 = (static_cast<size_t>(v2941) + static_cast<size_t>(1));
                            const bool v3044 = (v3042 < v2953);
                            double v3048;
                            if (v3044)
                            {
                                const double v3045 = (v2953 - v3042);
                                const double v3046 = (v3045 * v2939);
                                const double v3047 = (v3042 + v3046);
                                v3048 = v3047;
                            }
                            else
                            {
                                v3048 = v2953;
                            }

                            state.m_synthesisMagnitude[v3043][v2749] = v3048;
                        }

                    }

                }

                const size_t v3049 = input.m_frame.m_count;
                struct loop_v3050_Type
                {
                };

                [[maybe_unused]] loop_v3050_Type loop_v3050;
                for (std::size_t v3051 = 0; v3051 < v3049; ++v3051)
                {
                    const size_t v3052 = 0;
                    state.m_graph.m_size[v3051] = v3052;
                    [[maybe_unused]] double loop_v3053;
                    loop_v3053 = 0.0;
                    for (std::size_t v3054 = 0; v3054 < 2047; ++v3054)
                    {
                        const size_t v3088 = (static_cast<size_t>(v3054) + static_cast<size_t>(1));
                        const double v3090 = state.m_analysisMagnitude[v3088][v3051];
                        const size_t v3124 = (static_cast<size_t>(v3054) + static_cast<size_t>(1));
                        const double v3126 = state.m_previousMagnitude[v3124][v3051];
                        const bool v3127 = (loop_v3053 <= v3090);
                        double v3128;
                        if (v3127)
                        {
                            v3128 = v3090;
                        }
                        else
                        {
                            v3128 = loop_v3053;
                        }

                        const bool v3129 = (v3128 <= v3126);
                        double v3132;
                        if (v3129)
                        {
                            v3132 = v3126;
                        }
                        else
                        {
                            const bool v3130 = (loop_v3053 <= v3090);
                            double v3131;
                            if (v3130)
                            {
                                v3131 = v3090;
                            }
                            else
                            {
                                v3131 = loop_v3053;
                            }

                            v3132 = v3131;
                        }

                        loop_v3053 = v3132;
                    }

                    const bool v3133 = (input.m_schmitt == true);
                    double v3134;
                    if (v3133)
                    {
                        v3134 = 0x10763f01e8e5aep-64;
                    }
                    else
                    {
                        v3134 = input.m_fixedFloor;
                    }

                    const double v3135 = (loop_v3053 * v3134);
                    const double v3136 = (loop_v3053 * 0x10624dd2f1a9fcp-62);
                    struct loop_v3137_Type
                    {
                    };

                    [[maybe_unused]] loop_v3137_Type loop_v3137;
                    for (std::size_t v3138 = 0; v3138 < 2047; ++v3138)
                    {
                        const size_t v3172 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                        const double v3174 = state.m_analysisMagnitude[v3172][v3051];
                        const size_t v3183 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                        const unsigned v3184 = state.m_graph.m_gates[v3051][v3183];
                        const size_t v3185 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                        const bool v3186 = (input.m_schmitt == true);
                        unsigned v3196;
                        if (v3186)
                        {
                            const bool v3187 = (v3174 <= 0.0);
                            unsigned v3193;
                            if (v3187)
                            {
                                v3193 = 0u;
                            }
                            else
                            {
                                const bool v3188 = (v3174 < v3135);
                                unsigned v3192;
                                if (v3188)
                                {
                                    v3192 = 0u;
                                }
                                else
                                {
                                    unsigned v3191;
                                    if (v3184 == 0u)
                                    {
                                        const bool v3189 = (v3136 < v3174);
                                        unsigned v3190;
                                        if (v3189)
                                        {
                                            v3190 = 1u;
                                        }
                                        else
                                        {
                                            v3190 = 0u;
                                        }

                                        v3191 = v3190;
                                    }
                                    else
                                    {
                                        if (v3184 == 1u)
                                        {
                                        }
                                        else
                                        {
                                        }

                                        v3191 = 2u;
                                    }

                                    v3192 = v3191;
                                }

                                v3193 = v3192;
                            }

                            v3196 = v3193;
                        }
                        else
                        {
                            const bool v3194 = (v3174 < v3135);
                            unsigned v3195;
                            if (v3194)
                            {
                                v3195 = 0u;
                            }
                            else
                            {
                                v3195 = 2u;
                            }

                            v3196 = v3195;
                        }

                        state.m_graph.m_gates[v3051][v3185] = v3196;
                        const bool v3197 = (input.m_schmitt == true);
                        unsigned v3207;
                        if (v3197)
                        {
                            const bool v3198 = (v3174 <= 0.0);
                            unsigned v3204;
                            if (v3198)
                            {
                                v3204 = 0u;
                            }
                            else
                            {
                                const bool v3199 = (v3174 < v3135);
                                unsigned v3203;
                                if (v3199)
                                {
                                    v3203 = 0u;
                                }
                                else
                                {
                                    unsigned v3202;
                                    if (v3184 == 0u)
                                    {
                                        const bool v3200 = (v3136 < v3174);
                                        unsigned v3201;
                                        if (v3200)
                                        {
                                            v3201 = 1u;
                                        }
                                        else
                                        {
                                            v3201 = 0u;
                                        }

                                        v3202 = v3201;
                                    }
                                    else
                                    {
                                        if (v3184 == 1u)
                                        {
                                        }
                                        else
                                        {
                                        }

                                        v3202 = 2u;
                                    }

                                    v3203 = v3202;
                                }

                                v3204 = v3203;
                            }

                            v3207 = v3204;
                        }
                        else
                        {
                            const bool v3205 = (v3174 < v3135);
                            unsigned v3206;
                            if (v3205)
                            {
                                v3206 = 0u;
                            }
                            else
                            {
                                v3206 = 2u;
                            }

                            v3207 = v3206;
                        }

                        if (v3207 == 0u)
                        {
                            const std::uint64_t v3208 = (state.m_rng[v3051] + static_cast<std::uint64_t>(11400714819323198485ULL));
                            const std::uint64_t v3209 = (v3208 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                            const std::uint64_t v3210 = (v3208 ^ v3209);
                            const std::uint64_t v3211 = (v3210 * static_cast<std::uint64_t>(13787848793156543929ULL));
                            const std::uint64_t v3212 = (v3211 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                            const std::uint64_t v3213 = (v3211 ^ v3212);
                            const std::uint64_t v3214 = (v3213 * static_cast<std::uint64_t>(10723151780598845931ULL));
                            const std::uint64_t v3215 = (v3214 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                            const std::uint64_t v3216 = (v3214 ^ v3215);
                            const std::uint64_t v3217 = (v3216 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                            const double v3218 = static_cast<double>(v3217);
                            const float v3219 = static_cast<float>(v3218);
                            const float v3220 = (1.0f / 0x800000p1f);
                            const float v3221 = (v3219 * v3220);
                            const float v3222 = (v3221 - 0x800000p-24f);
                            const double v3223 = static_cast<double>(v3222);
                            state.m_rng[v3051] = v3208;
                            const size_t v3231 = state.m_graph.m_size[v3051];
                            const bool v3232 = (v3231 < 2047);
                            if (v3232)
                            {
                                const size_t v3233 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                                const size_t v3234 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                                const size_t v3235 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                                const bool v3236 = true;
                                const size_t v3237 = (static_cast<size_t>(v3231) + static_cast<size_t>(1));
                                state.m_graph.m_size[v3051] = v3237;
                                state.m_graph.m_lookup[v3051][v3233] = v3231;
                                state.m_graph.m_bins[v3051][v3231] = v3234;
                                state.m_graph.m_roots[v3051][v3231] = v3235;
                                state.m_graph.m_deltas[v3051][v3231] = v3223;
                                state.m_graph.m_small[v3051][v3231] = v3236;
                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            if (v3207 == 1u)
                            {
                                const size_t v3271 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                                const double v3273 = state.m_previousMagnitude[v3271][v3051];
                                const size_t v3274 = (static_cast<size_t>(v3138) + static_cast<size_t>(2047));
                                const size_t v3275 = state.m_queue.m_size;
                                const bool v3276 = (v3275 < 4096);
                                if (v3276)
                                {
                                    state.m_queue.Push(v3273, v3274);
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                                const size_t v3310 = (static_cast<size_t>(v3138) + static_cast<size_t>(1));
                                const double v3312 = state.m_previousMagnitude[v3310][v3051];
                                const size_t v3313 = (static_cast<size_t>(v3138) + static_cast<size_t>(2047));
                                const size_t v3314 = state.m_queue.m_size;
                                const bool v3315 = (v3314 < 4096);
                                if (v3315)
                                {
                                    state.m_queue.Push(v3312, v3313);
                                }
                                else
                                {
                                }

                            }

                        }

                    }

                    struct loop_v3316_Type
                    {
                    };

                    [[maybe_unused]] loop_v3316_Type loop_v3316;
                    for (std::size_t v3317 = 0; v3317 < 4094; ++v3317)
                    {
                        [[maybe_unused]] const auto v3318 = state.m_queue.TryPop();
                        bool v3323;
                        size_t v3324;
                        bool v3325;
                        if (v3318.m_present)
                        {
                            const bool v3319 = (2047 <= v3318.m_value.m_payload);
                            size_t v3321;
                            bool v3322;
                            if (v3319)
                            {
                                const size_t v3320 = (static_cast<size_t>(v3318.m_value.m_payload) - static_cast<size_t>(2047));
                                v3321 = v3320;
                                v3322 = true;
                            }
                            else
                            {
                                v3321 = v3318.m_value.m_payload;
                                v3322 = false;
                            }

                            v3323 = true;
                            v3324 = v3321;
                            v3325 = v3322;
                        }
                        else
                        {
                            v3323 = false;
                            v3324 = size_t{};
                            v3325 = bool{};
                        }

                        bool v3803;
                        if (v3323)
                        {
                            const bool v3327 = (v3325 == true);
                            if (v3327)
                            {
                                const size_t v3336 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                const size_t v3337 = state.m_graph.m_lookup[v3051][v3336];
                                const size_t v3338 = state.m_graph.m_size[v3051];
                                const bool v3339 = (v3337 < v3338);
                                bool v3340;
                                if (v3339)
                                {
                                    v3340 = true;
                                }
                                else
                                {
                                    v3340 = false;
                                }

                                bool v3346;
                                if (v3340)
                                {
                                    const size_t v3342 = state.m_graph.m_bins[v3051][v3337];
                                    const size_t v3343 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                    const bool v3344 = (v3342 == v3343);
                                    bool v3345;
                                    if (v3344)
                                    {
                                        v3345 = true;
                                    }
                                    else
                                    {
                                        v3345 = false;
                                    }

                                    v3346 = v3345;
                                }
                                else
                                {
                                    v3346 = false;
                                }

                                const bool v3347 = (v3346 == true);
                                if (v3347)
                                {
                                }
                                else
                                {
                                    const size_t v3381 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                    const double v3383 = state.m_omega[v3381][v3051];
                                    const size_t v3391 = state.m_graph.m_size[v3051];
                                    const bool v3392 = (v3391 < 2047);
                                    if (v3392)
                                    {
                                        const size_t v3393 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const size_t v3394 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const size_t v3395 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const double v3396 = (v3383 * 0x10000000000000p-42);
                                        const bool v3397 = false;
                                        const size_t v3398 = (static_cast<size_t>(v3391) + static_cast<size_t>(1));
                                        state.m_graph.m_size[v3051] = v3398;
                                        state.m_graph.m_lookup[v3051][v3393] = v3391;
                                        state.m_graph.m_bins[v3051][v3391] = v3394;
                                        state.m_graph.m_roots[v3051][v3391] = v3395;
                                        state.m_graph.m_deltas[v3051][v3391] = v3396;
                                        state.m_graph.m_small[v3051][v3391] = v3397;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v3432 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                    const double v3434 = state.m_analysisMagnitude[v3432][v3051];
                                    const size_t v3435 = state.m_queue.m_size;
                                    const bool v3436 = (v3435 < 4096);
                                    if (v3436)
                                    {
                                        state.m_queue.Push(v3434, v3324);
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                                const size_t v3437 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                const bool v3438 = (v3437 < 2047);
                                bool v3439;
                                size_t v3440;
                                if (v3438)
                                {
                                    v3439 = true;
                                    v3440 = v3437;
                                }
                                else
                                {
                                    v3439 = false;
                                    v3440 = size_t{};
                                }

                                if (v3439)
                                {
                                    const size_t v3449 = (static_cast<size_t>(v3440) + static_cast<size_t>(1));
                                    const size_t v3450 = state.m_graph.m_lookup[v3051][v3449];
                                    const size_t v3451 = state.m_graph.m_size[v3051];
                                    const bool v3452 = (v3450 < v3451);
                                    bool v3453;
                                    if (v3452)
                                    {
                                        v3453 = true;
                                    }
                                    else
                                    {
                                        v3453 = false;
                                    }

                                    bool v3459;
                                    if (v3453)
                                    {
                                        const size_t v3455 = state.m_graph.m_bins[v3051][v3450];
                                        const size_t v3456 = (static_cast<size_t>(v3440) + static_cast<size_t>(1));
                                        const bool v3457 = (v3455 == v3456);
                                        bool v3458;
                                        if (v3457)
                                        {
                                            v3458 = true;
                                        }
                                        else
                                        {
                                            v3458 = false;
                                        }

                                        v3459 = v3458;
                                    }
                                    else
                                    {
                                        v3459 = false;
                                    }

                                    const bool v3460 = (v3459 == true);
                                    if (v3460)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v3470 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const size_t v3471 = state.m_graph.m_lookup[v3051][v3470];
                                        const size_t v3472 = state.m_graph.m_roots[v3051][v3471];
                                        const bool v3473 = (0 < v3472);
                                        size_t v3480;
                                        if (v3473)
                                        {
                                            const size_t v3476 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                            const size_t v3477 = state.m_graph.m_lookup[v3051][v3476];
                                            const size_t v3478 = state.m_graph.m_roots[v3051][v3477];
                                            const size_t v3479 = (static_cast<size_t>(v3478) - static_cast<size_t>(1));
                                            v3480 = v3479;
                                        }
                                        else
                                        {
                                            v3480 = 0;
                                        }

                                        const size_t v3483 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const size_t v3484 = state.m_graph.m_lookup[v3051][v3483];
                                        const double v3485 = state.m_graph.m_deltas[v3051][v3484];
                                        const size_t v3524 = (static_cast<size_t>(v3440) + static_cast<size_t>(1));
                                        const double v3526 = state.m_analysisPhase[v3524][v3051];
                                        const size_t v3560 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const double v3562 = state.m_analysisPhase[v3560][v3051];
                                        const double v3563 = (v3526 - v3562);
                                        const bool v3564 = (v3480 == v3324);
                                        const bool v3565 = (v3564 == true);
                                        double v3567;
                                        if (v3565)
                                        {
                                            v3567 = v3563;
                                        }
                                        else
                                        {
                                            const double v3566 = (v3563 + v3485);
                                            v3567 = v3566;
                                        }

                                        const size_t v3575 = state.m_graph.m_size[v3051];
                                        const bool v3576 = (v3575 < 2047);
                                        if (v3576)
                                        {
                                            const size_t v3577 = (static_cast<size_t>(v3440) + static_cast<size_t>(1));
                                            const size_t v3578 = (static_cast<size_t>(v3440) + static_cast<size_t>(1));
                                            const size_t v3579 = (static_cast<size_t>(v3480) + static_cast<size_t>(1));
                                            const bool v3580 = false;
                                            const size_t v3581 = (static_cast<size_t>(v3575) + static_cast<size_t>(1));
                                            state.m_graph.m_size[v3051] = v3581;
                                            state.m_graph.m_lookup[v3051][v3577] = v3575;
                                            state.m_graph.m_bins[v3051][v3575] = v3578;
                                            state.m_graph.m_roots[v3051][v3575] = v3579;
                                            state.m_graph.m_deltas[v3051][v3575] = v3567;
                                            state.m_graph.m_small[v3051][v3575] = v3580;
                                        }
                                        else
                                        {
                                        }

                                        const size_t v3615 = (static_cast<size_t>(v3440) + static_cast<size_t>(1));
                                        const double v3617 = state.m_analysisMagnitude[v3615][v3051];
                                        const size_t v3618 = state.m_queue.m_size;
                                        const bool v3619 = (v3618 < 4096);
                                        if (v3619)
                                        {
                                            state.m_queue.Push(v3617, v3440);
                                        }
                                        else
                                        {
                                        }

                                    }

                                }
                                else
                                {
                                }

                                const bool v3620 = (0 < v3324);
                                bool v3622;
                                size_t v3623;
                                if (v3620)
                                {
                                    const size_t v3621 = (static_cast<size_t>(v3324) - static_cast<size_t>(1));
                                    v3622 = true;
                                    v3623 = v3621;
                                }
                                else
                                {
                                    v3622 = false;
                                    v3623 = size_t{};
                                }

                                if (v3622)
                                {
                                    const size_t v3632 = (static_cast<size_t>(v3623) + static_cast<size_t>(1));
                                    const size_t v3633 = state.m_graph.m_lookup[v3051][v3632];
                                    const size_t v3634 = state.m_graph.m_size[v3051];
                                    const bool v3635 = (v3633 < v3634);
                                    bool v3636;
                                    if (v3635)
                                    {
                                        v3636 = true;
                                    }
                                    else
                                    {
                                        v3636 = false;
                                    }

                                    bool v3642;
                                    if (v3636)
                                    {
                                        const size_t v3638 = state.m_graph.m_bins[v3051][v3633];
                                        const size_t v3639 = (static_cast<size_t>(v3623) + static_cast<size_t>(1));
                                        const bool v3640 = (v3638 == v3639);
                                        bool v3641;
                                        if (v3640)
                                        {
                                            v3641 = true;
                                        }
                                        else
                                        {
                                            v3641 = false;
                                        }

                                        v3642 = v3641;
                                    }
                                    else
                                    {
                                        v3642 = false;
                                    }

                                    const bool v3643 = (v3642 == true);
                                    if (v3643)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v3653 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const size_t v3654 = state.m_graph.m_lookup[v3051][v3653];
                                        const size_t v3655 = state.m_graph.m_roots[v3051][v3654];
                                        const bool v3656 = (0 < v3655);
                                        size_t v3663;
                                        if (v3656)
                                        {
                                            const size_t v3659 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                            const size_t v3660 = state.m_graph.m_lookup[v3051][v3659];
                                            const size_t v3661 = state.m_graph.m_roots[v3051][v3660];
                                            const size_t v3662 = (static_cast<size_t>(v3661) - static_cast<size_t>(1));
                                            v3663 = v3662;
                                        }
                                        else
                                        {
                                            v3663 = 0;
                                        }

                                        const size_t v3666 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const size_t v3667 = state.m_graph.m_lookup[v3051][v3666];
                                        const double v3668 = state.m_graph.m_deltas[v3051][v3667];
                                        const size_t v3707 = (static_cast<size_t>(v3623) + static_cast<size_t>(1));
                                        const double v3709 = state.m_analysisPhase[v3707][v3051];
                                        const size_t v3743 = (static_cast<size_t>(v3324) + static_cast<size_t>(1));
                                        const double v3745 = state.m_analysisPhase[v3743][v3051];
                                        const double v3746 = (v3709 - v3745);
                                        const bool v3747 = (v3663 == v3324);
                                        const bool v3748 = (v3747 == true);
                                        double v3750;
                                        if (v3748)
                                        {
                                            v3750 = v3746;
                                        }
                                        else
                                        {
                                            const double v3749 = (v3746 + v3668);
                                            v3750 = v3749;
                                        }

                                        const size_t v3758 = state.m_graph.m_size[v3051];
                                        const bool v3759 = (v3758 < 2047);
                                        if (v3759)
                                        {
                                            const size_t v3760 = (static_cast<size_t>(v3623) + static_cast<size_t>(1));
                                            const size_t v3761 = (static_cast<size_t>(v3623) + static_cast<size_t>(1));
                                            const size_t v3762 = (static_cast<size_t>(v3663) + static_cast<size_t>(1));
                                            const bool v3763 = false;
                                            const size_t v3764 = (static_cast<size_t>(v3758) + static_cast<size_t>(1));
                                            state.m_graph.m_size[v3051] = v3764;
                                            state.m_graph.m_lookup[v3051][v3760] = v3758;
                                            state.m_graph.m_bins[v3051][v3758] = v3761;
                                            state.m_graph.m_roots[v3051][v3758] = v3762;
                                            state.m_graph.m_deltas[v3051][v3758] = v3750;
                                            state.m_graph.m_small[v3051][v3758] = v3763;
                                        }
                                        else
                                        {
                                        }

                                        const size_t v3798 = (static_cast<size_t>(v3623) + static_cast<size_t>(1));
                                        const double v3800 = state.m_analysisMagnitude[v3798][v3051];
                                        const size_t v3801 = state.m_queue.m_size;
                                        const bool v3802 = (v3801 < 4096);
                                        if (v3802)
                                        {
                                            state.m_queue.Push(v3800, v3623);
                                        }
                                        else
                                        {
                                        }

                                    }

                                }
                                else
                                {
                                }

                            }

                            v3803 = false;
                        }
                        else
                        {
                            v3803 = true;
                        }

                        if (v3803)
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
                    state.m_previousTransform.FFT();
                    const size_t v3804 = input.m_frame.m_count;
                    struct loop_v3805_Type
                    {
                    };

                    [[maybe_unused]] loop_v3805_Type loop_v3805;
                    for (std::size_t v3806 = 0; v3806 < v3804; ++v3806)
                    {
                        struct loop_v3807_Type
                        {
                        };

                        [[maybe_unused]] loop_v3807_Type loop_v3807;
                        for (std::size_t v3808 = 0; v3808 < 2047; ++v3808)
                        {
                            const size_t v3811 = (static_cast<size_t>(v3808) + static_cast<size_t>(1));
                            const double v3813 = state.m_previousTransform.m_analysis.m_real[v3811][v3806];
                            const size_t v3814 = (static_cast<size_t>(v3808) + static_cast<size_t>(1));
                            const double v3816 = state.m_previousTransform.m_analysis.m_imag[v3814][v3806];
                            const double v3817 = (v3813 * v3813);
                            const double v3818 = (v3816 * v3816);
                            const double v3819 = (v3817 + v3818);
                            const double v3820 = std::sqrt(v3819);
                            const double v3821 = (Math::ATan2(v3816, v3813) / 0x1921FB54442D18p-50);
                            const size_t v3822 = (static_cast<size_t>(v3808) + static_cast<size_t>(1));
                            const size_t v3823 = (static_cast<size_t>(v3808) + static_cast<size_t>(1));
                            state.m_previousMagnitude[v3822][v3806] = v3820;
                            state.m_previousPhase[v3823][v3806] = v3821;
                        }

                    }

                }
                else
                {
                    if (input.m_frame.m_stage == 3u)
                    {
                        const size_t v3824 = input.m_frame.m_count;
                        struct loop_v3825_Type
                        {
                        };

                        [[maybe_unused]] loop_v3825_Type loop_v3825;
                        for (std::size_t v3826 = 0; v3826 < v3824; ++v3826)
                        {
                            struct loop_v3827_Type
                            {
                            };

                            [[maybe_unused]] loop_v3827_Type loop_v3827;
                            for (std::size_t v3828 = 0; v3828 < 2047; ++v3828)
                            {
                                const size_t v3831 = (static_cast<size_t>(v3828) + static_cast<size_t>(1));
                                const double v3833 = state.m_transform.m_analysis.m_real[v3831][v3826];
                                const size_t v3834 = (static_cast<size_t>(v3828) + static_cast<size_t>(1));
                                const double v3836 = state.m_transform.m_analysis.m_imag[v3834][v3826];
                                const double v3837 = (v3833 * v3833);
                                const double v3838 = (v3836 * v3836);
                                const double v3839 = (v3837 + v3838);
                                const double v3840 = std::sqrt(v3839);
                                const double v3841 = (Math::ATan2(v3836, v3833) / 0x1921FB54442D18p-50);
                                const size_t v3842 = (static_cast<size_t>(v3828) + static_cast<size_t>(1));
                                const size_t v3843 = (static_cast<size_t>(v3828) + static_cast<size_t>(1));
                                state.m_previousMagnitude[v3842][v3826] = v3840;
                                state.m_previousPhase[v3843][v3826] = v3841;
                            }

                        }

                    }
                    else
                    {
                        if (input.m_frame.m_stage == 4u)
                        {
                            const size_t v3844 = input.m_frame.m_count;
                            struct loop_v3845_Type
                            {
                            };

                            [[maybe_unused]] loop_v3845_Type loop_v3845;
                            for (std::size_t v3846 = 0; v3846 < v3844; ++v3846)
                            {
                                const double v3880 = state.m_slew[v3846];
                                const bool v3881 = (0x10000000000000p-53 <= v3880);
                                if (v3881)
                                {
                                    struct loop_v3882_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v3882_Type loop_v3882;
                                    for (std::size_t v3883 = 0; v3883 < 2047; ++v3883)
                                    {
                                        const size_t v3886 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const double v3888 = state.m_transform.m_analysis.m_real[v3886][v3846];
                                        const size_t v3889 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const double v3891 = state.m_transform.m_analysis.m_imag[v3889][v3846];
                                        const double v3892 = (v3888 * v3888);
                                        const double v3893 = (v3891 * v3891);
                                        const double v3894 = (v3892 + v3893);
                                        const double v3895 = std::sqrt(v3894);
                                        const double v3896 = (Math::ATan2(v3891, v3888) / 0x1921FB54442D18p-50);
                                        const size_t v3930 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const double v3932 = state.m_previousPhase[v3930][v3846];
                                        const size_t v3933 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const size_t v3934 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const size_t v3935 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const size_t v3936 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const double v3937 = static_cast<double>(v3936);
                                        const double v3938 = (v3937 / 0x10000000000000p-40);
                                        const double v3939 = (v3896 - v3932);
                                        const double v3940 = (v3938 * 0x10000000000000p-42);
                                        const double v3941 = (v3939 - v3940);
                                        const double v3942 = std::floor(v3941);
                                        const double v3943 = (v3941 - v3942);
                                        const bool v3944 = (0x10000000000000p-53 < v3943);
                                        double v3946;
                                        if (v3944)
                                        {
                                            const double v3945 = (v3943 - 1.0);
                                            v3946 = v3945;
                                        }
                                        else
                                        {
                                            v3946 = v3943;
                                        }

                                        const double v3947 = (v3946 / 0x10000000000000p-42);
                                        const double v3948 = (v3947 + v3938);
                                        state.m_analysisMagnitude[v3933][v3846] = v3895;
                                        state.m_analysisPhase[v3934][v3846] = v3896;
                                        state.m_omega[v3935][v3846] = v3948;
                                        const size_t v3982 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const double v3984 = state.m_synthesisMagnitude[v3982][v3846];
                                        const size_t v3985 = (static_cast<size_t>(v3883) + static_cast<size_t>(1));
                                        const bool v3986 = (v3984 < v3895);
                                        double v3990;
                                        if (v3986)
                                        {
                                            const double v3987 = (v3895 - v3984);
                                            const double v3988 = (v3987 * 1.0);
                                            const double v3989 = (v3984 + v3988);
                                            v3990 = v3989;
                                        }
                                        else
                                        {
                                            v3990 = v3895;
                                        }

                                        state.m_synthesisMagnitude[v3985][v3846] = v3990;
                                    }

                                }
                                else
                                {
                                    const bool v3991 = (v3880 < 0x1fef9db22d0e56p-54);
                                    double v3992;
                                    if (v3991)
                                    {
                                        v3992 = v3880;
                                    }
                                    else
                                    {
                                        v3992 = 0x1fef9db22d0e56p-54;
                                    }

                                    const double v3993 = (v3992 * 0x1921fb54442d18p-50);
                                    const bool v3994 = (v3993 <= 0x1999999999999ap-57);
                                    double v4036;
                                    if (v3994)
                                    {
                                        const double v3995 = (-1.0);
                                        const double v3996 = (v3995 / 0x18000000000000p-48);
                                        const double v3997 = (v3996 * v3993);
                                        const double v3998 = (1.0 / 0x18000000000000p-50);
                                        const double v3999 = (v3997 + v3998);
                                        const double v4000 = (v3999 * v3993);
                                        const double v4001 = (v4000 - 0x10000000000000p-53);
                                        const double v4002 = (v4001 * v3993);
                                        const double v4003 = (v4002 + 1.0);
                                        const double v4004 = (v3993 * v4003);
                                        v4036 = v4004;
                                    }
                                    else
                                    {
                                        const double v4005 = (v3993 * 0x10000000000000p-55);
                                        const double v4006 = (-1.0);
                                        const double v4007 = (v4006 / 0x16800000000000p-43);
                                        const double v4008 = (v4007 * v4005);
                                        const double v4009 = (1.0 / 0x1e000000000000p-46);
                                        const double v4010 = (v4008 + v4009);
                                        const double v4011 = (v4010 * v4005);
                                        const double v4012 = (1.0 / 0x18000000000000p-48);
                                        const double v4013 = (v4011 - v4012);
                                        const double v4014 = (v4013 * v4005);
                                        const double v4015 = (1.0 / 0x18000000000000p-50);
                                        const double v4016 = (v4014 + v4015);
                                        const double v4017 = (v4016 * v4005);
                                        const double v4018 = (v4017 - 0x10000000000000p-53);
                                        const double v4019 = (v4018 * v4005);
                                        const double v4020 = (v4019 + 1.0);
                                        const double v4021 = (v4005 * v4020);
                                        const double v4022 = (0x10000000000000p-51 - v4021);
                                        const double v4023 = (v4021 * v4022);
                                        const double v4024 = (0x10000000000000p-51 - v4021);
                                        const double v4025 = (v4021 * v4024);
                                        const double v4026 = (0x10000000000000p-51 - v4025);
                                        const double v4027 = (v4023 * v4026);
                                        const double v4028 = (0x10000000000000p-51 - v4021);
                                        const double v4029 = (v4021 * v4028);
                                        const double v4030 = (0x10000000000000p-51 - v4021);
                                        const double v4031 = (v4021 * v4030);
                                        const double v4032 = (0x10000000000000p-51 - v4031);
                                        const double v4033 = (v4029 * v4032);
                                        const double v4034 = (0x10000000000000p-51 - v4033);
                                        const double v4035 = (v4027 * v4034);
                                        v4036 = v4035;
                                    }

                                    struct loop_v4037_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v4037_Type loop_v4037;
                                    for (std::size_t v4038 = 0; v4038 < 2047; ++v4038)
                                    {
                                        const size_t v4041 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const double v4043 = state.m_transform.m_analysis.m_real[v4041][v3846];
                                        const size_t v4044 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const double v4046 = state.m_transform.m_analysis.m_imag[v4044][v3846];
                                        const double v4047 = (v4043 * v4043);
                                        const double v4048 = (v4046 * v4046);
                                        const double v4049 = (v4047 + v4048);
                                        const double v4050 = std::sqrt(v4049);
                                        const double v4051 = (Math::ATan2(v4046, v4043) / 0x1921FB54442D18p-50);
                                        const size_t v4085 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const double v4087 = state.m_previousPhase[v4085][v3846];
                                        const size_t v4088 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const size_t v4089 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const size_t v4090 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const size_t v4091 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const double v4092 = static_cast<double>(v4091);
                                        const double v4093 = (v4092 / 0x10000000000000p-40);
                                        const double v4094 = (v4051 - v4087);
                                        const double v4095 = (v4093 * 0x10000000000000p-42);
                                        const double v4096 = (v4094 - v4095);
                                        const double v4097 = std::floor(v4096);
                                        const double v4098 = (v4096 - v4097);
                                        const bool v4099 = (0x10000000000000p-53 < v4098);
                                        double v4101;
                                        if (v4099)
                                        {
                                            const double v4100 = (v4098 - 1.0);
                                            v4101 = v4100;
                                        }
                                        else
                                        {
                                            v4101 = v4098;
                                        }

                                        const double v4102 = (v4101 / 0x10000000000000p-42);
                                        const double v4103 = (v4102 + v4093);
                                        state.m_analysisMagnitude[v4088][v3846] = v4050;
                                        state.m_analysisPhase[v4089][v3846] = v4051;
                                        state.m_omega[v4090][v3846] = v4103;
                                        const size_t v4137 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const double v4139 = state.m_synthesisMagnitude[v4137][v3846];
                                        const size_t v4140 = (static_cast<size_t>(v4038) + static_cast<size_t>(1));
                                        const bool v4141 = (v4139 < v4050);
                                        double v4145;
                                        if (v4141)
                                        {
                                            const double v4142 = (v4050 - v4139);
                                            const double v4143 = (v4142 * v4036);
                                            const double v4144 = (v4139 + v4143);
                                            v4145 = v4144;
                                        }
                                        else
                                        {
                                            v4145 = v4050;
                                        }

                                        state.m_synthesisMagnitude[v4140][v3846] = v4145;
                                    }

                                }

                            }

                        }
                        else
                        {
                            if (input.m_frame.m_stage == 5u)
                            {
                                const size_t v4146 = input.m_frame.m_count;
                                struct loop_v4147_Type
                                {
                                };

                                [[maybe_unused]] loop_v4147_Type loop_v4147;
                                for (std::size_t v4148 = 0; v4148 < v4146; ++v4148)
                                {
                                    struct loop_v4149_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v4149_Type loop_v4149;
                                    for (std::size_t v4150 = 0; v4150 < 2047; ++v4150)
                                    {
                                        const size_t v4184 = (static_cast<size_t>(v4150) + static_cast<size_t>(1));
                                        const double v4186 = state.m_analysisMagnitude[v4184][v4148];
                                        const size_t v4187 = (static_cast<size_t>(v4150) + static_cast<size_t>(1));
                                        const double v4189 = state.m_analysisPhase[v4187][v4148];
                                        const size_t v4190 = (static_cast<size_t>(v4150) + static_cast<size_t>(1));
                                        const size_t v4191 = (static_cast<size_t>(v4150) + static_cast<size_t>(1));
                                        state.m_previousMagnitude[v4190][v4148] = v4186;
                                        state.m_previousPhase[v4191][v4148] = v4189;
                                    }

                                }

                            }
                            else
                            {
                                if (input.m_frame.m_stage == 6u)
                                {
                                    const size_t v4192 = input.m_frame.m_count;
                                    struct loop_v4193_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v4193_Type loop_v4193;
                                    for (std::size_t v4194 = 0; v4194 < v4192; ++v4194)
                                    {
                                        const size_t v4228 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const double v4230 = state.m_analysisMagnitude[v4228][v4194];
                                        const size_t v4231 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const double v4233 = state.m_analysisPhase[v4231][v4194];
                                        const size_t v4267 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const double v4269 = state.m_previousPhase[v4267][v4194];
                                        const size_t v4270 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const size_t v4271 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const size_t v4272 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const size_t v4273 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const double v4274 = static_cast<double>(v4273);
                                        const double v4275 = (v4274 / 0x10000000000000p-40);
                                        const double v4276 = (v4233 - v4269);
                                        const double v4277 = (v4275 * 0x10000000000000p-42);
                                        const double v4278 = (v4276 - v4277);
                                        const double v4279 = std::floor(v4278);
                                        const double v4280 = (v4278 - v4279);
                                        const bool v4281 = (0x10000000000000p-53 < v4280);
                                        double v4283;
                                        if (v4281)
                                        {
                                            const double v4282 = (v4280 - 1.0);
                                            v4283 = v4282;
                                        }
                                        else
                                        {
                                            v4283 = v4280;
                                        }

                                        const double v4284 = (v4283 / 0x10000000000000p-42);
                                        const double v4285 = (v4284 + v4275);
                                        state.m_analysisMagnitude[v4270][v4194] = v4230;
                                        state.m_analysisPhase[v4271][v4194] = v4233;
                                        state.m_omega[v4272][v4194] = v4285;
                                    }

                                }
                                else
                                {
                                    if (input.m_frame.m_stage == 7u)
                                    {
                                        const size_t v4286 = input.m_frame.m_count;
                                        struct loop_v4287_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v4287_Type loop_v4287;
                                        for (std::size_t v4288 = 0; v4288 < v4286; ++v4288)
                                        {
                                            struct loop_v4289_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4289_Type loop_v4289;
                                            for (std::size_t v4290 = 0; v4290 < 2048; ++v4290)
                                            {
                                                const double v4291 = 0.0;
                                                const double v4292 = 0.0;
                                                const double v4293 = 0.0;
                                                const double v4294 = 0.0;
                                                const double v4295 = 0.0;
                                                state.m_analysisMagnitude[v4290][v4288] = v4291;
                                                state.m_previousMagnitude[v4290][v4288] = v4292;
                                                state.m_analysisPhase[v4290][v4288] = v4293;
                                                state.m_previousPhase[v4290][v4288] = v4294;
                                                state.m_omega[v4290][v4288] = v4295;
                                            }

                                            struct loop_v4296_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4296_Type loop_v4296;
                                            for (std::size_t v4297 = 0; v4297 < 3; ++v4297)
                                            {
                                                struct loop_v4298_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4298_Type loop_v4298;
                                                for (std::size_t v4299 = 0; v4299 < 2048; ++v4299)
                                                {
                                                    const double v4300 = 0.0;
                                                    state.m_oscillatorPhase[v4297][v4299][v4288] = v4300;
                                                }

                                            }

                                            struct loop_v4301_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4301_Type loop_v4301;
                                            for (std::size_t v4302 = 0; v4302 < 2048; ++v4302)
                                            {
                                                const unsigned v4303 = 0u;
                                                state.m_graph.m_gates[v4288][v4302] = v4303;
                                            }

                                            const size_t v4304 = 0;
                                            state.m_graph.m_size[v4288] = v4304;
                                        }

                                    }
                                    else
                                    {
                                        if (input.m_frame.m_stage == 8u)
                                        {
                                            struct loop_v4305_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4305_Type loop_v4305;
                                            for (std::size_t v4306 = 0; v4306 < 2048; ++v4306)
                                            {
                                                const size_t v4307 = input.m_frame.m_lane;
                                                const double v4308 = 0.0;
                                                const size_t v4309 = input.m_frame.m_lane;
                                                const double v4310 = 0.0;
                                                const size_t v4311 = input.m_frame.m_lane;
                                                const double v4312 = 0.0;
                                                const size_t v4313 = input.m_frame.m_lane;
                                                const double v4314 = 0.0;
                                                const size_t v4315 = input.m_frame.m_lane;
                                                const double v4316 = 0.0;
                                                state.m_analysisMagnitude[v4306][v4307] = v4308;
                                                state.m_previousMagnitude[v4306][v4309] = v4310;
                                                state.m_analysisPhase[v4306][v4311] = v4312;
                                                state.m_previousPhase[v4306][v4313] = v4314;
                                                state.m_omega[v4306][v4315] = v4316;
                                            }

                                            struct loop_v4317_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4317_Type loop_v4317;
                                            for (std::size_t v4318 = 0; v4318 < 3; ++v4318)
                                            {
                                                struct loop_v4319_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4319_Type loop_v4319;
                                                for (std::size_t v4320 = 0; v4320 < 2048; ++v4320)
                                                {
                                                    const size_t v4321 = input.m_frame.m_lane;
                                                    const double v4322 = 0.0;
                                                    state.m_oscillatorPhase[v4318][v4320][v4321] = v4322;
                                                }

                                            }

                                            struct loop_v4323_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4323_Type loop_v4323;
                                            for (std::size_t v4324 = 0; v4324 < 2048; ++v4324)
                                            {
                                                const size_t v4325 = input.m_frame.m_lane;
                                                const unsigned v4326 = 0u;
                                                state.m_graph.m_gates[v4325][v4324] = v4326;
                                            }

                                            const size_t v4327 = input.m_frame.m_lane;
                                            const size_t v4328 = 0;
                                            state.m_graph.m_size[v4327] = v4328;
                                            struct loop_v4329_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4329_Type loop_v4329;
                                            for (std::size_t v4330 = 0; v4330 < 2048; ++v4330)
                                            {
                                                const size_t v4331 = input.m_frame.m_lane;
                                                const double v4332 = 0.0;
                                                state.m_synthesisMagnitude[v4330][v4331] = v4332;
                                            }

                                            const size_t v4333 = input.m_frame.m_lane;
                                            const double v4334 = 0.0;
                                            state.m_slew[v4333] = v4334;
                                        }
                                        else
                                        {
                                            if (input.m_frame.m_stage == 9u)
                                            {
                                                const size_t v4335 = input.m_frame.m_count;
                                                struct loop_v4336_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4336_Type loop_v4336;
                                                for (std::size_t v4337 = 0; v4337 < v4335; ++v4337)
                                                {
                                                    const double v4338 = input.m_slewUp[v4337];
                                                    state.m_slew[v4337] = v4338;
                                                }

                                                state.m_transform.FFT();
                                                const size_t v4339 = input.m_frame.m_count;
                                                struct loop_v4340_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4340_Type loop_v4340;
                                                for (std::size_t v4341 = 0; v4341 < v4339; ++v4341)
                                                {
                                                    const double v4375 = state.m_slew[v4341];
                                                    const bool v4376 = (0x10000000000000p-53 <= v4375);
                                                    if (v4376)
                                                    {
                                                        struct loop_v4377_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v4377_Type loop_v4377;
                                                        for (std::size_t v4378 = 0; v4378 < 2047; ++v4378)
                                                        {
                                                            const size_t v4381 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const double v4383 = state.m_transform.m_analysis.m_real[v4381][v4341];
                                                            const size_t v4384 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const double v4386 = state.m_transform.m_analysis.m_imag[v4384][v4341];
                                                            const double v4387 = (v4383 * v4383);
                                                            const double v4388 = (v4386 * v4386);
                                                            const double v4389 = (v4387 + v4388);
                                                            const double v4390 = std::sqrt(v4389);
                                                            const double v4391 = (Math::ATan2(v4386, v4383) / 0x1921FB54442D18p-50);
                                                            const size_t v4425 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const double v4427 = state.m_previousPhase[v4425][v4341];
                                                            const size_t v4428 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const size_t v4429 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const size_t v4430 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const size_t v4431 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const double v4432 = static_cast<double>(v4431);
                                                            const double v4433 = (v4432 / 0x10000000000000p-40);
                                                            const double v4434 = (v4391 - v4427);
                                                            const double v4435 = (v4433 * 0x10000000000000p-42);
                                                            const double v4436 = (v4434 - v4435);
                                                            const double v4437 = std::floor(v4436);
                                                            const double v4438 = (v4436 - v4437);
                                                            const bool v4439 = (0x10000000000000p-53 < v4438);
                                                            double v4441;
                                                            if (v4439)
                                                            {
                                                                const double v4440 = (v4438 - 1.0);
                                                                v4441 = v4440;
                                                            }
                                                            else
                                                            {
                                                                v4441 = v4438;
                                                            }

                                                            const double v4442 = (v4441 / 0x10000000000000p-42);
                                                            const double v4443 = (v4442 + v4433);
                                                            state.m_analysisMagnitude[v4428][v4341] = v4390;
                                                            state.m_analysisPhase[v4429][v4341] = v4391;
                                                            state.m_omega[v4430][v4341] = v4443;
                                                            const size_t v4477 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const double v4479 = state.m_synthesisMagnitude[v4477][v4341];
                                                            const size_t v4480 = (static_cast<size_t>(v4378) + static_cast<size_t>(1));
                                                            const bool v4481 = (v4479 < v4390);
                                                            double v4485;
                                                            if (v4481)
                                                            {
                                                                const double v4482 = (v4390 - v4479);
                                                                const double v4483 = (v4482 * 1.0);
                                                                const double v4484 = (v4479 + v4483);
                                                                v4485 = v4484;
                                                            }
                                                            else
                                                            {
                                                                v4485 = v4390;
                                                            }

                                                            state.m_synthesisMagnitude[v4480][v4341] = v4485;
                                                        }

                                                    }
                                                    else
                                                    {
                                                        const bool v4486 = (v4375 < 0x1fef9db22d0e56p-54);
                                                        double v4487;
                                                        if (v4486)
                                                        {
                                                            v4487 = v4375;
                                                        }
                                                        else
                                                        {
                                                            v4487 = 0x1fef9db22d0e56p-54;
                                                        }

                                                        const double v4488 = (v4487 * 0x1921fb54442d18p-50);
                                                        const bool v4489 = (v4488 <= 0x1999999999999ap-57);
                                                        double v4531;
                                                        if (v4489)
                                                        {
                                                            const double v4490 = (-1.0);
                                                            const double v4491 = (v4490 / 0x18000000000000p-48);
                                                            const double v4492 = (v4491 * v4488);
                                                            const double v4493 = (1.0 / 0x18000000000000p-50);
                                                            const double v4494 = (v4492 + v4493);
                                                            const double v4495 = (v4494 * v4488);
                                                            const double v4496 = (v4495 - 0x10000000000000p-53);
                                                            const double v4497 = (v4496 * v4488);
                                                            const double v4498 = (v4497 + 1.0);
                                                            const double v4499 = (v4488 * v4498);
                                                            v4531 = v4499;
                                                        }
                                                        else
                                                        {
                                                            const double v4500 = (v4488 * 0x10000000000000p-55);
                                                            const double v4501 = (-1.0);
                                                            const double v4502 = (v4501 / 0x16800000000000p-43);
                                                            const double v4503 = (v4502 * v4500);
                                                            const double v4504 = (1.0 / 0x1e000000000000p-46);
                                                            const double v4505 = (v4503 + v4504);
                                                            const double v4506 = (v4505 * v4500);
                                                            const double v4507 = (1.0 / 0x18000000000000p-48);
                                                            const double v4508 = (v4506 - v4507);
                                                            const double v4509 = (v4508 * v4500);
                                                            const double v4510 = (1.0 / 0x18000000000000p-50);
                                                            const double v4511 = (v4509 + v4510);
                                                            const double v4512 = (v4511 * v4500);
                                                            const double v4513 = (v4512 - 0x10000000000000p-53);
                                                            const double v4514 = (v4513 * v4500);
                                                            const double v4515 = (v4514 + 1.0);
                                                            const double v4516 = (v4500 * v4515);
                                                            const double v4517 = (0x10000000000000p-51 - v4516);
                                                            const double v4518 = (v4516 * v4517);
                                                            const double v4519 = (0x10000000000000p-51 - v4516);
                                                            const double v4520 = (v4516 * v4519);
                                                            const double v4521 = (0x10000000000000p-51 - v4520);
                                                            const double v4522 = (v4518 * v4521);
                                                            const double v4523 = (0x10000000000000p-51 - v4516);
                                                            const double v4524 = (v4516 * v4523);
                                                            const double v4525 = (0x10000000000000p-51 - v4516);
                                                            const double v4526 = (v4516 * v4525);
                                                            const double v4527 = (0x10000000000000p-51 - v4526);
                                                            const double v4528 = (v4524 * v4527);
                                                            const double v4529 = (0x10000000000000p-51 - v4528);
                                                            const double v4530 = (v4522 * v4529);
                                                            v4531 = v4530;
                                                        }

                                                        struct loop_v4532_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v4532_Type loop_v4532;
                                                        for (std::size_t v4533 = 0; v4533 < 2047; ++v4533)
                                                        {
                                                            const size_t v4536 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const double v4538 = state.m_transform.m_analysis.m_real[v4536][v4341];
                                                            const size_t v4539 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const double v4541 = state.m_transform.m_analysis.m_imag[v4539][v4341];
                                                            const double v4542 = (v4538 * v4538);
                                                            const double v4543 = (v4541 * v4541);
                                                            const double v4544 = (v4542 + v4543);
                                                            const double v4545 = std::sqrt(v4544);
                                                            const double v4546 = (Math::ATan2(v4541, v4538) / 0x1921FB54442D18p-50);
                                                            const size_t v4580 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const double v4582 = state.m_previousPhase[v4580][v4341];
                                                            const size_t v4583 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const size_t v4584 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const size_t v4585 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const size_t v4586 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const double v4587 = static_cast<double>(v4586);
                                                            const double v4588 = (v4587 / 0x10000000000000p-40);
                                                            const double v4589 = (v4546 - v4582);
                                                            const double v4590 = (v4588 * 0x10000000000000p-42);
                                                            const double v4591 = (v4589 - v4590);
                                                            const double v4592 = std::floor(v4591);
                                                            const double v4593 = (v4591 - v4592);
                                                            const bool v4594 = (0x10000000000000p-53 < v4593);
                                                            double v4596;
                                                            if (v4594)
                                                            {
                                                                const double v4595 = (v4593 - 1.0);
                                                                v4596 = v4595;
                                                            }
                                                            else
                                                            {
                                                                v4596 = v4593;
                                                            }

                                                            const double v4597 = (v4596 / 0x10000000000000p-42);
                                                            const double v4598 = (v4597 + v4588);
                                                            state.m_analysisMagnitude[v4583][v4341] = v4545;
                                                            state.m_analysisPhase[v4584][v4341] = v4546;
                                                            state.m_omega[v4585][v4341] = v4598;
                                                            const size_t v4632 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const double v4634 = state.m_synthesisMagnitude[v4632][v4341];
                                                            const size_t v4635 = (static_cast<size_t>(v4533) + static_cast<size_t>(1));
                                                            const bool v4636 = (v4634 < v4545);
                                                            double v4640;
                                                            if (v4636)
                                                            {
                                                                const double v4637 = (v4545 - v4634);
                                                                const double v4638 = (v4637 * v4531);
                                                                const double v4639 = (v4634 + v4638);
                                                                v4640 = v4639;
                                                            }
                                                            else
                                                            {
                                                                v4640 = v4545;
                                                            }

                                                            state.m_synthesisMagnitude[v4635][v4341] = v4640;
                                                        }

                                                    }

                                                }

                                                const size_t v4641 = input.m_frame.m_count;
                                                struct loop_v4642_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4642_Type loop_v4642;
                                                for (std::size_t v4643 = 0; v4643 < v4641; ++v4643)
                                                {
                                                    const size_t v4644 = 0;
                                                    state.m_graph.m_size[v4643] = v4644;
                                                    [[maybe_unused]] double loop_v4645;
                                                    loop_v4645 = 0.0;
                                                    for (std::size_t v4646 = 0; v4646 < 2047; ++v4646)
                                                    {
                                                        const size_t v4680 = (static_cast<size_t>(v4646) + static_cast<size_t>(1));
                                                        const double v4682 = state.m_analysisMagnitude[v4680][v4643];
                                                        const size_t v4716 = (static_cast<size_t>(v4646) + static_cast<size_t>(1));
                                                        const double v4718 = state.m_previousMagnitude[v4716][v4643];
                                                        const bool v4719 = (loop_v4645 <= v4682);
                                                        double v4720;
                                                        if (v4719)
                                                        {
                                                            v4720 = v4682;
                                                        }
                                                        else
                                                        {
                                                            v4720 = loop_v4645;
                                                        }

                                                        const bool v4721 = (v4720 <= v4718);
                                                        double v4724;
                                                        if (v4721)
                                                        {
                                                            v4724 = v4718;
                                                        }
                                                        else
                                                        {
                                                            const bool v4722 = (loop_v4645 <= v4682);
                                                            double v4723;
                                                            if (v4722)
                                                            {
                                                                v4723 = v4682;
                                                            }
                                                            else
                                                            {
                                                                v4723 = loop_v4645;
                                                            }

                                                            v4724 = v4723;
                                                        }

                                                        loop_v4645 = v4724;
                                                    }

                                                    const bool v4725 = (input.m_schmitt == true);
                                                    double v4726;
                                                    if (v4725)
                                                    {
                                                        v4726 = 0x10763f01e8e5aep-64;
                                                    }
                                                    else
                                                    {
                                                        v4726 = input.m_fixedFloor;
                                                    }

                                                    const double v4727 = (loop_v4645 * v4726);
                                                    const double v4728 = (loop_v4645 * 0x10624dd2f1a9fcp-62);
                                                    struct loop_v4729_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v4729_Type loop_v4729;
                                                    for (std::size_t v4730 = 0; v4730 < 2047; ++v4730)
                                                    {
                                                        const size_t v4764 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                        const double v4766 = state.m_analysisMagnitude[v4764][v4643];
                                                        const size_t v4775 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                        const unsigned v4776 = state.m_graph.m_gates[v4643][v4775];
                                                        const size_t v4777 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                        const bool v4778 = (input.m_schmitt == true);
                                                        unsigned v4788;
                                                        if (v4778)
                                                        {
                                                            const bool v4779 = (v4766 <= 0.0);
                                                            unsigned v4785;
                                                            if (v4779)
                                                            {
                                                                v4785 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v4780 = (v4766 < v4727);
                                                                unsigned v4784;
                                                                if (v4780)
                                                                {
                                                                    v4784 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v4783;
                                                                    if (v4776 == 0u)
                                                                    {
                                                                        const bool v4781 = (v4728 < v4766);
                                                                        unsigned v4782;
                                                                        if (v4781)
                                                                        {
                                                                            v4782 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v4782 = 0u;
                                                                        }

                                                                        v4783 = v4782;
                                                                    }
                                                                    else
                                                                    {
                                                                        if (v4776 == 1u)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        v4783 = 2u;
                                                                    }

                                                                    v4784 = v4783;
                                                                }

                                                                v4785 = v4784;
                                                            }

                                                            v4788 = v4785;
                                                        }
                                                        else
                                                        {
                                                            const bool v4786 = (v4766 < v4727);
                                                            unsigned v4787;
                                                            if (v4786)
                                                            {
                                                                v4787 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v4787 = 2u;
                                                            }

                                                            v4788 = v4787;
                                                        }

                                                        state.m_graph.m_gates[v4643][v4777] = v4788;
                                                        const bool v4789 = (input.m_schmitt == true);
                                                        unsigned v4799;
                                                        if (v4789)
                                                        {
                                                            const bool v4790 = (v4766 <= 0.0);
                                                            unsigned v4796;
                                                            if (v4790)
                                                            {
                                                                v4796 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v4791 = (v4766 < v4727);
                                                                unsigned v4795;
                                                                if (v4791)
                                                                {
                                                                    v4795 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v4794;
                                                                    if (v4776 == 0u)
                                                                    {
                                                                        const bool v4792 = (v4728 < v4766);
                                                                        unsigned v4793;
                                                                        if (v4792)
                                                                        {
                                                                            v4793 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v4793 = 0u;
                                                                        }

                                                                        v4794 = v4793;
                                                                    }
                                                                    else
                                                                    {
                                                                        if (v4776 == 1u)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        v4794 = 2u;
                                                                    }

                                                                    v4795 = v4794;
                                                                }

                                                                v4796 = v4795;
                                                            }

                                                            v4799 = v4796;
                                                        }
                                                        else
                                                        {
                                                            const bool v4797 = (v4766 < v4727);
                                                            unsigned v4798;
                                                            if (v4797)
                                                            {
                                                                v4798 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v4798 = 2u;
                                                            }

                                                            v4799 = v4798;
                                                        }

                                                        if (v4799 == 0u)
                                                        {
                                                            const std::uint64_t v4800 = (state.m_rng[v4643] + static_cast<std::uint64_t>(11400714819323198485ULL));
                                                            const std::uint64_t v4801 = (v4800 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                                                            const std::uint64_t v4802 = (v4800 ^ v4801);
                                                            const std::uint64_t v4803 = (v4802 * static_cast<std::uint64_t>(13787848793156543929ULL));
                                                            const std::uint64_t v4804 = (v4803 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                                                            const std::uint64_t v4805 = (v4803 ^ v4804);
                                                            const std::uint64_t v4806 = (v4805 * static_cast<std::uint64_t>(10723151780598845931ULL));
                                                            const std::uint64_t v4807 = (v4806 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                                                            const std::uint64_t v4808 = (v4806 ^ v4807);
                                                            const std::uint64_t v4809 = (v4808 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                                                            const double v4810 = static_cast<double>(v4809);
                                                            const float v4811 = static_cast<float>(v4810);
                                                            const float v4812 = (1.0f / 0x800000p1f);
                                                            const float v4813 = (v4811 * v4812);
                                                            const float v4814 = (v4813 - 0x800000p-24f);
                                                            const double v4815 = static_cast<double>(v4814);
                                                            state.m_rng[v4643] = v4800;
                                                            const size_t v4823 = state.m_graph.m_size[v4643];
                                                            const bool v4824 = (v4823 < 2047);
                                                            if (v4824)
                                                            {
                                                                const size_t v4825 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                                const size_t v4826 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                                const size_t v4827 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                                const bool v4828 = true;
                                                                const size_t v4829 = (static_cast<size_t>(v4823) + static_cast<size_t>(1));
                                                                state.m_graph.m_size[v4643] = v4829;
                                                                state.m_graph.m_lookup[v4643][v4825] = v4823;
                                                                state.m_graph.m_bins[v4643][v4823] = v4826;
                                                                state.m_graph.m_roots[v4643][v4823] = v4827;
                                                                state.m_graph.m_deltas[v4643][v4823] = v4815;
                                                                state.m_graph.m_small[v4643][v4823] = v4828;
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }
                                                        else
                                                        {
                                                            if (v4799 == 1u)
                                                            {
                                                                const size_t v4863 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                                const double v4865 = state.m_previousMagnitude[v4863][v4643];
                                                                const size_t v4866 = (static_cast<size_t>(v4730) + static_cast<size_t>(2047));
                                                                const size_t v4867 = state.m_queue.m_size;
                                                                const bool v4868 = (v4867 < 4096);
                                                                if (v4868)
                                                                {
                                                                    state.m_queue.Push(v4865, v4866);
                                                                }
                                                                else
                                                                {
                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v4902 = (static_cast<size_t>(v4730) + static_cast<size_t>(1));
                                                                const double v4904 = state.m_previousMagnitude[v4902][v4643];
                                                                const size_t v4905 = (static_cast<size_t>(v4730) + static_cast<size_t>(2047));
                                                                const size_t v4906 = state.m_queue.m_size;
                                                                const bool v4907 = (v4906 < 4096);
                                                                if (v4907)
                                                                {
                                                                    state.m_queue.Push(v4904, v4905);
                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                        }

                                                    }

                                                    struct loop_v4908_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v4908_Type loop_v4908;
                                                    for (std::size_t v4909 = 0; v4909 < 4094; ++v4909)
                                                    {
                                                        [[maybe_unused]] const auto v4910 = state.m_queue.TryPop();
                                                        bool v4915;
                                                        size_t v4916;
                                                        bool v4917;
                                                        if (v4910.m_present)
                                                        {
                                                            const bool v4911 = (2047 <= v4910.m_value.m_payload);
                                                            size_t v4913;
                                                            bool v4914;
                                                            if (v4911)
                                                            {
                                                                const size_t v4912 = (static_cast<size_t>(v4910.m_value.m_payload) - static_cast<size_t>(2047));
                                                                v4913 = v4912;
                                                                v4914 = true;
                                                            }
                                                            else
                                                            {
                                                                v4913 = v4910.m_value.m_payload;
                                                                v4914 = false;
                                                            }

                                                            v4915 = true;
                                                            v4916 = v4913;
                                                            v4917 = v4914;
                                                        }
                                                        else
                                                        {
                                                            v4915 = false;
                                                            v4916 = size_t{};
                                                            v4917 = bool{};
                                                        }

                                                        bool v5395;
                                                        if (v4915)
                                                        {
                                                            const bool v4919 = (v4917 == true);
                                                            if (v4919)
                                                            {
                                                                const size_t v4928 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                const size_t v4929 = state.m_graph.m_lookup[v4643][v4928];
                                                                const size_t v4930 = state.m_graph.m_size[v4643];
                                                                const bool v4931 = (v4929 < v4930);
                                                                bool v4932;
                                                                if (v4931)
                                                                {
                                                                    v4932 = true;
                                                                }
                                                                else
                                                                {
                                                                    v4932 = false;
                                                                }

                                                                bool v4938;
                                                                if (v4932)
                                                                {
                                                                    const size_t v4934 = state.m_graph.m_bins[v4643][v4929];
                                                                    const size_t v4935 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                    const bool v4936 = (v4934 == v4935);
                                                                    bool v4937;
                                                                    if (v4936)
                                                                    {
                                                                        v4937 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v4937 = false;
                                                                    }

                                                                    v4938 = v4937;
                                                                }
                                                                else
                                                                {
                                                                    v4938 = false;
                                                                }

                                                                const bool v4939 = (v4938 == true);
                                                                if (v4939)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    const size_t v4973 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                    const double v4975 = state.m_omega[v4973][v4643];
                                                                    const size_t v4983 = state.m_graph.m_size[v4643];
                                                                    const bool v4984 = (v4983 < 2047);
                                                                    if (v4984)
                                                                    {
                                                                        const size_t v4985 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const size_t v4986 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const size_t v4987 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const double v4988 = (v4975 * 0x10000000000000p-42);
                                                                        const bool v4989 = false;
                                                                        const size_t v4990 = (static_cast<size_t>(v4983) + static_cast<size_t>(1));
                                                                        state.m_graph.m_size[v4643] = v4990;
                                                                        state.m_graph.m_lookup[v4643][v4985] = v4983;
                                                                        state.m_graph.m_bins[v4643][v4983] = v4986;
                                                                        state.m_graph.m_roots[v4643][v4983] = v4987;
                                                                        state.m_graph.m_deltas[v4643][v4983] = v4988;
                                                                        state.m_graph.m_small[v4643][v4983] = v4989;
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const size_t v5024 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                    const double v5026 = state.m_analysisMagnitude[v5024][v4643];
                                                                    const size_t v5027 = state.m_queue.m_size;
                                                                    const bool v5028 = (v5027 < 4096);
                                                                    if (v5028)
                                                                    {
                                                                        state.m_queue.Push(v5026, v4916);
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v5029 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                const bool v5030 = (v5029 < 2047);
                                                                bool v5031;
                                                                size_t v5032;
                                                                if (v5030)
                                                                {
                                                                    v5031 = true;
                                                                    v5032 = v5029;
                                                                }
                                                                else
                                                                {
                                                                    v5031 = false;
                                                                    v5032 = size_t{};
                                                                }

                                                                if (v5031)
                                                                {
                                                                    const size_t v5041 = (static_cast<size_t>(v5032) + static_cast<size_t>(1));
                                                                    const size_t v5042 = state.m_graph.m_lookup[v4643][v5041];
                                                                    const size_t v5043 = state.m_graph.m_size[v4643];
                                                                    const bool v5044 = (v5042 < v5043);
                                                                    bool v5045;
                                                                    if (v5044)
                                                                    {
                                                                        v5045 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5045 = false;
                                                                    }

                                                                    bool v5051;
                                                                    if (v5045)
                                                                    {
                                                                        const size_t v5047 = state.m_graph.m_bins[v4643][v5042];
                                                                        const size_t v5048 = (static_cast<size_t>(v5032) + static_cast<size_t>(1));
                                                                        const bool v5049 = (v5047 == v5048);
                                                                        bool v5050;
                                                                        if (v5049)
                                                                        {
                                                                            v5050 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5050 = false;
                                                                        }

                                                                        v5051 = v5050;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5051 = false;
                                                                    }

                                                                    const bool v5052 = (v5051 == true);
                                                                    if (v5052)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v5062 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const size_t v5063 = state.m_graph.m_lookup[v4643][v5062];
                                                                        const size_t v5064 = state.m_graph.m_roots[v4643][v5063];
                                                                        const bool v5065 = (0 < v5064);
                                                                        size_t v5072;
                                                                        if (v5065)
                                                                        {
                                                                            const size_t v5068 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                            const size_t v5069 = state.m_graph.m_lookup[v4643][v5068];
                                                                            const size_t v5070 = state.m_graph.m_roots[v4643][v5069];
                                                                            const size_t v5071 = (static_cast<size_t>(v5070) - static_cast<size_t>(1));
                                                                            v5072 = v5071;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5072 = 0;
                                                                        }

                                                                        const size_t v5075 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const size_t v5076 = state.m_graph.m_lookup[v4643][v5075];
                                                                        const double v5077 = state.m_graph.m_deltas[v4643][v5076];
                                                                        const size_t v5116 = (static_cast<size_t>(v5032) + static_cast<size_t>(1));
                                                                        const double v5118 = state.m_analysisPhase[v5116][v4643];
                                                                        const size_t v5152 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const double v5154 = state.m_analysisPhase[v5152][v4643];
                                                                        const double v5155 = (v5118 - v5154);
                                                                        const bool v5156 = (v5072 == v4916);
                                                                        const bool v5157 = (v5156 == true);
                                                                        double v5159;
                                                                        if (v5157)
                                                                        {
                                                                            v5159 = v5155;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v5158 = (v5155 + v5077);
                                                                            v5159 = v5158;
                                                                        }

                                                                        const size_t v5167 = state.m_graph.m_size[v4643];
                                                                        const bool v5168 = (v5167 < 2047);
                                                                        if (v5168)
                                                                        {
                                                                            const size_t v5169 = (static_cast<size_t>(v5032) + static_cast<size_t>(1));
                                                                            const size_t v5170 = (static_cast<size_t>(v5032) + static_cast<size_t>(1));
                                                                            const size_t v5171 = (static_cast<size_t>(v5072) + static_cast<size_t>(1));
                                                                            const bool v5172 = false;
                                                                            const size_t v5173 = (static_cast<size_t>(v5167) + static_cast<size_t>(1));
                                                                            state.m_graph.m_size[v4643] = v5173;
                                                                            state.m_graph.m_lookup[v4643][v5169] = v5167;
                                                                            state.m_graph.m_bins[v4643][v5167] = v5170;
                                                                            state.m_graph.m_roots[v4643][v5167] = v5171;
                                                                            state.m_graph.m_deltas[v4643][v5167] = v5159;
                                                                            state.m_graph.m_small[v4643][v5167] = v5172;
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        const size_t v5207 = (static_cast<size_t>(v5032) + static_cast<size_t>(1));
                                                                        const double v5209 = state.m_analysisMagnitude[v5207][v4643];
                                                                        const size_t v5210 = state.m_queue.m_size;
                                                                        const bool v5211 = (v5210 < 4096);
                                                                        if (v5211)
                                                                        {
                                                                            state.m_queue.Push(v5209, v5032);
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                                const bool v5212 = (0 < v4916);
                                                                bool v5214;
                                                                size_t v5215;
                                                                if (v5212)
                                                                {
                                                                    const size_t v5213 = (static_cast<size_t>(v4916) - static_cast<size_t>(1));
                                                                    v5214 = true;
                                                                    v5215 = v5213;
                                                                }
                                                                else
                                                                {
                                                                    v5214 = false;
                                                                    v5215 = size_t{};
                                                                }

                                                                if (v5214)
                                                                {
                                                                    const size_t v5224 = (static_cast<size_t>(v5215) + static_cast<size_t>(1));
                                                                    const size_t v5225 = state.m_graph.m_lookup[v4643][v5224];
                                                                    const size_t v5226 = state.m_graph.m_size[v4643];
                                                                    const bool v5227 = (v5225 < v5226);
                                                                    bool v5228;
                                                                    if (v5227)
                                                                    {
                                                                        v5228 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5228 = false;
                                                                    }

                                                                    bool v5234;
                                                                    if (v5228)
                                                                    {
                                                                        const size_t v5230 = state.m_graph.m_bins[v4643][v5225];
                                                                        const size_t v5231 = (static_cast<size_t>(v5215) + static_cast<size_t>(1));
                                                                        const bool v5232 = (v5230 == v5231);
                                                                        bool v5233;
                                                                        if (v5232)
                                                                        {
                                                                            v5233 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5233 = false;
                                                                        }

                                                                        v5234 = v5233;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5234 = false;
                                                                    }

                                                                    const bool v5235 = (v5234 == true);
                                                                    if (v5235)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v5245 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const size_t v5246 = state.m_graph.m_lookup[v4643][v5245];
                                                                        const size_t v5247 = state.m_graph.m_roots[v4643][v5246];
                                                                        const bool v5248 = (0 < v5247);
                                                                        size_t v5255;
                                                                        if (v5248)
                                                                        {
                                                                            const size_t v5251 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                            const size_t v5252 = state.m_graph.m_lookup[v4643][v5251];
                                                                            const size_t v5253 = state.m_graph.m_roots[v4643][v5252];
                                                                            const size_t v5254 = (static_cast<size_t>(v5253) - static_cast<size_t>(1));
                                                                            v5255 = v5254;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5255 = 0;
                                                                        }

                                                                        const size_t v5258 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const size_t v5259 = state.m_graph.m_lookup[v4643][v5258];
                                                                        const double v5260 = state.m_graph.m_deltas[v4643][v5259];
                                                                        const size_t v5299 = (static_cast<size_t>(v5215) + static_cast<size_t>(1));
                                                                        const double v5301 = state.m_analysisPhase[v5299][v4643];
                                                                        const size_t v5335 = (static_cast<size_t>(v4916) + static_cast<size_t>(1));
                                                                        const double v5337 = state.m_analysisPhase[v5335][v4643];
                                                                        const double v5338 = (v5301 - v5337);
                                                                        const bool v5339 = (v5255 == v4916);
                                                                        const bool v5340 = (v5339 == true);
                                                                        double v5342;
                                                                        if (v5340)
                                                                        {
                                                                            v5342 = v5338;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v5341 = (v5338 + v5260);
                                                                            v5342 = v5341;
                                                                        }

                                                                        const size_t v5350 = state.m_graph.m_size[v4643];
                                                                        const bool v5351 = (v5350 < 2047);
                                                                        if (v5351)
                                                                        {
                                                                            const size_t v5352 = (static_cast<size_t>(v5215) + static_cast<size_t>(1));
                                                                            const size_t v5353 = (static_cast<size_t>(v5215) + static_cast<size_t>(1));
                                                                            const size_t v5354 = (static_cast<size_t>(v5255) + static_cast<size_t>(1));
                                                                            const bool v5355 = false;
                                                                            const size_t v5356 = (static_cast<size_t>(v5350) + static_cast<size_t>(1));
                                                                            state.m_graph.m_size[v4643] = v5356;
                                                                            state.m_graph.m_lookup[v4643][v5352] = v5350;
                                                                            state.m_graph.m_bins[v4643][v5350] = v5353;
                                                                            state.m_graph.m_roots[v4643][v5350] = v5354;
                                                                            state.m_graph.m_deltas[v4643][v5350] = v5342;
                                                                            state.m_graph.m_small[v4643][v5350] = v5355;
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        const size_t v5390 = (static_cast<size_t>(v5215) + static_cast<size_t>(1));
                                                                        const double v5392 = state.m_analysisMagnitude[v5390][v4643];
                                                                        const size_t v5393 = state.m_queue.m_size;
                                                                        const bool v5394 = (v5393 < 4096);
                                                                        if (v5394)
                                                                        {
                                                                            state.m_queue.Push(v5392, v5215);
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                            v5395 = false;
                                                        }
                                                        else
                                                        {
                                                            v5395 = true;
                                                        }

                                                        if (v5395)
                                                        {
                                                            break;
                                                        }
                                                    }

                                                }

                                                std::array<double, 4> v5396;
                                                for (std::size_t v5397 = 0; v5397 < 4; ++v5397)
                                                {
                                                    v5396[v5397] = 0.0;
                                                }

                                                struct loop_v5398_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v5398_Type loop_v5398;
                                                for (std::size_t v5399 = 0; v5399 < 2048; ++v5399)
                                                {
                                                    state.m_transform.m_synthesis.m_real[v5399] = v5396;
                                                    state.m_transform.m_synthesis.m_imag[v5399] = v5396;
                                                }

                                                const size_t v5400 = input.m_frame.m_count;
                                                struct loop_v5401_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v5401_Type loop_v5401;
                                                for (std::size_t v5402 = 0; v5402 < v5400; ++v5402)
                                                {
                                                    const std::int64_t v5436 = std::get<0>(std::get<0>(state.m_controls[v5402]));
                                                    const std::int64_t v5437 = std::get<1>(std::get<0>(state.m_controls[v5402]));
                                                    const double v5438 = std::get<1>(state.m_controls[v5402]);
                                                    const double v5439 = std::get<2>(state.m_controls[v5402]);
                                                    const double v5440 = std::get<3>(state.m_controls[v5402]);
                                                    struct loop_v5442_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v5442_Type loop_v5442;
                                                    for (std::size_t v5443 = 0; v5443 < 3; ++v5443)
                                                    {
                                                        const size_t v5451 = state.m_graph.m_size[v5402];
                                                        struct loop_v5452_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v5452_Type loop_v5452;
                                                        for (std::size_t v5453 = 0; v5453 < v5451; ++v5453)
                                                        {
                                                            const size_t v5462 = state.m_graph.m_bins[v5402][v5453];
                                                            const bool v5463 = (0 < v5462);
                                                            size_t v5467;
                                                            if (v5463)
                                                            {
                                                                const size_t v5465 = state.m_graph.m_bins[v5402][v5453];
                                                                const size_t v5466 = (static_cast<size_t>(v5465) - static_cast<size_t>(1));
                                                                v5467 = v5466;
                                                            }
                                                            else
                                                            {
                                                                v5467 = 0;
                                                            }

                                                            const size_t v5469 = state.m_graph.m_roots[v5402][v5453];
                                                            const bool v5470 = (0 < v5469);
                                                            size_t v5474;
                                                            if (v5470)
                                                            {
                                                                const size_t v5472 = state.m_graph.m_roots[v5402][v5453];
                                                                const size_t v5473 = (static_cast<size_t>(v5472) - static_cast<size_t>(1));
                                                                v5474 = v5473;
                                                            }
                                                            else
                                                            {
                                                                v5474 = 0;
                                                            }

                                                            const double v5476 = state.m_graph.m_deltas[v5402][v5453];
                                                            const bool v5479 = (v5474 == v5467);
                                                            const bool v5480 = (v5479 == true);
                                                            if (v5480)
                                                            {
                                                                const size_t v5515 = (static_cast<size_t>(v5467) + static_cast<size_t>(1));
                                                                const double v5517 = state.m_oscillatorPhase[v5443][v5515][v5402];
                                                                const size_t v5551 = (static_cast<size_t>(v5467) + static_cast<size_t>(1));
                                                                const double v5553 = state.m_analysisPhase[v5551][v5402];
                                                                const size_t v5562 = (static_cast<size_t>(v5467) + static_cast<size_t>(1));
                                                                const unsigned v5563 = state.m_graph.m_gates[v5402][v5562];
                                                                bool v5565;
                                                                if (v5563 == 0u)
                                                                {
                                                                    v5565 = false;
                                                                }
                                                                else
                                                                {
                                                                    bool v5564;
                                                                    if (v5563 == 1u)
                                                                    {
                                                                        v5564 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5564 = false;
                                                                    }

                                                                    v5565 = v5564;
                                                                }

                                                                const size_t v5566 = (static_cast<size_t>(v5467) + static_cast<size_t>(1));
                                                                const bool v5567 = (v5565 == true);
                                                                double v5575;
                                                                if (v5567)
                                                                {
                                                                    v5575 = v5553;
                                                                }
                                                                else
                                                                {
                                                                    const bool v5568 = (v5443 == 0);
                                                                    double v5572;
                                                                    if (v5568)
                                                                    {
                                                                        v5572 = 1.0;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v5569 = (v5443 == 1);
                                                                        double v5571;
                                                                        if (v5569)
                                                                        {
                                                                            v5571 = v5440;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v5570 = (1.0 / v5440);
                                                                            v5571 = v5570;
                                                                        }

                                                                        v5572 = v5571;
                                                                    }

                                                                    const double v5573 = (v5476 * v5572);
                                                                    const double v5574 = (v5517 + v5573);
                                                                    v5575 = v5574;
                                                                }

                                                                state.m_oscillatorPhase[v5443][v5566][v5402] = v5575;
                                                            }
                                                            else
                                                            {
                                                                const size_t v5610 = (static_cast<size_t>(v5474) + static_cast<size_t>(1));
                                                                const double v5612 = state.m_oscillatorPhase[v5443][v5610][v5402];
                                                                const size_t v5646 = (static_cast<size_t>(v5474) + static_cast<size_t>(1));
                                                                const double v5648 = state.m_omega[v5646][v5402];
                                                                const size_t v5649 = (static_cast<size_t>(v5467) + static_cast<size_t>(1));
                                                                state.m_omega[v5649][v5402] = v5648;
                                                                const size_t v5650 = (static_cast<size_t>(v5467) + static_cast<size_t>(1));
                                                                const double v5651 = (v5612 + v5476);
                                                                state.m_oscillatorPhase[v5443][v5650][v5402] = v5651;
                                                            }

                                                        }

                                                    }

                                                    const double v5652 = (v5438 * v5438);
                                                    const double v5653 = (v5652 * v5438);
                                                    const double v5654 = (v5653 * v5438);
                                                    struct loop_v5655_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v5655_Type loop_v5655;
                                                    for (std::size_t v5656 = 0; v5656 < 3; ++v5656)
                                                    {
                                                        const bool v5657 = (v5656 == 0);
                                                        double v5665;
                                                        if (v5657)
                                                        {
                                                            const double v5658 = (0x10000000000000p-51 * v5439);
                                                            const double v5659 = (v5658 * v5439);
                                                            const double v5660 = (v5659 / 0x18000000000000p-51);
                                                            const double v5661 = (1.0 - v5660);
                                                            const double v5662 = std::sqrt(v5661);
                                                            v5665 = v5662;
                                                        }
                                                        else
                                                        {
                                                            const double v5663 = std::sqrt(0x18000000000000p-51);
                                                            const double v5664 = (v5439 / v5663);
                                                            v5665 = v5664;
                                                        }

                                                        const double v5666 = (1.0 - v5654);
                                                        const bool v5667 = (0.0 <= v5666);
                                                        double v5669;
                                                        if (v5667)
                                                        {
                                                            const double v5668 = (1.0 - v5654);
                                                            v5669 = v5668;
                                                        }
                                                        else
                                                        {
                                                            v5669 = 0.0;
                                                        }

                                                        const double v5670 = (v5669 * v5665);
                                                        const bool v5671 = (0.0 <= v5654);
                                                        double v5672;
                                                        if (v5671)
                                                        {
                                                            v5672 = v5654;
                                                        }
                                                        else
                                                        {
                                                            v5672 = 0.0;
                                                        }

                                                        const double v5673 = (v5672 * v5665);
                                                        const bool v5674 = (v5670 == 0.0);
                                                        const bool v5675 = (v5674 == true);
                                                        if (v5675)
                                                        {
                                                            const bool v5676 = (v5673 == 0.0);
                                                            const bool v5677 = (v5676 == true);
                                                            if (v5677)
                                                            {
                                                            }
                                                            else
                                                            {
                                                                const bool v5678 = (v5436 == static_cast<std::int64_t>(1LL));
                                                                if (v5678)
                                                                {
                                                                    const bool v5679 = (v5437 == static_cast<std::int64_t>(1LL));
                                                                    if (v5679)
                                                                    {
                                                                        struct loop_v5680_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v5680_Type loop_v5680;
                                                                        for (std::size_t v5681 = 0; v5681 < 2047; ++v5681)
                                                                        {
                                                                            const size_t v5715 = (static_cast<size_t>(v5681) + static_cast<size_t>(1));
                                                                            const double v5717 = state.m_synthesisMagnitude[v5715][v5402];
                                                                            const size_t v5752 = (static_cast<size_t>(v5681) + static_cast<size_t>(1));
                                                                            const double v5754 = state.m_oscillatorPhase[v5656][v5752][v5402];
                                                                            const size_t v5757 = (static_cast<size_t>(v5681) + static_cast<size_t>(1));
                                                                            const double v5759 = state.m_transform.m_synthesis.m_real[v5757][v5402];
                                                                            const size_t v5760 = (static_cast<size_t>(v5681) + static_cast<size_t>(1));
                                                                            const double v5762 = state.m_transform.m_synthesis.m_imag[v5760][v5402];
                                                                            const double v5763 = std::floor(v5754);
                                                                            const double v5764 = (v5754 - v5763);
                                                                            const float v5765 = static_cast<float>(v5764);
                                                                            const double v5766 = (v5673 * v5717);
                                                                            const float v5767 = static_cast<float>(v5766);
                                                                            const bool v5768 = (0.0f <= v5765);
                                                                            bool v5769;
                                                                            if (v5768)
                                                                            {
                                                                                v5769 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5769 = false;
                                                                            }

                                                                            const bool v5770 = (v5765 <= 1.0f);
                                                                            bool v5771;
                                                                            if (v5770)
                                                                            {
                                                                                v5771 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5771 = false;
                                                                            }

                                                                            bool v5772;
                                                                            if (v5769)
                                                                            {
                                                                                v5772 = v5771;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5772 = false;
                                                                            }

                                                                            const bool v5773 = (v5772 == true);
                                                                            double v5783;
                                                                            double v5784;
                                                                            if (v5773)
                                                                            {
                                                                                const float v5774 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v5765))[0];
                                                                                const float v5775 = (v5767 * v5774);
                                                                                const double v5776 = static_cast<double>(v5775);
                                                                                const float v5777 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v5765))[0];
                                                                                const float v5778 = (v5767 * v5777);
                                                                                const double v5779 = static_cast<double>(v5778);
                                                                                v5783 = v5776;
                                                                                v5784 = v5779;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v5780 = static_cast<double>(v5767);
                                                                                const float v5781 = (v5767 * 0.0f);
                                                                                const double v5782 = static_cast<double>(v5781);
                                                                                v5783 = v5780;
                                                                                v5784 = v5782;
                                                                            }

                                                                            const size_t v5785 = (static_cast<size_t>(v5681) + static_cast<size_t>(1));
                                                                            const double v5786 = (v5762 + v5784);
                                                                            const size_t v5787 = (static_cast<size_t>(v5681) + static_cast<size_t>(1));
                                                                            const double v5788 = (v5759 + v5783);
                                                                            state.m_transform.m_synthesis.m_real[v5787][v5402] = v5788;
                                                                            state.m_transform.m_synthesis.m_imag[v5785][v5402] = v5786;
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                        const double v5789 = static_cast<double>(v5436);
                                                                        const double v5790 = static_cast<double>(v5437);
                                                                        const double v5791 = (v5789 / v5790);
                                                                        const size_t v5799 = state.m_graph.m_size[v5402];
                                                                        struct loop_v5800_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v5800_Type loop_v5800;
                                                                        for (std::size_t v5801 = 0; v5801 < v5799; ++v5801)
                                                                        {
                                                                            const size_t v5810 = state.m_graph.m_bins[v5402][v5801];
                                                                            const bool v5811 = (0 < v5810);
                                                                            size_t v5815;
                                                                            if (v5811)
                                                                            {
                                                                                const size_t v5813 = state.m_graph.m_bins[v5402][v5801];
                                                                                const size_t v5814 = (static_cast<size_t>(v5813) - static_cast<size_t>(1));
                                                                                v5815 = v5814;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5815 = 0;
                                                                            }

                                                                            const size_t v5817 = state.m_graph.m_roots[v5402][v5801];
                                                                            const bool v5818 = (0 < v5817);
                                                                            size_t v5822;
                                                                            if (v5818)
                                                                            {
                                                                                const size_t v5820 = state.m_graph.m_roots[v5402][v5801];
                                                                                const size_t v5821 = (static_cast<size_t>(v5820) - static_cast<size_t>(1));
                                                                                v5822 = v5821;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5822 = 0;
                                                                            }

                                                                            const double v5824 = state.m_graph.m_deltas[v5402][v5801];
                                                                            const bool v5826 = state.m_graph.m_small[v5402][v5801];
                                                                            const bool v5827 = (v5826 == true);
                                                                            if (v5827)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v5861 = (static_cast<size_t>(v5822) + static_cast<size_t>(1));
                                                                                const double v5863 = state.m_omega[v5861][v5402];
                                                                                const double v5864 = (v5863 * v5791);
                                                                                const double v5865 = (v5864 * 0x10000000000000p-40);
                                                                                const double v5866 = (-0x10000000000000p-40);
                                                                                const bool v5867 = (v5865 < v5866);
                                                                                double v5870;
                                                                                if (v5867)
                                                                                {
                                                                                    const double v5868 = (-0x10000000000000p-40);
                                                                                    v5870 = v5868;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v5869 = (v5864 * 0x10000000000000p-40);
                                                                                    v5870 = v5869;
                                                                                }

                                                                                const bool v5871 = (0x10000000000000p-40 < v5870);
                                                                                double v5878;
                                                                                if (v5871)
                                                                                {
                                                                                    v5878 = 0x10000000000000p-40;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v5872 = (v5864 * 0x10000000000000p-40);
                                                                                    const double v5873 = (-0x10000000000000p-40);
                                                                                    const bool v5874 = (v5872 < v5873);
                                                                                    double v5877;
                                                                                    if (v5874)
                                                                                    {
                                                                                        const double v5875 = (-0x10000000000000p-40);
                                                                                        v5877 = v5875;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v5876 = (v5864 * 0x10000000000000p-40);
                                                                                        v5877 = v5876;
                                                                                    }

                                                                                    v5878 = v5877;
                                                                                }

                                                                                const bool v5879 = (v5878 < 0.0);
                                                                                double v5881;
                                                                                if (v5879)
                                                                                {
                                                                                    const double v5880 = (-v5878);
                                                                                    v5881 = v5880;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5881 = v5878;
                                                                                }

                                                                                const double v5882 = std::floor(v5881);
                                                                                const double v5883 = (v5881 - v5882);
                                                                                const bool v5884 = (0x10000000000000p-53 <= v5883);
                                                                                double v5886;
                                                                                if (v5884)
                                                                                {
                                                                                    const double v5885 = (v5882 + 1.0);
                                                                                    v5886 = v5885;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5886 = v5882;
                                                                                }

                                                                                const bool v5887 = (v5878 < 0.0);
                                                                                double v5889;
                                                                                if (v5887)
                                                                                {
                                                                                    const double v5888 = (-v5886);
                                                                                    v5889 = v5888;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5889 = v5886;
                                                                                }

                                                                                const std::int64_t v5890 = CodegenInteger::SaturatingFromFloat(v5889);
                                                                                const bool v5891 = (static_cast<std::int64_t>(1LL) <= v5890);
                                                                                std::int64_t v5892;
                                                                                if (v5891)
                                                                                {
                                                                                    v5892 = v5890;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5892 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                const bool v5893 = (v5892 <= static_cast<std::int64_t>(4095LL));
                                                                                std::int64_t v5896;
                                                                                if (v5893)
                                                                                {
                                                                                    const bool v5894 = (static_cast<std::int64_t>(1LL) <= v5890);
                                                                                    std::int64_t v5895;
                                                                                    if (v5894)
                                                                                    {
                                                                                        v5895 = v5890;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v5895 = static_cast<std::int64_t>(1LL);
                                                                                    }

                                                                                    v5896 = v5895;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5896 = static_cast<std::int64_t>(4095LL);
                                                                                }

                                                                                const size_t v5931 = (static_cast<size_t>(v5822) + static_cast<size_t>(1));
                                                                                const double v5933 = state.m_oscillatorPhase[v5656][v5931][v5402];
                                                                                const double v5934 = (v5933 * v5791);
                                                                                const bool v5935 = (v5822 == v5815);
                                                                                const bool v5936 = (v5935 == true);
                                                                                std::int64_t v5943;
                                                                                if (v5936)
                                                                                {
                                                                                    v5943 = v5896;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const size_t v5937 = (static_cast<size_t>(v5822) + static_cast<size_t>(1));
                                                                                    const std::int64_t v5938 = static_cast<std::int64_t>(v5937);
                                                                                    const size_t v5939 = (static_cast<size_t>(v5815) + static_cast<size_t>(1));
                                                                                    const std::int64_t v5940 = static_cast<std::int64_t>(v5939);
                                                                                    const std::int64_t v5941 = (static_cast<std::int64_t>(v5896) - static_cast<std::int64_t>(v5938));
                                                                                    const std::int64_t v5942 = (static_cast<std::int64_t>(v5941) + static_cast<std::int64_t>(v5940));
                                                                                    v5943 = v5942;
                                                                                }

                                                                                const bool v5944 = (v5822 == v5815);
                                                                                const bool v5945 = (v5944 == true);
                                                                                double v5947;
                                                                                if (v5945)
                                                                                {
                                                                                    v5947 = v5934;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v5946 = (v5934 + v5824);
                                                                                    v5947 = v5946;
                                                                                }

                                                                                const bool v5948 = (static_cast<std::int64_t>(0LL) < v5943);
                                                                                bool v5949;
                                                                                if (v5948)
                                                                                {
                                                                                    v5949 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5949 = false;
                                                                                }

                                                                                bool v5968;
                                                                                size_t v5969;
                                                                                if (v5949)
                                                                                {
                                                                                    const bool v5950 = (v5943 < static_cast<std::int64_t>(2048LL));
                                                                                    bool v5951;
                                                                                    if (v5950)
                                                                                    {
                                                                                        v5951 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v5951 = false;
                                                                                    }

                                                                                    bool v5966;
                                                                                    size_t v5967;
                                                                                    if (v5951)
                                                                                    {
                                                                                        const size_t v5952 = static_cast<size_t>(v5943);
                                                                                        const size_t v5953 = (static_cast<size_t>(v5952) - static_cast<size_t>(1));
                                                                                        const size_t v5954 = (static_cast<size_t>(v5953) + static_cast<size_t>(1));
                                                                                        const double v5955 = static_cast<double>(v5954);
                                                                                        const double v5956 = (v5955 / 0x10000000000000p-40);
                                                                                        const double v5957 = (v5864 - v5956);
                                                                                        const double v5958 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                        const bool v5959 = (v5958 < v5957);
                                                                                        bool v5964;
                                                                                        size_t v5965;
                                                                                        if (v5959)
                                                                                        {
                                                                                            v5964 = false;
                                                                                            v5965 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            const double v5960 = (-v5957);
                                                                                            const bool v5961 = (v5958 < v5960);
                                                                                            bool v5962;
                                                                                            size_t v5963;
                                                                                            if (v5961)
                                                                                            {
                                                                                                v5962 = false;
                                                                                                v5963 = size_t{};
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                v5962 = true;
                                                                                                v5963 = v5953;
                                                                                            }

                                                                                            v5964 = v5962;
                                                                                            v5965 = v5963;
                                                                                        }

                                                                                        v5966 = v5964;
                                                                                        v5967 = v5965;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v5966 = false;
                                                                                        v5967 = size_t{};
                                                                                    }

                                                                                    v5968 = v5966;
                                                                                    v5969 = v5967;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5968 = false;
                                                                                    v5969 = size_t{};
                                                                                }

                                                                                if (v5968)
                                                                                {
                                                                                    const size_t v6003 = (static_cast<size_t>(v5815) + static_cast<size_t>(1));
                                                                                    const double v6005 = state.m_synthesisMagnitude[v6003][v5402];
                                                                                    const size_t v6008 = (static_cast<size_t>(v5969) + static_cast<size_t>(1));
                                                                                    const double v6010 = state.m_transform.m_synthesis.m_real[v6008][v5402];
                                                                                    const size_t v6011 = (static_cast<size_t>(v5969) + static_cast<size_t>(1));
                                                                                    const double v6013 = state.m_transform.m_synthesis.m_imag[v6011][v5402];
                                                                                    const double v6014 = std::floor(v5947);
                                                                                    const double v6015 = (v5947 - v6014);
                                                                                    const float v6016 = static_cast<float>(v6015);
                                                                                    const double v6017 = (v5673 * v6005);
                                                                                    const float v6018 = static_cast<float>(v6017);
                                                                                    const bool v6019 = (0.0f <= v6016);
                                                                                    bool v6020;
                                                                                    if (v6019)
                                                                                    {
                                                                                        v6020 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6020 = false;
                                                                                    }

                                                                                    const bool v6021 = (v6016 <= 1.0f);
                                                                                    bool v6022;
                                                                                    if (v6021)
                                                                                    {
                                                                                        v6022 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6022 = false;
                                                                                    }

                                                                                    bool v6023;
                                                                                    if (v6020)
                                                                                    {
                                                                                        v6023 = v6022;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6023 = false;
                                                                                    }

                                                                                    const bool v6024 = (v6023 == true);
                                                                                    double v6034;
                                                                                    double v6035;
                                                                                    if (v6024)
                                                                                    {
                                                                                        const float v6025 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6016))[0];
                                                                                        const float v6026 = (v6018 * v6025);
                                                                                        const double v6027 = static_cast<double>(v6026);
                                                                                        const float v6028 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6016))[0];
                                                                                        const float v6029 = (v6018 * v6028);
                                                                                        const double v6030 = static_cast<double>(v6029);
                                                                                        v6034 = v6027;
                                                                                        v6035 = v6030;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6031 = static_cast<double>(v6018);
                                                                                        const float v6032 = (v6018 * 0.0f);
                                                                                        const double v6033 = static_cast<double>(v6032);
                                                                                        v6034 = v6031;
                                                                                        v6035 = v6033;
                                                                                    }

                                                                                    const size_t v6036 = (static_cast<size_t>(v5969) + static_cast<size_t>(1));
                                                                                    const double v6037 = (v6013 + v6035);
                                                                                    const size_t v6038 = (static_cast<size_t>(v5969) + static_cast<size_t>(1));
                                                                                    const double v6039 = (v6010 + v6034);
                                                                                    state.m_transform.m_synthesis.m_real[v6038][v5402] = v6039;
                                                                                    state.m_transform.m_synthesis.m_imag[v6036][v5402] = v6037;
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
                                                                    const double v6040 = static_cast<double>(v5436);
                                                                    const double v6041 = static_cast<double>(v5437);
                                                                    const double v6042 = (v6040 / v6041);
                                                                    const size_t v6050 = state.m_graph.m_size[v5402];
                                                                    struct loop_v6051_Type
                                                                    {
                                                                    };

                                                                    [[maybe_unused]] loop_v6051_Type loop_v6051;
                                                                    for (std::size_t v6052 = 0; v6052 < v6050; ++v6052)
                                                                    {
                                                                        const size_t v6061 = state.m_graph.m_bins[v5402][v6052];
                                                                        const bool v6062 = (0 < v6061);
                                                                        size_t v6066;
                                                                        if (v6062)
                                                                        {
                                                                            const size_t v6064 = state.m_graph.m_bins[v5402][v6052];
                                                                            const size_t v6065 = (static_cast<size_t>(v6064) - static_cast<size_t>(1));
                                                                            v6066 = v6065;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6066 = 0;
                                                                        }

                                                                        const size_t v6068 = state.m_graph.m_roots[v5402][v6052];
                                                                        const bool v6069 = (0 < v6068);
                                                                        size_t v6073;
                                                                        if (v6069)
                                                                        {
                                                                            const size_t v6071 = state.m_graph.m_roots[v5402][v6052];
                                                                            const size_t v6072 = (static_cast<size_t>(v6071) - static_cast<size_t>(1));
                                                                            v6073 = v6072;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6073 = 0;
                                                                        }

                                                                        const double v6075 = state.m_graph.m_deltas[v5402][v6052];
                                                                        const bool v6077 = state.m_graph.m_small[v5402][v6052];
                                                                        const bool v6078 = (v6077 == true);
                                                                        if (v6078)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v6112 = (static_cast<size_t>(v6073) + static_cast<size_t>(1));
                                                                            const double v6114 = state.m_omega[v6112][v5402];
                                                                            const double v6115 = (v6114 * v6042);
                                                                            const double v6116 = (v6115 * 0x10000000000000p-40);
                                                                            const double v6117 = (-0x10000000000000p-40);
                                                                            const bool v6118 = (v6116 < v6117);
                                                                            double v6121;
                                                                            if (v6118)
                                                                            {
                                                                                const double v6119 = (-0x10000000000000p-40);
                                                                                v6121 = v6119;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6120 = (v6115 * 0x10000000000000p-40);
                                                                                v6121 = v6120;
                                                                            }

                                                                            const bool v6122 = (0x10000000000000p-40 < v6121);
                                                                            double v6129;
                                                                            if (v6122)
                                                                            {
                                                                                v6129 = 0x10000000000000p-40;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6123 = (v6115 * 0x10000000000000p-40);
                                                                                const double v6124 = (-0x10000000000000p-40);
                                                                                const bool v6125 = (v6123 < v6124);
                                                                                double v6128;
                                                                                if (v6125)
                                                                                {
                                                                                    const double v6126 = (-0x10000000000000p-40);
                                                                                    v6128 = v6126;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6127 = (v6115 * 0x10000000000000p-40);
                                                                                    v6128 = v6127;
                                                                                }

                                                                                v6129 = v6128;
                                                                            }

                                                                            const bool v6130 = (v6129 < 0.0);
                                                                            double v6132;
                                                                            if (v6130)
                                                                            {
                                                                                const double v6131 = (-v6129);
                                                                                v6132 = v6131;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6132 = v6129;
                                                                            }

                                                                            const double v6133 = std::floor(v6132);
                                                                            const double v6134 = (v6132 - v6133);
                                                                            const bool v6135 = (0x10000000000000p-53 <= v6134);
                                                                            double v6137;
                                                                            if (v6135)
                                                                            {
                                                                                const double v6136 = (v6133 + 1.0);
                                                                                v6137 = v6136;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6137 = v6133;
                                                                            }

                                                                            const bool v6138 = (v6129 < 0.0);
                                                                            double v6140;
                                                                            if (v6138)
                                                                            {
                                                                                const double v6139 = (-v6137);
                                                                                v6140 = v6139;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6140 = v6137;
                                                                            }

                                                                            const std::int64_t v6141 = CodegenInteger::SaturatingFromFloat(v6140);
                                                                            const bool v6142 = (static_cast<std::int64_t>(1LL) <= v6141);
                                                                            std::int64_t v6143;
                                                                            if (v6142)
                                                                            {
                                                                                v6143 = v6141;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6143 = static_cast<std::int64_t>(1LL);
                                                                            }

                                                                            const bool v6144 = (v6143 <= static_cast<std::int64_t>(4095LL));
                                                                            std::int64_t v6147;
                                                                            if (v6144)
                                                                            {
                                                                                const bool v6145 = (static_cast<std::int64_t>(1LL) <= v6141);
                                                                                std::int64_t v6146;
                                                                                if (v6145)
                                                                                {
                                                                                    v6146 = v6141;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6146 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                v6147 = v6146;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6147 = static_cast<std::int64_t>(4095LL);
                                                                            }

                                                                            const size_t v6182 = (static_cast<size_t>(v6073) + static_cast<size_t>(1));
                                                                            const double v6184 = state.m_oscillatorPhase[v5656][v6182][v5402];
                                                                            const double v6185 = (v6184 * v6042);
                                                                            const bool v6186 = (v6073 == v6066);
                                                                            const bool v6187 = (v6186 == true);
                                                                            std::int64_t v6194;
                                                                            if (v6187)
                                                                            {
                                                                                v6194 = v6147;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v6188 = (static_cast<size_t>(v6073) + static_cast<size_t>(1));
                                                                                const std::int64_t v6189 = static_cast<std::int64_t>(v6188);
                                                                                const size_t v6190 = (static_cast<size_t>(v6066) + static_cast<size_t>(1));
                                                                                const std::int64_t v6191 = static_cast<std::int64_t>(v6190);
                                                                                const std::int64_t v6192 = (static_cast<std::int64_t>(v6147) - static_cast<std::int64_t>(v6189));
                                                                                const std::int64_t v6193 = (static_cast<std::int64_t>(v6192) + static_cast<std::int64_t>(v6191));
                                                                                v6194 = v6193;
                                                                            }

                                                                            const bool v6195 = (v6073 == v6066);
                                                                            const bool v6196 = (v6195 == true);
                                                                            double v6198;
                                                                            if (v6196)
                                                                            {
                                                                                v6198 = v6185;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6197 = (v6185 + v6075);
                                                                                v6198 = v6197;
                                                                            }

                                                                            const bool v6199 = (static_cast<std::int64_t>(0LL) < v6194);
                                                                            bool v6200;
                                                                            if (v6199)
                                                                            {
                                                                                v6200 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6200 = false;
                                                                            }

                                                                            bool v6219;
                                                                            size_t v6220;
                                                                            if (v6200)
                                                                            {
                                                                                const bool v6201 = (v6194 < static_cast<std::int64_t>(2048LL));
                                                                                bool v6202;
                                                                                if (v6201)
                                                                                {
                                                                                    v6202 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6202 = false;
                                                                                }

                                                                                bool v6217;
                                                                                size_t v6218;
                                                                                if (v6202)
                                                                                {
                                                                                    const size_t v6203 = static_cast<size_t>(v6194);
                                                                                    const size_t v6204 = (static_cast<size_t>(v6203) - static_cast<size_t>(1));
                                                                                    const size_t v6205 = (static_cast<size_t>(v6204) + static_cast<size_t>(1));
                                                                                    const double v6206 = static_cast<double>(v6205);
                                                                                    const double v6207 = (v6206 / 0x10000000000000p-40);
                                                                                    const double v6208 = (v6115 - v6207);
                                                                                    const double v6209 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                    const bool v6210 = (v6209 < v6208);
                                                                                    bool v6215;
                                                                                    size_t v6216;
                                                                                    if (v6210)
                                                                                    {
                                                                                        v6215 = false;
                                                                                        v6216 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6211 = (-v6208);
                                                                                        const bool v6212 = (v6209 < v6211);
                                                                                        bool v6213;
                                                                                        size_t v6214;
                                                                                        if (v6212)
                                                                                        {
                                                                                            v6213 = false;
                                                                                            v6214 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            v6213 = true;
                                                                                            v6214 = v6204;
                                                                                        }

                                                                                        v6215 = v6213;
                                                                                        v6216 = v6214;
                                                                                    }

                                                                                    v6217 = v6215;
                                                                                    v6218 = v6216;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6217 = false;
                                                                                    v6218 = size_t{};
                                                                                }

                                                                                v6219 = v6217;
                                                                                v6220 = v6218;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6219 = false;
                                                                                v6220 = size_t{};
                                                                            }

                                                                            if (v6219)
                                                                            {
                                                                                const size_t v6254 = (static_cast<size_t>(v6066) + static_cast<size_t>(1));
                                                                                const double v6256 = state.m_synthesisMagnitude[v6254][v5402];
                                                                                const size_t v6259 = (static_cast<size_t>(v6220) + static_cast<size_t>(1));
                                                                                const double v6261 = state.m_transform.m_synthesis.m_real[v6259][v5402];
                                                                                const size_t v6262 = (static_cast<size_t>(v6220) + static_cast<size_t>(1));
                                                                                const double v6264 = state.m_transform.m_synthesis.m_imag[v6262][v5402];
                                                                                const double v6265 = std::floor(v6198);
                                                                                const double v6266 = (v6198 - v6265);
                                                                                const float v6267 = static_cast<float>(v6266);
                                                                                const double v6268 = (v5673 * v6256);
                                                                                const float v6269 = static_cast<float>(v6268);
                                                                                const bool v6270 = (0.0f <= v6267);
                                                                                bool v6271;
                                                                                if (v6270)
                                                                                {
                                                                                    v6271 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6271 = false;
                                                                                }

                                                                                const bool v6272 = (v6267 <= 1.0f);
                                                                                bool v6273;
                                                                                if (v6272)
                                                                                {
                                                                                    v6273 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6273 = false;
                                                                                }

                                                                                bool v6274;
                                                                                if (v6271)
                                                                                {
                                                                                    v6274 = v6273;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6274 = false;
                                                                                }

                                                                                const bool v6275 = (v6274 == true);
                                                                                double v6285;
                                                                                double v6286;
                                                                                if (v6275)
                                                                                {
                                                                                    const float v6276 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6267))[0];
                                                                                    const float v6277 = (v6269 * v6276);
                                                                                    const double v6278 = static_cast<double>(v6277);
                                                                                    const float v6279 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6267))[0];
                                                                                    const float v6280 = (v6269 * v6279);
                                                                                    const double v6281 = static_cast<double>(v6280);
                                                                                    v6285 = v6278;
                                                                                    v6286 = v6281;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6282 = static_cast<double>(v6269);
                                                                                    const float v6283 = (v6269 * 0.0f);
                                                                                    const double v6284 = static_cast<double>(v6283);
                                                                                    v6285 = v6282;
                                                                                    v6286 = v6284;
                                                                                }

                                                                                const size_t v6287 = (static_cast<size_t>(v6220) + static_cast<size_t>(1));
                                                                                const double v6288 = (v6264 + v6286);
                                                                                const size_t v6289 = (static_cast<size_t>(v6220) + static_cast<size_t>(1));
                                                                                const double v6290 = (v6261 + v6285);
                                                                                state.m_transform.m_synthesis.m_real[v6289][v5402] = v6290;
                                                                                state.m_transform.m_synthesis.m_imag[v6287][v5402] = v6288;
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                        }

                                                                    }

                                                                }

                                                            }

                                                        }
                                                        else
                                                        {
                                                            struct loop_v6291_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v6291_Type loop_v6291;
                                                            for (std::size_t v6292 = 0; v6292 < 2047; ++v6292)
                                                            {
                                                                const size_t v6326 = (static_cast<size_t>(v6292) + static_cast<size_t>(1));
                                                                const double v6328 = state.m_synthesisMagnitude[v6326][v5402];
                                                                const size_t v6363 = (static_cast<size_t>(v6292) + static_cast<size_t>(1));
                                                                const double v6365 = state.m_oscillatorPhase[v5656][v6363][v5402];
                                                                const size_t v6368 = (static_cast<size_t>(v6292) + static_cast<size_t>(1));
                                                                const double v6370 = state.m_transform.m_synthesis.m_real[v6368][v5402];
                                                                const size_t v6371 = (static_cast<size_t>(v6292) + static_cast<size_t>(1));
                                                                const double v6373 = state.m_transform.m_synthesis.m_imag[v6371][v5402];
                                                                const double v6374 = std::floor(v6365);
                                                                const double v6375 = (v6365 - v6374);
                                                                const float v6376 = static_cast<float>(v6375);
                                                                const double v6377 = (v5670 * v6328);
                                                                const float v6378 = static_cast<float>(v6377);
                                                                const bool v6379 = (0.0f <= v6376);
                                                                bool v6380;
                                                                if (v6379)
                                                                {
                                                                    v6380 = true;
                                                                }
                                                                else
                                                                {
                                                                    v6380 = false;
                                                                }

                                                                const bool v6381 = (v6376 <= 1.0f);
                                                                bool v6382;
                                                                if (v6381)
                                                                {
                                                                    v6382 = true;
                                                                }
                                                                else
                                                                {
                                                                    v6382 = false;
                                                                }

                                                                bool v6383;
                                                                if (v6380)
                                                                {
                                                                    v6383 = v6382;
                                                                }
                                                                else
                                                                {
                                                                    v6383 = false;
                                                                }

                                                                const bool v6384 = (v6383 == true);
                                                                double v6394;
                                                                double v6395;
                                                                if (v6384)
                                                                {
                                                                    const float v6385 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6376))[0];
                                                                    const float v6386 = (v6378 * v6385);
                                                                    const double v6387 = static_cast<double>(v6386);
                                                                    const float v6388 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6376))[0];
                                                                    const float v6389 = (v6378 * v6388);
                                                                    const double v6390 = static_cast<double>(v6389);
                                                                    v6394 = v6387;
                                                                    v6395 = v6390;
                                                                }
                                                                else
                                                                {
                                                                    const double v6391 = static_cast<double>(v6378);
                                                                    const float v6392 = (v6378 * 0.0f);
                                                                    const double v6393 = static_cast<double>(v6392);
                                                                    v6394 = v6391;
                                                                    v6395 = v6393;
                                                                }

                                                                const size_t v6396 = (static_cast<size_t>(v6292) + static_cast<size_t>(1));
                                                                const double v6397 = (v6373 + v6395);
                                                                const size_t v6398 = (static_cast<size_t>(v6292) + static_cast<size_t>(1));
                                                                const double v6399 = (v6370 + v6394);
                                                                state.m_transform.m_synthesis.m_real[v6398][v5402] = v6399;
                                                                state.m_transform.m_synthesis.m_imag[v6396][v5402] = v6397;
                                                            }

                                                            const bool v6400 = (v5673 == 0.0);
                                                            const bool v6401 = (v6400 == true);
                                                            if (v6401)
                                                            {
                                                            }
                                                            else
                                                            {
                                                                const bool v6402 = (v5436 == static_cast<std::int64_t>(1LL));
                                                                if (v6402)
                                                                {
                                                                    const bool v6403 = (v5437 == static_cast<std::int64_t>(1LL));
                                                                    if (v6403)
                                                                    {
                                                                        struct loop_v6404_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v6404_Type loop_v6404;
                                                                        for (std::size_t v6405 = 0; v6405 < 2047; ++v6405)
                                                                        {
                                                                            const size_t v6439 = (static_cast<size_t>(v6405) + static_cast<size_t>(1));
                                                                            const double v6441 = state.m_synthesisMagnitude[v6439][v5402];
                                                                            const size_t v6476 = (static_cast<size_t>(v6405) + static_cast<size_t>(1));
                                                                            const double v6478 = state.m_oscillatorPhase[v5656][v6476][v5402];
                                                                            const size_t v6481 = (static_cast<size_t>(v6405) + static_cast<size_t>(1));
                                                                            const double v6483 = state.m_transform.m_synthesis.m_real[v6481][v5402];
                                                                            const size_t v6484 = (static_cast<size_t>(v6405) + static_cast<size_t>(1));
                                                                            const double v6486 = state.m_transform.m_synthesis.m_imag[v6484][v5402];
                                                                            const double v6487 = std::floor(v6478);
                                                                            const double v6488 = (v6478 - v6487);
                                                                            const float v6489 = static_cast<float>(v6488);
                                                                            const double v6490 = (v5673 * v6441);
                                                                            const float v6491 = static_cast<float>(v6490);
                                                                            const bool v6492 = (0.0f <= v6489);
                                                                            bool v6493;
                                                                            if (v6492)
                                                                            {
                                                                                v6493 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6493 = false;
                                                                            }

                                                                            const bool v6494 = (v6489 <= 1.0f);
                                                                            bool v6495;
                                                                            if (v6494)
                                                                            {
                                                                                v6495 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6495 = false;
                                                                            }

                                                                            bool v6496;
                                                                            if (v6493)
                                                                            {
                                                                                v6496 = v6495;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6496 = false;
                                                                            }

                                                                            const bool v6497 = (v6496 == true);
                                                                            double v6507;
                                                                            double v6508;
                                                                            if (v6497)
                                                                            {
                                                                                const float v6498 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6489))[0];
                                                                                const float v6499 = (v6491 * v6498);
                                                                                const double v6500 = static_cast<double>(v6499);
                                                                                const float v6501 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6489))[0];
                                                                                const float v6502 = (v6491 * v6501);
                                                                                const double v6503 = static_cast<double>(v6502);
                                                                                v6507 = v6500;
                                                                                v6508 = v6503;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6504 = static_cast<double>(v6491);
                                                                                const float v6505 = (v6491 * 0.0f);
                                                                                const double v6506 = static_cast<double>(v6505);
                                                                                v6507 = v6504;
                                                                                v6508 = v6506;
                                                                            }

                                                                            const size_t v6509 = (static_cast<size_t>(v6405) + static_cast<size_t>(1));
                                                                            const double v6510 = (v6486 + v6508);
                                                                            const size_t v6511 = (static_cast<size_t>(v6405) + static_cast<size_t>(1));
                                                                            const double v6512 = (v6483 + v6507);
                                                                            state.m_transform.m_synthesis.m_real[v6511][v5402] = v6512;
                                                                            state.m_transform.m_synthesis.m_imag[v6509][v5402] = v6510;
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                        const double v6513 = static_cast<double>(v5436);
                                                                        const double v6514 = static_cast<double>(v5437);
                                                                        const double v6515 = (v6513 / v6514);
                                                                        const size_t v6523 = state.m_graph.m_size[v5402];
                                                                        struct loop_v6524_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v6524_Type loop_v6524;
                                                                        for (std::size_t v6525 = 0; v6525 < v6523; ++v6525)
                                                                        {
                                                                            const size_t v6534 = state.m_graph.m_bins[v5402][v6525];
                                                                            const bool v6535 = (0 < v6534);
                                                                            size_t v6539;
                                                                            if (v6535)
                                                                            {
                                                                                const size_t v6537 = state.m_graph.m_bins[v5402][v6525];
                                                                                const size_t v6538 = (static_cast<size_t>(v6537) - static_cast<size_t>(1));
                                                                                v6539 = v6538;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6539 = 0;
                                                                            }

                                                                            const size_t v6541 = state.m_graph.m_roots[v5402][v6525];
                                                                            const bool v6542 = (0 < v6541);
                                                                            size_t v6546;
                                                                            if (v6542)
                                                                            {
                                                                                const size_t v6544 = state.m_graph.m_roots[v5402][v6525];
                                                                                const size_t v6545 = (static_cast<size_t>(v6544) - static_cast<size_t>(1));
                                                                                v6546 = v6545;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6546 = 0;
                                                                            }

                                                                            const double v6548 = state.m_graph.m_deltas[v5402][v6525];
                                                                            const bool v6550 = state.m_graph.m_small[v5402][v6525];
                                                                            const bool v6551 = (v6550 == true);
                                                                            if (v6551)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v6585 = (static_cast<size_t>(v6546) + static_cast<size_t>(1));
                                                                                const double v6587 = state.m_omega[v6585][v5402];
                                                                                const double v6588 = (v6587 * v6515);
                                                                                const double v6589 = (v6588 * 0x10000000000000p-40);
                                                                                const double v6590 = (-0x10000000000000p-40);
                                                                                const bool v6591 = (v6589 < v6590);
                                                                                double v6594;
                                                                                if (v6591)
                                                                                {
                                                                                    const double v6592 = (-0x10000000000000p-40);
                                                                                    v6594 = v6592;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6593 = (v6588 * 0x10000000000000p-40);
                                                                                    v6594 = v6593;
                                                                                }

                                                                                const bool v6595 = (0x10000000000000p-40 < v6594);
                                                                                double v6602;
                                                                                if (v6595)
                                                                                {
                                                                                    v6602 = 0x10000000000000p-40;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6596 = (v6588 * 0x10000000000000p-40);
                                                                                    const double v6597 = (-0x10000000000000p-40);
                                                                                    const bool v6598 = (v6596 < v6597);
                                                                                    double v6601;
                                                                                    if (v6598)
                                                                                    {
                                                                                        const double v6599 = (-0x10000000000000p-40);
                                                                                        v6601 = v6599;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6600 = (v6588 * 0x10000000000000p-40);
                                                                                        v6601 = v6600;
                                                                                    }

                                                                                    v6602 = v6601;
                                                                                }

                                                                                const bool v6603 = (v6602 < 0.0);
                                                                                double v6605;
                                                                                if (v6603)
                                                                                {
                                                                                    const double v6604 = (-v6602);
                                                                                    v6605 = v6604;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6605 = v6602;
                                                                                }

                                                                                const double v6606 = std::floor(v6605);
                                                                                const double v6607 = (v6605 - v6606);
                                                                                const bool v6608 = (0x10000000000000p-53 <= v6607);
                                                                                double v6610;
                                                                                if (v6608)
                                                                                {
                                                                                    const double v6609 = (v6606 + 1.0);
                                                                                    v6610 = v6609;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6610 = v6606;
                                                                                }

                                                                                const bool v6611 = (v6602 < 0.0);
                                                                                double v6613;
                                                                                if (v6611)
                                                                                {
                                                                                    const double v6612 = (-v6610);
                                                                                    v6613 = v6612;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6613 = v6610;
                                                                                }

                                                                                const std::int64_t v6614 = CodegenInteger::SaturatingFromFloat(v6613);
                                                                                const bool v6615 = (static_cast<std::int64_t>(1LL) <= v6614);
                                                                                std::int64_t v6616;
                                                                                if (v6615)
                                                                                {
                                                                                    v6616 = v6614;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6616 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                const bool v6617 = (v6616 <= static_cast<std::int64_t>(4095LL));
                                                                                std::int64_t v6620;
                                                                                if (v6617)
                                                                                {
                                                                                    const bool v6618 = (static_cast<std::int64_t>(1LL) <= v6614);
                                                                                    std::int64_t v6619;
                                                                                    if (v6618)
                                                                                    {
                                                                                        v6619 = v6614;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6619 = static_cast<std::int64_t>(1LL);
                                                                                    }

                                                                                    v6620 = v6619;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6620 = static_cast<std::int64_t>(4095LL);
                                                                                }

                                                                                const size_t v6655 = (static_cast<size_t>(v6546) + static_cast<size_t>(1));
                                                                                const double v6657 = state.m_oscillatorPhase[v5656][v6655][v5402];
                                                                                const double v6658 = (v6657 * v6515);
                                                                                const bool v6659 = (v6546 == v6539);
                                                                                const bool v6660 = (v6659 == true);
                                                                                std::int64_t v6667;
                                                                                if (v6660)
                                                                                {
                                                                                    v6667 = v6620;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const size_t v6661 = (static_cast<size_t>(v6546) + static_cast<size_t>(1));
                                                                                    const std::int64_t v6662 = static_cast<std::int64_t>(v6661);
                                                                                    const size_t v6663 = (static_cast<size_t>(v6539) + static_cast<size_t>(1));
                                                                                    const std::int64_t v6664 = static_cast<std::int64_t>(v6663);
                                                                                    const std::int64_t v6665 = (static_cast<std::int64_t>(v6620) - static_cast<std::int64_t>(v6662));
                                                                                    const std::int64_t v6666 = (static_cast<std::int64_t>(v6665) + static_cast<std::int64_t>(v6664));
                                                                                    v6667 = v6666;
                                                                                }

                                                                                const bool v6668 = (v6546 == v6539);
                                                                                const bool v6669 = (v6668 == true);
                                                                                double v6671;
                                                                                if (v6669)
                                                                                {
                                                                                    v6671 = v6658;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6670 = (v6658 + v6548);
                                                                                    v6671 = v6670;
                                                                                }

                                                                                const bool v6672 = (static_cast<std::int64_t>(0LL) < v6667);
                                                                                bool v6673;
                                                                                if (v6672)
                                                                                {
                                                                                    v6673 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6673 = false;
                                                                                }

                                                                                bool v6692;
                                                                                size_t v6693;
                                                                                if (v6673)
                                                                                {
                                                                                    const bool v6674 = (v6667 < static_cast<std::int64_t>(2048LL));
                                                                                    bool v6675;
                                                                                    if (v6674)
                                                                                    {
                                                                                        v6675 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6675 = false;
                                                                                    }

                                                                                    bool v6690;
                                                                                    size_t v6691;
                                                                                    if (v6675)
                                                                                    {
                                                                                        const size_t v6676 = static_cast<size_t>(v6667);
                                                                                        const size_t v6677 = (static_cast<size_t>(v6676) - static_cast<size_t>(1));
                                                                                        const size_t v6678 = (static_cast<size_t>(v6677) + static_cast<size_t>(1));
                                                                                        const double v6679 = static_cast<double>(v6678);
                                                                                        const double v6680 = (v6679 / 0x10000000000000p-40);
                                                                                        const double v6681 = (v6588 - v6680);
                                                                                        const double v6682 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                        const bool v6683 = (v6682 < v6681);
                                                                                        bool v6688;
                                                                                        size_t v6689;
                                                                                        if (v6683)
                                                                                        {
                                                                                            v6688 = false;
                                                                                            v6689 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            const double v6684 = (-v6681);
                                                                                            const bool v6685 = (v6682 < v6684);
                                                                                            bool v6686;
                                                                                            size_t v6687;
                                                                                            if (v6685)
                                                                                            {
                                                                                                v6686 = false;
                                                                                                v6687 = size_t{};
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                v6686 = true;
                                                                                                v6687 = v6677;
                                                                                            }

                                                                                            v6688 = v6686;
                                                                                            v6689 = v6687;
                                                                                        }

                                                                                        v6690 = v6688;
                                                                                        v6691 = v6689;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6690 = false;
                                                                                        v6691 = size_t{};
                                                                                    }

                                                                                    v6692 = v6690;
                                                                                    v6693 = v6691;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6692 = false;
                                                                                    v6693 = size_t{};
                                                                                }

                                                                                if (v6692)
                                                                                {
                                                                                    const size_t v6727 = (static_cast<size_t>(v6539) + static_cast<size_t>(1));
                                                                                    const double v6729 = state.m_synthesisMagnitude[v6727][v5402];
                                                                                    const size_t v6732 = (static_cast<size_t>(v6693) + static_cast<size_t>(1));
                                                                                    const double v6734 = state.m_transform.m_synthesis.m_real[v6732][v5402];
                                                                                    const size_t v6735 = (static_cast<size_t>(v6693) + static_cast<size_t>(1));
                                                                                    const double v6737 = state.m_transform.m_synthesis.m_imag[v6735][v5402];
                                                                                    const double v6738 = std::floor(v6671);
                                                                                    const double v6739 = (v6671 - v6738);
                                                                                    const float v6740 = static_cast<float>(v6739);
                                                                                    const double v6741 = (v5673 * v6729);
                                                                                    const float v6742 = static_cast<float>(v6741);
                                                                                    const bool v6743 = (0.0f <= v6740);
                                                                                    bool v6744;
                                                                                    if (v6743)
                                                                                    {
                                                                                        v6744 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6744 = false;
                                                                                    }

                                                                                    const bool v6745 = (v6740 <= 1.0f);
                                                                                    bool v6746;
                                                                                    if (v6745)
                                                                                    {
                                                                                        v6746 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6746 = false;
                                                                                    }

                                                                                    bool v6747;
                                                                                    if (v6744)
                                                                                    {
                                                                                        v6747 = v6746;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6747 = false;
                                                                                    }

                                                                                    const bool v6748 = (v6747 == true);
                                                                                    double v6758;
                                                                                    double v6759;
                                                                                    if (v6748)
                                                                                    {
                                                                                        const float v6749 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6740))[0];
                                                                                        const float v6750 = (v6742 * v6749);
                                                                                        const double v6751 = static_cast<double>(v6750);
                                                                                        const float v6752 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6740))[0];
                                                                                        const float v6753 = (v6742 * v6752);
                                                                                        const double v6754 = static_cast<double>(v6753);
                                                                                        v6758 = v6751;
                                                                                        v6759 = v6754;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6755 = static_cast<double>(v6742);
                                                                                        const float v6756 = (v6742 * 0.0f);
                                                                                        const double v6757 = static_cast<double>(v6756);
                                                                                        v6758 = v6755;
                                                                                        v6759 = v6757;
                                                                                    }

                                                                                    const size_t v6760 = (static_cast<size_t>(v6693) + static_cast<size_t>(1));
                                                                                    const double v6761 = (v6737 + v6759);
                                                                                    const size_t v6762 = (static_cast<size_t>(v6693) + static_cast<size_t>(1));
                                                                                    const double v6763 = (v6734 + v6758);
                                                                                    state.m_transform.m_synthesis.m_real[v6762][v5402] = v6763;
                                                                                    state.m_transform.m_synthesis.m_imag[v6760][v5402] = v6761;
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
                                                                    const double v6764 = static_cast<double>(v5436);
                                                                    const double v6765 = static_cast<double>(v5437);
                                                                    const double v6766 = (v6764 / v6765);
                                                                    const size_t v6774 = state.m_graph.m_size[v5402];
                                                                    struct loop_v6775_Type
                                                                    {
                                                                    };

                                                                    [[maybe_unused]] loop_v6775_Type loop_v6775;
                                                                    for (std::size_t v6776 = 0; v6776 < v6774; ++v6776)
                                                                    {
                                                                        const size_t v6785 = state.m_graph.m_bins[v5402][v6776];
                                                                        const bool v6786 = (0 < v6785);
                                                                        size_t v6790;
                                                                        if (v6786)
                                                                        {
                                                                            const size_t v6788 = state.m_graph.m_bins[v5402][v6776];
                                                                            const size_t v6789 = (static_cast<size_t>(v6788) - static_cast<size_t>(1));
                                                                            v6790 = v6789;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6790 = 0;
                                                                        }

                                                                        const size_t v6792 = state.m_graph.m_roots[v5402][v6776];
                                                                        const bool v6793 = (0 < v6792);
                                                                        size_t v6797;
                                                                        if (v6793)
                                                                        {
                                                                            const size_t v6795 = state.m_graph.m_roots[v5402][v6776];
                                                                            const size_t v6796 = (static_cast<size_t>(v6795) - static_cast<size_t>(1));
                                                                            v6797 = v6796;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6797 = 0;
                                                                        }

                                                                        const double v6799 = state.m_graph.m_deltas[v5402][v6776];
                                                                        const bool v6801 = state.m_graph.m_small[v5402][v6776];
                                                                        const bool v6802 = (v6801 == true);
                                                                        if (v6802)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v6836 = (static_cast<size_t>(v6797) + static_cast<size_t>(1));
                                                                            const double v6838 = state.m_omega[v6836][v5402];
                                                                            const double v6839 = (v6838 * v6766);
                                                                            const double v6840 = (v6839 * 0x10000000000000p-40);
                                                                            const double v6841 = (-0x10000000000000p-40);
                                                                            const bool v6842 = (v6840 < v6841);
                                                                            double v6845;
                                                                            if (v6842)
                                                                            {
                                                                                const double v6843 = (-0x10000000000000p-40);
                                                                                v6845 = v6843;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6844 = (v6839 * 0x10000000000000p-40);
                                                                                v6845 = v6844;
                                                                            }

                                                                            const bool v6846 = (0x10000000000000p-40 < v6845);
                                                                            double v6853;
                                                                            if (v6846)
                                                                            {
                                                                                v6853 = 0x10000000000000p-40;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6847 = (v6839 * 0x10000000000000p-40);
                                                                                const double v6848 = (-0x10000000000000p-40);
                                                                                const bool v6849 = (v6847 < v6848);
                                                                                double v6852;
                                                                                if (v6849)
                                                                                {
                                                                                    const double v6850 = (-0x10000000000000p-40);
                                                                                    v6852 = v6850;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6851 = (v6839 * 0x10000000000000p-40);
                                                                                    v6852 = v6851;
                                                                                }

                                                                                v6853 = v6852;
                                                                            }

                                                                            const bool v6854 = (v6853 < 0.0);
                                                                            double v6856;
                                                                            if (v6854)
                                                                            {
                                                                                const double v6855 = (-v6853);
                                                                                v6856 = v6855;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6856 = v6853;
                                                                            }

                                                                            const double v6857 = std::floor(v6856);
                                                                            const double v6858 = (v6856 - v6857);
                                                                            const bool v6859 = (0x10000000000000p-53 <= v6858);
                                                                            double v6861;
                                                                            if (v6859)
                                                                            {
                                                                                const double v6860 = (v6857 + 1.0);
                                                                                v6861 = v6860;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6861 = v6857;
                                                                            }

                                                                            const bool v6862 = (v6853 < 0.0);
                                                                            double v6864;
                                                                            if (v6862)
                                                                            {
                                                                                const double v6863 = (-v6861);
                                                                                v6864 = v6863;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6864 = v6861;
                                                                            }

                                                                            const std::int64_t v6865 = CodegenInteger::SaturatingFromFloat(v6864);
                                                                            const bool v6866 = (static_cast<std::int64_t>(1LL) <= v6865);
                                                                            std::int64_t v6867;
                                                                            if (v6866)
                                                                            {
                                                                                v6867 = v6865;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6867 = static_cast<std::int64_t>(1LL);
                                                                            }

                                                                            const bool v6868 = (v6867 <= static_cast<std::int64_t>(4095LL));
                                                                            std::int64_t v6871;
                                                                            if (v6868)
                                                                            {
                                                                                const bool v6869 = (static_cast<std::int64_t>(1LL) <= v6865);
                                                                                std::int64_t v6870;
                                                                                if (v6869)
                                                                                {
                                                                                    v6870 = v6865;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6870 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                v6871 = v6870;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6871 = static_cast<std::int64_t>(4095LL);
                                                                            }

                                                                            const size_t v6906 = (static_cast<size_t>(v6797) + static_cast<size_t>(1));
                                                                            const double v6908 = state.m_oscillatorPhase[v5656][v6906][v5402];
                                                                            const double v6909 = (v6908 * v6766);
                                                                            const bool v6910 = (v6797 == v6790);
                                                                            const bool v6911 = (v6910 == true);
                                                                            std::int64_t v6918;
                                                                            if (v6911)
                                                                            {
                                                                                v6918 = v6871;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v6912 = (static_cast<size_t>(v6797) + static_cast<size_t>(1));
                                                                                const std::int64_t v6913 = static_cast<std::int64_t>(v6912);
                                                                                const size_t v6914 = (static_cast<size_t>(v6790) + static_cast<size_t>(1));
                                                                                const std::int64_t v6915 = static_cast<std::int64_t>(v6914);
                                                                                const std::int64_t v6916 = (static_cast<std::int64_t>(v6871) - static_cast<std::int64_t>(v6913));
                                                                                const std::int64_t v6917 = (static_cast<std::int64_t>(v6916) + static_cast<std::int64_t>(v6915));
                                                                                v6918 = v6917;
                                                                            }

                                                                            const bool v6919 = (v6797 == v6790);
                                                                            const bool v6920 = (v6919 == true);
                                                                            double v6922;
                                                                            if (v6920)
                                                                            {
                                                                                v6922 = v6909;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6921 = (v6909 + v6799);
                                                                                v6922 = v6921;
                                                                            }

                                                                            const bool v6923 = (static_cast<std::int64_t>(0LL) < v6918);
                                                                            bool v6924;
                                                                            if (v6923)
                                                                            {
                                                                                v6924 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6924 = false;
                                                                            }

                                                                            bool v6943;
                                                                            size_t v6944;
                                                                            if (v6924)
                                                                            {
                                                                                const bool v6925 = (v6918 < static_cast<std::int64_t>(2048LL));
                                                                                bool v6926;
                                                                                if (v6925)
                                                                                {
                                                                                    v6926 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6926 = false;
                                                                                }

                                                                                bool v6941;
                                                                                size_t v6942;
                                                                                if (v6926)
                                                                                {
                                                                                    const size_t v6927 = static_cast<size_t>(v6918);
                                                                                    const size_t v6928 = (static_cast<size_t>(v6927) - static_cast<size_t>(1));
                                                                                    const size_t v6929 = (static_cast<size_t>(v6928) + static_cast<size_t>(1));
                                                                                    const double v6930 = static_cast<double>(v6929);
                                                                                    const double v6931 = (v6930 / 0x10000000000000p-40);
                                                                                    const double v6932 = (v6839 - v6931);
                                                                                    const double v6933 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                    const bool v6934 = (v6933 < v6932);
                                                                                    bool v6939;
                                                                                    size_t v6940;
                                                                                    if (v6934)
                                                                                    {
                                                                                        v6939 = false;
                                                                                        v6940 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6935 = (-v6932);
                                                                                        const bool v6936 = (v6933 < v6935);
                                                                                        bool v6937;
                                                                                        size_t v6938;
                                                                                        if (v6936)
                                                                                        {
                                                                                            v6937 = false;
                                                                                            v6938 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            v6937 = true;
                                                                                            v6938 = v6928;
                                                                                        }

                                                                                        v6939 = v6937;
                                                                                        v6940 = v6938;
                                                                                    }

                                                                                    v6941 = v6939;
                                                                                    v6942 = v6940;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6941 = false;
                                                                                    v6942 = size_t{};
                                                                                }

                                                                                v6943 = v6941;
                                                                                v6944 = v6942;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6943 = false;
                                                                                v6944 = size_t{};
                                                                            }

                                                                            if (v6943)
                                                                            {
                                                                                const size_t v6978 = (static_cast<size_t>(v6790) + static_cast<size_t>(1));
                                                                                const double v6980 = state.m_synthesisMagnitude[v6978][v5402];
                                                                                const size_t v6983 = (static_cast<size_t>(v6944) + static_cast<size_t>(1));
                                                                                const double v6985 = state.m_transform.m_synthesis.m_real[v6983][v5402];
                                                                                const size_t v6986 = (static_cast<size_t>(v6944) + static_cast<size_t>(1));
                                                                                const double v6988 = state.m_transform.m_synthesis.m_imag[v6986][v5402];
                                                                                const double v6989 = std::floor(v6922);
                                                                                const double v6990 = (v6922 - v6989);
                                                                                const float v6991 = static_cast<float>(v6990);
                                                                                const double v6992 = (v5673 * v6980);
                                                                                const float v6993 = static_cast<float>(v6992);
                                                                                const bool v6994 = (0.0f <= v6991);
                                                                                bool v6995;
                                                                                if (v6994)
                                                                                {
                                                                                    v6995 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6995 = false;
                                                                                }

                                                                                const bool v6996 = (v6991 <= 1.0f);
                                                                                bool v6997;
                                                                                if (v6996)
                                                                                {
                                                                                    v6997 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6997 = false;
                                                                                }

                                                                                bool v6998;
                                                                                if (v6995)
                                                                                {
                                                                                    v6998 = v6997;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6998 = false;
                                                                                }

                                                                                const bool v6999 = (v6998 == true);
                                                                                double v7009;
                                                                                double v7010;
                                                                                if (v6999)
                                                                                {
                                                                                    const float v7000 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6991))[0];
                                                                                    const float v7001 = (v6993 * v7000);
                                                                                    const double v7002 = static_cast<double>(v7001);
                                                                                    const float v7003 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6991))[0];
                                                                                    const float v7004 = (v6993 * v7003);
                                                                                    const double v7005 = static_cast<double>(v7004);
                                                                                    v7009 = v7002;
                                                                                    v7010 = v7005;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v7006 = static_cast<double>(v6993);
                                                                                    const float v7007 = (v6993 * 0.0f);
                                                                                    const double v7008 = static_cast<double>(v7007);
                                                                                    v7009 = v7006;
                                                                                    v7010 = v7008;
                                                                                }

                                                                                const size_t v7011 = (static_cast<size_t>(v6944) + static_cast<size_t>(1));
                                                                                const double v7012 = (v6988 + v7010);
                                                                                const size_t v7013 = (static_cast<size_t>(v6944) + static_cast<size_t>(1));
                                                                                const double v7014 = (v6985 + v7009);
                                                                                state.m_transform.m_synthesis.m_real[v7013][v5402] = v7014;
                                                                                state.m_transform.m_synthesis.m_imag[v7011][v5402] = v7012;
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                        }

                                                                    }

                                                                }

                                                            }

                                                        }

                                                    }

                                                }

                                                state.m_transform.IFFT();
                                                const size_t v7015 = input.m_frame.m_frameSize;
                                                struct loop_v7016_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v7016_Type loop_v7016;
                                                for (std::size_t v7017 = 0; v7017 < v7015; ++v7017)
                                                {
                                                    const float v7051 = state.m_windowCosine[v7017];
                                                    const float v7052 = (1.0f - v7051);
                                                    const float v7053 = (0x800000p-24f * v7052);
                                                    const double v7054 = static_cast<double>(v7053);
                                                    const size_t v7055 = input.m_frame.m_count;
                                                    struct loop_v7056_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v7056_Type loop_v7056;
                                                    for (std::size_t v7057 = 0; v7057 < v7055; ++v7057)
                                                    {
                                                        const double v7060 = state.m_transform.m_output.m_table[v7017][v7057];
                                                        const double v7061 = (v7060 * v7054);
                                                        state.m_transform.m_output.m_table[v7017][v7057] = v7061;
                                                    }

                                                }

                                            }
                                            else
                                            {
                                                if (input.m_frame.m_stage == 10u)
                                                {
                                                    const size_t v7062 = input.m_frame.m_count;
                                                    struct loop_v7063_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v7063_Type loop_v7063;
                                                    for (std::size_t v7064 = 0; v7064 < v7062; ++v7064)
                                                    {
                                                        const size_t v7065 = 0;
                                                        state.m_graph.m_size[v7064] = v7065;
                                                        [[maybe_unused]] double loop_v7066;
                                                        loop_v7066 = 0.0;
                                                        for (std::size_t v7067 = 0; v7067 < 2047; ++v7067)
                                                        {
                                                            const size_t v7101 = (static_cast<size_t>(v7067) + static_cast<size_t>(1));
                                                            const double v7103 = state.m_analysisMagnitude[v7101][v7064];
                                                            const size_t v7137 = (static_cast<size_t>(v7067) + static_cast<size_t>(1));
                                                            const double v7139 = state.m_previousMagnitude[v7137][v7064];
                                                            const bool v7140 = (loop_v7066 <= v7103);
                                                            double v7141;
                                                            if (v7140)
                                                            {
                                                                v7141 = v7103;
                                                            }
                                                            else
                                                            {
                                                                v7141 = loop_v7066;
                                                            }

                                                            const bool v7142 = (v7141 <= v7139);
                                                            double v7145;
                                                            if (v7142)
                                                            {
                                                                v7145 = v7139;
                                                            }
                                                            else
                                                            {
                                                                const bool v7143 = (loop_v7066 <= v7103);
                                                                double v7144;
                                                                if (v7143)
                                                                {
                                                                    v7144 = v7103;
                                                                }
                                                                else
                                                                {
                                                                    v7144 = loop_v7066;
                                                                }

                                                                v7145 = v7144;
                                                            }

                                                            loop_v7066 = v7145;
                                                        }

                                                        const bool v7146 = (input.m_schmitt == true);
                                                        double v7147;
                                                        if (v7146)
                                                        {
                                                            v7147 = 0x10763f01e8e5aep-64;
                                                        }
                                                        else
                                                        {
                                                            v7147 = input.m_fixedFloor;
                                                        }

                                                        const double v7148 = (loop_v7066 * v7147);
                                                        const double v7149 = (loop_v7066 * 0x10624dd2f1a9fcp-62);
                                                        struct loop_v7150_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v7150_Type loop_v7150;
                                                        for (std::size_t v7151 = 0; v7151 < 2047; ++v7151)
                                                        {
                                                            const size_t v7185 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                            const double v7187 = state.m_analysisMagnitude[v7185][v7064];
                                                            const size_t v7196 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                            const unsigned v7197 = state.m_graph.m_gates[v7064][v7196];
                                                            const size_t v7198 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                            const bool v7199 = (input.m_schmitt == true);
                                                            unsigned v7209;
                                                            if (v7199)
                                                            {
                                                                const bool v7200 = (v7187 <= 0.0);
                                                                unsigned v7206;
                                                                if (v7200)
                                                                {
                                                                    v7206 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v7201 = (v7187 < v7148);
                                                                    unsigned v7205;
                                                                    if (v7201)
                                                                    {
                                                                        v7205 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v7204;
                                                                        if (v7197 == 0u)
                                                                        {
                                                                            const bool v7202 = (v7149 < v7187);
                                                                            unsigned v7203;
                                                                            if (v7202)
                                                                            {
                                                                                v7203 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7203 = 0u;
                                                                            }

                                                                            v7204 = v7203;
                                                                        }
                                                                        else
                                                                        {
                                                                            if (v7197 == 1u)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            v7204 = 2u;
                                                                        }

                                                                        v7205 = v7204;
                                                                    }

                                                                    v7206 = v7205;
                                                                }

                                                                v7209 = v7206;
                                                            }
                                                            else
                                                            {
                                                                const bool v7207 = (v7187 < v7148);
                                                                unsigned v7208;
                                                                if (v7207)
                                                                {
                                                                    v7208 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v7208 = 2u;
                                                                }

                                                                v7209 = v7208;
                                                            }

                                                            state.m_graph.m_gates[v7064][v7198] = v7209;
                                                            const bool v7210 = (input.m_schmitt == true);
                                                            unsigned v7220;
                                                            if (v7210)
                                                            {
                                                                const bool v7211 = (v7187 <= 0.0);
                                                                unsigned v7217;
                                                                if (v7211)
                                                                {
                                                                    v7217 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v7212 = (v7187 < v7148);
                                                                    unsigned v7216;
                                                                    if (v7212)
                                                                    {
                                                                        v7216 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v7215;
                                                                        if (v7197 == 0u)
                                                                        {
                                                                            const bool v7213 = (v7149 < v7187);
                                                                            unsigned v7214;
                                                                            if (v7213)
                                                                            {
                                                                                v7214 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7214 = 0u;
                                                                            }

                                                                            v7215 = v7214;
                                                                        }
                                                                        else
                                                                        {
                                                                            if (v7197 == 1u)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            v7215 = 2u;
                                                                        }

                                                                        v7216 = v7215;
                                                                    }

                                                                    v7217 = v7216;
                                                                }

                                                                v7220 = v7217;
                                                            }
                                                            else
                                                            {
                                                                const bool v7218 = (v7187 < v7148);
                                                                unsigned v7219;
                                                                if (v7218)
                                                                {
                                                                    v7219 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v7219 = 2u;
                                                                }

                                                                v7220 = v7219;
                                                            }

                                                            if (v7220 == 0u)
                                                            {
                                                                const std::uint64_t v7221 = (state.m_rng[v7064] + static_cast<std::uint64_t>(11400714819323198485ULL));
                                                                const std::uint64_t v7222 = (v7221 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                                                                const std::uint64_t v7223 = (v7221 ^ v7222);
                                                                const std::uint64_t v7224 = (v7223 * static_cast<std::uint64_t>(13787848793156543929ULL));
                                                                const std::uint64_t v7225 = (v7224 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                                                                const std::uint64_t v7226 = (v7224 ^ v7225);
                                                                const std::uint64_t v7227 = (v7226 * static_cast<std::uint64_t>(10723151780598845931ULL));
                                                                const std::uint64_t v7228 = (v7227 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                                                                const std::uint64_t v7229 = (v7227 ^ v7228);
                                                                const std::uint64_t v7230 = (v7229 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                                                                const double v7231 = static_cast<double>(v7230);
                                                                const float v7232 = static_cast<float>(v7231);
                                                                const float v7233 = (1.0f / 0x800000p1f);
                                                                const float v7234 = (v7232 * v7233);
                                                                const float v7235 = (v7234 - 0x800000p-24f);
                                                                const double v7236 = static_cast<double>(v7235);
                                                                state.m_rng[v7064] = v7221;
                                                                const size_t v7244 = state.m_graph.m_size[v7064];
                                                                const bool v7245 = (v7244 < 2047);
                                                                if (v7245)
                                                                {
                                                                    const size_t v7246 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                                    const size_t v7247 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                                    const size_t v7248 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                                    const bool v7249 = true;
                                                                    const size_t v7250 = (static_cast<size_t>(v7244) + static_cast<size_t>(1));
                                                                    state.m_graph.m_size[v7064] = v7250;
                                                                    state.m_graph.m_lookup[v7064][v7246] = v7244;
                                                                    state.m_graph.m_bins[v7064][v7244] = v7247;
                                                                    state.m_graph.m_roots[v7064][v7244] = v7248;
                                                                    state.m_graph.m_deltas[v7064][v7244] = v7236;
                                                                    state.m_graph.m_small[v7064][v7244] = v7249;
                                                                }
                                                                else
                                                                {
                                                                }

                                                            }
                                                            else
                                                            {
                                                                if (v7220 == 1u)
                                                                {
                                                                    const size_t v7284 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                                    const double v7286 = state.m_previousMagnitude[v7284][v7064];
                                                                    const size_t v7287 = (static_cast<size_t>(v7151) + static_cast<size_t>(2047));
                                                                    const size_t v7288 = state.m_queue.m_size;
                                                                    const bool v7289 = (v7288 < 4096);
                                                                    if (v7289)
                                                                    {
                                                                        state.m_queue.Push(v7286, v7287);
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v7323 = (static_cast<size_t>(v7151) + static_cast<size_t>(1));
                                                                    const double v7325 = state.m_previousMagnitude[v7323][v7064];
                                                                    const size_t v7326 = (static_cast<size_t>(v7151) + static_cast<size_t>(2047));
                                                                    const size_t v7327 = state.m_queue.m_size;
                                                                    const bool v7328 = (v7327 < 4096);
                                                                    if (v7328)
                                                                    {
                                                                        state.m_queue.Push(v7325, v7326);
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                            }

                                                        }

                                                        struct loop_v7329_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v7329_Type loop_v7329;
                                                        for (std::size_t v7330 = 0; v7330 < 4094; ++v7330)
                                                        {
                                                            [[maybe_unused]] const auto v7331 = state.m_queue.TryPop();
                                                            bool v7336;
                                                            size_t v7337;
                                                            bool v7338;
                                                            if (v7331.m_present)
                                                            {
                                                                const bool v7332 = (2047 <= v7331.m_value.m_payload);
                                                                size_t v7334;
                                                                bool v7335;
                                                                if (v7332)
                                                                {
                                                                    const size_t v7333 = (static_cast<size_t>(v7331.m_value.m_payload) - static_cast<size_t>(2047));
                                                                    v7334 = v7333;
                                                                    v7335 = true;
                                                                }
                                                                else
                                                                {
                                                                    v7334 = v7331.m_value.m_payload;
                                                                    v7335 = false;
                                                                }

                                                                v7336 = true;
                                                                v7337 = v7334;
                                                                v7338 = v7335;
                                                            }
                                                            else
                                                            {
                                                                v7336 = false;
                                                                v7337 = size_t{};
                                                                v7338 = bool{};
                                                            }

                                                            bool v7816;
                                                            if (v7336)
                                                            {
                                                                const bool v7340 = (v7338 == true);
                                                                if (v7340)
                                                                {
                                                                    const size_t v7349 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                    const size_t v7350 = state.m_graph.m_lookup[v7064][v7349];
                                                                    const size_t v7351 = state.m_graph.m_size[v7064];
                                                                    const bool v7352 = (v7350 < v7351);
                                                                    bool v7353;
                                                                    if (v7352)
                                                                    {
                                                                        v7353 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7353 = false;
                                                                    }

                                                                    bool v7359;
                                                                    if (v7353)
                                                                    {
                                                                        const size_t v7355 = state.m_graph.m_bins[v7064][v7350];
                                                                        const size_t v7356 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                        const bool v7357 = (v7355 == v7356);
                                                                        bool v7358;
                                                                        if (v7357)
                                                                        {
                                                                            v7358 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7358 = false;
                                                                        }

                                                                        v7359 = v7358;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7359 = false;
                                                                    }

                                                                    const bool v7360 = (v7359 == true);
                                                                    if (v7360)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v7394 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                        const double v7396 = state.m_omega[v7394][v7064];
                                                                        const size_t v7404 = state.m_graph.m_size[v7064];
                                                                        const bool v7405 = (v7404 < 2047);
                                                                        if (v7405)
                                                                        {
                                                                            const size_t v7406 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const size_t v7407 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const size_t v7408 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const double v7409 = (v7396 * 0x10000000000000p-42);
                                                                            const bool v7410 = false;
                                                                            const size_t v7411 = (static_cast<size_t>(v7404) + static_cast<size_t>(1));
                                                                            state.m_graph.m_size[v7064] = v7411;
                                                                            state.m_graph.m_lookup[v7064][v7406] = v7404;
                                                                            state.m_graph.m_bins[v7064][v7404] = v7407;
                                                                            state.m_graph.m_roots[v7064][v7404] = v7408;
                                                                            state.m_graph.m_deltas[v7064][v7404] = v7409;
                                                                            state.m_graph.m_small[v7064][v7404] = v7410;
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        const size_t v7445 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                        const double v7447 = state.m_analysisMagnitude[v7445][v7064];
                                                                        const size_t v7448 = state.m_queue.m_size;
                                                                        const bool v7449 = (v7448 < 4096);
                                                                        if (v7449)
                                                                        {
                                                                            state.m_queue.Push(v7447, v7337);
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v7450 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                    const bool v7451 = (v7450 < 2047);
                                                                    bool v7452;
                                                                    size_t v7453;
                                                                    if (v7451)
                                                                    {
                                                                        v7452 = true;
                                                                        v7453 = v7450;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7452 = false;
                                                                        v7453 = size_t{};
                                                                    }

                                                                    if (v7452)
                                                                    {
                                                                        const size_t v7462 = (static_cast<size_t>(v7453) + static_cast<size_t>(1));
                                                                        const size_t v7463 = state.m_graph.m_lookup[v7064][v7462];
                                                                        const size_t v7464 = state.m_graph.m_size[v7064];
                                                                        const bool v7465 = (v7463 < v7464);
                                                                        bool v7466;
                                                                        if (v7465)
                                                                        {
                                                                            v7466 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7466 = false;
                                                                        }

                                                                        bool v7472;
                                                                        if (v7466)
                                                                        {
                                                                            const size_t v7468 = state.m_graph.m_bins[v7064][v7463];
                                                                            const size_t v7469 = (static_cast<size_t>(v7453) + static_cast<size_t>(1));
                                                                            const bool v7470 = (v7468 == v7469);
                                                                            bool v7471;
                                                                            if (v7470)
                                                                            {
                                                                                v7471 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7471 = false;
                                                                            }

                                                                            v7472 = v7471;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7472 = false;
                                                                        }

                                                                        const bool v7473 = (v7472 == true);
                                                                        if (v7473)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v7483 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const size_t v7484 = state.m_graph.m_lookup[v7064][v7483];
                                                                            const size_t v7485 = state.m_graph.m_roots[v7064][v7484];
                                                                            const bool v7486 = (0 < v7485);
                                                                            size_t v7493;
                                                                            if (v7486)
                                                                            {
                                                                                const size_t v7489 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                                const size_t v7490 = state.m_graph.m_lookup[v7064][v7489];
                                                                                const size_t v7491 = state.m_graph.m_roots[v7064][v7490];
                                                                                const size_t v7492 = (static_cast<size_t>(v7491) - static_cast<size_t>(1));
                                                                                v7493 = v7492;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7493 = 0;
                                                                            }

                                                                            const size_t v7496 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const size_t v7497 = state.m_graph.m_lookup[v7064][v7496];
                                                                            const double v7498 = state.m_graph.m_deltas[v7064][v7497];
                                                                            const size_t v7537 = (static_cast<size_t>(v7453) + static_cast<size_t>(1));
                                                                            const double v7539 = state.m_analysisPhase[v7537][v7064];
                                                                            const size_t v7573 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const double v7575 = state.m_analysisPhase[v7573][v7064];
                                                                            const double v7576 = (v7539 - v7575);
                                                                            const bool v7577 = (v7493 == v7337);
                                                                            const bool v7578 = (v7577 == true);
                                                                            double v7580;
                                                                            if (v7578)
                                                                            {
                                                                                v7580 = v7576;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v7579 = (v7576 + v7498);
                                                                                v7580 = v7579;
                                                                            }

                                                                            const size_t v7588 = state.m_graph.m_size[v7064];
                                                                            const bool v7589 = (v7588 < 2047);
                                                                            if (v7589)
                                                                            {
                                                                                const size_t v7590 = (static_cast<size_t>(v7453) + static_cast<size_t>(1));
                                                                                const size_t v7591 = (static_cast<size_t>(v7453) + static_cast<size_t>(1));
                                                                                const size_t v7592 = (static_cast<size_t>(v7493) + static_cast<size_t>(1));
                                                                                const bool v7593 = false;
                                                                                const size_t v7594 = (static_cast<size_t>(v7588) + static_cast<size_t>(1));
                                                                                state.m_graph.m_size[v7064] = v7594;
                                                                                state.m_graph.m_lookup[v7064][v7590] = v7588;
                                                                                state.m_graph.m_bins[v7064][v7588] = v7591;
                                                                                state.m_graph.m_roots[v7064][v7588] = v7592;
                                                                                state.m_graph.m_deltas[v7064][v7588] = v7580;
                                                                                state.m_graph.m_small[v7064][v7588] = v7593;
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            const size_t v7628 = (static_cast<size_t>(v7453) + static_cast<size_t>(1));
                                                                            const double v7630 = state.m_analysisMagnitude[v7628][v7064];
                                                                            const size_t v7631 = state.m_queue.m_size;
                                                                            const bool v7632 = (v7631 < 4096);
                                                                            if (v7632)
                                                                            {
                                                                                state.m_queue.Push(v7630, v7453);
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const bool v7633 = (0 < v7337);
                                                                    bool v7635;
                                                                    size_t v7636;
                                                                    if (v7633)
                                                                    {
                                                                        const size_t v7634 = (static_cast<size_t>(v7337) - static_cast<size_t>(1));
                                                                        v7635 = true;
                                                                        v7636 = v7634;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7635 = false;
                                                                        v7636 = size_t{};
                                                                    }

                                                                    if (v7635)
                                                                    {
                                                                        const size_t v7645 = (static_cast<size_t>(v7636) + static_cast<size_t>(1));
                                                                        const size_t v7646 = state.m_graph.m_lookup[v7064][v7645];
                                                                        const size_t v7647 = state.m_graph.m_size[v7064];
                                                                        const bool v7648 = (v7646 < v7647);
                                                                        bool v7649;
                                                                        if (v7648)
                                                                        {
                                                                            v7649 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7649 = false;
                                                                        }

                                                                        bool v7655;
                                                                        if (v7649)
                                                                        {
                                                                            const size_t v7651 = state.m_graph.m_bins[v7064][v7646];
                                                                            const size_t v7652 = (static_cast<size_t>(v7636) + static_cast<size_t>(1));
                                                                            const bool v7653 = (v7651 == v7652);
                                                                            bool v7654;
                                                                            if (v7653)
                                                                            {
                                                                                v7654 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7654 = false;
                                                                            }

                                                                            v7655 = v7654;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7655 = false;
                                                                        }

                                                                        const bool v7656 = (v7655 == true);
                                                                        if (v7656)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v7666 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const size_t v7667 = state.m_graph.m_lookup[v7064][v7666];
                                                                            const size_t v7668 = state.m_graph.m_roots[v7064][v7667];
                                                                            const bool v7669 = (0 < v7668);
                                                                            size_t v7676;
                                                                            if (v7669)
                                                                            {
                                                                                const size_t v7672 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                                const size_t v7673 = state.m_graph.m_lookup[v7064][v7672];
                                                                                const size_t v7674 = state.m_graph.m_roots[v7064][v7673];
                                                                                const size_t v7675 = (static_cast<size_t>(v7674) - static_cast<size_t>(1));
                                                                                v7676 = v7675;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7676 = 0;
                                                                            }

                                                                            const size_t v7679 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const size_t v7680 = state.m_graph.m_lookup[v7064][v7679];
                                                                            const double v7681 = state.m_graph.m_deltas[v7064][v7680];
                                                                            const size_t v7720 = (static_cast<size_t>(v7636) + static_cast<size_t>(1));
                                                                            const double v7722 = state.m_analysisPhase[v7720][v7064];
                                                                            const size_t v7756 = (static_cast<size_t>(v7337) + static_cast<size_t>(1));
                                                                            const double v7758 = state.m_analysisPhase[v7756][v7064];
                                                                            const double v7759 = (v7722 - v7758);
                                                                            const bool v7760 = (v7676 == v7337);
                                                                            const bool v7761 = (v7760 == true);
                                                                            double v7763;
                                                                            if (v7761)
                                                                            {
                                                                                v7763 = v7759;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v7762 = (v7759 + v7681);
                                                                                v7763 = v7762;
                                                                            }

                                                                            const size_t v7771 = state.m_graph.m_size[v7064];
                                                                            const bool v7772 = (v7771 < 2047);
                                                                            if (v7772)
                                                                            {
                                                                                const size_t v7773 = (static_cast<size_t>(v7636) + static_cast<size_t>(1));
                                                                                const size_t v7774 = (static_cast<size_t>(v7636) + static_cast<size_t>(1));
                                                                                const size_t v7775 = (static_cast<size_t>(v7676) + static_cast<size_t>(1));
                                                                                const bool v7776 = false;
                                                                                const size_t v7777 = (static_cast<size_t>(v7771) + static_cast<size_t>(1));
                                                                                state.m_graph.m_size[v7064] = v7777;
                                                                                state.m_graph.m_lookup[v7064][v7773] = v7771;
                                                                                state.m_graph.m_bins[v7064][v7771] = v7774;
                                                                                state.m_graph.m_roots[v7064][v7771] = v7775;
                                                                                state.m_graph.m_deltas[v7064][v7771] = v7763;
                                                                                state.m_graph.m_small[v7064][v7771] = v7776;
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            const size_t v7811 = (static_cast<size_t>(v7636) + static_cast<size_t>(1));
                                                                            const double v7813 = state.m_analysisMagnitude[v7811][v7064];
                                                                            const size_t v7814 = state.m_queue.m_size;
                                                                            const bool v7815 = (v7814 < 4096);
                                                                            if (v7815)
                                                                            {
                                                                                state.m_queue.Push(v7813, v7636);
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                                v7816 = false;
                                                            }
                                                            else
                                                            {
                                                                v7816 = true;
                                                            }

                                                            if (v7816)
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
                                                        const size_t v7817 = input.m_frame.m_count;
                                                        struct loop_v7818_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v7818_Type loop_v7818;
                                                        for (std::size_t v7819 = 0; v7819 < v7817; ++v7819)
                                                        {
                                                            const double v7853 = state.m_drive[v7819];
                                                            const size_t v7861 = state.m_graph.m_size[v7819];
                                                            struct loop_v7862_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v7862_Type loop_v7862;
                                                            for (std::size_t v7863 = 0; v7863 < v7861; ++v7863)
                                                            {
                                                                const size_t v7872 = state.m_graph.m_bins[v7819][v7863];
                                                                const bool v7873 = (0 < v7872);
                                                                size_t v7877;
                                                                if (v7873)
                                                                {
                                                                    const size_t v7875 = state.m_graph.m_bins[v7819][v7863];
                                                                    const size_t v7876 = (static_cast<size_t>(v7875) - static_cast<size_t>(1));
                                                                    v7877 = v7876;
                                                                }
                                                                else
                                                                {
                                                                    v7877 = 0;
                                                                }

                                                                const size_t v7879 = state.m_graph.m_roots[v7819][v7863];
                                                                const bool v7880 = (0 < v7879);
                                                                size_t v7884;
                                                                if (v7880)
                                                                {
                                                                    const size_t v7882 = state.m_graph.m_roots[v7819][v7863];
                                                                    const size_t v7883 = (static_cast<size_t>(v7882) - static_cast<size_t>(1));
                                                                    v7884 = v7883;
                                                                }
                                                                else
                                                                {
                                                                    v7884 = 0;
                                                                }

                                                                const double v7886 = state.m_graph.m_deltas[v7819][v7863];
                                                                const bool v7889 = (v7884 == v7877);
                                                                const bool v7890 = (v7889 == true);
                                                                if (v7890)
                                                                {
                                                                    const size_t v7925 = (static_cast<size_t>(v7877) + static_cast<size_t>(1));
                                                                    const double v7927 = state.m_oscillatorPhase[input.m_oscillator][v7925][v7819];
                                                                    const size_t v7961 = (static_cast<size_t>(v7877) + static_cast<size_t>(1));
                                                                    const double v7963 = state.m_analysisPhase[v7961][v7819];
                                                                    const size_t v7972 = (static_cast<size_t>(v7877) + static_cast<size_t>(1));
                                                                    const unsigned v7973 = state.m_graph.m_gates[v7819][v7972];
                                                                    bool v7975;
                                                                    if (v7973 == 0u)
                                                                    {
                                                                        v7975 = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        bool v7974;
                                                                        if (v7973 == 1u)
                                                                        {
                                                                            v7974 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7974 = false;
                                                                        }

                                                                        v7975 = v7974;
                                                                    }

                                                                    const size_t v7976 = (static_cast<size_t>(v7877) + static_cast<size_t>(1));
                                                                    const bool v7977 = (v7975 == true);
                                                                    double v7980;
                                                                    if (v7977)
                                                                    {
                                                                        v7980 = v7963;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v7978 = (v7886 * v7853);
                                                                        const double v7979 = (v7927 + v7978);
                                                                        v7980 = v7979;
                                                                    }

                                                                    const size_t v7981 = input.m_oscillator;
                                                                    state.m_oscillatorPhase[v7981][v7976][v7819] = v7980;
                                                                }
                                                                else
                                                                {
                                                                    const size_t v8016 = (static_cast<size_t>(v7884) + static_cast<size_t>(1));
                                                                    const double v8018 = state.m_oscillatorPhase[input.m_oscillator][v8016][v7819];
                                                                    const size_t v8052 = (static_cast<size_t>(v7884) + static_cast<size_t>(1));
                                                                    const double v8054 = state.m_omega[v8052][v7819];
                                                                    const size_t v8055 = (static_cast<size_t>(v7877) + static_cast<size_t>(1));
                                                                    state.m_omega[v8055][v7819] = v8054;
                                                                    const size_t v8056 = (static_cast<size_t>(v7877) + static_cast<size_t>(1));
                                                                    const double v8057 = (v8018 + v7886);
                                                                    const size_t v8058 = input.m_oscillator;
                                                                    state.m_oscillatorPhase[v8058][v8056][v7819] = v8057;
                                                                }

                                                            }

                                                        }

                                                    }
                                                    else
                                                    {
                                                        const size_t v8059 = input.m_frame.m_count;
                                                        struct loop_v8060_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v8060_Type loop_v8060;
                                                        for (std::size_t v8061 = 0; v8061 < v8059; ++v8061)
                                                        {
                                                            const double v8095 = state.m_drive[v8061];
                                                            struct loop_v8096_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v8096_Type loop_v8096;
                                                            for (std::size_t v8097 = 0; v8097 < 2047; ++v8097)
                                                            {
                                                                const size_t v8131 = (static_cast<size_t>(v8097) + static_cast<size_t>(1));
                                                                const double v8133 = state.m_synthesisMagnitude[v8131][v8061];
                                                                const size_t v8168 = (static_cast<size_t>(v8097) + static_cast<size_t>(1));
                                                                const double v8170 = state.m_oscillatorPhase[input.m_oscillator][v8168][v8061];
                                                                const size_t v8173 = (static_cast<size_t>(v8097) + static_cast<size_t>(1));
                                                                const double v8175 = state.m_transform.m_synthesis.m_real[v8173][v8061];
                                                                const size_t v8176 = (static_cast<size_t>(v8097) + static_cast<size_t>(1));
                                                                const double v8178 = state.m_transform.m_synthesis.m_imag[v8176][v8061];
                                                                const double v8179 = std::floor(v8170);
                                                                const double v8180 = (v8170 - v8179);
                                                                const float v8181 = static_cast<float>(v8180);
                                                                const double v8182 = (v8095 * v8133);
                                                                const float v8183 = static_cast<float>(v8182);
                                                                const bool v8184 = (0.0f <= v8181);
                                                                bool v8185;
                                                                if (v8184)
                                                                {
                                                                    v8185 = true;
                                                                }
                                                                else
                                                                {
                                                                    v8185 = false;
                                                                }

                                                                const bool v8186 = (v8181 <= 1.0f);
                                                                bool v8187;
                                                                if (v8186)
                                                                {
                                                                    v8187 = true;
                                                                }
                                                                else
                                                                {
                                                                    v8187 = false;
                                                                }

                                                                bool v8188;
                                                                if (v8185)
                                                                {
                                                                    v8188 = v8187;
                                                                }
                                                                else
                                                                {
                                                                    v8188 = false;
                                                                }

                                                                const bool v8189 = (v8188 == true);
                                                                double v8199;
                                                                double v8200;
                                                                if (v8189)
                                                                {
                                                                    const float v8190 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v8181))[0];
                                                                    const float v8191 = (v8183 * v8190);
                                                                    const double v8192 = static_cast<double>(v8191);
                                                                    const float v8193 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v8181))[0];
                                                                    const float v8194 = (v8183 * v8193);
                                                                    const double v8195 = static_cast<double>(v8194);
                                                                    v8199 = v8192;
                                                                    v8200 = v8195;
                                                                }
                                                                else
                                                                {
                                                                    const double v8196 = static_cast<double>(v8183);
                                                                    const float v8197 = (v8183 * 0.0f);
                                                                    const double v8198 = static_cast<double>(v8197);
                                                                    v8199 = v8196;
                                                                    v8200 = v8198;
                                                                }

                                                                const size_t v8201 = (static_cast<size_t>(v8097) + static_cast<size_t>(1));
                                                                const double v8202 = (v8178 + v8200);
                                                                const size_t v8203 = (static_cast<size_t>(v8097) + static_cast<size_t>(1));
                                                                const double v8204 = (v8175 + v8199);
                                                                state.m_transform.m_synthesis.m_real[v8203][v8061] = v8204;
                                                                state.m_transform.m_synthesis.m_imag[v8201][v8061] = v8202;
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
