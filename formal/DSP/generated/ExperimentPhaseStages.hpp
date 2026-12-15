#pragma once

// Generated from DSP.Resynthesis.FrameRuntime.run32. Do not edit.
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

struct ExperimentPhaseStages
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

        std::array<float, 4> m_slewUp;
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
                const float v3 = input.m_slewUp[v2];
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
                    const float v13 = state.m_previousTransform.m_analysis.m_real[v11][v6];
                    const size_t v14 = (static_cast<size_t>(v8) + static_cast<size_t>(1));
                    const float v16 = state.m_previousTransform.m_analysis.m_imag[v14][v6];
                    const float v17 = (v13 * v13);
                    const float v18 = (v16 * v16);
                    const float v19 = (v17 + v18);
                    const float v20 = std::sqrt(v19);
                    const float v21 = static_cast<float>(static_cast<double>(Math::ATan2(v16, v13)) / 0x1921FB54442D18p-50);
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
                const float v60 = state.m_slew[v26];
                const bool v61 = (0x800000p-24f <= v60);
                if (v61)
                {
                    struct loop_v62_Type
                    {
                    };

                    [[maybe_unused]] loop_v62_Type loop_v62;
                    for (std::size_t v63 = 0; v63 < 2047; ++v63)
                    {
                        const size_t v66 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const float v68 = state.m_transform.m_analysis.m_real[v66][v26];
                        const size_t v69 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const float v71 = state.m_transform.m_analysis.m_imag[v69][v26];
                        const float v72 = (v68 * v68);
                        const float v73 = (v71 * v71);
                        const float v74 = (v72 + v73);
                        const float v75 = std::sqrt(v74);
                        const float v76 = static_cast<float>(static_cast<double>(Math::ATan2(v71, v68)) / 0x1921FB54442D18p-50);
                        const size_t v110 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const float v112 = state.m_previousPhase[v110][v26];
                        const size_t v113 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const size_t v114 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const size_t v115 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const size_t v116 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const float v117 = static_cast<float>(v116);
                        const float v118 = (v117 / 0x800000p-11f);
                        const double v119 = static_cast<double>(v118);
                        const double v120 = static_cast<double>(v76);
                        const double v121 = static_cast<double>(v112);
                        const double v122 = (v120 - v121);
                        const double v123 = (v119 * 0x10000000000000p-42);
                        const double v124 = (v122 - v123);
                        const double v125 = std::floor(v124);
                        const double v126 = (v124 - v125);
                        const bool v127 = (0x10000000000000p-53 < v126);
                        double v129;
                        if (v127)
                        {
                            const double v128 = (v126 - 1.0);
                            v129 = v128;
                        }
                        else
                        {
                            v129 = v126;
                        }

                        const double v130 = (v129 / 0x10000000000000p-42);
                        const double v131 = (v130 + v119);
                        state.m_analysisMagnitude[v113][v26] = v75;
                        state.m_analysisPhase[v114][v26] = v76;
                        state.m_omega[v115][v26] = v131;
                        const size_t v165 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const float v167 = state.m_synthesisMagnitude[v165][v26];
                        const size_t v168 = (static_cast<size_t>(v63) + static_cast<size_t>(1));
                        const bool v169 = (v167 < v75);
                        float v173;
                        if (v169)
                        {
                            const float v170 = (v75 - v167);
                            const float v171 = (v170 * 1.0f);
                            const float v172 = (v167 + v171);
                            v173 = v172;
                        }
                        else
                        {
                            v173 = v75;
                        }

                        state.m_synthesisMagnitude[v168][v26] = v173;
                    }

                }
                else
                {
                    const bool v174 = (v60 < 0xff7ceep-25f);
                    float v175;
                    if (v174)
                    {
                        v175 = v60;
                    }
                    else
                    {
                        v175 = 0xff7ceep-25f;
                    }

                    const float v176 = (v175 * 0xc90fdbp-21f);
                    const bool v177 = (v176 <= 0xcccccdp-28f);
                    float v219;
                    if (v177)
                    {
                        const float v178 = (-1.0f);
                        const float v179 = (v178 / 0xc00000p-19f);
                        const float v180 = (v179 * v176);
                        const float v181 = (1.0f / 0xc00000p-21f);
                        const float v182 = (v180 + v181);
                        const float v183 = (v182 * v176);
                        const float v184 = (v183 - 0x800000p-24f);
                        const float v185 = (v184 * v176);
                        const float v186 = (v185 + 1.0f);
                        const float v187 = (v176 * v186);
                        v219 = v187;
                    }
                    else
                    {
                        const float v188 = (v176 * 0x800000p-26f);
                        const float v189 = (-1.0f);
                        const float v190 = (v189 / 0xb40000p-14f);
                        const float v191 = (v190 * v188);
                        const float v192 = (1.0f / 0xf00000p-17f);
                        const float v193 = (v191 + v192);
                        const float v194 = (v193 * v188);
                        const float v195 = (1.0f / 0xc00000p-19f);
                        const float v196 = (v194 - v195);
                        const float v197 = (v196 * v188);
                        const float v198 = (1.0f / 0xc00000p-21f);
                        const float v199 = (v197 + v198);
                        const float v200 = (v199 * v188);
                        const float v201 = (v200 - 0x800000p-24f);
                        const float v202 = (v201 * v188);
                        const float v203 = (v202 + 1.0f);
                        const float v204 = (v188 * v203);
                        const float v205 = (0x800000p-22f - v204);
                        const float v206 = (v204 * v205);
                        const float v207 = (0x800000p-22f - v204);
                        const float v208 = (v204 * v207);
                        const float v209 = (0x800000p-22f - v208);
                        const float v210 = (v206 * v209);
                        const float v211 = (0x800000p-22f - v204);
                        const float v212 = (v204 * v211);
                        const float v213 = (0x800000p-22f - v204);
                        const float v214 = (v204 * v213);
                        const float v215 = (0x800000p-22f - v214);
                        const float v216 = (v212 * v215);
                        const float v217 = (0x800000p-22f - v216);
                        const float v218 = (v210 * v217);
                        v219 = v218;
                    }

                    struct loop_v220_Type
                    {
                    };

                    [[maybe_unused]] loop_v220_Type loop_v220;
                    for (std::size_t v221 = 0; v221 < 2047; ++v221)
                    {
                        const size_t v224 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const float v226 = state.m_transform.m_analysis.m_real[v224][v26];
                        const size_t v227 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const float v229 = state.m_transform.m_analysis.m_imag[v227][v26];
                        const float v230 = (v226 * v226);
                        const float v231 = (v229 * v229);
                        const float v232 = (v230 + v231);
                        const float v233 = std::sqrt(v232);
                        const float v234 = static_cast<float>(static_cast<double>(Math::ATan2(v229, v226)) / 0x1921FB54442D18p-50);
                        const size_t v268 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const float v270 = state.m_previousPhase[v268][v26];
                        const size_t v271 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const size_t v272 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const size_t v273 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const size_t v274 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const float v275 = static_cast<float>(v274);
                        const float v276 = (v275 / 0x800000p-11f);
                        const double v277 = static_cast<double>(v276);
                        const double v278 = static_cast<double>(v234);
                        const double v279 = static_cast<double>(v270);
                        const double v280 = (v278 - v279);
                        const double v281 = (v277 * 0x10000000000000p-42);
                        const double v282 = (v280 - v281);
                        const double v283 = std::floor(v282);
                        const double v284 = (v282 - v283);
                        const bool v285 = (0x10000000000000p-53 < v284);
                        double v287;
                        if (v285)
                        {
                            const double v286 = (v284 - 1.0);
                            v287 = v286;
                        }
                        else
                        {
                            v287 = v284;
                        }

                        const double v288 = (v287 / 0x10000000000000p-42);
                        const double v289 = (v288 + v277);
                        state.m_analysisMagnitude[v271][v26] = v233;
                        state.m_analysisPhase[v272][v26] = v234;
                        state.m_omega[v273][v26] = v289;
                        const size_t v323 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const float v325 = state.m_synthesisMagnitude[v323][v26];
                        const size_t v326 = (static_cast<size_t>(v221) + static_cast<size_t>(1));
                        const bool v327 = (v325 < v233);
                        float v331;
                        if (v327)
                        {
                            const float v328 = (v233 - v325);
                            const float v329 = (v328 * v219);
                            const float v330 = (v325 + v329);
                            v331 = v330;
                        }
                        else
                        {
                            v331 = v233;
                        }

                        state.m_synthesisMagnitude[v326][v26] = v331;
                    }

                }

            }

            const size_t v332 = input.m_frame.m_count;
            struct loop_v333_Type
            {
            };

            [[maybe_unused]] loop_v333_Type loop_v333;
            for (std::size_t v334 = 0; v334 < v332; ++v334)
            {
                const size_t v335 = 0;
                state.m_graph.m_size[v334] = v335;
                [[maybe_unused]] float loop_v336;
                loop_v336 = 0.0f;
                for (std::size_t v337 = 0; v337 < 2047; ++v337)
                {
                    const size_t v371 = (static_cast<size_t>(v337) + static_cast<size_t>(1));
                    const float v373 = state.m_analysisMagnitude[v371][v334];
                    const size_t v407 = (static_cast<size_t>(v337) + static_cast<size_t>(1));
                    const float v409 = state.m_previousMagnitude[v407][v334];
                    const bool v410 = (loop_v336 <= v373);
                    float v411;
                    if (v410)
                    {
                        v411 = v373;
                    }
                    else
                    {
                        v411 = loop_v336;
                    }

                    const bool v412 = (v411 <= v409);
                    float v415;
                    if (v412)
                    {
                        v415 = v409;
                    }
                    else
                    {
                        const bool v413 = (loop_v336 <= v373);
                        float v414;
                        if (v413)
                        {
                            v414 = v373;
                        }
                        else
                        {
                            v414 = loop_v336;
                        }

                        v415 = v414;
                    }

                    loop_v336 = v415;
                }

                const bool v416 = (input.m_schmitt == true);
                double v417;
                if (v416)
                {
                    v417 = 0x10763f01e8e5aep-64;
                }
                else
                {
                    v417 = input.m_fixedFloor;
                }

                const double v418 = static_cast<double>(loop_v336);
                const double v419 = (v418 * v417);
                const float v420 = static_cast<float>(v419);
                const double v421 = static_cast<double>(loop_v336);
                const double v422 = (v421 * 0x10624dd2f1a9fcp-62);
                const float v423 = static_cast<float>(v422);
                struct loop_v424_Type
                {
                };

                [[maybe_unused]] loop_v424_Type loop_v424;
                for (std::size_t v425 = 0; v425 < 2047; ++v425)
                {
                    const size_t v459 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                    const float v461 = state.m_analysisMagnitude[v459][v334];
                    const size_t v470 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                    const unsigned v471 = state.m_graph.m_gates[v334][v470];
                    const size_t v472 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                    const bool v473 = (input.m_schmitt == true);
                    unsigned v483;
                    if (v473)
                    {
                        const bool v474 = (v461 <= 0.0f);
                        unsigned v480;
                        if (v474)
                        {
                            v480 = 0u;
                        }
                        else
                        {
                            const bool v475 = (v461 < v420);
                            unsigned v479;
                            if (v475)
                            {
                                v479 = 0u;
                            }
                            else
                            {
                                unsigned v478;
                                if (v471 == 0u)
                                {
                                    const bool v476 = (v423 < v461);
                                    unsigned v477;
                                    if (v476)
                                    {
                                        v477 = 1u;
                                    }
                                    else
                                    {
                                        v477 = 0u;
                                    }

                                    v478 = v477;
                                }
                                else
                                {
                                    if (v471 == 1u)
                                    {
                                    }
                                    else
                                    {
                                    }

                                    v478 = 2u;
                                }

                                v479 = v478;
                            }

                            v480 = v479;
                        }

                        v483 = v480;
                    }
                    else
                    {
                        const bool v481 = (v461 < v420);
                        unsigned v482;
                        if (v481)
                        {
                            v482 = 0u;
                        }
                        else
                        {
                            v482 = 2u;
                        }

                        v483 = v482;
                    }

                    state.m_graph.m_gates[v334][v472] = v483;
                    const bool v484 = (input.m_schmitt == true);
                    unsigned v494;
                    if (v484)
                    {
                        const bool v485 = (v461 <= 0.0f);
                        unsigned v491;
                        if (v485)
                        {
                            v491 = 0u;
                        }
                        else
                        {
                            const bool v486 = (v461 < v420);
                            unsigned v490;
                            if (v486)
                            {
                                v490 = 0u;
                            }
                            else
                            {
                                unsigned v489;
                                if (v471 == 0u)
                                {
                                    const bool v487 = (v423 < v461);
                                    unsigned v488;
                                    if (v487)
                                    {
                                        v488 = 1u;
                                    }
                                    else
                                    {
                                        v488 = 0u;
                                    }

                                    v489 = v488;
                                }
                                else
                                {
                                    if (v471 == 1u)
                                    {
                                    }
                                    else
                                    {
                                    }

                                    v489 = 2u;
                                }

                                v490 = v489;
                            }

                            v491 = v490;
                        }

                        v494 = v491;
                    }
                    else
                    {
                        const bool v492 = (v461 < v420);
                        unsigned v493;
                        if (v492)
                        {
                            v493 = 0u;
                        }
                        else
                        {
                            v493 = 2u;
                        }

                        v494 = v493;
                    }

                    if (v494 == 0u)
                    {
                        const std::uint64_t v495 = (state.m_rng[v334] + static_cast<std::uint64_t>(11400714819323198485ULL));
                        const std::uint64_t v496 = (v495 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                        const std::uint64_t v497 = (v495 ^ v496);
                        const std::uint64_t v498 = (v497 * static_cast<std::uint64_t>(13787848793156543929ULL));
                        const std::uint64_t v499 = (v498 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                        const std::uint64_t v500 = (v498 ^ v499);
                        const std::uint64_t v501 = (v500 * static_cast<std::uint64_t>(10723151780598845931ULL));
                        const std::uint64_t v502 = (v501 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                        const std::uint64_t v503 = (v501 ^ v502);
                        const std::uint64_t v504 = (v503 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                        const double v505 = static_cast<double>(v504);
                        const float v506 = static_cast<float>(v505);
                        const float v507 = (1.0f / 0x800000p1f);
                        const float v508 = (v506 * v507);
                        const float v509 = (v508 - 0x800000p-24f);
                        state.m_rng[v334] = v495;
                        const size_t v517 = state.m_graph.m_size[v334];
                        const bool v518 = (v517 < 2047);
                        if (v518)
                        {
                            const size_t v519 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                            const size_t v520 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                            const size_t v521 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                            const double v522 = static_cast<double>(v509);
                            const bool v523 = true;
                            const size_t v524 = (static_cast<size_t>(v517) + static_cast<size_t>(1));
                            state.m_graph.m_size[v334] = v524;
                            state.m_graph.m_lookup[v334][v519] = v517;
                            state.m_graph.m_bins[v334][v517] = v520;
                            state.m_graph.m_roots[v334][v517] = v521;
                            state.m_graph.m_deltas[v334][v517] = v522;
                            state.m_graph.m_small[v334][v517] = v523;
                        }
                        else
                        {
                        }

                    }
                    else
                    {
                        if (v494 == 1u)
                        {
                            const size_t v558 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                            const float v560 = state.m_previousMagnitude[v558][v334];
                            const size_t v561 = (static_cast<size_t>(v425) + static_cast<size_t>(2047));
                            const size_t v562 = state.m_queue.m_size;
                            const bool v563 = (v562 < 4096);
                            if (v563)
                            {
                                state.m_queue.Push(v560, v561);
                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            const size_t v597 = (static_cast<size_t>(v425) + static_cast<size_t>(1));
                            const float v599 = state.m_previousMagnitude[v597][v334];
                            const size_t v600 = (static_cast<size_t>(v425) + static_cast<size_t>(2047));
                            const size_t v601 = state.m_queue.m_size;
                            const bool v602 = (v601 < 4096);
                            if (v602)
                            {
                                state.m_queue.Push(v599, v600);
                            }
                            else
                            {
                            }

                        }

                    }

                }

                struct loop_v603_Type
                {
                };

                [[maybe_unused]] loop_v603_Type loop_v603;
                for (std::size_t v604 = 0; v604 < 4094; ++v604)
                {
                    [[maybe_unused]] const auto v605 = state.m_queue.TryPop();
                    bool v610;
                    size_t v611;
                    bool v612;
                    if (v605.m_present)
                    {
                        const bool v606 = (2047 <= v605.m_value.m_payload);
                        size_t v608;
                        bool v609;
                        if (v606)
                        {
                            const size_t v607 = (static_cast<size_t>(v605.m_value.m_payload) - static_cast<size_t>(2047));
                            v608 = v607;
                            v609 = true;
                        }
                        else
                        {
                            v608 = v605.m_value.m_payload;
                            v609 = false;
                        }

                        v610 = true;
                        v611 = v608;
                        v612 = v609;
                    }
                    else
                    {
                        v610 = false;
                        v611 = size_t{};
                        v612 = bool{};
                    }

                    bool v1092;
                    if (v610)
                    {
                        const bool v614 = (v612 == true);
                        if (v614)
                        {
                            const size_t v623 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                            const size_t v624 = state.m_graph.m_lookup[v334][v623];
                            const size_t v625 = state.m_graph.m_size[v334];
                            const bool v626 = (v624 < v625);
                            bool v627;
                            if (v626)
                            {
                                v627 = true;
                            }
                            else
                            {
                                v627 = false;
                            }

                            bool v633;
                            if (v627)
                            {
                                const size_t v629 = state.m_graph.m_bins[v334][v624];
                                const size_t v630 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                const bool v631 = (v629 == v630);
                                bool v632;
                                if (v631)
                                {
                                    v632 = true;
                                }
                                else
                                {
                                    v632 = false;
                                }

                                v633 = v632;
                            }
                            else
                            {
                                v633 = false;
                            }

                            const bool v634 = (v633 == true);
                            if (v634)
                            {
                            }
                            else
                            {
                                const size_t v668 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                const double v670 = state.m_omega[v668][v334];
                                const size_t v678 = state.m_graph.m_size[v334];
                                const bool v679 = (v678 < 2047);
                                if (v679)
                                {
                                    const size_t v680 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const size_t v681 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const size_t v682 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const double v683 = (v670 * 0x10000000000000p-42);
                                    const bool v684 = false;
                                    const size_t v685 = (static_cast<size_t>(v678) + static_cast<size_t>(1));
                                    state.m_graph.m_size[v334] = v685;
                                    state.m_graph.m_lookup[v334][v680] = v678;
                                    state.m_graph.m_bins[v334][v678] = v681;
                                    state.m_graph.m_roots[v334][v678] = v682;
                                    state.m_graph.m_deltas[v334][v678] = v683;
                                    state.m_graph.m_small[v334][v678] = v684;
                                }
                                else
                                {
                                }

                                const size_t v719 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                const float v721 = state.m_analysisMagnitude[v719][v334];
                                const size_t v722 = state.m_queue.m_size;
                                const bool v723 = (v722 < 4096);
                                if (v723)
                                {
                                    state.m_queue.Push(v721, v611);
                                }
                                else
                                {
                                }

                            }

                        }
                        else
                        {
                            const size_t v724 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                            const bool v725 = (v724 < 2047);
                            bool v726;
                            size_t v727;
                            if (v725)
                            {
                                v726 = true;
                                v727 = v724;
                            }
                            else
                            {
                                v726 = false;
                                v727 = size_t{};
                            }

                            if (v726)
                            {
                                const size_t v736 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                                const size_t v737 = state.m_graph.m_lookup[v334][v736];
                                const size_t v738 = state.m_graph.m_size[v334];
                                const bool v739 = (v737 < v738);
                                bool v740;
                                if (v739)
                                {
                                    v740 = true;
                                }
                                else
                                {
                                    v740 = false;
                                }

                                bool v746;
                                if (v740)
                                {
                                    const size_t v742 = state.m_graph.m_bins[v334][v737];
                                    const size_t v743 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                                    const bool v744 = (v742 == v743);
                                    bool v745;
                                    if (v744)
                                    {
                                        v745 = true;
                                    }
                                    else
                                    {
                                        v745 = false;
                                    }

                                    v746 = v745;
                                }
                                else
                                {
                                    v746 = false;
                                }

                                const bool v747 = (v746 == true);
                                if (v747)
                                {
                                }
                                else
                                {
                                    const size_t v757 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const size_t v758 = state.m_graph.m_lookup[v334][v757];
                                    const size_t v759 = state.m_graph.m_roots[v334][v758];
                                    const bool v760 = (0 < v759);
                                    size_t v767;
                                    if (v760)
                                    {
                                        const size_t v763 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                        const size_t v764 = state.m_graph.m_lookup[v334][v763];
                                        const size_t v765 = state.m_graph.m_roots[v334][v764];
                                        const size_t v766 = (static_cast<size_t>(v765) - static_cast<size_t>(1));
                                        v767 = v766;
                                    }
                                    else
                                    {
                                        v767 = 0;
                                    }

                                    const size_t v770 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const size_t v771 = state.m_graph.m_lookup[v334][v770];
                                    const double v772 = state.m_graph.m_deltas[v334][v771];
                                    const size_t v811 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                                    const float v813 = state.m_analysisPhase[v811][v334];
                                    const size_t v847 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const float v849 = state.m_analysisPhase[v847][v334];
                                    const float v850 = (v813 - v849);
                                    const double v851 = static_cast<double>(v850);
                                    const bool v852 = (v767 == v611);
                                    const bool v853 = (v852 == true);
                                    double v855;
                                    if (v853)
                                    {
                                        v855 = v851;
                                    }
                                    else
                                    {
                                        const double v854 = (v851 + v772);
                                        v855 = v854;
                                    }

                                    const size_t v863 = state.m_graph.m_size[v334];
                                    const bool v864 = (v863 < 2047);
                                    if (v864)
                                    {
                                        const size_t v865 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                                        const size_t v866 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                                        const size_t v867 = (static_cast<size_t>(v767) + static_cast<size_t>(1));
                                        const bool v868 = false;
                                        const size_t v869 = (static_cast<size_t>(v863) + static_cast<size_t>(1));
                                        state.m_graph.m_size[v334] = v869;
                                        state.m_graph.m_lookup[v334][v865] = v863;
                                        state.m_graph.m_bins[v334][v863] = v866;
                                        state.m_graph.m_roots[v334][v863] = v867;
                                        state.m_graph.m_deltas[v334][v863] = v855;
                                        state.m_graph.m_small[v334][v863] = v868;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v903 = (static_cast<size_t>(v727) + static_cast<size_t>(1));
                                    const float v905 = state.m_analysisMagnitude[v903][v334];
                                    const size_t v906 = state.m_queue.m_size;
                                    const bool v907 = (v906 < 4096);
                                    if (v907)
                                    {
                                        state.m_queue.Push(v905, v727);
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                            }

                            const bool v908 = (0 < v611);
                            bool v910;
                            size_t v911;
                            if (v908)
                            {
                                const size_t v909 = (static_cast<size_t>(v611) - static_cast<size_t>(1));
                                v910 = true;
                                v911 = v909;
                            }
                            else
                            {
                                v910 = false;
                                v911 = size_t{};
                            }

                            if (v910)
                            {
                                const size_t v920 = (static_cast<size_t>(v911) + static_cast<size_t>(1));
                                const size_t v921 = state.m_graph.m_lookup[v334][v920];
                                const size_t v922 = state.m_graph.m_size[v334];
                                const bool v923 = (v921 < v922);
                                bool v924;
                                if (v923)
                                {
                                    v924 = true;
                                }
                                else
                                {
                                    v924 = false;
                                }

                                bool v930;
                                if (v924)
                                {
                                    const size_t v926 = state.m_graph.m_bins[v334][v921];
                                    const size_t v927 = (static_cast<size_t>(v911) + static_cast<size_t>(1));
                                    const bool v928 = (v926 == v927);
                                    bool v929;
                                    if (v928)
                                    {
                                        v929 = true;
                                    }
                                    else
                                    {
                                        v929 = false;
                                    }

                                    v930 = v929;
                                }
                                else
                                {
                                    v930 = false;
                                }

                                const bool v931 = (v930 == true);
                                if (v931)
                                {
                                }
                                else
                                {
                                    const size_t v941 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const size_t v942 = state.m_graph.m_lookup[v334][v941];
                                    const size_t v943 = state.m_graph.m_roots[v334][v942];
                                    const bool v944 = (0 < v943);
                                    size_t v951;
                                    if (v944)
                                    {
                                        const size_t v947 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                        const size_t v948 = state.m_graph.m_lookup[v334][v947];
                                        const size_t v949 = state.m_graph.m_roots[v334][v948];
                                        const size_t v950 = (static_cast<size_t>(v949) - static_cast<size_t>(1));
                                        v951 = v950;
                                    }
                                    else
                                    {
                                        v951 = 0;
                                    }

                                    const size_t v954 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const size_t v955 = state.m_graph.m_lookup[v334][v954];
                                    const double v956 = state.m_graph.m_deltas[v334][v955];
                                    const size_t v995 = (static_cast<size_t>(v911) + static_cast<size_t>(1));
                                    const float v997 = state.m_analysisPhase[v995][v334];
                                    const size_t v1031 = (static_cast<size_t>(v611) + static_cast<size_t>(1));
                                    const float v1033 = state.m_analysisPhase[v1031][v334];
                                    const float v1034 = (v997 - v1033);
                                    const double v1035 = static_cast<double>(v1034);
                                    const bool v1036 = (v951 == v611);
                                    const bool v1037 = (v1036 == true);
                                    double v1039;
                                    if (v1037)
                                    {
                                        v1039 = v1035;
                                    }
                                    else
                                    {
                                        const double v1038 = (v1035 + v956);
                                        v1039 = v1038;
                                    }

                                    const size_t v1047 = state.m_graph.m_size[v334];
                                    const bool v1048 = (v1047 < 2047);
                                    if (v1048)
                                    {
                                        const size_t v1049 = (static_cast<size_t>(v911) + static_cast<size_t>(1));
                                        const size_t v1050 = (static_cast<size_t>(v911) + static_cast<size_t>(1));
                                        const size_t v1051 = (static_cast<size_t>(v951) + static_cast<size_t>(1));
                                        const bool v1052 = false;
                                        const size_t v1053 = (static_cast<size_t>(v1047) + static_cast<size_t>(1));
                                        state.m_graph.m_size[v334] = v1053;
                                        state.m_graph.m_lookup[v334][v1049] = v1047;
                                        state.m_graph.m_bins[v334][v1047] = v1050;
                                        state.m_graph.m_roots[v334][v1047] = v1051;
                                        state.m_graph.m_deltas[v334][v1047] = v1039;
                                        state.m_graph.m_small[v334][v1047] = v1052;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v1087 = (static_cast<size_t>(v911) + static_cast<size_t>(1));
                                    const float v1089 = state.m_analysisMagnitude[v1087][v334];
                                    const size_t v1090 = state.m_queue.m_size;
                                    const bool v1091 = (v1090 < 4096);
                                    if (v1091)
                                    {
                                        state.m_queue.Push(v1089, v911);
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

                        v1092 = false;
                    }
                    else
                    {
                        v1092 = true;
                    }

                    if (v1092)
                    {
                        break;
                    }
                }

            }

            std::array<float, 4> v1093;
            for (std::size_t v1094 = 0; v1094 < 4; ++v1094)
            {
                v1093[v1094] = 0.0f;
            }

            struct loop_v1095_Type
            {
            };

            [[maybe_unused]] loop_v1095_Type loop_v1095;
            for (std::size_t v1096 = 0; v1096 < 2048; ++v1096)
            {
                state.m_transform.m_synthesis.m_real[v1096] = v1093;
                state.m_transform.m_synthesis.m_imag[v1096] = v1093;
            }

            const size_t v1097 = input.m_frame.m_count;
            struct loop_v1098_Type
            {
            };

            [[maybe_unused]] loop_v1098_Type loop_v1098;
            for (std::size_t v1099 = 0; v1099 < v1097; ++v1099)
            {
                const std::int64_t v1133 = std::get<0>(std::get<0>(state.m_controls[v1099]));
                const std::int64_t v1134 = std::get<1>(std::get<0>(state.m_controls[v1099]));
                const float v1135 = std::get<1>(state.m_controls[v1099]);
                const float v1136 = std::get<2>(state.m_controls[v1099]);
                const float v1137 = std::get<3>(state.m_controls[v1099]);
                struct loop_v1139_Type
                {
                };

                [[maybe_unused]] loop_v1139_Type loop_v1139;
                for (std::size_t v1140 = 0; v1140 < 3; ++v1140)
                {
                    const size_t v1148 = state.m_graph.m_size[v1099];
                    struct loop_v1149_Type
                    {
                    };

                    [[maybe_unused]] loop_v1149_Type loop_v1149;
                    for (std::size_t v1150 = 0; v1150 < v1148; ++v1150)
                    {
                        const size_t v1159 = state.m_graph.m_bins[v1099][v1150];
                        const bool v1160 = (0 < v1159);
                        size_t v1164;
                        if (v1160)
                        {
                            const size_t v1162 = state.m_graph.m_bins[v1099][v1150];
                            const size_t v1163 = (static_cast<size_t>(v1162) - static_cast<size_t>(1));
                            v1164 = v1163;
                        }
                        else
                        {
                            v1164 = 0;
                        }

                        const size_t v1166 = state.m_graph.m_roots[v1099][v1150];
                        const bool v1167 = (0 < v1166);
                        size_t v1171;
                        if (v1167)
                        {
                            const size_t v1169 = state.m_graph.m_roots[v1099][v1150];
                            const size_t v1170 = (static_cast<size_t>(v1169) - static_cast<size_t>(1));
                            v1171 = v1170;
                        }
                        else
                        {
                            v1171 = 0;
                        }

                        const double v1173 = state.m_graph.m_deltas[v1099][v1150];
                        const bool v1176 = (v1171 == v1164);
                        const bool v1177 = (v1176 == true);
                        if (v1177)
                        {
                            const size_t v1212 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            const double v1214 = state.m_oscillatorPhase[v1140][v1212][v1099];
                            const size_t v1248 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            const float v1250 = state.m_analysisPhase[v1248][v1099];
                            const size_t v1259 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            const unsigned v1260 = state.m_graph.m_gates[v1099][v1259];
                            bool v1262;
                            if (v1260 == 0u)
                            {
                                v1262 = false;
                            }
                            else
                            {
                                bool v1261;
                                if (v1260 == 1u)
                                {
                                    v1261 = true;
                                }
                                else
                                {
                                    v1261 = false;
                                }

                                v1262 = v1261;
                            }

                            const size_t v1263 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            const bool v1264 = (v1262 == true);
                            double v1274;
                            if (v1264)
                            {
                                const double v1265 = static_cast<double>(v1250);
                                v1274 = v1265;
                            }
                            else
                            {
                                const bool v1266 = (v1140 == 0);
                                float v1270;
                                if (v1266)
                                {
                                    v1270 = 1.0f;
                                }
                                else
                                {
                                    const bool v1267 = (v1140 == 1);
                                    float v1269;
                                    if (v1267)
                                    {
                                        v1269 = v1137;
                                    }
                                    else
                                    {
                                        const float v1268 = (1.0f / v1137);
                                        v1269 = v1268;
                                    }

                                    v1270 = v1269;
                                }

                                const double v1271 = static_cast<double>(v1270);
                                const double v1272 = (v1173 * v1271);
                                const double v1273 = (v1214 + v1272);
                                v1274 = v1273;
                            }

                            state.m_oscillatorPhase[v1140][v1263][v1099] = v1274;
                        }
                        else
                        {
                            const size_t v1309 = (static_cast<size_t>(v1171) + static_cast<size_t>(1));
                            const double v1311 = state.m_oscillatorPhase[v1140][v1309][v1099];
                            const size_t v1345 = (static_cast<size_t>(v1171) + static_cast<size_t>(1));
                            const double v1347 = state.m_omega[v1345][v1099];
                            const size_t v1348 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            state.m_omega[v1348][v1099] = v1347;
                            const size_t v1349 = (static_cast<size_t>(v1164) + static_cast<size_t>(1));
                            const double v1350 = (v1311 + v1173);
                            state.m_oscillatorPhase[v1140][v1349][v1099] = v1350;
                        }

                    }

                }

                const float v1351 = (v1135 * v1135);
                const float v1352 = (v1351 * v1135);
                const float v1353 = (v1352 * v1135);
                struct loop_v1354_Type
                {
                };

                [[maybe_unused]] loop_v1354_Type loop_v1354;
                for (std::size_t v1355 = 0; v1355 < 3; ++v1355)
                {
                    const bool v1356 = (v1355 == 0);
                    float v1364;
                    if (v1356)
                    {
                        const float v1357 = (0x800000p-22f * v1136);
                        const float v1358 = (v1357 * v1136);
                        const float v1359 = (v1358 / 0xc00000p-22f);
                        const float v1360 = (1.0f - v1359);
                        const float v1361 = std::sqrt(v1360);
                        v1364 = v1361;
                    }
                    else
                    {
                        const float v1362 = std::sqrt(0xc00000p-22f);
                        const float v1363 = (v1136 / v1362);
                        v1364 = v1363;
                    }

                    const float v1365 = (1.0f - v1353);
                    const bool v1366 = (0.0f <= v1365);
                    float v1368;
                    if (v1366)
                    {
                        const float v1367 = (1.0f - v1353);
                        v1368 = v1367;
                    }
                    else
                    {
                        v1368 = 0.0f;
                    }

                    const float v1369 = (v1368 * v1364);
                    const bool v1370 = (0.0f <= v1353);
                    float v1371;
                    if (v1370)
                    {
                        v1371 = v1353;
                    }
                    else
                    {
                        v1371 = 0.0f;
                    }

                    const float v1372 = (v1371 * v1364);
                    const bool v1373 = (v1369 == 0.0f);
                    const bool v1374 = (v1373 == true);
                    if (v1374)
                    {
                        const bool v1375 = (v1372 == 0.0f);
                        const bool v1376 = (v1375 == true);
                        if (v1376)
                        {
                        }
                        else
                        {
                            const bool v1377 = (v1133 == static_cast<std::int64_t>(1LL));
                            if (v1377)
                            {
                                const bool v1378 = (v1134 == static_cast<std::int64_t>(1LL));
                                if (v1378)
                                {
                                    struct loop_v1379_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v1379_Type loop_v1379;
                                    for (std::size_t v1380 = 0; v1380 < 2047; ++v1380)
                                    {
                                        const size_t v1414 = (static_cast<size_t>(v1380) + static_cast<size_t>(1));
                                        const float v1416 = state.m_synthesisMagnitude[v1414][v1099];
                                        const size_t v1451 = (static_cast<size_t>(v1380) + static_cast<size_t>(1));
                                        const double v1453 = state.m_oscillatorPhase[v1355][v1451][v1099];
                                        const size_t v1456 = (static_cast<size_t>(v1380) + static_cast<size_t>(1));
                                        const float v1458 = state.m_transform.m_synthesis.m_real[v1456][v1099];
                                        const size_t v1459 = (static_cast<size_t>(v1380) + static_cast<size_t>(1));
                                        const float v1461 = state.m_transform.m_synthesis.m_imag[v1459][v1099];
                                        const double v1462 = std::floor(v1453);
                                        const double v1463 = (v1453 - v1462);
                                        const float v1464 = static_cast<float>(v1463);
                                        const float v1465 = (v1372 * v1416);
                                        const bool v1466 = (0.0f <= v1464);
                                        bool v1467;
                                        if (v1466)
                                        {
                                            v1467 = true;
                                        }
                                        else
                                        {
                                            v1467 = false;
                                        }

                                        const bool v1468 = (v1464 <= 1.0f);
                                        bool v1469;
                                        if (v1468)
                                        {
                                            v1469 = true;
                                        }
                                        else
                                        {
                                            v1469 = false;
                                        }

                                        bool v1470;
                                        if (v1467)
                                        {
                                            v1470 = v1469;
                                        }
                                        else
                                        {
                                            v1470 = false;
                                        }

                                        const bool v1471 = (v1470 == true);
                                        float v1477;
                                        float v1478;
                                        if (v1471)
                                        {
                                            const float v1472 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1464))[0];
                                            const float v1473 = (v1465 * v1472);
                                            const float v1474 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1464))[0];
                                            const float v1475 = (v1465 * v1474);
                                            v1477 = v1473;
                                            v1478 = v1475;
                                        }
                                        else
                                        {
                                            const float v1476 = (v1465 * 0.0f);
                                            v1477 = v1465;
                                            v1478 = v1476;
                                        }

                                        const size_t v1479 = (static_cast<size_t>(v1380) + static_cast<size_t>(1));
                                        const float v1480 = (v1461 + v1478);
                                        const size_t v1481 = (static_cast<size_t>(v1380) + static_cast<size_t>(1));
                                        const float v1482 = (v1458 + v1477);
                                        state.m_transform.m_synthesis.m_real[v1481][v1099] = v1482;
                                        state.m_transform.m_synthesis.m_imag[v1479][v1099] = v1480;
                                    }

                                }
                                else
                                {
                                    const double v1483 = static_cast<double>(v1133);
                                    const double v1484 = static_cast<double>(v1134);
                                    const double v1485 = (v1483 / v1484);
                                    const size_t v1493 = state.m_graph.m_size[v1099];
                                    struct loop_v1494_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v1494_Type loop_v1494;
                                    for (std::size_t v1495 = 0; v1495 < v1493; ++v1495)
                                    {
                                        const size_t v1504 = state.m_graph.m_bins[v1099][v1495];
                                        const bool v1505 = (0 < v1504);
                                        size_t v1509;
                                        if (v1505)
                                        {
                                            const size_t v1507 = state.m_graph.m_bins[v1099][v1495];
                                            const size_t v1508 = (static_cast<size_t>(v1507) - static_cast<size_t>(1));
                                            v1509 = v1508;
                                        }
                                        else
                                        {
                                            v1509 = 0;
                                        }

                                        const size_t v1511 = state.m_graph.m_roots[v1099][v1495];
                                        const bool v1512 = (0 < v1511);
                                        size_t v1516;
                                        if (v1512)
                                        {
                                            const size_t v1514 = state.m_graph.m_roots[v1099][v1495];
                                            const size_t v1515 = (static_cast<size_t>(v1514) - static_cast<size_t>(1));
                                            v1516 = v1515;
                                        }
                                        else
                                        {
                                            v1516 = 0;
                                        }

                                        const double v1518 = state.m_graph.m_deltas[v1099][v1495];
                                        const bool v1520 = state.m_graph.m_small[v1099][v1495];
                                        const bool v1521 = (v1520 == true);
                                        if (v1521)
                                        {
                                        }
                                        else
                                        {
                                            const size_t v1555 = (static_cast<size_t>(v1516) + static_cast<size_t>(1));
                                            const double v1557 = state.m_omega[v1555][v1099];
                                            const double v1558 = (v1557 * v1485);
                                            const double v1559 = (v1558 * 0x10000000000000p-40);
                                            const double v1560 = (-0x10000000000000p-40);
                                            const bool v1561 = (v1559 < v1560);
                                            double v1564;
                                            if (v1561)
                                            {
                                                const double v1562 = (-0x10000000000000p-40);
                                                v1564 = v1562;
                                            }
                                            else
                                            {
                                                const double v1563 = (v1558 * 0x10000000000000p-40);
                                                v1564 = v1563;
                                            }

                                            const bool v1565 = (0x10000000000000p-40 < v1564);
                                            double v1572;
                                            if (v1565)
                                            {
                                                v1572 = 0x10000000000000p-40;
                                            }
                                            else
                                            {
                                                const double v1566 = (v1558 * 0x10000000000000p-40);
                                                const double v1567 = (-0x10000000000000p-40);
                                                const bool v1568 = (v1566 < v1567);
                                                double v1571;
                                                if (v1568)
                                                {
                                                    const double v1569 = (-0x10000000000000p-40);
                                                    v1571 = v1569;
                                                }
                                                else
                                                {
                                                    const double v1570 = (v1558 * 0x10000000000000p-40);
                                                    v1571 = v1570;
                                                }

                                                v1572 = v1571;
                                            }

                                            const bool v1573 = (v1572 < 0.0);
                                            double v1575;
                                            if (v1573)
                                            {
                                                const double v1574 = (-v1572);
                                                v1575 = v1574;
                                            }
                                            else
                                            {
                                                v1575 = v1572;
                                            }

                                            const double v1576 = std::floor(v1575);
                                            const double v1577 = (v1575 - v1576);
                                            const bool v1578 = (0x10000000000000p-53 <= v1577);
                                            double v1580;
                                            if (v1578)
                                            {
                                                const double v1579 = (v1576 + 1.0);
                                                v1580 = v1579;
                                            }
                                            else
                                            {
                                                v1580 = v1576;
                                            }

                                            const bool v1581 = (v1572 < 0.0);
                                            double v1583;
                                            if (v1581)
                                            {
                                                const double v1582 = (-v1580);
                                                v1583 = v1582;
                                            }
                                            else
                                            {
                                                v1583 = v1580;
                                            }

                                            const std::int64_t v1584 = CodegenInteger::SaturatingFromFloat(v1583);
                                            const bool v1585 = (static_cast<std::int64_t>(1LL) <= v1584);
                                            std::int64_t v1586;
                                            if (v1585)
                                            {
                                                v1586 = v1584;
                                            }
                                            else
                                            {
                                                v1586 = static_cast<std::int64_t>(1LL);
                                            }

                                            const bool v1587 = (v1586 <= static_cast<std::int64_t>(4095LL));
                                            std::int64_t v1590;
                                            if (v1587)
                                            {
                                                const bool v1588 = (static_cast<std::int64_t>(1LL) <= v1584);
                                                std::int64_t v1589;
                                                if (v1588)
                                                {
                                                    v1589 = v1584;
                                                }
                                                else
                                                {
                                                    v1589 = static_cast<std::int64_t>(1LL);
                                                }

                                                v1590 = v1589;
                                            }
                                            else
                                            {
                                                v1590 = static_cast<std::int64_t>(4095LL);
                                            }

                                            const size_t v1625 = (static_cast<size_t>(v1516) + static_cast<size_t>(1));
                                            const double v1627 = state.m_oscillatorPhase[v1355][v1625][v1099];
                                            const double v1628 = (v1627 * v1485);
                                            const bool v1629 = (v1516 == v1509);
                                            const bool v1630 = (v1629 == true);
                                            std::int64_t v1637;
                                            if (v1630)
                                            {
                                                v1637 = v1590;
                                            }
                                            else
                                            {
                                                const size_t v1631 = (static_cast<size_t>(v1516) + static_cast<size_t>(1));
                                                const std::int64_t v1632 = static_cast<std::int64_t>(v1631);
                                                const size_t v1633 = (static_cast<size_t>(v1509) + static_cast<size_t>(1));
                                                const std::int64_t v1634 = static_cast<std::int64_t>(v1633);
                                                const std::int64_t v1635 = (static_cast<std::int64_t>(v1590) - static_cast<std::int64_t>(v1632));
                                                const std::int64_t v1636 = (static_cast<std::int64_t>(v1635) + static_cast<std::int64_t>(v1634));
                                                v1637 = v1636;
                                            }

                                            const bool v1638 = (v1516 == v1509);
                                            const bool v1639 = (v1638 == true);
                                            double v1641;
                                            if (v1639)
                                            {
                                                v1641 = v1628;
                                            }
                                            else
                                            {
                                                const double v1640 = (v1628 + v1518);
                                                v1641 = v1640;
                                            }

                                            const bool v1642 = (static_cast<std::int64_t>(0LL) < v1637);
                                            bool v1643;
                                            if (v1642)
                                            {
                                                v1643 = true;
                                            }
                                            else
                                            {
                                                v1643 = false;
                                            }

                                            bool v1663;
                                            size_t v1664;
                                            if (v1643)
                                            {
                                                const bool v1644 = (v1637 < static_cast<std::int64_t>(2048LL));
                                                bool v1645;
                                                if (v1644)
                                                {
                                                    v1645 = true;
                                                }
                                                else
                                                {
                                                    v1645 = false;
                                                }

                                                bool v1661;
                                                size_t v1662;
                                                if (v1645)
                                                {
                                                    const size_t v1646 = static_cast<size_t>(v1637);
                                                    const size_t v1647 = (static_cast<size_t>(v1646) - static_cast<size_t>(1));
                                                    const size_t v1648 = (static_cast<size_t>(v1647) + static_cast<size_t>(1));
                                                    const float v1649 = static_cast<float>(v1648);
                                                    const float v1650 = (v1649 / 0x800000p-11f);
                                                    const double v1651 = static_cast<double>(v1650);
                                                    const double v1652 = (v1558 - v1651);
                                                    const double v1653 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                    const bool v1654 = (v1653 < v1652);
                                                    bool v1659;
                                                    size_t v1660;
                                                    if (v1654)
                                                    {
                                                        v1659 = false;
                                                        v1660 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        const double v1655 = (-v1652);
                                                        const bool v1656 = (v1653 < v1655);
                                                        bool v1657;
                                                        size_t v1658;
                                                        if (v1656)
                                                        {
                                                            v1657 = false;
                                                            v1658 = size_t{};
                                                        }
                                                        else
                                                        {
                                                            v1657 = true;
                                                            v1658 = v1647;
                                                        }

                                                        v1659 = v1657;
                                                        v1660 = v1658;
                                                    }

                                                    v1661 = v1659;
                                                    v1662 = v1660;
                                                }
                                                else
                                                {
                                                    v1661 = false;
                                                    v1662 = size_t{};
                                                }

                                                v1663 = v1661;
                                                v1664 = v1662;
                                            }
                                            else
                                            {
                                                v1663 = false;
                                                v1664 = size_t{};
                                            }

                                            if (v1663)
                                            {
                                                const size_t v1698 = (static_cast<size_t>(v1509) + static_cast<size_t>(1));
                                                const float v1700 = state.m_synthesisMagnitude[v1698][v1099];
                                                const size_t v1703 = (static_cast<size_t>(v1664) + static_cast<size_t>(1));
                                                const float v1705 = state.m_transform.m_synthesis.m_real[v1703][v1099];
                                                const size_t v1706 = (static_cast<size_t>(v1664) + static_cast<size_t>(1));
                                                const float v1708 = state.m_transform.m_synthesis.m_imag[v1706][v1099];
                                                const double v1709 = std::floor(v1641);
                                                const double v1710 = (v1641 - v1709);
                                                const float v1711 = static_cast<float>(v1710);
                                                const float v1712 = (v1372 * v1700);
                                                const bool v1713 = (0.0f <= v1711);
                                                bool v1714;
                                                if (v1713)
                                                {
                                                    v1714 = true;
                                                }
                                                else
                                                {
                                                    v1714 = false;
                                                }

                                                const bool v1715 = (v1711 <= 1.0f);
                                                bool v1716;
                                                if (v1715)
                                                {
                                                    v1716 = true;
                                                }
                                                else
                                                {
                                                    v1716 = false;
                                                }

                                                bool v1717;
                                                if (v1714)
                                                {
                                                    v1717 = v1716;
                                                }
                                                else
                                                {
                                                    v1717 = false;
                                                }

                                                const bool v1718 = (v1717 == true);
                                                float v1724;
                                                float v1725;
                                                if (v1718)
                                                {
                                                    const float v1719 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1711))[0];
                                                    const float v1720 = (v1712 * v1719);
                                                    const float v1721 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1711))[0];
                                                    const float v1722 = (v1712 * v1721);
                                                    v1724 = v1720;
                                                    v1725 = v1722;
                                                }
                                                else
                                                {
                                                    const float v1723 = (v1712 * 0.0f);
                                                    v1724 = v1712;
                                                    v1725 = v1723;
                                                }

                                                const size_t v1726 = (static_cast<size_t>(v1664) + static_cast<size_t>(1));
                                                const float v1727 = (v1708 + v1725);
                                                const size_t v1728 = (static_cast<size_t>(v1664) + static_cast<size_t>(1));
                                                const float v1729 = (v1705 + v1724);
                                                state.m_transform.m_synthesis.m_real[v1728][v1099] = v1729;
                                                state.m_transform.m_synthesis.m_imag[v1726][v1099] = v1727;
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
                                const double v1730 = static_cast<double>(v1133);
                                const double v1731 = static_cast<double>(v1134);
                                const double v1732 = (v1730 / v1731);
                                const size_t v1740 = state.m_graph.m_size[v1099];
                                struct loop_v1741_Type
                                {
                                };

                                [[maybe_unused]] loop_v1741_Type loop_v1741;
                                for (std::size_t v1742 = 0; v1742 < v1740; ++v1742)
                                {
                                    const size_t v1751 = state.m_graph.m_bins[v1099][v1742];
                                    const bool v1752 = (0 < v1751);
                                    size_t v1756;
                                    if (v1752)
                                    {
                                        const size_t v1754 = state.m_graph.m_bins[v1099][v1742];
                                        const size_t v1755 = (static_cast<size_t>(v1754) - static_cast<size_t>(1));
                                        v1756 = v1755;
                                    }
                                    else
                                    {
                                        v1756 = 0;
                                    }

                                    const size_t v1758 = state.m_graph.m_roots[v1099][v1742];
                                    const bool v1759 = (0 < v1758);
                                    size_t v1763;
                                    if (v1759)
                                    {
                                        const size_t v1761 = state.m_graph.m_roots[v1099][v1742];
                                        const size_t v1762 = (static_cast<size_t>(v1761) - static_cast<size_t>(1));
                                        v1763 = v1762;
                                    }
                                    else
                                    {
                                        v1763 = 0;
                                    }

                                    const double v1765 = state.m_graph.m_deltas[v1099][v1742];
                                    const bool v1767 = state.m_graph.m_small[v1099][v1742];
                                    const bool v1768 = (v1767 == true);
                                    if (v1768)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v1802 = (static_cast<size_t>(v1763) + static_cast<size_t>(1));
                                        const double v1804 = state.m_omega[v1802][v1099];
                                        const double v1805 = (v1804 * v1732);
                                        const double v1806 = (v1805 * 0x10000000000000p-40);
                                        const double v1807 = (-0x10000000000000p-40);
                                        const bool v1808 = (v1806 < v1807);
                                        double v1811;
                                        if (v1808)
                                        {
                                            const double v1809 = (-0x10000000000000p-40);
                                            v1811 = v1809;
                                        }
                                        else
                                        {
                                            const double v1810 = (v1805 * 0x10000000000000p-40);
                                            v1811 = v1810;
                                        }

                                        const bool v1812 = (0x10000000000000p-40 < v1811);
                                        double v1819;
                                        if (v1812)
                                        {
                                            v1819 = 0x10000000000000p-40;
                                        }
                                        else
                                        {
                                            const double v1813 = (v1805 * 0x10000000000000p-40);
                                            const double v1814 = (-0x10000000000000p-40);
                                            const bool v1815 = (v1813 < v1814);
                                            double v1818;
                                            if (v1815)
                                            {
                                                const double v1816 = (-0x10000000000000p-40);
                                                v1818 = v1816;
                                            }
                                            else
                                            {
                                                const double v1817 = (v1805 * 0x10000000000000p-40);
                                                v1818 = v1817;
                                            }

                                            v1819 = v1818;
                                        }

                                        const bool v1820 = (v1819 < 0.0);
                                        double v1822;
                                        if (v1820)
                                        {
                                            const double v1821 = (-v1819);
                                            v1822 = v1821;
                                        }
                                        else
                                        {
                                            v1822 = v1819;
                                        }

                                        const double v1823 = std::floor(v1822);
                                        const double v1824 = (v1822 - v1823);
                                        const bool v1825 = (0x10000000000000p-53 <= v1824);
                                        double v1827;
                                        if (v1825)
                                        {
                                            const double v1826 = (v1823 + 1.0);
                                            v1827 = v1826;
                                        }
                                        else
                                        {
                                            v1827 = v1823;
                                        }

                                        const bool v1828 = (v1819 < 0.0);
                                        double v1830;
                                        if (v1828)
                                        {
                                            const double v1829 = (-v1827);
                                            v1830 = v1829;
                                        }
                                        else
                                        {
                                            v1830 = v1827;
                                        }

                                        const std::int64_t v1831 = CodegenInteger::SaturatingFromFloat(v1830);
                                        const bool v1832 = (static_cast<std::int64_t>(1LL) <= v1831);
                                        std::int64_t v1833;
                                        if (v1832)
                                        {
                                            v1833 = v1831;
                                        }
                                        else
                                        {
                                            v1833 = static_cast<std::int64_t>(1LL);
                                        }

                                        const bool v1834 = (v1833 <= static_cast<std::int64_t>(4095LL));
                                        std::int64_t v1837;
                                        if (v1834)
                                        {
                                            const bool v1835 = (static_cast<std::int64_t>(1LL) <= v1831);
                                            std::int64_t v1836;
                                            if (v1835)
                                            {
                                                v1836 = v1831;
                                            }
                                            else
                                            {
                                                v1836 = static_cast<std::int64_t>(1LL);
                                            }

                                            v1837 = v1836;
                                        }
                                        else
                                        {
                                            v1837 = static_cast<std::int64_t>(4095LL);
                                        }

                                        const size_t v1872 = (static_cast<size_t>(v1763) + static_cast<size_t>(1));
                                        const double v1874 = state.m_oscillatorPhase[v1355][v1872][v1099];
                                        const double v1875 = (v1874 * v1732);
                                        const bool v1876 = (v1763 == v1756);
                                        const bool v1877 = (v1876 == true);
                                        std::int64_t v1884;
                                        if (v1877)
                                        {
                                            v1884 = v1837;
                                        }
                                        else
                                        {
                                            const size_t v1878 = (static_cast<size_t>(v1763) + static_cast<size_t>(1));
                                            const std::int64_t v1879 = static_cast<std::int64_t>(v1878);
                                            const size_t v1880 = (static_cast<size_t>(v1756) + static_cast<size_t>(1));
                                            const std::int64_t v1881 = static_cast<std::int64_t>(v1880);
                                            const std::int64_t v1882 = (static_cast<std::int64_t>(v1837) - static_cast<std::int64_t>(v1879));
                                            const std::int64_t v1883 = (static_cast<std::int64_t>(v1882) + static_cast<std::int64_t>(v1881));
                                            v1884 = v1883;
                                        }

                                        const bool v1885 = (v1763 == v1756);
                                        const bool v1886 = (v1885 == true);
                                        double v1888;
                                        if (v1886)
                                        {
                                            v1888 = v1875;
                                        }
                                        else
                                        {
                                            const double v1887 = (v1875 + v1765);
                                            v1888 = v1887;
                                        }

                                        const bool v1889 = (static_cast<std::int64_t>(0LL) < v1884);
                                        bool v1890;
                                        if (v1889)
                                        {
                                            v1890 = true;
                                        }
                                        else
                                        {
                                            v1890 = false;
                                        }

                                        bool v1910;
                                        size_t v1911;
                                        if (v1890)
                                        {
                                            const bool v1891 = (v1884 < static_cast<std::int64_t>(2048LL));
                                            bool v1892;
                                            if (v1891)
                                            {
                                                v1892 = true;
                                            }
                                            else
                                            {
                                                v1892 = false;
                                            }

                                            bool v1908;
                                            size_t v1909;
                                            if (v1892)
                                            {
                                                const size_t v1893 = static_cast<size_t>(v1884);
                                                const size_t v1894 = (static_cast<size_t>(v1893) - static_cast<size_t>(1));
                                                const size_t v1895 = (static_cast<size_t>(v1894) + static_cast<size_t>(1));
                                                const float v1896 = static_cast<float>(v1895);
                                                const float v1897 = (v1896 / 0x800000p-11f);
                                                const double v1898 = static_cast<double>(v1897);
                                                const double v1899 = (v1805 - v1898);
                                                const double v1900 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                const bool v1901 = (v1900 < v1899);
                                                bool v1906;
                                                size_t v1907;
                                                if (v1901)
                                                {
                                                    v1906 = false;
                                                    v1907 = size_t{};
                                                }
                                                else
                                                {
                                                    const double v1902 = (-v1899);
                                                    const bool v1903 = (v1900 < v1902);
                                                    bool v1904;
                                                    size_t v1905;
                                                    if (v1903)
                                                    {
                                                        v1904 = false;
                                                        v1905 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        v1904 = true;
                                                        v1905 = v1894;
                                                    }

                                                    v1906 = v1904;
                                                    v1907 = v1905;
                                                }

                                                v1908 = v1906;
                                                v1909 = v1907;
                                            }
                                            else
                                            {
                                                v1908 = false;
                                                v1909 = size_t{};
                                            }

                                            v1910 = v1908;
                                            v1911 = v1909;
                                        }
                                        else
                                        {
                                            v1910 = false;
                                            v1911 = size_t{};
                                        }

                                        if (v1910)
                                        {
                                            const size_t v1945 = (static_cast<size_t>(v1756) + static_cast<size_t>(1));
                                            const float v1947 = state.m_synthesisMagnitude[v1945][v1099];
                                            const size_t v1950 = (static_cast<size_t>(v1911) + static_cast<size_t>(1));
                                            const float v1952 = state.m_transform.m_synthesis.m_real[v1950][v1099];
                                            const size_t v1953 = (static_cast<size_t>(v1911) + static_cast<size_t>(1));
                                            const float v1955 = state.m_transform.m_synthesis.m_imag[v1953][v1099];
                                            const double v1956 = std::floor(v1888);
                                            const double v1957 = (v1888 - v1956);
                                            const float v1958 = static_cast<float>(v1957);
                                            const float v1959 = (v1372 * v1947);
                                            const bool v1960 = (0.0f <= v1958);
                                            bool v1961;
                                            if (v1960)
                                            {
                                                v1961 = true;
                                            }
                                            else
                                            {
                                                v1961 = false;
                                            }

                                            const bool v1962 = (v1958 <= 1.0f);
                                            bool v1963;
                                            if (v1962)
                                            {
                                                v1963 = true;
                                            }
                                            else
                                            {
                                                v1963 = false;
                                            }

                                            bool v1964;
                                            if (v1961)
                                            {
                                                v1964 = v1963;
                                            }
                                            else
                                            {
                                                v1964 = false;
                                            }

                                            const bool v1965 = (v1964 == true);
                                            float v1971;
                                            float v1972;
                                            if (v1965)
                                            {
                                                const float v1966 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v1958))[0];
                                                const float v1967 = (v1959 * v1966);
                                                const float v1968 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v1958))[0];
                                                const float v1969 = (v1959 * v1968);
                                                v1971 = v1967;
                                                v1972 = v1969;
                                            }
                                            else
                                            {
                                                const float v1970 = (v1959 * 0.0f);
                                                v1971 = v1959;
                                                v1972 = v1970;
                                            }

                                            const size_t v1973 = (static_cast<size_t>(v1911) + static_cast<size_t>(1));
                                            const float v1974 = (v1955 + v1972);
                                            const size_t v1975 = (static_cast<size_t>(v1911) + static_cast<size_t>(1));
                                            const float v1976 = (v1952 + v1971);
                                            state.m_transform.m_synthesis.m_real[v1975][v1099] = v1976;
                                            state.m_transform.m_synthesis.m_imag[v1973][v1099] = v1974;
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
                        struct loop_v1977_Type
                        {
                        };

                        [[maybe_unused]] loop_v1977_Type loop_v1977;
                        for (std::size_t v1978 = 0; v1978 < 2047; ++v1978)
                        {
                            const size_t v2012 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                            const float v2014 = state.m_synthesisMagnitude[v2012][v1099];
                            const size_t v2049 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                            const double v2051 = state.m_oscillatorPhase[v1355][v2049][v1099];
                            const size_t v2054 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                            const float v2056 = state.m_transform.m_synthesis.m_real[v2054][v1099];
                            const size_t v2057 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                            const float v2059 = state.m_transform.m_synthesis.m_imag[v2057][v1099];
                            const double v2060 = std::floor(v2051);
                            const double v2061 = (v2051 - v2060);
                            const float v2062 = static_cast<float>(v2061);
                            const float v2063 = (v1369 * v2014);
                            const bool v2064 = (0.0f <= v2062);
                            bool v2065;
                            if (v2064)
                            {
                                v2065 = true;
                            }
                            else
                            {
                                v2065 = false;
                            }

                            const bool v2066 = (v2062 <= 1.0f);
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
                            float v2075;
                            float v2076;
                            if (v2069)
                            {
                                const float v2070 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2062))[0];
                                const float v2071 = (v2063 * v2070);
                                const float v2072 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2062))[0];
                                const float v2073 = (v2063 * v2072);
                                v2075 = v2071;
                                v2076 = v2073;
                            }
                            else
                            {
                                const float v2074 = (v2063 * 0.0f);
                                v2075 = v2063;
                                v2076 = v2074;
                            }

                            const size_t v2077 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                            const float v2078 = (v2059 + v2076);
                            const size_t v2079 = (static_cast<size_t>(v1978) + static_cast<size_t>(1));
                            const float v2080 = (v2056 + v2075);
                            state.m_transform.m_synthesis.m_real[v2079][v1099] = v2080;
                            state.m_transform.m_synthesis.m_imag[v2077][v1099] = v2078;
                        }

                        const bool v2081 = (v1372 == 0.0f);
                        const bool v2082 = (v2081 == true);
                        if (v2082)
                        {
                        }
                        else
                        {
                            const bool v2083 = (v1133 == static_cast<std::int64_t>(1LL));
                            if (v2083)
                            {
                                const bool v2084 = (v1134 == static_cast<std::int64_t>(1LL));
                                if (v2084)
                                {
                                    struct loop_v2085_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v2085_Type loop_v2085;
                                    for (std::size_t v2086 = 0; v2086 < 2047; ++v2086)
                                    {
                                        const size_t v2120 = (static_cast<size_t>(v2086) + static_cast<size_t>(1));
                                        const float v2122 = state.m_synthesisMagnitude[v2120][v1099];
                                        const size_t v2157 = (static_cast<size_t>(v2086) + static_cast<size_t>(1));
                                        const double v2159 = state.m_oscillatorPhase[v1355][v2157][v1099];
                                        const size_t v2162 = (static_cast<size_t>(v2086) + static_cast<size_t>(1));
                                        const float v2164 = state.m_transform.m_synthesis.m_real[v2162][v1099];
                                        const size_t v2165 = (static_cast<size_t>(v2086) + static_cast<size_t>(1));
                                        const float v2167 = state.m_transform.m_synthesis.m_imag[v2165][v1099];
                                        const double v2168 = std::floor(v2159);
                                        const double v2169 = (v2159 - v2168);
                                        const float v2170 = static_cast<float>(v2169);
                                        const float v2171 = (v1372 * v2122);
                                        const bool v2172 = (0.0f <= v2170);
                                        bool v2173;
                                        if (v2172)
                                        {
                                            v2173 = true;
                                        }
                                        else
                                        {
                                            v2173 = false;
                                        }

                                        const bool v2174 = (v2170 <= 1.0f);
                                        bool v2175;
                                        if (v2174)
                                        {
                                            v2175 = true;
                                        }
                                        else
                                        {
                                            v2175 = false;
                                        }

                                        bool v2176;
                                        if (v2173)
                                        {
                                            v2176 = v2175;
                                        }
                                        else
                                        {
                                            v2176 = false;
                                        }

                                        const bool v2177 = (v2176 == true);
                                        float v2183;
                                        float v2184;
                                        if (v2177)
                                        {
                                            const float v2178 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2170))[0];
                                            const float v2179 = (v2171 * v2178);
                                            const float v2180 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2170))[0];
                                            const float v2181 = (v2171 * v2180);
                                            v2183 = v2179;
                                            v2184 = v2181;
                                        }
                                        else
                                        {
                                            const float v2182 = (v2171 * 0.0f);
                                            v2183 = v2171;
                                            v2184 = v2182;
                                        }

                                        const size_t v2185 = (static_cast<size_t>(v2086) + static_cast<size_t>(1));
                                        const float v2186 = (v2167 + v2184);
                                        const size_t v2187 = (static_cast<size_t>(v2086) + static_cast<size_t>(1));
                                        const float v2188 = (v2164 + v2183);
                                        state.m_transform.m_synthesis.m_real[v2187][v1099] = v2188;
                                        state.m_transform.m_synthesis.m_imag[v2185][v1099] = v2186;
                                    }

                                }
                                else
                                {
                                    const double v2189 = static_cast<double>(v1133);
                                    const double v2190 = static_cast<double>(v1134);
                                    const double v2191 = (v2189 / v2190);
                                    const size_t v2199 = state.m_graph.m_size[v1099];
                                    struct loop_v2200_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v2200_Type loop_v2200;
                                    for (std::size_t v2201 = 0; v2201 < v2199; ++v2201)
                                    {
                                        const size_t v2210 = state.m_graph.m_bins[v1099][v2201];
                                        const bool v2211 = (0 < v2210);
                                        size_t v2215;
                                        if (v2211)
                                        {
                                            const size_t v2213 = state.m_graph.m_bins[v1099][v2201];
                                            const size_t v2214 = (static_cast<size_t>(v2213) - static_cast<size_t>(1));
                                            v2215 = v2214;
                                        }
                                        else
                                        {
                                            v2215 = 0;
                                        }

                                        const size_t v2217 = state.m_graph.m_roots[v1099][v2201];
                                        const bool v2218 = (0 < v2217);
                                        size_t v2222;
                                        if (v2218)
                                        {
                                            const size_t v2220 = state.m_graph.m_roots[v1099][v2201];
                                            const size_t v2221 = (static_cast<size_t>(v2220) - static_cast<size_t>(1));
                                            v2222 = v2221;
                                        }
                                        else
                                        {
                                            v2222 = 0;
                                        }

                                        const double v2224 = state.m_graph.m_deltas[v1099][v2201];
                                        const bool v2226 = state.m_graph.m_small[v1099][v2201];
                                        const bool v2227 = (v2226 == true);
                                        if (v2227)
                                        {
                                        }
                                        else
                                        {
                                            const size_t v2261 = (static_cast<size_t>(v2222) + static_cast<size_t>(1));
                                            const double v2263 = state.m_omega[v2261][v1099];
                                            const double v2264 = (v2263 * v2191);
                                            const double v2265 = (v2264 * 0x10000000000000p-40);
                                            const double v2266 = (-0x10000000000000p-40);
                                            const bool v2267 = (v2265 < v2266);
                                            double v2270;
                                            if (v2267)
                                            {
                                                const double v2268 = (-0x10000000000000p-40);
                                                v2270 = v2268;
                                            }
                                            else
                                            {
                                                const double v2269 = (v2264 * 0x10000000000000p-40);
                                                v2270 = v2269;
                                            }

                                            const bool v2271 = (0x10000000000000p-40 < v2270);
                                            double v2278;
                                            if (v2271)
                                            {
                                                v2278 = 0x10000000000000p-40;
                                            }
                                            else
                                            {
                                                const double v2272 = (v2264 * 0x10000000000000p-40);
                                                const double v2273 = (-0x10000000000000p-40);
                                                const bool v2274 = (v2272 < v2273);
                                                double v2277;
                                                if (v2274)
                                                {
                                                    const double v2275 = (-0x10000000000000p-40);
                                                    v2277 = v2275;
                                                }
                                                else
                                                {
                                                    const double v2276 = (v2264 * 0x10000000000000p-40);
                                                    v2277 = v2276;
                                                }

                                                v2278 = v2277;
                                            }

                                            const bool v2279 = (v2278 < 0.0);
                                            double v2281;
                                            if (v2279)
                                            {
                                                const double v2280 = (-v2278);
                                                v2281 = v2280;
                                            }
                                            else
                                            {
                                                v2281 = v2278;
                                            }

                                            const double v2282 = std::floor(v2281);
                                            const double v2283 = (v2281 - v2282);
                                            const bool v2284 = (0x10000000000000p-53 <= v2283);
                                            double v2286;
                                            if (v2284)
                                            {
                                                const double v2285 = (v2282 + 1.0);
                                                v2286 = v2285;
                                            }
                                            else
                                            {
                                                v2286 = v2282;
                                            }

                                            const bool v2287 = (v2278 < 0.0);
                                            double v2289;
                                            if (v2287)
                                            {
                                                const double v2288 = (-v2286);
                                                v2289 = v2288;
                                            }
                                            else
                                            {
                                                v2289 = v2286;
                                            }

                                            const std::int64_t v2290 = CodegenInteger::SaturatingFromFloat(v2289);
                                            const bool v2291 = (static_cast<std::int64_t>(1LL) <= v2290);
                                            std::int64_t v2292;
                                            if (v2291)
                                            {
                                                v2292 = v2290;
                                            }
                                            else
                                            {
                                                v2292 = static_cast<std::int64_t>(1LL);
                                            }

                                            const bool v2293 = (v2292 <= static_cast<std::int64_t>(4095LL));
                                            std::int64_t v2296;
                                            if (v2293)
                                            {
                                                const bool v2294 = (static_cast<std::int64_t>(1LL) <= v2290);
                                                std::int64_t v2295;
                                                if (v2294)
                                                {
                                                    v2295 = v2290;
                                                }
                                                else
                                                {
                                                    v2295 = static_cast<std::int64_t>(1LL);
                                                }

                                                v2296 = v2295;
                                            }
                                            else
                                            {
                                                v2296 = static_cast<std::int64_t>(4095LL);
                                            }

                                            const size_t v2331 = (static_cast<size_t>(v2222) + static_cast<size_t>(1));
                                            const double v2333 = state.m_oscillatorPhase[v1355][v2331][v1099];
                                            const double v2334 = (v2333 * v2191);
                                            const bool v2335 = (v2222 == v2215);
                                            const bool v2336 = (v2335 == true);
                                            std::int64_t v2343;
                                            if (v2336)
                                            {
                                                v2343 = v2296;
                                            }
                                            else
                                            {
                                                const size_t v2337 = (static_cast<size_t>(v2222) + static_cast<size_t>(1));
                                                const std::int64_t v2338 = static_cast<std::int64_t>(v2337);
                                                const size_t v2339 = (static_cast<size_t>(v2215) + static_cast<size_t>(1));
                                                const std::int64_t v2340 = static_cast<std::int64_t>(v2339);
                                                const std::int64_t v2341 = (static_cast<std::int64_t>(v2296) - static_cast<std::int64_t>(v2338));
                                                const std::int64_t v2342 = (static_cast<std::int64_t>(v2341) + static_cast<std::int64_t>(v2340));
                                                v2343 = v2342;
                                            }

                                            const bool v2344 = (v2222 == v2215);
                                            const bool v2345 = (v2344 == true);
                                            double v2347;
                                            if (v2345)
                                            {
                                                v2347 = v2334;
                                            }
                                            else
                                            {
                                                const double v2346 = (v2334 + v2224);
                                                v2347 = v2346;
                                            }

                                            const bool v2348 = (static_cast<std::int64_t>(0LL) < v2343);
                                            bool v2349;
                                            if (v2348)
                                            {
                                                v2349 = true;
                                            }
                                            else
                                            {
                                                v2349 = false;
                                            }

                                            bool v2369;
                                            size_t v2370;
                                            if (v2349)
                                            {
                                                const bool v2350 = (v2343 < static_cast<std::int64_t>(2048LL));
                                                bool v2351;
                                                if (v2350)
                                                {
                                                    v2351 = true;
                                                }
                                                else
                                                {
                                                    v2351 = false;
                                                }

                                                bool v2367;
                                                size_t v2368;
                                                if (v2351)
                                                {
                                                    const size_t v2352 = static_cast<size_t>(v2343);
                                                    const size_t v2353 = (static_cast<size_t>(v2352) - static_cast<size_t>(1));
                                                    const size_t v2354 = (static_cast<size_t>(v2353) + static_cast<size_t>(1));
                                                    const float v2355 = static_cast<float>(v2354);
                                                    const float v2356 = (v2355 / 0x800000p-11f);
                                                    const double v2357 = static_cast<double>(v2356);
                                                    const double v2358 = (v2264 - v2357);
                                                    const double v2359 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                    const bool v2360 = (v2359 < v2358);
                                                    bool v2365;
                                                    size_t v2366;
                                                    if (v2360)
                                                    {
                                                        v2365 = false;
                                                        v2366 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        const double v2361 = (-v2358);
                                                        const bool v2362 = (v2359 < v2361);
                                                        bool v2363;
                                                        size_t v2364;
                                                        if (v2362)
                                                        {
                                                            v2363 = false;
                                                            v2364 = size_t{};
                                                        }
                                                        else
                                                        {
                                                            v2363 = true;
                                                            v2364 = v2353;
                                                        }

                                                        v2365 = v2363;
                                                        v2366 = v2364;
                                                    }

                                                    v2367 = v2365;
                                                    v2368 = v2366;
                                                }
                                                else
                                                {
                                                    v2367 = false;
                                                    v2368 = size_t{};
                                                }

                                                v2369 = v2367;
                                                v2370 = v2368;
                                            }
                                            else
                                            {
                                                v2369 = false;
                                                v2370 = size_t{};
                                            }

                                            if (v2369)
                                            {
                                                const size_t v2404 = (static_cast<size_t>(v2215) + static_cast<size_t>(1));
                                                const float v2406 = state.m_synthesisMagnitude[v2404][v1099];
                                                const size_t v2409 = (static_cast<size_t>(v2370) + static_cast<size_t>(1));
                                                const float v2411 = state.m_transform.m_synthesis.m_real[v2409][v1099];
                                                const size_t v2412 = (static_cast<size_t>(v2370) + static_cast<size_t>(1));
                                                const float v2414 = state.m_transform.m_synthesis.m_imag[v2412][v1099];
                                                const double v2415 = std::floor(v2347);
                                                const double v2416 = (v2347 - v2415);
                                                const float v2417 = static_cast<float>(v2416);
                                                const float v2418 = (v1372 * v2406);
                                                const bool v2419 = (0.0f <= v2417);
                                                bool v2420;
                                                if (v2419)
                                                {
                                                    v2420 = true;
                                                }
                                                else
                                                {
                                                    v2420 = false;
                                                }

                                                const bool v2421 = (v2417 <= 1.0f);
                                                bool v2422;
                                                if (v2421)
                                                {
                                                    v2422 = true;
                                                }
                                                else
                                                {
                                                    v2422 = false;
                                                }

                                                bool v2423;
                                                if (v2420)
                                                {
                                                    v2423 = v2422;
                                                }
                                                else
                                                {
                                                    v2423 = false;
                                                }

                                                const bool v2424 = (v2423 == true);
                                                float v2430;
                                                float v2431;
                                                if (v2424)
                                                {
                                                    const float v2425 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2417))[0];
                                                    const float v2426 = (v2418 * v2425);
                                                    const float v2427 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2417))[0];
                                                    const float v2428 = (v2418 * v2427);
                                                    v2430 = v2426;
                                                    v2431 = v2428;
                                                }
                                                else
                                                {
                                                    const float v2429 = (v2418 * 0.0f);
                                                    v2430 = v2418;
                                                    v2431 = v2429;
                                                }

                                                const size_t v2432 = (static_cast<size_t>(v2370) + static_cast<size_t>(1));
                                                const float v2433 = (v2414 + v2431);
                                                const size_t v2434 = (static_cast<size_t>(v2370) + static_cast<size_t>(1));
                                                const float v2435 = (v2411 + v2430);
                                                state.m_transform.m_synthesis.m_real[v2434][v1099] = v2435;
                                                state.m_transform.m_synthesis.m_imag[v2432][v1099] = v2433;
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
                                const double v2436 = static_cast<double>(v1133);
                                const double v2437 = static_cast<double>(v1134);
                                const double v2438 = (v2436 / v2437);
                                const size_t v2446 = state.m_graph.m_size[v1099];
                                struct loop_v2447_Type
                                {
                                };

                                [[maybe_unused]] loop_v2447_Type loop_v2447;
                                for (std::size_t v2448 = 0; v2448 < v2446; ++v2448)
                                {
                                    const size_t v2457 = state.m_graph.m_bins[v1099][v2448];
                                    const bool v2458 = (0 < v2457);
                                    size_t v2462;
                                    if (v2458)
                                    {
                                        const size_t v2460 = state.m_graph.m_bins[v1099][v2448];
                                        const size_t v2461 = (static_cast<size_t>(v2460) - static_cast<size_t>(1));
                                        v2462 = v2461;
                                    }
                                    else
                                    {
                                        v2462 = 0;
                                    }

                                    const size_t v2464 = state.m_graph.m_roots[v1099][v2448];
                                    const bool v2465 = (0 < v2464);
                                    size_t v2469;
                                    if (v2465)
                                    {
                                        const size_t v2467 = state.m_graph.m_roots[v1099][v2448];
                                        const size_t v2468 = (static_cast<size_t>(v2467) - static_cast<size_t>(1));
                                        v2469 = v2468;
                                    }
                                    else
                                    {
                                        v2469 = 0;
                                    }

                                    const double v2471 = state.m_graph.m_deltas[v1099][v2448];
                                    const bool v2473 = state.m_graph.m_small[v1099][v2448];
                                    const bool v2474 = (v2473 == true);
                                    if (v2474)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v2508 = (static_cast<size_t>(v2469) + static_cast<size_t>(1));
                                        const double v2510 = state.m_omega[v2508][v1099];
                                        const double v2511 = (v2510 * v2438);
                                        const double v2512 = (v2511 * 0x10000000000000p-40);
                                        const double v2513 = (-0x10000000000000p-40);
                                        const bool v2514 = (v2512 < v2513);
                                        double v2517;
                                        if (v2514)
                                        {
                                            const double v2515 = (-0x10000000000000p-40);
                                            v2517 = v2515;
                                        }
                                        else
                                        {
                                            const double v2516 = (v2511 * 0x10000000000000p-40);
                                            v2517 = v2516;
                                        }

                                        const bool v2518 = (0x10000000000000p-40 < v2517);
                                        double v2525;
                                        if (v2518)
                                        {
                                            v2525 = 0x10000000000000p-40;
                                        }
                                        else
                                        {
                                            const double v2519 = (v2511 * 0x10000000000000p-40);
                                            const double v2520 = (-0x10000000000000p-40);
                                            const bool v2521 = (v2519 < v2520);
                                            double v2524;
                                            if (v2521)
                                            {
                                                const double v2522 = (-0x10000000000000p-40);
                                                v2524 = v2522;
                                            }
                                            else
                                            {
                                                const double v2523 = (v2511 * 0x10000000000000p-40);
                                                v2524 = v2523;
                                            }

                                            v2525 = v2524;
                                        }

                                        const bool v2526 = (v2525 < 0.0);
                                        double v2528;
                                        if (v2526)
                                        {
                                            const double v2527 = (-v2525);
                                            v2528 = v2527;
                                        }
                                        else
                                        {
                                            v2528 = v2525;
                                        }

                                        const double v2529 = std::floor(v2528);
                                        const double v2530 = (v2528 - v2529);
                                        const bool v2531 = (0x10000000000000p-53 <= v2530);
                                        double v2533;
                                        if (v2531)
                                        {
                                            const double v2532 = (v2529 + 1.0);
                                            v2533 = v2532;
                                        }
                                        else
                                        {
                                            v2533 = v2529;
                                        }

                                        const bool v2534 = (v2525 < 0.0);
                                        double v2536;
                                        if (v2534)
                                        {
                                            const double v2535 = (-v2533);
                                            v2536 = v2535;
                                        }
                                        else
                                        {
                                            v2536 = v2533;
                                        }

                                        const std::int64_t v2537 = CodegenInteger::SaturatingFromFloat(v2536);
                                        const bool v2538 = (static_cast<std::int64_t>(1LL) <= v2537);
                                        std::int64_t v2539;
                                        if (v2538)
                                        {
                                            v2539 = v2537;
                                        }
                                        else
                                        {
                                            v2539 = static_cast<std::int64_t>(1LL);
                                        }

                                        const bool v2540 = (v2539 <= static_cast<std::int64_t>(4095LL));
                                        std::int64_t v2543;
                                        if (v2540)
                                        {
                                            const bool v2541 = (static_cast<std::int64_t>(1LL) <= v2537);
                                            std::int64_t v2542;
                                            if (v2541)
                                            {
                                                v2542 = v2537;
                                            }
                                            else
                                            {
                                                v2542 = static_cast<std::int64_t>(1LL);
                                            }

                                            v2543 = v2542;
                                        }
                                        else
                                        {
                                            v2543 = static_cast<std::int64_t>(4095LL);
                                        }

                                        const size_t v2578 = (static_cast<size_t>(v2469) + static_cast<size_t>(1));
                                        const double v2580 = state.m_oscillatorPhase[v1355][v2578][v1099];
                                        const double v2581 = (v2580 * v2438);
                                        const bool v2582 = (v2469 == v2462);
                                        const bool v2583 = (v2582 == true);
                                        std::int64_t v2590;
                                        if (v2583)
                                        {
                                            v2590 = v2543;
                                        }
                                        else
                                        {
                                            const size_t v2584 = (static_cast<size_t>(v2469) + static_cast<size_t>(1));
                                            const std::int64_t v2585 = static_cast<std::int64_t>(v2584);
                                            const size_t v2586 = (static_cast<size_t>(v2462) + static_cast<size_t>(1));
                                            const std::int64_t v2587 = static_cast<std::int64_t>(v2586);
                                            const std::int64_t v2588 = (static_cast<std::int64_t>(v2543) - static_cast<std::int64_t>(v2585));
                                            const std::int64_t v2589 = (static_cast<std::int64_t>(v2588) + static_cast<std::int64_t>(v2587));
                                            v2590 = v2589;
                                        }

                                        const bool v2591 = (v2469 == v2462);
                                        const bool v2592 = (v2591 == true);
                                        double v2594;
                                        if (v2592)
                                        {
                                            v2594 = v2581;
                                        }
                                        else
                                        {
                                            const double v2593 = (v2581 + v2471);
                                            v2594 = v2593;
                                        }

                                        const bool v2595 = (static_cast<std::int64_t>(0LL) < v2590);
                                        bool v2596;
                                        if (v2595)
                                        {
                                            v2596 = true;
                                        }
                                        else
                                        {
                                            v2596 = false;
                                        }

                                        bool v2616;
                                        size_t v2617;
                                        if (v2596)
                                        {
                                            const bool v2597 = (v2590 < static_cast<std::int64_t>(2048LL));
                                            bool v2598;
                                            if (v2597)
                                            {
                                                v2598 = true;
                                            }
                                            else
                                            {
                                                v2598 = false;
                                            }

                                            bool v2614;
                                            size_t v2615;
                                            if (v2598)
                                            {
                                                const size_t v2599 = static_cast<size_t>(v2590);
                                                const size_t v2600 = (static_cast<size_t>(v2599) - static_cast<size_t>(1));
                                                const size_t v2601 = (static_cast<size_t>(v2600) + static_cast<size_t>(1));
                                                const float v2602 = static_cast<float>(v2601);
                                                const float v2603 = (v2602 / 0x800000p-11f);
                                                const double v2604 = static_cast<double>(v2603);
                                                const double v2605 = (v2511 - v2604);
                                                const double v2606 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                const bool v2607 = (v2606 < v2605);
                                                bool v2612;
                                                size_t v2613;
                                                if (v2607)
                                                {
                                                    v2612 = false;
                                                    v2613 = size_t{};
                                                }
                                                else
                                                {
                                                    const double v2608 = (-v2605);
                                                    const bool v2609 = (v2606 < v2608);
                                                    bool v2610;
                                                    size_t v2611;
                                                    if (v2609)
                                                    {
                                                        v2610 = false;
                                                        v2611 = size_t{};
                                                    }
                                                    else
                                                    {
                                                        v2610 = true;
                                                        v2611 = v2600;
                                                    }

                                                    v2612 = v2610;
                                                    v2613 = v2611;
                                                }

                                                v2614 = v2612;
                                                v2615 = v2613;
                                            }
                                            else
                                            {
                                                v2614 = false;
                                                v2615 = size_t{};
                                            }

                                            v2616 = v2614;
                                            v2617 = v2615;
                                        }
                                        else
                                        {
                                            v2616 = false;
                                            v2617 = size_t{};
                                        }

                                        if (v2616)
                                        {
                                            const size_t v2651 = (static_cast<size_t>(v2462) + static_cast<size_t>(1));
                                            const float v2653 = state.m_synthesisMagnitude[v2651][v1099];
                                            const size_t v2656 = (static_cast<size_t>(v2617) + static_cast<size_t>(1));
                                            const float v2658 = state.m_transform.m_synthesis.m_real[v2656][v1099];
                                            const size_t v2659 = (static_cast<size_t>(v2617) + static_cast<size_t>(1));
                                            const float v2661 = state.m_transform.m_synthesis.m_imag[v2659][v1099];
                                            const double v2662 = std::floor(v2594);
                                            const double v2663 = (v2594 - v2662);
                                            const float v2664 = static_cast<float>(v2663);
                                            const float v2665 = (v1372 * v2653);
                                            const bool v2666 = (0.0f <= v2664);
                                            bool v2667;
                                            if (v2666)
                                            {
                                                v2667 = true;
                                            }
                                            else
                                            {
                                                v2667 = false;
                                            }

                                            const bool v2668 = (v2664 <= 1.0f);
                                            bool v2669;
                                            if (v2668)
                                            {
                                                v2669 = true;
                                            }
                                            else
                                            {
                                                v2669 = false;
                                            }

                                            bool v2670;
                                            if (v2667)
                                            {
                                                v2670 = v2669;
                                            }
                                            else
                                            {
                                                v2670 = false;
                                            }

                                            const bool v2671 = (v2670 == true);
                                            float v2677;
                                            float v2678;
                                            if (v2671)
                                            {
                                                const float v2672 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v2664))[0];
                                                const float v2673 = (v2665 * v2672);
                                                const float v2674 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v2664))[0];
                                                const float v2675 = (v2665 * v2674);
                                                v2677 = v2673;
                                                v2678 = v2675;
                                            }
                                            else
                                            {
                                                const float v2676 = (v2665 * 0.0f);
                                                v2677 = v2665;
                                                v2678 = v2676;
                                            }

                                            const size_t v2679 = (static_cast<size_t>(v2617) + static_cast<size_t>(1));
                                            const float v2680 = (v2661 + v2678);
                                            const size_t v2681 = (static_cast<size_t>(v2617) + static_cast<size_t>(1));
                                            const float v2682 = (v2658 + v2677);
                                            state.m_transform.m_synthesis.m_real[v2681][v1099] = v2682;
                                            state.m_transform.m_synthesis.m_imag[v2679][v1099] = v2680;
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
            const size_t v2683 = input.m_frame.m_frameSize;
            struct loop_v2684_Type
            {
            };

            [[maybe_unused]] loop_v2684_Type loop_v2684;
            for (std::size_t v2685 = 0; v2685 < v2683; ++v2685)
            {
                const float v2719 = state.m_windowCosine[v2685];
                const float v2720 = (1.0f - v2719);
                const float v2721 = (0x800000p-24f * v2720);
                const size_t v2722 = input.m_frame.m_count;
                struct loop_v2723_Type
                {
                };

                [[maybe_unused]] loop_v2723_Type loop_v2723;
                for (std::size_t v2724 = 0; v2724 < v2722; ++v2724)
                {
                    const float v2727 = state.m_transform.m_output.m_table[v2685][v2724];
                    const float v2728 = (v2727 * v2721);
                    state.m_transform.m_output.m_table[v2685][v2724] = v2728;
                }

            }

        }
        else
        {
            if (input.m_frame.m_stage == 1u)
            {
                state.m_transform.FFT();
                const size_t v2729 = input.m_frame.m_count;
                struct loop_v2730_Type
                {
                };

                [[maybe_unused]] loop_v2730_Type loop_v2730;
                for (std::size_t v2731 = 0; v2731 < v2729; ++v2731)
                {
                    const float v2765 = state.m_slew[v2731];
                    const bool v2766 = (0x800000p-24f <= v2765);
                    if (v2766)
                    {
                        struct loop_v2767_Type
                        {
                        };

                        [[maybe_unused]] loop_v2767_Type loop_v2767;
                        for (std::size_t v2768 = 0; v2768 < 2047; ++v2768)
                        {
                            const size_t v2771 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const float v2773 = state.m_transform.m_analysis.m_real[v2771][v2731];
                            const size_t v2774 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const float v2776 = state.m_transform.m_analysis.m_imag[v2774][v2731];
                            const float v2777 = (v2773 * v2773);
                            const float v2778 = (v2776 * v2776);
                            const float v2779 = (v2777 + v2778);
                            const float v2780 = std::sqrt(v2779);
                            const float v2781 = static_cast<float>(static_cast<double>(Math::ATan2(v2776, v2773)) / 0x1921FB54442D18p-50);
                            const size_t v2815 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const float v2817 = state.m_previousPhase[v2815][v2731];
                            const size_t v2818 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const size_t v2819 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const size_t v2820 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const size_t v2821 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const float v2822 = static_cast<float>(v2821);
                            const float v2823 = (v2822 / 0x800000p-11f);
                            const double v2824 = static_cast<double>(v2823);
                            const double v2825 = static_cast<double>(v2781);
                            const double v2826 = static_cast<double>(v2817);
                            const double v2827 = (v2825 - v2826);
                            const double v2828 = (v2824 * 0x10000000000000p-42);
                            const double v2829 = (v2827 - v2828);
                            const double v2830 = std::floor(v2829);
                            const double v2831 = (v2829 - v2830);
                            const bool v2832 = (0x10000000000000p-53 < v2831);
                            double v2834;
                            if (v2832)
                            {
                                const double v2833 = (v2831 - 1.0);
                                v2834 = v2833;
                            }
                            else
                            {
                                v2834 = v2831;
                            }

                            const double v2835 = (v2834 / 0x10000000000000p-42);
                            const double v2836 = (v2835 + v2824);
                            state.m_analysisMagnitude[v2818][v2731] = v2780;
                            state.m_analysisPhase[v2819][v2731] = v2781;
                            state.m_omega[v2820][v2731] = v2836;
                            const size_t v2870 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const float v2872 = state.m_synthesisMagnitude[v2870][v2731];
                            const size_t v2873 = (static_cast<size_t>(v2768) + static_cast<size_t>(1));
                            const bool v2874 = (v2872 < v2780);
                            float v2878;
                            if (v2874)
                            {
                                const float v2875 = (v2780 - v2872);
                                const float v2876 = (v2875 * 1.0f);
                                const float v2877 = (v2872 + v2876);
                                v2878 = v2877;
                            }
                            else
                            {
                                v2878 = v2780;
                            }

                            state.m_synthesisMagnitude[v2873][v2731] = v2878;
                        }

                    }
                    else
                    {
                        const bool v2879 = (v2765 < 0xff7ceep-25f);
                        float v2880;
                        if (v2879)
                        {
                            v2880 = v2765;
                        }
                        else
                        {
                            v2880 = 0xff7ceep-25f;
                        }

                        const float v2881 = (v2880 * 0xc90fdbp-21f);
                        const bool v2882 = (v2881 <= 0xcccccdp-28f);
                        float v2924;
                        if (v2882)
                        {
                            const float v2883 = (-1.0f);
                            const float v2884 = (v2883 / 0xc00000p-19f);
                            const float v2885 = (v2884 * v2881);
                            const float v2886 = (1.0f / 0xc00000p-21f);
                            const float v2887 = (v2885 + v2886);
                            const float v2888 = (v2887 * v2881);
                            const float v2889 = (v2888 - 0x800000p-24f);
                            const float v2890 = (v2889 * v2881);
                            const float v2891 = (v2890 + 1.0f);
                            const float v2892 = (v2881 * v2891);
                            v2924 = v2892;
                        }
                        else
                        {
                            const float v2893 = (v2881 * 0x800000p-26f);
                            const float v2894 = (-1.0f);
                            const float v2895 = (v2894 / 0xb40000p-14f);
                            const float v2896 = (v2895 * v2893);
                            const float v2897 = (1.0f / 0xf00000p-17f);
                            const float v2898 = (v2896 + v2897);
                            const float v2899 = (v2898 * v2893);
                            const float v2900 = (1.0f / 0xc00000p-19f);
                            const float v2901 = (v2899 - v2900);
                            const float v2902 = (v2901 * v2893);
                            const float v2903 = (1.0f / 0xc00000p-21f);
                            const float v2904 = (v2902 + v2903);
                            const float v2905 = (v2904 * v2893);
                            const float v2906 = (v2905 - 0x800000p-24f);
                            const float v2907 = (v2906 * v2893);
                            const float v2908 = (v2907 + 1.0f);
                            const float v2909 = (v2893 * v2908);
                            const float v2910 = (0x800000p-22f - v2909);
                            const float v2911 = (v2909 * v2910);
                            const float v2912 = (0x800000p-22f - v2909);
                            const float v2913 = (v2909 * v2912);
                            const float v2914 = (0x800000p-22f - v2913);
                            const float v2915 = (v2911 * v2914);
                            const float v2916 = (0x800000p-22f - v2909);
                            const float v2917 = (v2909 * v2916);
                            const float v2918 = (0x800000p-22f - v2909);
                            const float v2919 = (v2909 * v2918);
                            const float v2920 = (0x800000p-22f - v2919);
                            const float v2921 = (v2917 * v2920);
                            const float v2922 = (0x800000p-22f - v2921);
                            const float v2923 = (v2915 * v2922);
                            v2924 = v2923;
                        }

                        struct loop_v2925_Type
                        {
                        };

                        [[maybe_unused]] loop_v2925_Type loop_v2925;
                        for (std::size_t v2926 = 0; v2926 < 2047; ++v2926)
                        {
                            const size_t v2929 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const float v2931 = state.m_transform.m_analysis.m_real[v2929][v2731];
                            const size_t v2932 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const float v2934 = state.m_transform.m_analysis.m_imag[v2932][v2731];
                            const float v2935 = (v2931 * v2931);
                            const float v2936 = (v2934 * v2934);
                            const float v2937 = (v2935 + v2936);
                            const float v2938 = std::sqrt(v2937);
                            const float v2939 = static_cast<float>(static_cast<double>(Math::ATan2(v2934, v2931)) / 0x1921FB54442D18p-50);
                            const size_t v2973 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const float v2975 = state.m_previousPhase[v2973][v2731];
                            const size_t v2976 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const size_t v2977 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const size_t v2978 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const size_t v2979 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const float v2980 = static_cast<float>(v2979);
                            const float v2981 = (v2980 / 0x800000p-11f);
                            const double v2982 = static_cast<double>(v2981);
                            const double v2983 = static_cast<double>(v2939);
                            const double v2984 = static_cast<double>(v2975);
                            const double v2985 = (v2983 - v2984);
                            const double v2986 = (v2982 * 0x10000000000000p-42);
                            const double v2987 = (v2985 - v2986);
                            const double v2988 = std::floor(v2987);
                            const double v2989 = (v2987 - v2988);
                            const bool v2990 = (0x10000000000000p-53 < v2989);
                            double v2992;
                            if (v2990)
                            {
                                const double v2991 = (v2989 - 1.0);
                                v2992 = v2991;
                            }
                            else
                            {
                                v2992 = v2989;
                            }

                            const double v2993 = (v2992 / 0x10000000000000p-42);
                            const double v2994 = (v2993 + v2982);
                            state.m_analysisMagnitude[v2976][v2731] = v2938;
                            state.m_analysisPhase[v2977][v2731] = v2939;
                            state.m_omega[v2978][v2731] = v2994;
                            const size_t v3028 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const float v3030 = state.m_synthesisMagnitude[v3028][v2731];
                            const size_t v3031 = (static_cast<size_t>(v2926) + static_cast<size_t>(1));
                            const bool v3032 = (v3030 < v2938);
                            float v3036;
                            if (v3032)
                            {
                                const float v3033 = (v2938 - v3030);
                                const float v3034 = (v3033 * v2924);
                                const float v3035 = (v3030 + v3034);
                                v3036 = v3035;
                            }
                            else
                            {
                                v3036 = v2938;
                            }

                            state.m_synthesisMagnitude[v3031][v2731] = v3036;
                        }

                    }

                }

                const size_t v3037 = input.m_frame.m_count;
                struct loop_v3038_Type
                {
                };

                [[maybe_unused]] loop_v3038_Type loop_v3038;
                for (std::size_t v3039 = 0; v3039 < v3037; ++v3039)
                {
                    const size_t v3040 = 0;
                    state.m_graph.m_size[v3039] = v3040;
                    [[maybe_unused]] float loop_v3041;
                    loop_v3041 = 0.0f;
                    for (std::size_t v3042 = 0; v3042 < 2047; ++v3042)
                    {
                        const size_t v3076 = (static_cast<size_t>(v3042) + static_cast<size_t>(1));
                        const float v3078 = state.m_analysisMagnitude[v3076][v3039];
                        const size_t v3112 = (static_cast<size_t>(v3042) + static_cast<size_t>(1));
                        const float v3114 = state.m_previousMagnitude[v3112][v3039];
                        const bool v3115 = (loop_v3041 <= v3078);
                        float v3116;
                        if (v3115)
                        {
                            v3116 = v3078;
                        }
                        else
                        {
                            v3116 = loop_v3041;
                        }

                        const bool v3117 = (v3116 <= v3114);
                        float v3120;
                        if (v3117)
                        {
                            v3120 = v3114;
                        }
                        else
                        {
                            const bool v3118 = (loop_v3041 <= v3078);
                            float v3119;
                            if (v3118)
                            {
                                v3119 = v3078;
                            }
                            else
                            {
                                v3119 = loop_v3041;
                            }

                            v3120 = v3119;
                        }

                        loop_v3041 = v3120;
                    }

                    const bool v3121 = (input.m_schmitt == true);
                    double v3122;
                    if (v3121)
                    {
                        v3122 = 0x10763f01e8e5aep-64;
                    }
                    else
                    {
                        v3122 = input.m_fixedFloor;
                    }

                    const double v3123 = static_cast<double>(loop_v3041);
                    const double v3124 = (v3123 * v3122);
                    const float v3125 = static_cast<float>(v3124);
                    const double v3126 = static_cast<double>(loop_v3041);
                    const double v3127 = (v3126 * 0x10624dd2f1a9fcp-62);
                    const float v3128 = static_cast<float>(v3127);
                    struct loop_v3129_Type
                    {
                    };

                    [[maybe_unused]] loop_v3129_Type loop_v3129;
                    for (std::size_t v3130 = 0; v3130 < 2047; ++v3130)
                    {
                        const size_t v3164 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                        const float v3166 = state.m_analysisMagnitude[v3164][v3039];
                        const size_t v3175 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                        const unsigned v3176 = state.m_graph.m_gates[v3039][v3175];
                        const size_t v3177 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                        const bool v3178 = (input.m_schmitt == true);
                        unsigned v3188;
                        if (v3178)
                        {
                            const bool v3179 = (v3166 <= 0.0f);
                            unsigned v3185;
                            if (v3179)
                            {
                                v3185 = 0u;
                            }
                            else
                            {
                                const bool v3180 = (v3166 < v3125);
                                unsigned v3184;
                                if (v3180)
                                {
                                    v3184 = 0u;
                                }
                                else
                                {
                                    unsigned v3183;
                                    if (v3176 == 0u)
                                    {
                                        const bool v3181 = (v3128 < v3166);
                                        unsigned v3182;
                                        if (v3181)
                                        {
                                            v3182 = 1u;
                                        }
                                        else
                                        {
                                            v3182 = 0u;
                                        }

                                        v3183 = v3182;
                                    }
                                    else
                                    {
                                        if (v3176 == 1u)
                                        {
                                        }
                                        else
                                        {
                                        }

                                        v3183 = 2u;
                                    }

                                    v3184 = v3183;
                                }

                                v3185 = v3184;
                            }

                            v3188 = v3185;
                        }
                        else
                        {
                            const bool v3186 = (v3166 < v3125);
                            unsigned v3187;
                            if (v3186)
                            {
                                v3187 = 0u;
                            }
                            else
                            {
                                v3187 = 2u;
                            }

                            v3188 = v3187;
                        }

                        state.m_graph.m_gates[v3039][v3177] = v3188;
                        const bool v3189 = (input.m_schmitt == true);
                        unsigned v3199;
                        if (v3189)
                        {
                            const bool v3190 = (v3166 <= 0.0f);
                            unsigned v3196;
                            if (v3190)
                            {
                                v3196 = 0u;
                            }
                            else
                            {
                                const bool v3191 = (v3166 < v3125);
                                unsigned v3195;
                                if (v3191)
                                {
                                    v3195 = 0u;
                                }
                                else
                                {
                                    unsigned v3194;
                                    if (v3176 == 0u)
                                    {
                                        const bool v3192 = (v3128 < v3166);
                                        unsigned v3193;
                                        if (v3192)
                                        {
                                            v3193 = 1u;
                                        }
                                        else
                                        {
                                            v3193 = 0u;
                                        }

                                        v3194 = v3193;
                                    }
                                    else
                                    {
                                        if (v3176 == 1u)
                                        {
                                        }
                                        else
                                        {
                                        }

                                        v3194 = 2u;
                                    }

                                    v3195 = v3194;
                                }

                                v3196 = v3195;
                            }

                            v3199 = v3196;
                        }
                        else
                        {
                            const bool v3197 = (v3166 < v3125);
                            unsigned v3198;
                            if (v3197)
                            {
                                v3198 = 0u;
                            }
                            else
                            {
                                v3198 = 2u;
                            }

                            v3199 = v3198;
                        }

                        if (v3199 == 0u)
                        {
                            const std::uint64_t v3200 = (state.m_rng[v3039] + static_cast<std::uint64_t>(11400714819323198485ULL));
                            const std::uint64_t v3201 = (v3200 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                            const std::uint64_t v3202 = (v3200 ^ v3201);
                            const std::uint64_t v3203 = (v3202 * static_cast<std::uint64_t>(13787848793156543929ULL));
                            const std::uint64_t v3204 = (v3203 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                            const std::uint64_t v3205 = (v3203 ^ v3204);
                            const std::uint64_t v3206 = (v3205 * static_cast<std::uint64_t>(10723151780598845931ULL));
                            const std::uint64_t v3207 = (v3206 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                            const std::uint64_t v3208 = (v3206 ^ v3207);
                            const std::uint64_t v3209 = (v3208 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                            const double v3210 = static_cast<double>(v3209);
                            const float v3211 = static_cast<float>(v3210);
                            const float v3212 = (1.0f / 0x800000p1f);
                            const float v3213 = (v3211 * v3212);
                            const float v3214 = (v3213 - 0x800000p-24f);
                            state.m_rng[v3039] = v3200;
                            const size_t v3222 = state.m_graph.m_size[v3039];
                            const bool v3223 = (v3222 < 2047);
                            if (v3223)
                            {
                                const size_t v3224 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                                const size_t v3225 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                                const size_t v3226 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                                const double v3227 = static_cast<double>(v3214);
                                const bool v3228 = true;
                                const size_t v3229 = (static_cast<size_t>(v3222) + static_cast<size_t>(1));
                                state.m_graph.m_size[v3039] = v3229;
                                state.m_graph.m_lookup[v3039][v3224] = v3222;
                                state.m_graph.m_bins[v3039][v3222] = v3225;
                                state.m_graph.m_roots[v3039][v3222] = v3226;
                                state.m_graph.m_deltas[v3039][v3222] = v3227;
                                state.m_graph.m_small[v3039][v3222] = v3228;
                            }
                            else
                            {
                            }

                        }
                        else
                        {
                            if (v3199 == 1u)
                            {
                                const size_t v3263 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                                const float v3265 = state.m_previousMagnitude[v3263][v3039];
                                const size_t v3266 = (static_cast<size_t>(v3130) + static_cast<size_t>(2047));
                                const size_t v3267 = state.m_queue.m_size;
                                const bool v3268 = (v3267 < 4096);
                                if (v3268)
                                {
                                    state.m_queue.Push(v3265, v3266);
                                }
                                else
                                {
                                }

                            }
                            else
                            {
                                const size_t v3302 = (static_cast<size_t>(v3130) + static_cast<size_t>(1));
                                const float v3304 = state.m_previousMagnitude[v3302][v3039];
                                const size_t v3305 = (static_cast<size_t>(v3130) + static_cast<size_t>(2047));
                                const size_t v3306 = state.m_queue.m_size;
                                const bool v3307 = (v3306 < 4096);
                                if (v3307)
                                {
                                    state.m_queue.Push(v3304, v3305);
                                }
                                else
                                {
                                }

                            }

                        }

                    }

                    struct loop_v3308_Type
                    {
                    };

                    [[maybe_unused]] loop_v3308_Type loop_v3308;
                    for (std::size_t v3309 = 0; v3309 < 4094; ++v3309)
                    {
                        [[maybe_unused]] const auto v3310 = state.m_queue.TryPop();
                        bool v3315;
                        size_t v3316;
                        bool v3317;
                        if (v3310.m_present)
                        {
                            const bool v3311 = (2047 <= v3310.m_value.m_payload);
                            size_t v3313;
                            bool v3314;
                            if (v3311)
                            {
                                const size_t v3312 = (static_cast<size_t>(v3310.m_value.m_payload) - static_cast<size_t>(2047));
                                v3313 = v3312;
                                v3314 = true;
                            }
                            else
                            {
                                v3313 = v3310.m_value.m_payload;
                                v3314 = false;
                            }

                            v3315 = true;
                            v3316 = v3313;
                            v3317 = v3314;
                        }
                        else
                        {
                            v3315 = false;
                            v3316 = size_t{};
                            v3317 = bool{};
                        }

                        bool v3797;
                        if (v3315)
                        {
                            const bool v3319 = (v3317 == true);
                            if (v3319)
                            {
                                const size_t v3328 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                const size_t v3329 = state.m_graph.m_lookup[v3039][v3328];
                                const size_t v3330 = state.m_graph.m_size[v3039];
                                const bool v3331 = (v3329 < v3330);
                                bool v3332;
                                if (v3331)
                                {
                                    v3332 = true;
                                }
                                else
                                {
                                    v3332 = false;
                                }

                                bool v3338;
                                if (v3332)
                                {
                                    const size_t v3334 = state.m_graph.m_bins[v3039][v3329];
                                    const size_t v3335 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                    const bool v3336 = (v3334 == v3335);
                                    bool v3337;
                                    if (v3336)
                                    {
                                        v3337 = true;
                                    }
                                    else
                                    {
                                        v3337 = false;
                                    }

                                    v3338 = v3337;
                                }
                                else
                                {
                                    v3338 = false;
                                }

                                const bool v3339 = (v3338 == true);
                                if (v3339)
                                {
                                }
                                else
                                {
                                    const size_t v3373 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                    const double v3375 = state.m_omega[v3373][v3039];
                                    const size_t v3383 = state.m_graph.m_size[v3039];
                                    const bool v3384 = (v3383 < 2047);
                                    if (v3384)
                                    {
                                        const size_t v3385 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const size_t v3386 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const size_t v3387 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const double v3388 = (v3375 * 0x10000000000000p-42);
                                        const bool v3389 = false;
                                        const size_t v3390 = (static_cast<size_t>(v3383) + static_cast<size_t>(1));
                                        state.m_graph.m_size[v3039] = v3390;
                                        state.m_graph.m_lookup[v3039][v3385] = v3383;
                                        state.m_graph.m_bins[v3039][v3383] = v3386;
                                        state.m_graph.m_roots[v3039][v3383] = v3387;
                                        state.m_graph.m_deltas[v3039][v3383] = v3388;
                                        state.m_graph.m_small[v3039][v3383] = v3389;
                                    }
                                    else
                                    {
                                    }

                                    const size_t v3424 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                    const float v3426 = state.m_analysisMagnitude[v3424][v3039];
                                    const size_t v3427 = state.m_queue.m_size;
                                    const bool v3428 = (v3427 < 4096);
                                    if (v3428)
                                    {
                                        state.m_queue.Push(v3426, v3316);
                                    }
                                    else
                                    {
                                    }

                                }

                            }
                            else
                            {
                                const size_t v3429 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                const bool v3430 = (v3429 < 2047);
                                bool v3431;
                                size_t v3432;
                                if (v3430)
                                {
                                    v3431 = true;
                                    v3432 = v3429;
                                }
                                else
                                {
                                    v3431 = false;
                                    v3432 = size_t{};
                                }

                                if (v3431)
                                {
                                    const size_t v3441 = (static_cast<size_t>(v3432) + static_cast<size_t>(1));
                                    const size_t v3442 = state.m_graph.m_lookup[v3039][v3441];
                                    const size_t v3443 = state.m_graph.m_size[v3039];
                                    const bool v3444 = (v3442 < v3443);
                                    bool v3445;
                                    if (v3444)
                                    {
                                        v3445 = true;
                                    }
                                    else
                                    {
                                        v3445 = false;
                                    }

                                    bool v3451;
                                    if (v3445)
                                    {
                                        const size_t v3447 = state.m_graph.m_bins[v3039][v3442];
                                        const size_t v3448 = (static_cast<size_t>(v3432) + static_cast<size_t>(1));
                                        const bool v3449 = (v3447 == v3448);
                                        bool v3450;
                                        if (v3449)
                                        {
                                            v3450 = true;
                                        }
                                        else
                                        {
                                            v3450 = false;
                                        }

                                        v3451 = v3450;
                                    }
                                    else
                                    {
                                        v3451 = false;
                                    }

                                    const bool v3452 = (v3451 == true);
                                    if (v3452)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v3462 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const size_t v3463 = state.m_graph.m_lookup[v3039][v3462];
                                        const size_t v3464 = state.m_graph.m_roots[v3039][v3463];
                                        const bool v3465 = (0 < v3464);
                                        size_t v3472;
                                        if (v3465)
                                        {
                                            const size_t v3468 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                            const size_t v3469 = state.m_graph.m_lookup[v3039][v3468];
                                            const size_t v3470 = state.m_graph.m_roots[v3039][v3469];
                                            const size_t v3471 = (static_cast<size_t>(v3470) - static_cast<size_t>(1));
                                            v3472 = v3471;
                                        }
                                        else
                                        {
                                            v3472 = 0;
                                        }

                                        const size_t v3475 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const size_t v3476 = state.m_graph.m_lookup[v3039][v3475];
                                        const double v3477 = state.m_graph.m_deltas[v3039][v3476];
                                        const size_t v3516 = (static_cast<size_t>(v3432) + static_cast<size_t>(1));
                                        const float v3518 = state.m_analysisPhase[v3516][v3039];
                                        const size_t v3552 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const float v3554 = state.m_analysisPhase[v3552][v3039];
                                        const float v3555 = (v3518 - v3554);
                                        const double v3556 = static_cast<double>(v3555);
                                        const bool v3557 = (v3472 == v3316);
                                        const bool v3558 = (v3557 == true);
                                        double v3560;
                                        if (v3558)
                                        {
                                            v3560 = v3556;
                                        }
                                        else
                                        {
                                            const double v3559 = (v3556 + v3477);
                                            v3560 = v3559;
                                        }

                                        const size_t v3568 = state.m_graph.m_size[v3039];
                                        const bool v3569 = (v3568 < 2047);
                                        if (v3569)
                                        {
                                            const size_t v3570 = (static_cast<size_t>(v3432) + static_cast<size_t>(1));
                                            const size_t v3571 = (static_cast<size_t>(v3432) + static_cast<size_t>(1));
                                            const size_t v3572 = (static_cast<size_t>(v3472) + static_cast<size_t>(1));
                                            const bool v3573 = false;
                                            const size_t v3574 = (static_cast<size_t>(v3568) + static_cast<size_t>(1));
                                            state.m_graph.m_size[v3039] = v3574;
                                            state.m_graph.m_lookup[v3039][v3570] = v3568;
                                            state.m_graph.m_bins[v3039][v3568] = v3571;
                                            state.m_graph.m_roots[v3039][v3568] = v3572;
                                            state.m_graph.m_deltas[v3039][v3568] = v3560;
                                            state.m_graph.m_small[v3039][v3568] = v3573;
                                        }
                                        else
                                        {
                                        }

                                        const size_t v3608 = (static_cast<size_t>(v3432) + static_cast<size_t>(1));
                                        const float v3610 = state.m_analysisMagnitude[v3608][v3039];
                                        const size_t v3611 = state.m_queue.m_size;
                                        const bool v3612 = (v3611 < 4096);
                                        if (v3612)
                                        {
                                            state.m_queue.Push(v3610, v3432);
                                        }
                                        else
                                        {
                                        }

                                    }

                                }
                                else
                                {
                                }

                                const bool v3613 = (0 < v3316);
                                bool v3615;
                                size_t v3616;
                                if (v3613)
                                {
                                    const size_t v3614 = (static_cast<size_t>(v3316) - static_cast<size_t>(1));
                                    v3615 = true;
                                    v3616 = v3614;
                                }
                                else
                                {
                                    v3615 = false;
                                    v3616 = size_t{};
                                }

                                if (v3615)
                                {
                                    const size_t v3625 = (static_cast<size_t>(v3616) + static_cast<size_t>(1));
                                    const size_t v3626 = state.m_graph.m_lookup[v3039][v3625];
                                    const size_t v3627 = state.m_graph.m_size[v3039];
                                    const bool v3628 = (v3626 < v3627);
                                    bool v3629;
                                    if (v3628)
                                    {
                                        v3629 = true;
                                    }
                                    else
                                    {
                                        v3629 = false;
                                    }

                                    bool v3635;
                                    if (v3629)
                                    {
                                        const size_t v3631 = state.m_graph.m_bins[v3039][v3626];
                                        const size_t v3632 = (static_cast<size_t>(v3616) + static_cast<size_t>(1));
                                        const bool v3633 = (v3631 == v3632);
                                        bool v3634;
                                        if (v3633)
                                        {
                                            v3634 = true;
                                        }
                                        else
                                        {
                                            v3634 = false;
                                        }

                                        v3635 = v3634;
                                    }
                                    else
                                    {
                                        v3635 = false;
                                    }

                                    const bool v3636 = (v3635 == true);
                                    if (v3636)
                                    {
                                    }
                                    else
                                    {
                                        const size_t v3646 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const size_t v3647 = state.m_graph.m_lookup[v3039][v3646];
                                        const size_t v3648 = state.m_graph.m_roots[v3039][v3647];
                                        const bool v3649 = (0 < v3648);
                                        size_t v3656;
                                        if (v3649)
                                        {
                                            const size_t v3652 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                            const size_t v3653 = state.m_graph.m_lookup[v3039][v3652];
                                            const size_t v3654 = state.m_graph.m_roots[v3039][v3653];
                                            const size_t v3655 = (static_cast<size_t>(v3654) - static_cast<size_t>(1));
                                            v3656 = v3655;
                                        }
                                        else
                                        {
                                            v3656 = 0;
                                        }

                                        const size_t v3659 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const size_t v3660 = state.m_graph.m_lookup[v3039][v3659];
                                        const double v3661 = state.m_graph.m_deltas[v3039][v3660];
                                        const size_t v3700 = (static_cast<size_t>(v3616) + static_cast<size_t>(1));
                                        const float v3702 = state.m_analysisPhase[v3700][v3039];
                                        const size_t v3736 = (static_cast<size_t>(v3316) + static_cast<size_t>(1));
                                        const float v3738 = state.m_analysisPhase[v3736][v3039];
                                        const float v3739 = (v3702 - v3738);
                                        const double v3740 = static_cast<double>(v3739);
                                        const bool v3741 = (v3656 == v3316);
                                        const bool v3742 = (v3741 == true);
                                        double v3744;
                                        if (v3742)
                                        {
                                            v3744 = v3740;
                                        }
                                        else
                                        {
                                            const double v3743 = (v3740 + v3661);
                                            v3744 = v3743;
                                        }

                                        const size_t v3752 = state.m_graph.m_size[v3039];
                                        const bool v3753 = (v3752 < 2047);
                                        if (v3753)
                                        {
                                            const size_t v3754 = (static_cast<size_t>(v3616) + static_cast<size_t>(1));
                                            const size_t v3755 = (static_cast<size_t>(v3616) + static_cast<size_t>(1));
                                            const size_t v3756 = (static_cast<size_t>(v3656) + static_cast<size_t>(1));
                                            const bool v3757 = false;
                                            const size_t v3758 = (static_cast<size_t>(v3752) + static_cast<size_t>(1));
                                            state.m_graph.m_size[v3039] = v3758;
                                            state.m_graph.m_lookup[v3039][v3754] = v3752;
                                            state.m_graph.m_bins[v3039][v3752] = v3755;
                                            state.m_graph.m_roots[v3039][v3752] = v3756;
                                            state.m_graph.m_deltas[v3039][v3752] = v3744;
                                            state.m_graph.m_small[v3039][v3752] = v3757;
                                        }
                                        else
                                        {
                                        }

                                        const size_t v3792 = (static_cast<size_t>(v3616) + static_cast<size_t>(1));
                                        const float v3794 = state.m_analysisMagnitude[v3792][v3039];
                                        const size_t v3795 = state.m_queue.m_size;
                                        const bool v3796 = (v3795 < 4096);
                                        if (v3796)
                                        {
                                            state.m_queue.Push(v3794, v3616);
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

                            v3797 = false;
                        }
                        else
                        {
                            v3797 = true;
                        }

                        if (v3797)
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
                    const size_t v3798 = input.m_frame.m_count;
                    struct loop_v3799_Type
                    {
                    };

                    [[maybe_unused]] loop_v3799_Type loop_v3799;
                    for (std::size_t v3800 = 0; v3800 < v3798; ++v3800)
                    {
                        struct loop_v3801_Type
                        {
                        };

                        [[maybe_unused]] loop_v3801_Type loop_v3801;
                        for (std::size_t v3802 = 0; v3802 < 2047; ++v3802)
                        {
                            const size_t v3805 = (static_cast<size_t>(v3802) + static_cast<size_t>(1));
                            const float v3807 = state.m_previousTransform.m_analysis.m_real[v3805][v3800];
                            const size_t v3808 = (static_cast<size_t>(v3802) + static_cast<size_t>(1));
                            const float v3810 = state.m_previousTransform.m_analysis.m_imag[v3808][v3800];
                            const float v3811 = (v3807 * v3807);
                            const float v3812 = (v3810 * v3810);
                            const float v3813 = (v3811 + v3812);
                            const float v3814 = std::sqrt(v3813);
                            const float v3815 = static_cast<float>(static_cast<double>(Math::ATan2(v3810, v3807)) / 0x1921FB54442D18p-50);
                            const size_t v3816 = (static_cast<size_t>(v3802) + static_cast<size_t>(1));
                            const size_t v3817 = (static_cast<size_t>(v3802) + static_cast<size_t>(1));
                            state.m_previousMagnitude[v3816][v3800] = v3814;
                            state.m_previousPhase[v3817][v3800] = v3815;
                        }

                    }

                }
                else
                {
                    if (input.m_frame.m_stage == 3u)
                    {
                        const size_t v3818 = input.m_frame.m_count;
                        struct loop_v3819_Type
                        {
                        };

                        [[maybe_unused]] loop_v3819_Type loop_v3819;
                        for (std::size_t v3820 = 0; v3820 < v3818; ++v3820)
                        {
                            struct loop_v3821_Type
                            {
                            };

                            [[maybe_unused]] loop_v3821_Type loop_v3821;
                            for (std::size_t v3822 = 0; v3822 < 2047; ++v3822)
                            {
                                const size_t v3825 = (static_cast<size_t>(v3822) + static_cast<size_t>(1));
                                const float v3827 = state.m_transform.m_analysis.m_real[v3825][v3820];
                                const size_t v3828 = (static_cast<size_t>(v3822) + static_cast<size_t>(1));
                                const float v3830 = state.m_transform.m_analysis.m_imag[v3828][v3820];
                                const float v3831 = (v3827 * v3827);
                                const float v3832 = (v3830 * v3830);
                                const float v3833 = (v3831 + v3832);
                                const float v3834 = std::sqrt(v3833);
                                const float v3835 = static_cast<float>(static_cast<double>(Math::ATan2(v3830, v3827)) / 0x1921FB54442D18p-50);
                                const size_t v3836 = (static_cast<size_t>(v3822) + static_cast<size_t>(1));
                                const size_t v3837 = (static_cast<size_t>(v3822) + static_cast<size_t>(1));
                                state.m_previousMagnitude[v3836][v3820] = v3834;
                                state.m_previousPhase[v3837][v3820] = v3835;
                            }

                        }

                    }
                    else
                    {
                        if (input.m_frame.m_stage == 4u)
                        {
                            const size_t v3838 = input.m_frame.m_count;
                            struct loop_v3839_Type
                            {
                            };

                            [[maybe_unused]] loop_v3839_Type loop_v3839;
                            for (std::size_t v3840 = 0; v3840 < v3838; ++v3840)
                            {
                                const float v3874 = state.m_slew[v3840];
                                const bool v3875 = (0x800000p-24f <= v3874);
                                if (v3875)
                                {
                                    struct loop_v3876_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v3876_Type loop_v3876;
                                    for (std::size_t v3877 = 0; v3877 < 2047; ++v3877)
                                    {
                                        const size_t v3880 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const float v3882 = state.m_transform.m_analysis.m_real[v3880][v3840];
                                        const size_t v3883 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const float v3885 = state.m_transform.m_analysis.m_imag[v3883][v3840];
                                        const float v3886 = (v3882 * v3882);
                                        const float v3887 = (v3885 * v3885);
                                        const float v3888 = (v3886 + v3887);
                                        const float v3889 = std::sqrt(v3888);
                                        const float v3890 = static_cast<float>(static_cast<double>(Math::ATan2(v3885, v3882)) / 0x1921FB54442D18p-50);
                                        const size_t v3924 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const float v3926 = state.m_previousPhase[v3924][v3840];
                                        const size_t v3927 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const size_t v3928 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const size_t v3929 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const size_t v3930 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const float v3931 = static_cast<float>(v3930);
                                        const float v3932 = (v3931 / 0x800000p-11f);
                                        const double v3933 = static_cast<double>(v3932);
                                        const double v3934 = static_cast<double>(v3890);
                                        const double v3935 = static_cast<double>(v3926);
                                        const double v3936 = (v3934 - v3935);
                                        const double v3937 = (v3933 * 0x10000000000000p-42);
                                        const double v3938 = (v3936 - v3937);
                                        const double v3939 = std::floor(v3938);
                                        const double v3940 = (v3938 - v3939);
                                        const bool v3941 = (0x10000000000000p-53 < v3940);
                                        double v3943;
                                        if (v3941)
                                        {
                                            const double v3942 = (v3940 - 1.0);
                                            v3943 = v3942;
                                        }
                                        else
                                        {
                                            v3943 = v3940;
                                        }

                                        const double v3944 = (v3943 / 0x10000000000000p-42);
                                        const double v3945 = (v3944 + v3933);
                                        state.m_analysisMagnitude[v3927][v3840] = v3889;
                                        state.m_analysisPhase[v3928][v3840] = v3890;
                                        state.m_omega[v3929][v3840] = v3945;
                                        const size_t v3979 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const float v3981 = state.m_synthesisMagnitude[v3979][v3840];
                                        const size_t v3982 = (static_cast<size_t>(v3877) + static_cast<size_t>(1));
                                        const bool v3983 = (v3981 < v3889);
                                        float v3987;
                                        if (v3983)
                                        {
                                            const float v3984 = (v3889 - v3981);
                                            const float v3985 = (v3984 * 1.0f);
                                            const float v3986 = (v3981 + v3985);
                                            v3987 = v3986;
                                        }
                                        else
                                        {
                                            v3987 = v3889;
                                        }

                                        state.m_synthesisMagnitude[v3982][v3840] = v3987;
                                    }

                                }
                                else
                                {
                                    const bool v3988 = (v3874 < 0xff7ceep-25f);
                                    float v3989;
                                    if (v3988)
                                    {
                                        v3989 = v3874;
                                    }
                                    else
                                    {
                                        v3989 = 0xff7ceep-25f;
                                    }

                                    const float v3990 = (v3989 * 0xc90fdbp-21f);
                                    const bool v3991 = (v3990 <= 0xcccccdp-28f);
                                    float v4033;
                                    if (v3991)
                                    {
                                        const float v3992 = (-1.0f);
                                        const float v3993 = (v3992 / 0xc00000p-19f);
                                        const float v3994 = (v3993 * v3990);
                                        const float v3995 = (1.0f / 0xc00000p-21f);
                                        const float v3996 = (v3994 + v3995);
                                        const float v3997 = (v3996 * v3990);
                                        const float v3998 = (v3997 - 0x800000p-24f);
                                        const float v3999 = (v3998 * v3990);
                                        const float v4000 = (v3999 + 1.0f);
                                        const float v4001 = (v3990 * v4000);
                                        v4033 = v4001;
                                    }
                                    else
                                    {
                                        const float v4002 = (v3990 * 0x800000p-26f);
                                        const float v4003 = (-1.0f);
                                        const float v4004 = (v4003 / 0xb40000p-14f);
                                        const float v4005 = (v4004 * v4002);
                                        const float v4006 = (1.0f / 0xf00000p-17f);
                                        const float v4007 = (v4005 + v4006);
                                        const float v4008 = (v4007 * v4002);
                                        const float v4009 = (1.0f / 0xc00000p-19f);
                                        const float v4010 = (v4008 - v4009);
                                        const float v4011 = (v4010 * v4002);
                                        const float v4012 = (1.0f / 0xc00000p-21f);
                                        const float v4013 = (v4011 + v4012);
                                        const float v4014 = (v4013 * v4002);
                                        const float v4015 = (v4014 - 0x800000p-24f);
                                        const float v4016 = (v4015 * v4002);
                                        const float v4017 = (v4016 + 1.0f);
                                        const float v4018 = (v4002 * v4017);
                                        const float v4019 = (0x800000p-22f - v4018);
                                        const float v4020 = (v4018 * v4019);
                                        const float v4021 = (0x800000p-22f - v4018);
                                        const float v4022 = (v4018 * v4021);
                                        const float v4023 = (0x800000p-22f - v4022);
                                        const float v4024 = (v4020 * v4023);
                                        const float v4025 = (0x800000p-22f - v4018);
                                        const float v4026 = (v4018 * v4025);
                                        const float v4027 = (0x800000p-22f - v4018);
                                        const float v4028 = (v4018 * v4027);
                                        const float v4029 = (0x800000p-22f - v4028);
                                        const float v4030 = (v4026 * v4029);
                                        const float v4031 = (0x800000p-22f - v4030);
                                        const float v4032 = (v4024 * v4031);
                                        v4033 = v4032;
                                    }

                                    struct loop_v4034_Type
                                    {
                                    };

                                    [[maybe_unused]] loop_v4034_Type loop_v4034;
                                    for (std::size_t v4035 = 0; v4035 < 2047; ++v4035)
                                    {
                                        const size_t v4038 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const float v4040 = state.m_transform.m_analysis.m_real[v4038][v3840];
                                        const size_t v4041 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const float v4043 = state.m_transform.m_analysis.m_imag[v4041][v3840];
                                        const float v4044 = (v4040 * v4040);
                                        const float v4045 = (v4043 * v4043);
                                        const float v4046 = (v4044 + v4045);
                                        const float v4047 = std::sqrt(v4046);
                                        const float v4048 = static_cast<float>(static_cast<double>(Math::ATan2(v4043, v4040)) / 0x1921FB54442D18p-50);
                                        const size_t v4082 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const float v4084 = state.m_previousPhase[v4082][v3840];
                                        const size_t v4085 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const size_t v4086 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const size_t v4087 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const size_t v4088 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const float v4089 = static_cast<float>(v4088);
                                        const float v4090 = (v4089 / 0x800000p-11f);
                                        const double v4091 = static_cast<double>(v4090);
                                        const double v4092 = static_cast<double>(v4048);
                                        const double v4093 = static_cast<double>(v4084);
                                        const double v4094 = (v4092 - v4093);
                                        const double v4095 = (v4091 * 0x10000000000000p-42);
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
                                        const double v4103 = (v4102 + v4091);
                                        state.m_analysisMagnitude[v4085][v3840] = v4047;
                                        state.m_analysisPhase[v4086][v3840] = v4048;
                                        state.m_omega[v4087][v3840] = v4103;
                                        const size_t v4137 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const float v4139 = state.m_synthesisMagnitude[v4137][v3840];
                                        const size_t v4140 = (static_cast<size_t>(v4035) + static_cast<size_t>(1));
                                        const bool v4141 = (v4139 < v4047);
                                        float v4145;
                                        if (v4141)
                                        {
                                            const float v4142 = (v4047 - v4139);
                                            const float v4143 = (v4142 * v4033);
                                            const float v4144 = (v4139 + v4143);
                                            v4145 = v4144;
                                        }
                                        else
                                        {
                                            v4145 = v4047;
                                        }

                                        state.m_synthesisMagnitude[v4140][v3840] = v4145;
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
                                        const float v4186 = state.m_analysisMagnitude[v4184][v4148];
                                        const size_t v4187 = (static_cast<size_t>(v4150) + static_cast<size_t>(1));
                                        const float v4189 = state.m_analysisPhase[v4187][v4148];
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
                                        const float v4230 = state.m_analysisMagnitude[v4228][v4194];
                                        const size_t v4231 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const float v4233 = state.m_analysisPhase[v4231][v4194];
                                        const size_t v4267 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const float v4269 = state.m_previousPhase[v4267][v4194];
                                        const size_t v4270 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const size_t v4271 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const size_t v4272 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const size_t v4273 = (static_cast<size_t>(input.m_frame.m_bin) + static_cast<size_t>(1));
                                        const float v4274 = static_cast<float>(v4273);
                                        const float v4275 = (v4274 / 0x800000p-11f);
                                        const double v4276 = static_cast<double>(v4275);
                                        const double v4277 = static_cast<double>(v4233);
                                        const double v4278 = static_cast<double>(v4269);
                                        const double v4279 = (v4277 - v4278);
                                        const double v4280 = (v4276 * 0x10000000000000p-42);
                                        const double v4281 = (v4279 - v4280);
                                        const double v4282 = std::floor(v4281);
                                        const double v4283 = (v4281 - v4282);
                                        const bool v4284 = (0x10000000000000p-53 < v4283);
                                        double v4286;
                                        if (v4284)
                                        {
                                            const double v4285 = (v4283 - 1.0);
                                            v4286 = v4285;
                                        }
                                        else
                                        {
                                            v4286 = v4283;
                                        }

                                        const double v4287 = (v4286 / 0x10000000000000p-42);
                                        const double v4288 = (v4287 + v4276);
                                        state.m_analysisMagnitude[v4270][v4194] = v4230;
                                        state.m_analysisPhase[v4271][v4194] = v4233;
                                        state.m_omega[v4272][v4194] = v4288;
                                    }

                                }
                                else
                                {
                                    if (input.m_frame.m_stage == 7u)
                                    {
                                        const size_t v4289 = input.m_frame.m_count;
                                        struct loop_v4290_Type
                                        {
                                        };

                                        [[maybe_unused]] loop_v4290_Type loop_v4290;
                                        for (std::size_t v4291 = 0; v4291 < v4289; ++v4291)
                                        {
                                            struct loop_v4292_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4292_Type loop_v4292;
                                            for (std::size_t v4293 = 0; v4293 < 2048; ++v4293)
                                            {
                                                const float v4294 = 0.0f;
                                                const float v4295 = 0.0f;
                                                const float v4296 = 0.0f;
                                                const float v4297 = 0.0f;
                                                const double v4298 = 0.0;
                                                state.m_analysisMagnitude[v4293][v4291] = v4294;
                                                state.m_previousMagnitude[v4293][v4291] = v4295;
                                                state.m_analysisPhase[v4293][v4291] = v4296;
                                                state.m_previousPhase[v4293][v4291] = v4297;
                                                state.m_omega[v4293][v4291] = v4298;
                                            }

                                            struct loop_v4299_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4299_Type loop_v4299;
                                            for (std::size_t v4300 = 0; v4300 < 3; ++v4300)
                                            {
                                                struct loop_v4301_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4301_Type loop_v4301;
                                                for (std::size_t v4302 = 0; v4302 < 2048; ++v4302)
                                                {
                                                    const double v4303 = 0.0;
                                                    state.m_oscillatorPhase[v4300][v4302][v4291] = v4303;
                                                }

                                            }

                                            struct loop_v4304_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4304_Type loop_v4304;
                                            for (std::size_t v4305 = 0; v4305 < 2048; ++v4305)
                                            {
                                                const unsigned v4306 = 0u;
                                                state.m_graph.m_gates[v4291][v4305] = v4306;
                                            }

                                            const size_t v4307 = 0;
                                            state.m_graph.m_size[v4291] = v4307;
                                        }

                                    }
                                    else
                                    {
                                        if (input.m_frame.m_stage == 8u)
                                        {
                                            struct loop_v4308_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4308_Type loop_v4308;
                                            for (std::size_t v4309 = 0; v4309 < 2048; ++v4309)
                                            {
                                                const size_t v4310 = input.m_frame.m_lane;
                                                const float v4311 = 0.0f;
                                                const size_t v4312 = input.m_frame.m_lane;
                                                const float v4313 = 0.0f;
                                                const size_t v4314 = input.m_frame.m_lane;
                                                const float v4315 = 0.0f;
                                                const size_t v4316 = input.m_frame.m_lane;
                                                const float v4317 = 0.0f;
                                                const size_t v4318 = input.m_frame.m_lane;
                                                const double v4319 = 0.0;
                                                state.m_analysisMagnitude[v4309][v4310] = v4311;
                                                state.m_previousMagnitude[v4309][v4312] = v4313;
                                                state.m_analysisPhase[v4309][v4314] = v4315;
                                                state.m_previousPhase[v4309][v4316] = v4317;
                                                state.m_omega[v4309][v4318] = v4319;
                                            }

                                            struct loop_v4320_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4320_Type loop_v4320;
                                            for (std::size_t v4321 = 0; v4321 < 3; ++v4321)
                                            {
                                                struct loop_v4322_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4322_Type loop_v4322;
                                                for (std::size_t v4323 = 0; v4323 < 2048; ++v4323)
                                                {
                                                    const size_t v4324 = input.m_frame.m_lane;
                                                    const double v4325 = 0.0;
                                                    state.m_oscillatorPhase[v4321][v4323][v4324] = v4325;
                                                }

                                            }

                                            struct loop_v4326_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4326_Type loop_v4326;
                                            for (std::size_t v4327 = 0; v4327 < 2048; ++v4327)
                                            {
                                                const size_t v4328 = input.m_frame.m_lane;
                                                const unsigned v4329 = 0u;
                                                state.m_graph.m_gates[v4328][v4327] = v4329;
                                            }

                                            const size_t v4330 = input.m_frame.m_lane;
                                            const size_t v4331 = 0;
                                            state.m_graph.m_size[v4330] = v4331;
                                            struct loop_v4332_Type
                                            {
                                            };

                                            [[maybe_unused]] loop_v4332_Type loop_v4332;
                                            for (std::size_t v4333 = 0; v4333 < 2048; ++v4333)
                                            {
                                                const size_t v4334 = input.m_frame.m_lane;
                                                const float v4335 = 0.0f;
                                                state.m_synthesisMagnitude[v4333][v4334] = v4335;
                                            }

                                            const size_t v4336 = input.m_frame.m_lane;
                                            const float v4337 = 0.0f;
                                            state.m_slew[v4336] = v4337;
                                        }
                                        else
                                        {
                                            if (input.m_frame.m_stage == 9u)
                                            {
                                                const size_t v4338 = input.m_frame.m_count;
                                                struct loop_v4339_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4339_Type loop_v4339;
                                                for (std::size_t v4340 = 0; v4340 < v4338; ++v4340)
                                                {
                                                    const float v4341 = input.m_slewUp[v4340];
                                                    state.m_slew[v4340] = v4341;
                                                }

                                                state.m_transform.FFT();
                                                const size_t v4342 = input.m_frame.m_count;
                                                struct loop_v4343_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4343_Type loop_v4343;
                                                for (std::size_t v4344 = 0; v4344 < v4342; ++v4344)
                                                {
                                                    const float v4378 = state.m_slew[v4344];
                                                    const bool v4379 = (0x800000p-24f <= v4378);
                                                    if (v4379)
                                                    {
                                                        struct loop_v4380_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v4380_Type loop_v4380;
                                                        for (std::size_t v4381 = 0; v4381 < 2047; ++v4381)
                                                        {
                                                            const size_t v4384 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const float v4386 = state.m_transform.m_analysis.m_real[v4384][v4344];
                                                            const size_t v4387 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const float v4389 = state.m_transform.m_analysis.m_imag[v4387][v4344];
                                                            const float v4390 = (v4386 * v4386);
                                                            const float v4391 = (v4389 * v4389);
                                                            const float v4392 = (v4390 + v4391);
                                                            const float v4393 = std::sqrt(v4392);
                                                            const float v4394 = static_cast<float>(static_cast<double>(Math::ATan2(v4389, v4386)) / 0x1921FB54442D18p-50);
                                                            const size_t v4428 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const float v4430 = state.m_previousPhase[v4428][v4344];
                                                            const size_t v4431 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const size_t v4432 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const size_t v4433 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const size_t v4434 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const float v4435 = static_cast<float>(v4434);
                                                            const float v4436 = (v4435 / 0x800000p-11f);
                                                            const double v4437 = static_cast<double>(v4436);
                                                            const double v4438 = static_cast<double>(v4394);
                                                            const double v4439 = static_cast<double>(v4430);
                                                            const double v4440 = (v4438 - v4439);
                                                            const double v4441 = (v4437 * 0x10000000000000p-42);
                                                            const double v4442 = (v4440 - v4441);
                                                            const double v4443 = std::floor(v4442);
                                                            const double v4444 = (v4442 - v4443);
                                                            const bool v4445 = (0x10000000000000p-53 < v4444);
                                                            double v4447;
                                                            if (v4445)
                                                            {
                                                                const double v4446 = (v4444 - 1.0);
                                                                v4447 = v4446;
                                                            }
                                                            else
                                                            {
                                                                v4447 = v4444;
                                                            }

                                                            const double v4448 = (v4447 / 0x10000000000000p-42);
                                                            const double v4449 = (v4448 + v4437);
                                                            state.m_analysisMagnitude[v4431][v4344] = v4393;
                                                            state.m_analysisPhase[v4432][v4344] = v4394;
                                                            state.m_omega[v4433][v4344] = v4449;
                                                            const size_t v4483 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const float v4485 = state.m_synthesisMagnitude[v4483][v4344];
                                                            const size_t v4486 = (static_cast<size_t>(v4381) + static_cast<size_t>(1));
                                                            const bool v4487 = (v4485 < v4393);
                                                            float v4491;
                                                            if (v4487)
                                                            {
                                                                const float v4488 = (v4393 - v4485);
                                                                const float v4489 = (v4488 * 1.0f);
                                                                const float v4490 = (v4485 + v4489);
                                                                v4491 = v4490;
                                                            }
                                                            else
                                                            {
                                                                v4491 = v4393;
                                                            }

                                                            state.m_synthesisMagnitude[v4486][v4344] = v4491;
                                                        }

                                                    }
                                                    else
                                                    {
                                                        const bool v4492 = (v4378 < 0xff7ceep-25f);
                                                        float v4493;
                                                        if (v4492)
                                                        {
                                                            v4493 = v4378;
                                                        }
                                                        else
                                                        {
                                                            v4493 = 0xff7ceep-25f;
                                                        }

                                                        const float v4494 = (v4493 * 0xc90fdbp-21f);
                                                        const bool v4495 = (v4494 <= 0xcccccdp-28f);
                                                        float v4537;
                                                        if (v4495)
                                                        {
                                                            const float v4496 = (-1.0f);
                                                            const float v4497 = (v4496 / 0xc00000p-19f);
                                                            const float v4498 = (v4497 * v4494);
                                                            const float v4499 = (1.0f / 0xc00000p-21f);
                                                            const float v4500 = (v4498 + v4499);
                                                            const float v4501 = (v4500 * v4494);
                                                            const float v4502 = (v4501 - 0x800000p-24f);
                                                            const float v4503 = (v4502 * v4494);
                                                            const float v4504 = (v4503 + 1.0f);
                                                            const float v4505 = (v4494 * v4504);
                                                            v4537 = v4505;
                                                        }
                                                        else
                                                        {
                                                            const float v4506 = (v4494 * 0x800000p-26f);
                                                            const float v4507 = (-1.0f);
                                                            const float v4508 = (v4507 / 0xb40000p-14f);
                                                            const float v4509 = (v4508 * v4506);
                                                            const float v4510 = (1.0f / 0xf00000p-17f);
                                                            const float v4511 = (v4509 + v4510);
                                                            const float v4512 = (v4511 * v4506);
                                                            const float v4513 = (1.0f / 0xc00000p-19f);
                                                            const float v4514 = (v4512 - v4513);
                                                            const float v4515 = (v4514 * v4506);
                                                            const float v4516 = (1.0f / 0xc00000p-21f);
                                                            const float v4517 = (v4515 + v4516);
                                                            const float v4518 = (v4517 * v4506);
                                                            const float v4519 = (v4518 - 0x800000p-24f);
                                                            const float v4520 = (v4519 * v4506);
                                                            const float v4521 = (v4520 + 1.0f);
                                                            const float v4522 = (v4506 * v4521);
                                                            const float v4523 = (0x800000p-22f - v4522);
                                                            const float v4524 = (v4522 * v4523);
                                                            const float v4525 = (0x800000p-22f - v4522);
                                                            const float v4526 = (v4522 * v4525);
                                                            const float v4527 = (0x800000p-22f - v4526);
                                                            const float v4528 = (v4524 * v4527);
                                                            const float v4529 = (0x800000p-22f - v4522);
                                                            const float v4530 = (v4522 * v4529);
                                                            const float v4531 = (0x800000p-22f - v4522);
                                                            const float v4532 = (v4522 * v4531);
                                                            const float v4533 = (0x800000p-22f - v4532);
                                                            const float v4534 = (v4530 * v4533);
                                                            const float v4535 = (0x800000p-22f - v4534);
                                                            const float v4536 = (v4528 * v4535);
                                                            v4537 = v4536;
                                                        }

                                                        struct loop_v4538_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v4538_Type loop_v4538;
                                                        for (std::size_t v4539 = 0; v4539 < 2047; ++v4539)
                                                        {
                                                            const size_t v4542 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const float v4544 = state.m_transform.m_analysis.m_real[v4542][v4344];
                                                            const size_t v4545 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const float v4547 = state.m_transform.m_analysis.m_imag[v4545][v4344];
                                                            const float v4548 = (v4544 * v4544);
                                                            const float v4549 = (v4547 * v4547);
                                                            const float v4550 = (v4548 + v4549);
                                                            const float v4551 = std::sqrt(v4550);
                                                            const float v4552 = static_cast<float>(static_cast<double>(Math::ATan2(v4547, v4544)) / 0x1921FB54442D18p-50);
                                                            const size_t v4586 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const float v4588 = state.m_previousPhase[v4586][v4344];
                                                            const size_t v4589 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const size_t v4590 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const size_t v4591 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const size_t v4592 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const float v4593 = static_cast<float>(v4592);
                                                            const float v4594 = (v4593 / 0x800000p-11f);
                                                            const double v4595 = static_cast<double>(v4594);
                                                            const double v4596 = static_cast<double>(v4552);
                                                            const double v4597 = static_cast<double>(v4588);
                                                            const double v4598 = (v4596 - v4597);
                                                            const double v4599 = (v4595 * 0x10000000000000p-42);
                                                            const double v4600 = (v4598 - v4599);
                                                            const double v4601 = std::floor(v4600);
                                                            const double v4602 = (v4600 - v4601);
                                                            const bool v4603 = (0x10000000000000p-53 < v4602);
                                                            double v4605;
                                                            if (v4603)
                                                            {
                                                                const double v4604 = (v4602 - 1.0);
                                                                v4605 = v4604;
                                                            }
                                                            else
                                                            {
                                                                v4605 = v4602;
                                                            }

                                                            const double v4606 = (v4605 / 0x10000000000000p-42);
                                                            const double v4607 = (v4606 + v4595);
                                                            state.m_analysisMagnitude[v4589][v4344] = v4551;
                                                            state.m_analysisPhase[v4590][v4344] = v4552;
                                                            state.m_omega[v4591][v4344] = v4607;
                                                            const size_t v4641 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const float v4643 = state.m_synthesisMagnitude[v4641][v4344];
                                                            const size_t v4644 = (static_cast<size_t>(v4539) + static_cast<size_t>(1));
                                                            const bool v4645 = (v4643 < v4551);
                                                            float v4649;
                                                            if (v4645)
                                                            {
                                                                const float v4646 = (v4551 - v4643);
                                                                const float v4647 = (v4646 * v4537);
                                                                const float v4648 = (v4643 + v4647);
                                                                v4649 = v4648;
                                                            }
                                                            else
                                                            {
                                                                v4649 = v4551;
                                                            }

                                                            state.m_synthesisMagnitude[v4644][v4344] = v4649;
                                                        }

                                                    }

                                                }

                                                const size_t v4650 = input.m_frame.m_count;
                                                struct loop_v4651_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v4651_Type loop_v4651;
                                                for (std::size_t v4652 = 0; v4652 < v4650; ++v4652)
                                                {
                                                    const size_t v4653 = 0;
                                                    state.m_graph.m_size[v4652] = v4653;
                                                    [[maybe_unused]] float loop_v4654;
                                                    loop_v4654 = 0.0f;
                                                    for (std::size_t v4655 = 0; v4655 < 2047; ++v4655)
                                                    {
                                                        const size_t v4689 = (static_cast<size_t>(v4655) + static_cast<size_t>(1));
                                                        const float v4691 = state.m_analysisMagnitude[v4689][v4652];
                                                        const size_t v4725 = (static_cast<size_t>(v4655) + static_cast<size_t>(1));
                                                        const float v4727 = state.m_previousMagnitude[v4725][v4652];
                                                        const bool v4728 = (loop_v4654 <= v4691);
                                                        float v4729;
                                                        if (v4728)
                                                        {
                                                            v4729 = v4691;
                                                        }
                                                        else
                                                        {
                                                            v4729 = loop_v4654;
                                                        }

                                                        const bool v4730 = (v4729 <= v4727);
                                                        float v4733;
                                                        if (v4730)
                                                        {
                                                            v4733 = v4727;
                                                        }
                                                        else
                                                        {
                                                            const bool v4731 = (loop_v4654 <= v4691);
                                                            float v4732;
                                                            if (v4731)
                                                            {
                                                                v4732 = v4691;
                                                            }
                                                            else
                                                            {
                                                                v4732 = loop_v4654;
                                                            }

                                                            v4733 = v4732;
                                                        }

                                                        loop_v4654 = v4733;
                                                    }

                                                    const bool v4734 = (input.m_schmitt == true);
                                                    double v4735;
                                                    if (v4734)
                                                    {
                                                        v4735 = 0x10763f01e8e5aep-64;
                                                    }
                                                    else
                                                    {
                                                        v4735 = input.m_fixedFloor;
                                                    }

                                                    const double v4736 = static_cast<double>(loop_v4654);
                                                    const double v4737 = (v4736 * v4735);
                                                    const float v4738 = static_cast<float>(v4737);
                                                    const double v4739 = static_cast<double>(loop_v4654);
                                                    const double v4740 = (v4739 * 0x10624dd2f1a9fcp-62);
                                                    const float v4741 = static_cast<float>(v4740);
                                                    struct loop_v4742_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v4742_Type loop_v4742;
                                                    for (std::size_t v4743 = 0; v4743 < 2047; ++v4743)
                                                    {
                                                        const size_t v4777 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                        const float v4779 = state.m_analysisMagnitude[v4777][v4652];
                                                        const size_t v4788 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                        const unsigned v4789 = state.m_graph.m_gates[v4652][v4788];
                                                        const size_t v4790 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                        const bool v4791 = (input.m_schmitt == true);
                                                        unsigned v4801;
                                                        if (v4791)
                                                        {
                                                            const bool v4792 = (v4779 <= 0.0f);
                                                            unsigned v4798;
                                                            if (v4792)
                                                            {
                                                                v4798 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v4793 = (v4779 < v4738);
                                                                unsigned v4797;
                                                                if (v4793)
                                                                {
                                                                    v4797 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v4796;
                                                                    if (v4789 == 0u)
                                                                    {
                                                                        const bool v4794 = (v4741 < v4779);
                                                                        unsigned v4795;
                                                                        if (v4794)
                                                                        {
                                                                            v4795 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v4795 = 0u;
                                                                        }

                                                                        v4796 = v4795;
                                                                    }
                                                                    else
                                                                    {
                                                                        if (v4789 == 1u)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        v4796 = 2u;
                                                                    }

                                                                    v4797 = v4796;
                                                                }

                                                                v4798 = v4797;
                                                            }

                                                            v4801 = v4798;
                                                        }
                                                        else
                                                        {
                                                            const bool v4799 = (v4779 < v4738);
                                                            unsigned v4800;
                                                            if (v4799)
                                                            {
                                                                v4800 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v4800 = 2u;
                                                            }

                                                            v4801 = v4800;
                                                        }

                                                        state.m_graph.m_gates[v4652][v4790] = v4801;
                                                        const bool v4802 = (input.m_schmitt == true);
                                                        unsigned v4812;
                                                        if (v4802)
                                                        {
                                                            const bool v4803 = (v4779 <= 0.0f);
                                                            unsigned v4809;
                                                            if (v4803)
                                                            {
                                                                v4809 = 0u;
                                                            }
                                                            else
                                                            {
                                                                const bool v4804 = (v4779 < v4738);
                                                                unsigned v4808;
                                                                if (v4804)
                                                                {
                                                                    v4808 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    unsigned v4807;
                                                                    if (v4789 == 0u)
                                                                    {
                                                                        const bool v4805 = (v4741 < v4779);
                                                                        unsigned v4806;
                                                                        if (v4805)
                                                                        {
                                                                            v4806 = 1u;
                                                                        }
                                                                        else
                                                                        {
                                                                            v4806 = 0u;
                                                                        }

                                                                        v4807 = v4806;
                                                                    }
                                                                    else
                                                                    {
                                                                        if (v4789 == 1u)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        v4807 = 2u;
                                                                    }

                                                                    v4808 = v4807;
                                                                }

                                                                v4809 = v4808;
                                                            }

                                                            v4812 = v4809;
                                                        }
                                                        else
                                                        {
                                                            const bool v4810 = (v4779 < v4738);
                                                            unsigned v4811;
                                                            if (v4810)
                                                            {
                                                                v4811 = 0u;
                                                            }
                                                            else
                                                            {
                                                                v4811 = 2u;
                                                            }

                                                            v4812 = v4811;
                                                        }

                                                        if (v4812 == 0u)
                                                        {
                                                            const std::uint64_t v4813 = (state.m_rng[v4652] + static_cast<std::uint64_t>(11400714819323198485ULL));
                                                            const std::uint64_t v4814 = (v4813 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                                                            const std::uint64_t v4815 = (v4813 ^ v4814);
                                                            const std::uint64_t v4816 = (v4815 * static_cast<std::uint64_t>(13787848793156543929ULL));
                                                            const std::uint64_t v4817 = (v4816 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                                                            const std::uint64_t v4818 = (v4816 ^ v4817);
                                                            const std::uint64_t v4819 = (v4818 * static_cast<std::uint64_t>(10723151780598845931ULL));
                                                            const std::uint64_t v4820 = (v4819 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                                                            const std::uint64_t v4821 = (v4819 ^ v4820);
                                                            const std::uint64_t v4822 = (v4821 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                                                            const double v4823 = static_cast<double>(v4822);
                                                            const float v4824 = static_cast<float>(v4823);
                                                            const float v4825 = (1.0f / 0x800000p1f);
                                                            const float v4826 = (v4824 * v4825);
                                                            const float v4827 = (v4826 - 0x800000p-24f);
                                                            state.m_rng[v4652] = v4813;
                                                            const size_t v4835 = state.m_graph.m_size[v4652];
                                                            const bool v4836 = (v4835 < 2047);
                                                            if (v4836)
                                                            {
                                                                const size_t v4837 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                                const size_t v4838 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                                const size_t v4839 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                                const double v4840 = static_cast<double>(v4827);
                                                                const bool v4841 = true;
                                                                const size_t v4842 = (static_cast<size_t>(v4835) + static_cast<size_t>(1));
                                                                state.m_graph.m_size[v4652] = v4842;
                                                                state.m_graph.m_lookup[v4652][v4837] = v4835;
                                                                state.m_graph.m_bins[v4652][v4835] = v4838;
                                                                state.m_graph.m_roots[v4652][v4835] = v4839;
                                                                state.m_graph.m_deltas[v4652][v4835] = v4840;
                                                                state.m_graph.m_small[v4652][v4835] = v4841;
                                                            }
                                                            else
                                                            {
                                                            }

                                                        }
                                                        else
                                                        {
                                                            if (v4812 == 1u)
                                                            {
                                                                const size_t v4876 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                                const float v4878 = state.m_previousMagnitude[v4876][v4652];
                                                                const size_t v4879 = (static_cast<size_t>(v4743) + static_cast<size_t>(2047));
                                                                const size_t v4880 = state.m_queue.m_size;
                                                                const bool v4881 = (v4880 < 4096);
                                                                if (v4881)
                                                                {
                                                                    state.m_queue.Push(v4878, v4879);
                                                                }
                                                                else
                                                                {
                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v4915 = (static_cast<size_t>(v4743) + static_cast<size_t>(1));
                                                                const float v4917 = state.m_previousMagnitude[v4915][v4652];
                                                                const size_t v4918 = (static_cast<size_t>(v4743) + static_cast<size_t>(2047));
                                                                const size_t v4919 = state.m_queue.m_size;
                                                                const bool v4920 = (v4919 < 4096);
                                                                if (v4920)
                                                                {
                                                                    state.m_queue.Push(v4917, v4918);
                                                                }
                                                                else
                                                                {
                                                                }

                                                            }

                                                        }

                                                    }

                                                    struct loop_v4921_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v4921_Type loop_v4921;
                                                    for (std::size_t v4922 = 0; v4922 < 4094; ++v4922)
                                                    {
                                                        [[maybe_unused]] const auto v4923 = state.m_queue.TryPop();
                                                        bool v4928;
                                                        size_t v4929;
                                                        bool v4930;
                                                        if (v4923.m_present)
                                                        {
                                                            const bool v4924 = (2047 <= v4923.m_value.m_payload);
                                                            size_t v4926;
                                                            bool v4927;
                                                            if (v4924)
                                                            {
                                                                const size_t v4925 = (static_cast<size_t>(v4923.m_value.m_payload) - static_cast<size_t>(2047));
                                                                v4926 = v4925;
                                                                v4927 = true;
                                                            }
                                                            else
                                                            {
                                                                v4926 = v4923.m_value.m_payload;
                                                                v4927 = false;
                                                            }

                                                            v4928 = true;
                                                            v4929 = v4926;
                                                            v4930 = v4927;
                                                        }
                                                        else
                                                        {
                                                            v4928 = false;
                                                            v4929 = size_t{};
                                                            v4930 = bool{};
                                                        }

                                                        bool v5410;
                                                        if (v4928)
                                                        {
                                                            const bool v4932 = (v4930 == true);
                                                            if (v4932)
                                                            {
                                                                const size_t v4941 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                const size_t v4942 = state.m_graph.m_lookup[v4652][v4941];
                                                                const size_t v4943 = state.m_graph.m_size[v4652];
                                                                const bool v4944 = (v4942 < v4943);
                                                                bool v4945;
                                                                if (v4944)
                                                                {
                                                                    v4945 = true;
                                                                }
                                                                else
                                                                {
                                                                    v4945 = false;
                                                                }

                                                                bool v4951;
                                                                if (v4945)
                                                                {
                                                                    const size_t v4947 = state.m_graph.m_bins[v4652][v4942];
                                                                    const size_t v4948 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                    const bool v4949 = (v4947 == v4948);
                                                                    bool v4950;
                                                                    if (v4949)
                                                                    {
                                                                        v4950 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v4950 = false;
                                                                    }

                                                                    v4951 = v4950;
                                                                }
                                                                else
                                                                {
                                                                    v4951 = false;
                                                                }

                                                                const bool v4952 = (v4951 == true);
                                                                if (v4952)
                                                                {
                                                                }
                                                                else
                                                                {
                                                                    const size_t v4986 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                    const double v4988 = state.m_omega[v4986][v4652];
                                                                    const size_t v4996 = state.m_graph.m_size[v4652];
                                                                    const bool v4997 = (v4996 < 2047);
                                                                    if (v4997)
                                                                    {
                                                                        const size_t v4998 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const size_t v4999 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const size_t v5000 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const double v5001 = (v4988 * 0x10000000000000p-42);
                                                                        const bool v5002 = false;
                                                                        const size_t v5003 = (static_cast<size_t>(v4996) + static_cast<size_t>(1));
                                                                        state.m_graph.m_size[v4652] = v5003;
                                                                        state.m_graph.m_lookup[v4652][v4998] = v4996;
                                                                        state.m_graph.m_bins[v4652][v4996] = v4999;
                                                                        state.m_graph.m_roots[v4652][v4996] = v5000;
                                                                        state.m_graph.m_deltas[v4652][v4996] = v5001;
                                                                        state.m_graph.m_small[v4652][v4996] = v5002;
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const size_t v5037 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                    const float v5039 = state.m_analysisMagnitude[v5037][v4652];
                                                                    const size_t v5040 = state.m_queue.m_size;
                                                                    const bool v5041 = (v5040 < 4096);
                                                                    if (v5041)
                                                                    {
                                                                        state.m_queue.Push(v5039, v4929);
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                            }
                                                            else
                                                            {
                                                                const size_t v5042 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                const bool v5043 = (v5042 < 2047);
                                                                bool v5044;
                                                                size_t v5045;
                                                                if (v5043)
                                                                {
                                                                    v5044 = true;
                                                                    v5045 = v5042;
                                                                }
                                                                else
                                                                {
                                                                    v5044 = false;
                                                                    v5045 = size_t{};
                                                                }

                                                                if (v5044)
                                                                {
                                                                    const size_t v5054 = (static_cast<size_t>(v5045) + static_cast<size_t>(1));
                                                                    const size_t v5055 = state.m_graph.m_lookup[v4652][v5054];
                                                                    const size_t v5056 = state.m_graph.m_size[v4652];
                                                                    const bool v5057 = (v5055 < v5056);
                                                                    bool v5058;
                                                                    if (v5057)
                                                                    {
                                                                        v5058 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5058 = false;
                                                                    }

                                                                    bool v5064;
                                                                    if (v5058)
                                                                    {
                                                                        const size_t v5060 = state.m_graph.m_bins[v4652][v5055];
                                                                        const size_t v5061 = (static_cast<size_t>(v5045) + static_cast<size_t>(1));
                                                                        const bool v5062 = (v5060 == v5061);
                                                                        bool v5063;
                                                                        if (v5062)
                                                                        {
                                                                            v5063 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5063 = false;
                                                                        }

                                                                        v5064 = v5063;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5064 = false;
                                                                    }

                                                                    const bool v5065 = (v5064 == true);
                                                                    if (v5065)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v5075 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const size_t v5076 = state.m_graph.m_lookup[v4652][v5075];
                                                                        const size_t v5077 = state.m_graph.m_roots[v4652][v5076];
                                                                        const bool v5078 = (0 < v5077);
                                                                        size_t v5085;
                                                                        if (v5078)
                                                                        {
                                                                            const size_t v5081 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                            const size_t v5082 = state.m_graph.m_lookup[v4652][v5081];
                                                                            const size_t v5083 = state.m_graph.m_roots[v4652][v5082];
                                                                            const size_t v5084 = (static_cast<size_t>(v5083) - static_cast<size_t>(1));
                                                                            v5085 = v5084;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5085 = 0;
                                                                        }

                                                                        const size_t v5088 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const size_t v5089 = state.m_graph.m_lookup[v4652][v5088];
                                                                        const double v5090 = state.m_graph.m_deltas[v4652][v5089];
                                                                        const size_t v5129 = (static_cast<size_t>(v5045) + static_cast<size_t>(1));
                                                                        const float v5131 = state.m_analysisPhase[v5129][v4652];
                                                                        const size_t v5165 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const float v5167 = state.m_analysisPhase[v5165][v4652];
                                                                        const float v5168 = (v5131 - v5167);
                                                                        const double v5169 = static_cast<double>(v5168);
                                                                        const bool v5170 = (v5085 == v4929);
                                                                        const bool v5171 = (v5170 == true);
                                                                        double v5173;
                                                                        if (v5171)
                                                                        {
                                                                            v5173 = v5169;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v5172 = (v5169 + v5090);
                                                                            v5173 = v5172;
                                                                        }

                                                                        const size_t v5181 = state.m_graph.m_size[v4652];
                                                                        const bool v5182 = (v5181 < 2047);
                                                                        if (v5182)
                                                                        {
                                                                            const size_t v5183 = (static_cast<size_t>(v5045) + static_cast<size_t>(1));
                                                                            const size_t v5184 = (static_cast<size_t>(v5045) + static_cast<size_t>(1));
                                                                            const size_t v5185 = (static_cast<size_t>(v5085) + static_cast<size_t>(1));
                                                                            const bool v5186 = false;
                                                                            const size_t v5187 = (static_cast<size_t>(v5181) + static_cast<size_t>(1));
                                                                            state.m_graph.m_size[v4652] = v5187;
                                                                            state.m_graph.m_lookup[v4652][v5183] = v5181;
                                                                            state.m_graph.m_bins[v4652][v5181] = v5184;
                                                                            state.m_graph.m_roots[v4652][v5181] = v5185;
                                                                            state.m_graph.m_deltas[v4652][v5181] = v5173;
                                                                            state.m_graph.m_small[v4652][v5181] = v5186;
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        const size_t v5221 = (static_cast<size_t>(v5045) + static_cast<size_t>(1));
                                                                        const float v5223 = state.m_analysisMagnitude[v5221][v4652];
                                                                        const size_t v5224 = state.m_queue.m_size;
                                                                        const bool v5225 = (v5224 < 4096);
                                                                        if (v5225)
                                                                        {
                                                                            state.m_queue.Push(v5223, v5045);
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                    }

                                                                }
                                                                else
                                                                {
                                                                }

                                                                const bool v5226 = (0 < v4929);
                                                                bool v5228;
                                                                size_t v5229;
                                                                if (v5226)
                                                                {
                                                                    const size_t v5227 = (static_cast<size_t>(v4929) - static_cast<size_t>(1));
                                                                    v5228 = true;
                                                                    v5229 = v5227;
                                                                }
                                                                else
                                                                {
                                                                    v5228 = false;
                                                                    v5229 = size_t{};
                                                                }

                                                                if (v5228)
                                                                {
                                                                    const size_t v5238 = (static_cast<size_t>(v5229) + static_cast<size_t>(1));
                                                                    const size_t v5239 = state.m_graph.m_lookup[v4652][v5238];
                                                                    const size_t v5240 = state.m_graph.m_size[v4652];
                                                                    const bool v5241 = (v5239 < v5240);
                                                                    bool v5242;
                                                                    if (v5241)
                                                                    {
                                                                        v5242 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5242 = false;
                                                                    }

                                                                    bool v5248;
                                                                    if (v5242)
                                                                    {
                                                                        const size_t v5244 = state.m_graph.m_bins[v4652][v5239];
                                                                        const size_t v5245 = (static_cast<size_t>(v5229) + static_cast<size_t>(1));
                                                                        const bool v5246 = (v5244 == v5245);
                                                                        bool v5247;
                                                                        if (v5246)
                                                                        {
                                                                            v5247 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5247 = false;
                                                                        }

                                                                        v5248 = v5247;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5248 = false;
                                                                    }

                                                                    const bool v5249 = (v5248 == true);
                                                                    if (v5249)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v5259 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const size_t v5260 = state.m_graph.m_lookup[v4652][v5259];
                                                                        const size_t v5261 = state.m_graph.m_roots[v4652][v5260];
                                                                        const bool v5262 = (0 < v5261);
                                                                        size_t v5269;
                                                                        if (v5262)
                                                                        {
                                                                            const size_t v5265 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                            const size_t v5266 = state.m_graph.m_lookup[v4652][v5265];
                                                                            const size_t v5267 = state.m_graph.m_roots[v4652][v5266];
                                                                            const size_t v5268 = (static_cast<size_t>(v5267) - static_cast<size_t>(1));
                                                                            v5269 = v5268;
                                                                        }
                                                                        else
                                                                        {
                                                                            v5269 = 0;
                                                                        }

                                                                        const size_t v5272 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const size_t v5273 = state.m_graph.m_lookup[v4652][v5272];
                                                                        const double v5274 = state.m_graph.m_deltas[v4652][v5273];
                                                                        const size_t v5313 = (static_cast<size_t>(v5229) + static_cast<size_t>(1));
                                                                        const float v5315 = state.m_analysisPhase[v5313][v4652];
                                                                        const size_t v5349 = (static_cast<size_t>(v4929) + static_cast<size_t>(1));
                                                                        const float v5351 = state.m_analysisPhase[v5349][v4652];
                                                                        const float v5352 = (v5315 - v5351);
                                                                        const double v5353 = static_cast<double>(v5352);
                                                                        const bool v5354 = (v5269 == v4929);
                                                                        const bool v5355 = (v5354 == true);
                                                                        double v5357;
                                                                        if (v5355)
                                                                        {
                                                                            v5357 = v5353;
                                                                        }
                                                                        else
                                                                        {
                                                                            const double v5356 = (v5353 + v5274);
                                                                            v5357 = v5356;
                                                                        }

                                                                        const size_t v5365 = state.m_graph.m_size[v4652];
                                                                        const bool v5366 = (v5365 < 2047);
                                                                        if (v5366)
                                                                        {
                                                                            const size_t v5367 = (static_cast<size_t>(v5229) + static_cast<size_t>(1));
                                                                            const size_t v5368 = (static_cast<size_t>(v5229) + static_cast<size_t>(1));
                                                                            const size_t v5369 = (static_cast<size_t>(v5269) + static_cast<size_t>(1));
                                                                            const bool v5370 = false;
                                                                            const size_t v5371 = (static_cast<size_t>(v5365) + static_cast<size_t>(1));
                                                                            state.m_graph.m_size[v4652] = v5371;
                                                                            state.m_graph.m_lookup[v4652][v5367] = v5365;
                                                                            state.m_graph.m_bins[v4652][v5365] = v5368;
                                                                            state.m_graph.m_roots[v4652][v5365] = v5369;
                                                                            state.m_graph.m_deltas[v4652][v5365] = v5357;
                                                                            state.m_graph.m_small[v4652][v5365] = v5370;
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        const size_t v5405 = (static_cast<size_t>(v5229) + static_cast<size_t>(1));
                                                                        const float v5407 = state.m_analysisMagnitude[v5405][v4652];
                                                                        const size_t v5408 = state.m_queue.m_size;
                                                                        const bool v5409 = (v5408 < 4096);
                                                                        if (v5409)
                                                                        {
                                                                            state.m_queue.Push(v5407, v5229);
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

                                                            v5410 = false;
                                                        }
                                                        else
                                                        {
                                                            v5410 = true;
                                                        }

                                                        if (v5410)
                                                        {
                                                            break;
                                                        }
                                                    }

                                                }

                                                std::array<float, 4> v5411;
                                                for (std::size_t v5412 = 0; v5412 < 4; ++v5412)
                                                {
                                                    v5411[v5412] = 0.0f;
                                                }

                                                struct loop_v5413_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v5413_Type loop_v5413;
                                                for (std::size_t v5414 = 0; v5414 < 2048; ++v5414)
                                                {
                                                    state.m_transform.m_synthesis.m_real[v5414] = v5411;
                                                    state.m_transform.m_synthesis.m_imag[v5414] = v5411;
                                                }

                                                const size_t v5415 = input.m_frame.m_count;
                                                struct loop_v5416_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v5416_Type loop_v5416;
                                                for (std::size_t v5417 = 0; v5417 < v5415; ++v5417)
                                                {
                                                    const std::int64_t v5451 = std::get<0>(std::get<0>(state.m_controls[v5417]));
                                                    const std::int64_t v5452 = std::get<1>(std::get<0>(state.m_controls[v5417]));
                                                    const float v5453 = std::get<1>(state.m_controls[v5417]);
                                                    const float v5454 = std::get<2>(state.m_controls[v5417]);
                                                    const float v5455 = std::get<3>(state.m_controls[v5417]);
                                                    struct loop_v5457_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v5457_Type loop_v5457;
                                                    for (std::size_t v5458 = 0; v5458 < 3; ++v5458)
                                                    {
                                                        const size_t v5466 = state.m_graph.m_size[v5417];
                                                        struct loop_v5467_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v5467_Type loop_v5467;
                                                        for (std::size_t v5468 = 0; v5468 < v5466; ++v5468)
                                                        {
                                                            const size_t v5477 = state.m_graph.m_bins[v5417][v5468];
                                                            const bool v5478 = (0 < v5477);
                                                            size_t v5482;
                                                            if (v5478)
                                                            {
                                                                const size_t v5480 = state.m_graph.m_bins[v5417][v5468];
                                                                const size_t v5481 = (static_cast<size_t>(v5480) - static_cast<size_t>(1));
                                                                v5482 = v5481;
                                                            }
                                                            else
                                                            {
                                                                v5482 = 0;
                                                            }

                                                            const size_t v5484 = state.m_graph.m_roots[v5417][v5468];
                                                            const bool v5485 = (0 < v5484);
                                                            size_t v5489;
                                                            if (v5485)
                                                            {
                                                                const size_t v5487 = state.m_graph.m_roots[v5417][v5468];
                                                                const size_t v5488 = (static_cast<size_t>(v5487) - static_cast<size_t>(1));
                                                                v5489 = v5488;
                                                            }
                                                            else
                                                            {
                                                                v5489 = 0;
                                                            }

                                                            const double v5491 = state.m_graph.m_deltas[v5417][v5468];
                                                            const bool v5494 = (v5489 == v5482);
                                                            const bool v5495 = (v5494 == true);
                                                            if (v5495)
                                                            {
                                                                const size_t v5530 = (static_cast<size_t>(v5482) + static_cast<size_t>(1));
                                                                const double v5532 = state.m_oscillatorPhase[v5458][v5530][v5417];
                                                                const size_t v5566 = (static_cast<size_t>(v5482) + static_cast<size_t>(1));
                                                                const float v5568 = state.m_analysisPhase[v5566][v5417];
                                                                const size_t v5577 = (static_cast<size_t>(v5482) + static_cast<size_t>(1));
                                                                const unsigned v5578 = state.m_graph.m_gates[v5417][v5577];
                                                                bool v5580;
                                                                if (v5578 == 0u)
                                                                {
                                                                    v5580 = false;
                                                                }
                                                                else
                                                                {
                                                                    bool v5579;
                                                                    if (v5578 == 1u)
                                                                    {
                                                                        v5579 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v5579 = false;
                                                                    }

                                                                    v5580 = v5579;
                                                                }

                                                                const size_t v5581 = (static_cast<size_t>(v5482) + static_cast<size_t>(1));
                                                                const bool v5582 = (v5580 == true);
                                                                double v5592;
                                                                if (v5582)
                                                                {
                                                                    const double v5583 = static_cast<double>(v5568);
                                                                    v5592 = v5583;
                                                                }
                                                                else
                                                                {
                                                                    const bool v5584 = (v5458 == 0);
                                                                    float v5588;
                                                                    if (v5584)
                                                                    {
                                                                        v5588 = 1.0f;
                                                                    }
                                                                    else
                                                                    {
                                                                        const bool v5585 = (v5458 == 1);
                                                                        float v5587;
                                                                        if (v5585)
                                                                        {
                                                                            v5587 = v5455;
                                                                        }
                                                                        else
                                                                        {
                                                                            const float v5586 = (1.0f / v5455);
                                                                            v5587 = v5586;
                                                                        }

                                                                        v5588 = v5587;
                                                                    }

                                                                    const double v5589 = static_cast<double>(v5588);
                                                                    const double v5590 = (v5491 * v5589);
                                                                    const double v5591 = (v5532 + v5590);
                                                                    v5592 = v5591;
                                                                }

                                                                state.m_oscillatorPhase[v5458][v5581][v5417] = v5592;
                                                            }
                                                            else
                                                            {
                                                                const size_t v5627 = (static_cast<size_t>(v5489) + static_cast<size_t>(1));
                                                                const double v5629 = state.m_oscillatorPhase[v5458][v5627][v5417];
                                                                const size_t v5663 = (static_cast<size_t>(v5489) + static_cast<size_t>(1));
                                                                const double v5665 = state.m_omega[v5663][v5417];
                                                                const size_t v5666 = (static_cast<size_t>(v5482) + static_cast<size_t>(1));
                                                                state.m_omega[v5666][v5417] = v5665;
                                                                const size_t v5667 = (static_cast<size_t>(v5482) + static_cast<size_t>(1));
                                                                const double v5668 = (v5629 + v5491);
                                                                state.m_oscillatorPhase[v5458][v5667][v5417] = v5668;
                                                            }

                                                        }

                                                    }

                                                    const float v5669 = (v5453 * v5453);
                                                    const float v5670 = (v5669 * v5453);
                                                    const float v5671 = (v5670 * v5453);
                                                    struct loop_v5672_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v5672_Type loop_v5672;
                                                    for (std::size_t v5673 = 0; v5673 < 3; ++v5673)
                                                    {
                                                        const bool v5674 = (v5673 == 0);
                                                        float v5682;
                                                        if (v5674)
                                                        {
                                                            const float v5675 = (0x800000p-22f * v5454);
                                                            const float v5676 = (v5675 * v5454);
                                                            const float v5677 = (v5676 / 0xc00000p-22f);
                                                            const float v5678 = (1.0f - v5677);
                                                            const float v5679 = std::sqrt(v5678);
                                                            v5682 = v5679;
                                                        }
                                                        else
                                                        {
                                                            const float v5680 = std::sqrt(0xc00000p-22f);
                                                            const float v5681 = (v5454 / v5680);
                                                            v5682 = v5681;
                                                        }

                                                        const float v5683 = (1.0f - v5671);
                                                        const bool v5684 = (0.0f <= v5683);
                                                        float v5686;
                                                        if (v5684)
                                                        {
                                                            const float v5685 = (1.0f - v5671);
                                                            v5686 = v5685;
                                                        }
                                                        else
                                                        {
                                                            v5686 = 0.0f;
                                                        }

                                                        const float v5687 = (v5686 * v5682);
                                                        const bool v5688 = (0.0f <= v5671);
                                                        float v5689;
                                                        if (v5688)
                                                        {
                                                            v5689 = v5671;
                                                        }
                                                        else
                                                        {
                                                            v5689 = 0.0f;
                                                        }

                                                        const float v5690 = (v5689 * v5682);
                                                        const bool v5691 = (v5687 == 0.0f);
                                                        const bool v5692 = (v5691 == true);
                                                        if (v5692)
                                                        {
                                                            const bool v5693 = (v5690 == 0.0f);
                                                            const bool v5694 = (v5693 == true);
                                                            if (v5694)
                                                            {
                                                            }
                                                            else
                                                            {
                                                                const bool v5695 = (v5451 == static_cast<std::int64_t>(1LL));
                                                                if (v5695)
                                                                {
                                                                    const bool v5696 = (v5452 == static_cast<std::int64_t>(1LL));
                                                                    if (v5696)
                                                                    {
                                                                        struct loop_v5697_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v5697_Type loop_v5697;
                                                                        for (std::size_t v5698 = 0; v5698 < 2047; ++v5698)
                                                                        {
                                                                            const size_t v5732 = (static_cast<size_t>(v5698) + static_cast<size_t>(1));
                                                                            const float v5734 = state.m_synthesisMagnitude[v5732][v5417];
                                                                            const size_t v5769 = (static_cast<size_t>(v5698) + static_cast<size_t>(1));
                                                                            const double v5771 = state.m_oscillatorPhase[v5673][v5769][v5417];
                                                                            const size_t v5774 = (static_cast<size_t>(v5698) + static_cast<size_t>(1));
                                                                            const float v5776 = state.m_transform.m_synthesis.m_real[v5774][v5417];
                                                                            const size_t v5777 = (static_cast<size_t>(v5698) + static_cast<size_t>(1));
                                                                            const float v5779 = state.m_transform.m_synthesis.m_imag[v5777][v5417];
                                                                            const double v5780 = std::floor(v5771);
                                                                            const double v5781 = (v5771 - v5780);
                                                                            const float v5782 = static_cast<float>(v5781);
                                                                            const float v5783 = (v5690 * v5734);
                                                                            const bool v5784 = (0.0f <= v5782);
                                                                            bool v5785;
                                                                            if (v5784)
                                                                            {
                                                                                v5785 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5785 = false;
                                                                            }

                                                                            const bool v5786 = (v5782 <= 1.0f);
                                                                            bool v5787;
                                                                            if (v5786)
                                                                            {
                                                                                v5787 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5787 = false;
                                                                            }

                                                                            bool v5788;
                                                                            if (v5785)
                                                                            {
                                                                                v5788 = v5787;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5788 = false;
                                                                            }

                                                                            const bool v5789 = (v5788 == true);
                                                                            float v5795;
                                                                            float v5796;
                                                                            if (v5789)
                                                                            {
                                                                                const float v5790 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v5782))[0];
                                                                                const float v5791 = (v5783 * v5790);
                                                                                const float v5792 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v5782))[0];
                                                                                const float v5793 = (v5783 * v5792);
                                                                                v5795 = v5791;
                                                                                v5796 = v5793;
                                                                            }
                                                                            else
                                                                            {
                                                                                const float v5794 = (v5783 * 0.0f);
                                                                                v5795 = v5783;
                                                                                v5796 = v5794;
                                                                            }

                                                                            const size_t v5797 = (static_cast<size_t>(v5698) + static_cast<size_t>(1));
                                                                            const float v5798 = (v5779 + v5796);
                                                                            const size_t v5799 = (static_cast<size_t>(v5698) + static_cast<size_t>(1));
                                                                            const float v5800 = (v5776 + v5795);
                                                                            state.m_transform.m_synthesis.m_real[v5799][v5417] = v5800;
                                                                            state.m_transform.m_synthesis.m_imag[v5797][v5417] = v5798;
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                        const double v5801 = static_cast<double>(v5451);
                                                                        const double v5802 = static_cast<double>(v5452);
                                                                        const double v5803 = (v5801 / v5802);
                                                                        const size_t v5811 = state.m_graph.m_size[v5417];
                                                                        struct loop_v5812_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v5812_Type loop_v5812;
                                                                        for (std::size_t v5813 = 0; v5813 < v5811; ++v5813)
                                                                        {
                                                                            const size_t v5822 = state.m_graph.m_bins[v5417][v5813];
                                                                            const bool v5823 = (0 < v5822);
                                                                            size_t v5827;
                                                                            if (v5823)
                                                                            {
                                                                                const size_t v5825 = state.m_graph.m_bins[v5417][v5813];
                                                                                const size_t v5826 = (static_cast<size_t>(v5825) - static_cast<size_t>(1));
                                                                                v5827 = v5826;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5827 = 0;
                                                                            }

                                                                            const size_t v5829 = state.m_graph.m_roots[v5417][v5813];
                                                                            const bool v5830 = (0 < v5829);
                                                                            size_t v5834;
                                                                            if (v5830)
                                                                            {
                                                                                const size_t v5832 = state.m_graph.m_roots[v5417][v5813];
                                                                                const size_t v5833 = (static_cast<size_t>(v5832) - static_cast<size_t>(1));
                                                                                v5834 = v5833;
                                                                            }
                                                                            else
                                                                            {
                                                                                v5834 = 0;
                                                                            }

                                                                            const double v5836 = state.m_graph.m_deltas[v5417][v5813];
                                                                            const bool v5838 = state.m_graph.m_small[v5417][v5813];
                                                                            const bool v5839 = (v5838 == true);
                                                                            if (v5839)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v5873 = (static_cast<size_t>(v5834) + static_cast<size_t>(1));
                                                                                const double v5875 = state.m_omega[v5873][v5417];
                                                                                const double v5876 = (v5875 * v5803);
                                                                                const double v5877 = (v5876 * 0x10000000000000p-40);
                                                                                const double v5878 = (-0x10000000000000p-40);
                                                                                const bool v5879 = (v5877 < v5878);
                                                                                double v5882;
                                                                                if (v5879)
                                                                                {
                                                                                    const double v5880 = (-0x10000000000000p-40);
                                                                                    v5882 = v5880;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v5881 = (v5876 * 0x10000000000000p-40);
                                                                                    v5882 = v5881;
                                                                                }

                                                                                const bool v5883 = (0x10000000000000p-40 < v5882);
                                                                                double v5890;
                                                                                if (v5883)
                                                                                {
                                                                                    v5890 = 0x10000000000000p-40;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v5884 = (v5876 * 0x10000000000000p-40);
                                                                                    const double v5885 = (-0x10000000000000p-40);
                                                                                    const bool v5886 = (v5884 < v5885);
                                                                                    double v5889;
                                                                                    if (v5886)
                                                                                    {
                                                                                        const double v5887 = (-0x10000000000000p-40);
                                                                                        v5889 = v5887;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v5888 = (v5876 * 0x10000000000000p-40);
                                                                                        v5889 = v5888;
                                                                                    }

                                                                                    v5890 = v5889;
                                                                                }

                                                                                const bool v5891 = (v5890 < 0.0);
                                                                                double v5893;
                                                                                if (v5891)
                                                                                {
                                                                                    const double v5892 = (-v5890);
                                                                                    v5893 = v5892;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5893 = v5890;
                                                                                }

                                                                                const double v5894 = std::floor(v5893);
                                                                                const double v5895 = (v5893 - v5894);
                                                                                const bool v5896 = (0x10000000000000p-53 <= v5895);
                                                                                double v5898;
                                                                                if (v5896)
                                                                                {
                                                                                    const double v5897 = (v5894 + 1.0);
                                                                                    v5898 = v5897;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5898 = v5894;
                                                                                }

                                                                                const bool v5899 = (v5890 < 0.0);
                                                                                double v5901;
                                                                                if (v5899)
                                                                                {
                                                                                    const double v5900 = (-v5898);
                                                                                    v5901 = v5900;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5901 = v5898;
                                                                                }

                                                                                const std::int64_t v5902 = CodegenInteger::SaturatingFromFloat(v5901);
                                                                                const bool v5903 = (static_cast<std::int64_t>(1LL) <= v5902);
                                                                                std::int64_t v5904;
                                                                                if (v5903)
                                                                                {
                                                                                    v5904 = v5902;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5904 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                const bool v5905 = (v5904 <= static_cast<std::int64_t>(4095LL));
                                                                                std::int64_t v5908;
                                                                                if (v5905)
                                                                                {
                                                                                    const bool v5906 = (static_cast<std::int64_t>(1LL) <= v5902);
                                                                                    std::int64_t v5907;
                                                                                    if (v5906)
                                                                                    {
                                                                                        v5907 = v5902;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v5907 = static_cast<std::int64_t>(1LL);
                                                                                    }

                                                                                    v5908 = v5907;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5908 = static_cast<std::int64_t>(4095LL);
                                                                                }

                                                                                const size_t v5943 = (static_cast<size_t>(v5834) + static_cast<size_t>(1));
                                                                                const double v5945 = state.m_oscillatorPhase[v5673][v5943][v5417];
                                                                                const double v5946 = (v5945 * v5803);
                                                                                const bool v5947 = (v5834 == v5827);
                                                                                const bool v5948 = (v5947 == true);
                                                                                std::int64_t v5955;
                                                                                if (v5948)
                                                                                {
                                                                                    v5955 = v5908;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const size_t v5949 = (static_cast<size_t>(v5834) + static_cast<size_t>(1));
                                                                                    const std::int64_t v5950 = static_cast<std::int64_t>(v5949);
                                                                                    const size_t v5951 = (static_cast<size_t>(v5827) + static_cast<size_t>(1));
                                                                                    const std::int64_t v5952 = static_cast<std::int64_t>(v5951);
                                                                                    const std::int64_t v5953 = (static_cast<std::int64_t>(v5908) - static_cast<std::int64_t>(v5950));
                                                                                    const std::int64_t v5954 = (static_cast<std::int64_t>(v5953) + static_cast<std::int64_t>(v5952));
                                                                                    v5955 = v5954;
                                                                                }

                                                                                const bool v5956 = (v5834 == v5827);
                                                                                const bool v5957 = (v5956 == true);
                                                                                double v5959;
                                                                                if (v5957)
                                                                                {
                                                                                    v5959 = v5946;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v5958 = (v5946 + v5836);
                                                                                    v5959 = v5958;
                                                                                }

                                                                                const bool v5960 = (static_cast<std::int64_t>(0LL) < v5955);
                                                                                bool v5961;
                                                                                if (v5960)
                                                                                {
                                                                                    v5961 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5961 = false;
                                                                                }

                                                                                bool v5981;
                                                                                size_t v5982;
                                                                                if (v5961)
                                                                                {
                                                                                    const bool v5962 = (v5955 < static_cast<std::int64_t>(2048LL));
                                                                                    bool v5963;
                                                                                    if (v5962)
                                                                                    {
                                                                                        v5963 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v5963 = false;
                                                                                    }

                                                                                    bool v5979;
                                                                                    size_t v5980;
                                                                                    if (v5963)
                                                                                    {
                                                                                        const size_t v5964 = static_cast<size_t>(v5955);
                                                                                        const size_t v5965 = (static_cast<size_t>(v5964) - static_cast<size_t>(1));
                                                                                        const size_t v5966 = (static_cast<size_t>(v5965) + static_cast<size_t>(1));
                                                                                        const float v5967 = static_cast<float>(v5966);
                                                                                        const float v5968 = (v5967 / 0x800000p-11f);
                                                                                        const double v5969 = static_cast<double>(v5968);
                                                                                        const double v5970 = (v5876 - v5969);
                                                                                        const double v5971 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                        const bool v5972 = (v5971 < v5970);
                                                                                        bool v5977;
                                                                                        size_t v5978;
                                                                                        if (v5972)
                                                                                        {
                                                                                            v5977 = false;
                                                                                            v5978 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            const double v5973 = (-v5970);
                                                                                            const bool v5974 = (v5971 < v5973);
                                                                                            bool v5975;
                                                                                            size_t v5976;
                                                                                            if (v5974)
                                                                                            {
                                                                                                v5975 = false;
                                                                                                v5976 = size_t{};
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                v5975 = true;
                                                                                                v5976 = v5965;
                                                                                            }

                                                                                            v5977 = v5975;
                                                                                            v5978 = v5976;
                                                                                        }

                                                                                        v5979 = v5977;
                                                                                        v5980 = v5978;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v5979 = false;
                                                                                        v5980 = size_t{};
                                                                                    }

                                                                                    v5981 = v5979;
                                                                                    v5982 = v5980;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v5981 = false;
                                                                                    v5982 = size_t{};
                                                                                }

                                                                                if (v5981)
                                                                                {
                                                                                    const size_t v6016 = (static_cast<size_t>(v5827) + static_cast<size_t>(1));
                                                                                    const float v6018 = state.m_synthesisMagnitude[v6016][v5417];
                                                                                    const size_t v6021 = (static_cast<size_t>(v5982) + static_cast<size_t>(1));
                                                                                    const float v6023 = state.m_transform.m_synthesis.m_real[v6021][v5417];
                                                                                    const size_t v6024 = (static_cast<size_t>(v5982) + static_cast<size_t>(1));
                                                                                    const float v6026 = state.m_transform.m_synthesis.m_imag[v6024][v5417];
                                                                                    const double v6027 = std::floor(v5959);
                                                                                    const double v6028 = (v5959 - v6027);
                                                                                    const float v6029 = static_cast<float>(v6028);
                                                                                    const float v6030 = (v5690 * v6018);
                                                                                    const bool v6031 = (0.0f <= v6029);
                                                                                    bool v6032;
                                                                                    if (v6031)
                                                                                    {
                                                                                        v6032 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6032 = false;
                                                                                    }

                                                                                    const bool v6033 = (v6029 <= 1.0f);
                                                                                    bool v6034;
                                                                                    if (v6033)
                                                                                    {
                                                                                        v6034 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6034 = false;
                                                                                    }

                                                                                    bool v6035;
                                                                                    if (v6032)
                                                                                    {
                                                                                        v6035 = v6034;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6035 = false;
                                                                                    }

                                                                                    const bool v6036 = (v6035 == true);
                                                                                    float v6042;
                                                                                    float v6043;
                                                                                    if (v6036)
                                                                                    {
                                                                                        const float v6037 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6029))[0];
                                                                                        const float v6038 = (v6030 * v6037);
                                                                                        const float v6039 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6029))[0];
                                                                                        const float v6040 = (v6030 * v6039);
                                                                                        v6042 = v6038;
                                                                                        v6043 = v6040;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const float v6041 = (v6030 * 0.0f);
                                                                                        v6042 = v6030;
                                                                                        v6043 = v6041;
                                                                                    }

                                                                                    const size_t v6044 = (static_cast<size_t>(v5982) + static_cast<size_t>(1));
                                                                                    const float v6045 = (v6026 + v6043);
                                                                                    const size_t v6046 = (static_cast<size_t>(v5982) + static_cast<size_t>(1));
                                                                                    const float v6047 = (v6023 + v6042);
                                                                                    state.m_transform.m_synthesis.m_real[v6046][v5417] = v6047;
                                                                                    state.m_transform.m_synthesis.m_imag[v6044][v5417] = v6045;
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
                                                                    const double v6048 = static_cast<double>(v5451);
                                                                    const double v6049 = static_cast<double>(v5452);
                                                                    const double v6050 = (v6048 / v6049);
                                                                    const size_t v6058 = state.m_graph.m_size[v5417];
                                                                    struct loop_v6059_Type
                                                                    {
                                                                    };

                                                                    [[maybe_unused]] loop_v6059_Type loop_v6059;
                                                                    for (std::size_t v6060 = 0; v6060 < v6058; ++v6060)
                                                                    {
                                                                        const size_t v6069 = state.m_graph.m_bins[v5417][v6060];
                                                                        const bool v6070 = (0 < v6069);
                                                                        size_t v6074;
                                                                        if (v6070)
                                                                        {
                                                                            const size_t v6072 = state.m_graph.m_bins[v5417][v6060];
                                                                            const size_t v6073 = (static_cast<size_t>(v6072) - static_cast<size_t>(1));
                                                                            v6074 = v6073;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6074 = 0;
                                                                        }

                                                                        const size_t v6076 = state.m_graph.m_roots[v5417][v6060];
                                                                        const bool v6077 = (0 < v6076);
                                                                        size_t v6081;
                                                                        if (v6077)
                                                                        {
                                                                            const size_t v6079 = state.m_graph.m_roots[v5417][v6060];
                                                                            const size_t v6080 = (static_cast<size_t>(v6079) - static_cast<size_t>(1));
                                                                            v6081 = v6080;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6081 = 0;
                                                                        }

                                                                        const double v6083 = state.m_graph.m_deltas[v5417][v6060];
                                                                        const bool v6085 = state.m_graph.m_small[v5417][v6060];
                                                                        const bool v6086 = (v6085 == true);
                                                                        if (v6086)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v6120 = (static_cast<size_t>(v6081) + static_cast<size_t>(1));
                                                                            const double v6122 = state.m_omega[v6120][v5417];
                                                                            const double v6123 = (v6122 * v6050);
                                                                            const double v6124 = (v6123 * 0x10000000000000p-40);
                                                                            const double v6125 = (-0x10000000000000p-40);
                                                                            const bool v6126 = (v6124 < v6125);
                                                                            double v6129;
                                                                            if (v6126)
                                                                            {
                                                                                const double v6127 = (-0x10000000000000p-40);
                                                                                v6129 = v6127;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6128 = (v6123 * 0x10000000000000p-40);
                                                                                v6129 = v6128;
                                                                            }

                                                                            const bool v6130 = (0x10000000000000p-40 < v6129);
                                                                            double v6137;
                                                                            if (v6130)
                                                                            {
                                                                                v6137 = 0x10000000000000p-40;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6131 = (v6123 * 0x10000000000000p-40);
                                                                                const double v6132 = (-0x10000000000000p-40);
                                                                                const bool v6133 = (v6131 < v6132);
                                                                                double v6136;
                                                                                if (v6133)
                                                                                {
                                                                                    const double v6134 = (-0x10000000000000p-40);
                                                                                    v6136 = v6134;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6135 = (v6123 * 0x10000000000000p-40);
                                                                                    v6136 = v6135;
                                                                                }

                                                                                v6137 = v6136;
                                                                            }

                                                                            const bool v6138 = (v6137 < 0.0);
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

                                                                            const double v6141 = std::floor(v6140);
                                                                            const double v6142 = (v6140 - v6141);
                                                                            const bool v6143 = (0x10000000000000p-53 <= v6142);
                                                                            double v6145;
                                                                            if (v6143)
                                                                            {
                                                                                const double v6144 = (v6141 + 1.0);
                                                                                v6145 = v6144;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6145 = v6141;
                                                                            }

                                                                            const bool v6146 = (v6137 < 0.0);
                                                                            double v6148;
                                                                            if (v6146)
                                                                            {
                                                                                const double v6147 = (-v6145);
                                                                                v6148 = v6147;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6148 = v6145;
                                                                            }

                                                                            const std::int64_t v6149 = CodegenInteger::SaturatingFromFloat(v6148);
                                                                            const bool v6150 = (static_cast<std::int64_t>(1LL) <= v6149);
                                                                            std::int64_t v6151;
                                                                            if (v6150)
                                                                            {
                                                                                v6151 = v6149;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6151 = static_cast<std::int64_t>(1LL);
                                                                            }

                                                                            const bool v6152 = (v6151 <= static_cast<std::int64_t>(4095LL));
                                                                            std::int64_t v6155;
                                                                            if (v6152)
                                                                            {
                                                                                const bool v6153 = (static_cast<std::int64_t>(1LL) <= v6149);
                                                                                std::int64_t v6154;
                                                                                if (v6153)
                                                                                {
                                                                                    v6154 = v6149;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6154 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                v6155 = v6154;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6155 = static_cast<std::int64_t>(4095LL);
                                                                            }

                                                                            const size_t v6190 = (static_cast<size_t>(v6081) + static_cast<size_t>(1));
                                                                            const double v6192 = state.m_oscillatorPhase[v5673][v6190][v5417];
                                                                            const double v6193 = (v6192 * v6050);
                                                                            const bool v6194 = (v6081 == v6074);
                                                                            const bool v6195 = (v6194 == true);
                                                                            std::int64_t v6202;
                                                                            if (v6195)
                                                                            {
                                                                                v6202 = v6155;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v6196 = (static_cast<size_t>(v6081) + static_cast<size_t>(1));
                                                                                const std::int64_t v6197 = static_cast<std::int64_t>(v6196);
                                                                                const size_t v6198 = (static_cast<size_t>(v6074) + static_cast<size_t>(1));
                                                                                const std::int64_t v6199 = static_cast<std::int64_t>(v6198);
                                                                                const std::int64_t v6200 = (static_cast<std::int64_t>(v6155) - static_cast<std::int64_t>(v6197));
                                                                                const std::int64_t v6201 = (static_cast<std::int64_t>(v6200) + static_cast<std::int64_t>(v6199));
                                                                                v6202 = v6201;
                                                                            }

                                                                            const bool v6203 = (v6081 == v6074);
                                                                            const bool v6204 = (v6203 == true);
                                                                            double v6206;
                                                                            if (v6204)
                                                                            {
                                                                                v6206 = v6193;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6205 = (v6193 + v6083);
                                                                                v6206 = v6205;
                                                                            }

                                                                            const bool v6207 = (static_cast<std::int64_t>(0LL) < v6202);
                                                                            bool v6208;
                                                                            if (v6207)
                                                                            {
                                                                                v6208 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6208 = false;
                                                                            }

                                                                            bool v6228;
                                                                            size_t v6229;
                                                                            if (v6208)
                                                                            {
                                                                                const bool v6209 = (v6202 < static_cast<std::int64_t>(2048LL));
                                                                                bool v6210;
                                                                                if (v6209)
                                                                                {
                                                                                    v6210 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6210 = false;
                                                                                }

                                                                                bool v6226;
                                                                                size_t v6227;
                                                                                if (v6210)
                                                                                {
                                                                                    const size_t v6211 = static_cast<size_t>(v6202);
                                                                                    const size_t v6212 = (static_cast<size_t>(v6211) - static_cast<size_t>(1));
                                                                                    const size_t v6213 = (static_cast<size_t>(v6212) + static_cast<size_t>(1));
                                                                                    const float v6214 = static_cast<float>(v6213);
                                                                                    const float v6215 = (v6214 / 0x800000p-11f);
                                                                                    const double v6216 = static_cast<double>(v6215);
                                                                                    const double v6217 = (v6123 - v6216);
                                                                                    const double v6218 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                    const bool v6219 = (v6218 < v6217);
                                                                                    bool v6224;
                                                                                    size_t v6225;
                                                                                    if (v6219)
                                                                                    {
                                                                                        v6224 = false;
                                                                                        v6225 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6220 = (-v6217);
                                                                                        const bool v6221 = (v6218 < v6220);
                                                                                        bool v6222;
                                                                                        size_t v6223;
                                                                                        if (v6221)
                                                                                        {
                                                                                            v6222 = false;
                                                                                            v6223 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            v6222 = true;
                                                                                            v6223 = v6212;
                                                                                        }

                                                                                        v6224 = v6222;
                                                                                        v6225 = v6223;
                                                                                    }

                                                                                    v6226 = v6224;
                                                                                    v6227 = v6225;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6226 = false;
                                                                                    v6227 = size_t{};
                                                                                }

                                                                                v6228 = v6226;
                                                                                v6229 = v6227;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6228 = false;
                                                                                v6229 = size_t{};
                                                                            }

                                                                            if (v6228)
                                                                            {
                                                                                const size_t v6263 = (static_cast<size_t>(v6074) + static_cast<size_t>(1));
                                                                                const float v6265 = state.m_synthesisMagnitude[v6263][v5417];
                                                                                const size_t v6268 = (static_cast<size_t>(v6229) + static_cast<size_t>(1));
                                                                                const float v6270 = state.m_transform.m_synthesis.m_real[v6268][v5417];
                                                                                const size_t v6271 = (static_cast<size_t>(v6229) + static_cast<size_t>(1));
                                                                                const float v6273 = state.m_transform.m_synthesis.m_imag[v6271][v5417];
                                                                                const double v6274 = std::floor(v6206);
                                                                                const double v6275 = (v6206 - v6274);
                                                                                const float v6276 = static_cast<float>(v6275);
                                                                                const float v6277 = (v5690 * v6265);
                                                                                const bool v6278 = (0.0f <= v6276);
                                                                                bool v6279;
                                                                                if (v6278)
                                                                                {
                                                                                    v6279 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6279 = false;
                                                                                }

                                                                                const bool v6280 = (v6276 <= 1.0f);
                                                                                bool v6281;
                                                                                if (v6280)
                                                                                {
                                                                                    v6281 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6281 = false;
                                                                                }

                                                                                bool v6282;
                                                                                if (v6279)
                                                                                {
                                                                                    v6282 = v6281;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6282 = false;
                                                                                }

                                                                                const bool v6283 = (v6282 == true);
                                                                                float v6289;
                                                                                float v6290;
                                                                                if (v6283)
                                                                                {
                                                                                    const float v6284 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6276))[0];
                                                                                    const float v6285 = (v6277 * v6284);
                                                                                    const float v6286 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6276))[0];
                                                                                    const float v6287 = (v6277 * v6286);
                                                                                    v6289 = v6285;
                                                                                    v6290 = v6287;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const float v6288 = (v6277 * 0.0f);
                                                                                    v6289 = v6277;
                                                                                    v6290 = v6288;
                                                                                }

                                                                                const size_t v6291 = (static_cast<size_t>(v6229) + static_cast<size_t>(1));
                                                                                const float v6292 = (v6273 + v6290);
                                                                                const size_t v6293 = (static_cast<size_t>(v6229) + static_cast<size_t>(1));
                                                                                const float v6294 = (v6270 + v6289);
                                                                                state.m_transform.m_synthesis.m_real[v6293][v5417] = v6294;
                                                                                state.m_transform.m_synthesis.m_imag[v6291][v5417] = v6292;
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
                                                            struct loop_v6295_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v6295_Type loop_v6295;
                                                            for (std::size_t v6296 = 0; v6296 < 2047; ++v6296)
                                                            {
                                                                const size_t v6330 = (static_cast<size_t>(v6296) + static_cast<size_t>(1));
                                                                const float v6332 = state.m_synthesisMagnitude[v6330][v5417];
                                                                const size_t v6367 = (static_cast<size_t>(v6296) + static_cast<size_t>(1));
                                                                const double v6369 = state.m_oscillatorPhase[v5673][v6367][v5417];
                                                                const size_t v6372 = (static_cast<size_t>(v6296) + static_cast<size_t>(1));
                                                                const float v6374 = state.m_transform.m_synthesis.m_real[v6372][v5417];
                                                                const size_t v6375 = (static_cast<size_t>(v6296) + static_cast<size_t>(1));
                                                                const float v6377 = state.m_transform.m_synthesis.m_imag[v6375][v5417];
                                                                const double v6378 = std::floor(v6369);
                                                                const double v6379 = (v6369 - v6378);
                                                                const float v6380 = static_cast<float>(v6379);
                                                                const float v6381 = (v5687 * v6332);
                                                                const bool v6382 = (0.0f <= v6380);
                                                                bool v6383;
                                                                if (v6382)
                                                                {
                                                                    v6383 = true;
                                                                }
                                                                else
                                                                {
                                                                    v6383 = false;
                                                                }

                                                                const bool v6384 = (v6380 <= 1.0f);
                                                                bool v6385;
                                                                if (v6384)
                                                                {
                                                                    v6385 = true;
                                                                }
                                                                else
                                                                {
                                                                    v6385 = false;
                                                                }

                                                                bool v6386;
                                                                if (v6383)
                                                                {
                                                                    v6386 = v6385;
                                                                }
                                                                else
                                                                {
                                                                    v6386 = false;
                                                                }

                                                                const bool v6387 = (v6386 == true);
                                                                float v6393;
                                                                float v6394;
                                                                if (v6387)
                                                                {
                                                                    const float v6388 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6380))[0];
                                                                    const float v6389 = (v6381 * v6388);
                                                                    const float v6390 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6380))[0];
                                                                    const float v6391 = (v6381 * v6390);
                                                                    v6393 = v6389;
                                                                    v6394 = v6391;
                                                                }
                                                                else
                                                                {
                                                                    const float v6392 = (v6381 * 0.0f);
                                                                    v6393 = v6381;
                                                                    v6394 = v6392;
                                                                }

                                                                const size_t v6395 = (static_cast<size_t>(v6296) + static_cast<size_t>(1));
                                                                const float v6396 = (v6377 + v6394);
                                                                const size_t v6397 = (static_cast<size_t>(v6296) + static_cast<size_t>(1));
                                                                const float v6398 = (v6374 + v6393);
                                                                state.m_transform.m_synthesis.m_real[v6397][v5417] = v6398;
                                                                state.m_transform.m_synthesis.m_imag[v6395][v5417] = v6396;
                                                            }

                                                            const bool v6399 = (v5690 == 0.0f);
                                                            const bool v6400 = (v6399 == true);
                                                            if (v6400)
                                                            {
                                                            }
                                                            else
                                                            {
                                                                const bool v6401 = (v5451 == static_cast<std::int64_t>(1LL));
                                                                if (v6401)
                                                                {
                                                                    const bool v6402 = (v5452 == static_cast<std::int64_t>(1LL));
                                                                    if (v6402)
                                                                    {
                                                                        struct loop_v6403_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v6403_Type loop_v6403;
                                                                        for (std::size_t v6404 = 0; v6404 < 2047; ++v6404)
                                                                        {
                                                                            const size_t v6438 = (static_cast<size_t>(v6404) + static_cast<size_t>(1));
                                                                            const float v6440 = state.m_synthesisMagnitude[v6438][v5417];
                                                                            const size_t v6475 = (static_cast<size_t>(v6404) + static_cast<size_t>(1));
                                                                            const double v6477 = state.m_oscillatorPhase[v5673][v6475][v5417];
                                                                            const size_t v6480 = (static_cast<size_t>(v6404) + static_cast<size_t>(1));
                                                                            const float v6482 = state.m_transform.m_synthesis.m_real[v6480][v5417];
                                                                            const size_t v6483 = (static_cast<size_t>(v6404) + static_cast<size_t>(1));
                                                                            const float v6485 = state.m_transform.m_synthesis.m_imag[v6483][v5417];
                                                                            const double v6486 = std::floor(v6477);
                                                                            const double v6487 = (v6477 - v6486);
                                                                            const float v6488 = static_cast<float>(v6487);
                                                                            const float v6489 = (v5690 * v6440);
                                                                            const bool v6490 = (0.0f <= v6488);
                                                                            bool v6491;
                                                                            if (v6490)
                                                                            {
                                                                                v6491 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6491 = false;
                                                                            }

                                                                            const bool v6492 = (v6488 <= 1.0f);
                                                                            bool v6493;
                                                                            if (v6492)
                                                                            {
                                                                                v6493 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6493 = false;
                                                                            }

                                                                            bool v6494;
                                                                            if (v6491)
                                                                            {
                                                                                v6494 = v6493;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6494 = false;
                                                                            }

                                                                            const bool v6495 = (v6494 == true);
                                                                            float v6501;
                                                                            float v6502;
                                                                            if (v6495)
                                                                            {
                                                                                const float v6496 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6488))[0];
                                                                                const float v6497 = (v6489 * v6496);
                                                                                const float v6498 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6488))[0];
                                                                                const float v6499 = (v6489 * v6498);
                                                                                v6501 = v6497;
                                                                                v6502 = v6499;
                                                                            }
                                                                            else
                                                                            {
                                                                                const float v6500 = (v6489 * 0.0f);
                                                                                v6501 = v6489;
                                                                                v6502 = v6500;
                                                                            }

                                                                            const size_t v6503 = (static_cast<size_t>(v6404) + static_cast<size_t>(1));
                                                                            const float v6504 = (v6485 + v6502);
                                                                            const size_t v6505 = (static_cast<size_t>(v6404) + static_cast<size_t>(1));
                                                                            const float v6506 = (v6482 + v6501);
                                                                            state.m_transform.m_synthesis.m_real[v6505][v5417] = v6506;
                                                                            state.m_transform.m_synthesis.m_imag[v6503][v5417] = v6504;
                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                        const double v6507 = static_cast<double>(v5451);
                                                                        const double v6508 = static_cast<double>(v5452);
                                                                        const double v6509 = (v6507 / v6508);
                                                                        const size_t v6517 = state.m_graph.m_size[v5417];
                                                                        struct loop_v6518_Type
                                                                        {
                                                                        };

                                                                        [[maybe_unused]] loop_v6518_Type loop_v6518;
                                                                        for (std::size_t v6519 = 0; v6519 < v6517; ++v6519)
                                                                        {
                                                                            const size_t v6528 = state.m_graph.m_bins[v5417][v6519];
                                                                            const bool v6529 = (0 < v6528);
                                                                            size_t v6533;
                                                                            if (v6529)
                                                                            {
                                                                                const size_t v6531 = state.m_graph.m_bins[v5417][v6519];
                                                                                const size_t v6532 = (static_cast<size_t>(v6531) - static_cast<size_t>(1));
                                                                                v6533 = v6532;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6533 = 0;
                                                                            }

                                                                            const size_t v6535 = state.m_graph.m_roots[v5417][v6519];
                                                                            const bool v6536 = (0 < v6535);
                                                                            size_t v6540;
                                                                            if (v6536)
                                                                            {
                                                                                const size_t v6538 = state.m_graph.m_roots[v5417][v6519];
                                                                                const size_t v6539 = (static_cast<size_t>(v6538) - static_cast<size_t>(1));
                                                                                v6540 = v6539;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6540 = 0;
                                                                            }

                                                                            const double v6542 = state.m_graph.m_deltas[v5417][v6519];
                                                                            const bool v6544 = state.m_graph.m_small[v5417][v6519];
                                                                            const bool v6545 = (v6544 == true);
                                                                            if (v6545)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v6579 = (static_cast<size_t>(v6540) + static_cast<size_t>(1));
                                                                                const double v6581 = state.m_omega[v6579][v5417];
                                                                                const double v6582 = (v6581 * v6509);
                                                                                const double v6583 = (v6582 * 0x10000000000000p-40);
                                                                                const double v6584 = (-0x10000000000000p-40);
                                                                                const bool v6585 = (v6583 < v6584);
                                                                                double v6588;
                                                                                if (v6585)
                                                                                {
                                                                                    const double v6586 = (-0x10000000000000p-40);
                                                                                    v6588 = v6586;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6587 = (v6582 * 0x10000000000000p-40);
                                                                                    v6588 = v6587;
                                                                                }

                                                                                const bool v6589 = (0x10000000000000p-40 < v6588);
                                                                                double v6596;
                                                                                if (v6589)
                                                                                {
                                                                                    v6596 = 0x10000000000000p-40;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6590 = (v6582 * 0x10000000000000p-40);
                                                                                    const double v6591 = (-0x10000000000000p-40);
                                                                                    const bool v6592 = (v6590 < v6591);
                                                                                    double v6595;
                                                                                    if (v6592)
                                                                                    {
                                                                                        const double v6593 = (-0x10000000000000p-40);
                                                                                        v6595 = v6593;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6594 = (v6582 * 0x10000000000000p-40);
                                                                                        v6595 = v6594;
                                                                                    }

                                                                                    v6596 = v6595;
                                                                                }

                                                                                const bool v6597 = (v6596 < 0.0);
                                                                                double v6599;
                                                                                if (v6597)
                                                                                {
                                                                                    const double v6598 = (-v6596);
                                                                                    v6599 = v6598;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6599 = v6596;
                                                                                }

                                                                                const double v6600 = std::floor(v6599);
                                                                                const double v6601 = (v6599 - v6600);
                                                                                const bool v6602 = (0x10000000000000p-53 <= v6601);
                                                                                double v6604;
                                                                                if (v6602)
                                                                                {
                                                                                    const double v6603 = (v6600 + 1.0);
                                                                                    v6604 = v6603;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6604 = v6600;
                                                                                }

                                                                                const bool v6605 = (v6596 < 0.0);
                                                                                double v6607;
                                                                                if (v6605)
                                                                                {
                                                                                    const double v6606 = (-v6604);
                                                                                    v6607 = v6606;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6607 = v6604;
                                                                                }

                                                                                const std::int64_t v6608 = CodegenInteger::SaturatingFromFloat(v6607);
                                                                                const bool v6609 = (static_cast<std::int64_t>(1LL) <= v6608);
                                                                                std::int64_t v6610;
                                                                                if (v6609)
                                                                                {
                                                                                    v6610 = v6608;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6610 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                const bool v6611 = (v6610 <= static_cast<std::int64_t>(4095LL));
                                                                                std::int64_t v6614;
                                                                                if (v6611)
                                                                                {
                                                                                    const bool v6612 = (static_cast<std::int64_t>(1LL) <= v6608);
                                                                                    std::int64_t v6613;
                                                                                    if (v6612)
                                                                                    {
                                                                                        v6613 = v6608;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6613 = static_cast<std::int64_t>(1LL);
                                                                                    }

                                                                                    v6614 = v6613;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6614 = static_cast<std::int64_t>(4095LL);
                                                                                }

                                                                                const size_t v6649 = (static_cast<size_t>(v6540) + static_cast<size_t>(1));
                                                                                const double v6651 = state.m_oscillatorPhase[v5673][v6649][v5417];
                                                                                const double v6652 = (v6651 * v6509);
                                                                                const bool v6653 = (v6540 == v6533);
                                                                                const bool v6654 = (v6653 == true);
                                                                                std::int64_t v6661;
                                                                                if (v6654)
                                                                                {
                                                                                    v6661 = v6614;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const size_t v6655 = (static_cast<size_t>(v6540) + static_cast<size_t>(1));
                                                                                    const std::int64_t v6656 = static_cast<std::int64_t>(v6655);
                                                                                    const size_t v6657 = (static_cast<size_t>(v6533) + static_cast<size_t>(1));
                                                                                    const std::int64_t v6658 = static_cast<std::int64_t>(v6657);
                                                                                    const std::int64_t v6659 = (static_cast<std::int64_t>(v6614) - static_cast<std::int64_t>(v6656));
                                                                                    const std::int64_t v6660 = (static_cast<std::int64_t>(v6659) + static_cast<std::int64_t>(v6658));
                                                                                    v6661 = v6660;
                                                                                }

                                                                                const bool v6662 = (v6540 == v6533);
                                                                                const bool v6663 = (v6662 == true);
                                                                                double v6665;
                                                                                if (v6663)
                                                                                {
                                                                                    v6665 = v6652;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6664 = (v6652 + v6542);
                                                                                    v6665 = v6664;
                                                                                }

                                                                                const bool v6666 = (static_cast<std::int64_t>(0LL) < v6661);
                                                                                bool v6667;
                                                                                if (v6666)
                                                                                {
                                                                                    v6667 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6667 = false;
                                                                                }

                                                                                bool v6687;
                                                                                size_t v6688;
                                                                                if (v6667)
                                                                                {
                                                                                    const bool v6668 = (v6661 < static_cast<std::int64_t>(2048LL));
                                                                                    bool v6669;
                                                                                    if (v6668)
                                                                                    {
                                                                                        v6669 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6669 = false;
                                                                                    }

                                                                                    bool v6685;
                                                                                    size_t v6686;
                                                                                    if (v6669)
                                                                                    {
                                                                                        const size_t v6670 = static_cast<size_t>(v6661);
                                                                                        const size_t v6671 = (static_cast<size_t>(v6670) - static_cast<size_t>(1));
                                                                                        const size_t v6672 = (static_cast<size_t>(v6671) + static_cast<size_t>(1));
                                                                                        const float v6673 = static_cast<float>(v6672);
                                                                                        const float v6674 = (v6673 / 0x800000p-11f);
                                                                                        const double v6675 = static_cast<double>(v6674);
                                                                                        const double v6676 = (v6582 - v6675);
                                                                                        const double v6677 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                        const bool v6678 = (v6677 < v6676);
                                                                                        bool v6683;
                                                                                        size_t v6684;
                                                                                        if (v6678)
                                                                                        {
                                                                                            v6683 = false;
                                                                                            v6684 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            const double v6679 = (-v6676);
                                                                                            const bool v6680 = (v6677 < v6679);
                                                                                            bool v6681;
                                                                                            size_t v6682;
                                                                                            if (v6680)
                                                                                            {
                                                                                                v6681 = false;
                                                                                                v6682 = size_t{};
                                                                                            }
                                                                                            else
                                                                                            {
                                                                                                v6681 = true;
                                                                                                v6682 = v6671;
                                                                                            }

                                                                                            v6683 = v6681;
                                                                                            v6684 = v6682;
                                                                                        }

                                                                                        v6685 = v6683;
                                                                                        v6686 = v6684;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6685 = false;
                                                                                        v6686 = size_t{};
                                                                                    }

                                                                                    v6687 = v6685;
                                                                                    v6688 = v6686;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6687 = false;
                                                                                    v6688 = size_t{};
                                                                                }

                                                                                if (v6687)
                                                                                {
                                                                                    const size_t v6722 = (static_cast<size_t>(v6533) + static_cast<size_t>(1));
                                                                                    const float v6724 = state.m_synthesisMagnitude[v6722][v5417];
                                                                                    const size_t v6727 = (static_cast<size_t>(v6688) + static_cast<size_t>(1));
                                                                                    const float v6729 = state.m_transform.m_synthesis.m_real[v6727][v5417];
                                                                                    const size_t v6730 = (static_cast<size_t>(v6688) + static_cast<size_t>(1));
                                                                                    const float v6732 = state.m_transform.m_synthesis.m_imag[v6730][v5417];
                                                                                    const double v6733 = std::floor(v6665);
                                                                                    const double v6734 = (v6665 - v6733);
                                                                                    const float v6735 = static_cast<float>(v6734);
                                                                                    const float v6736 = (v5690 * v6724);
                                                                                    const bool v6737 = (0.0f <= v6735);
                                                                                    bool v6738;
                                                                                    if (v6737)
                                                                                    {
                                                                                        v6738 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6738 = false;
                                                                                    }

                                                                                    const bool v6739 = (v6735 <= 1.0f);
                                                                                    bool v6740;
                                                                                    if (v6739)
                                                                                    {
                                                                                        v6740 = true;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6740 = false;
                                                                                    }

                                                                                    bool v6741;
                                                                                    if (v6738)
                                                                                    {
                                                                                        v6741 = v6740;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        v6741 = false;
                                                                                    }

                                                                                    const bool v6742 = (v6741 == true);
                                                                                    float v6748;
                                                                                    float v6749;
                                                                                    if (v6742)
                                                                                    {
                                                                                        const float v6743 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6735))[0];
                                                                                        const float v6744 = (v6736 * v6743);
                                                                                        const float v6745 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6735))[0];
                                                                                        const float v6746 = (v6736 * v6745);
                                                                                        v6748 = v6744;
                                                                                        v6749 = v6746;
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const float v6747 = (v6736 * 0.0f);
                                                                                        v6748 = v6736;
                                                                                        v6749 = v6747;
                                                                                    }

                                                                                    const size_t v6750 = (static_cast<size_t>(v6688) + static_cast<size_t>(1));
                                                                                    const float v6751 = (v6732 + v6749);
                                                                                    const size_t v6752 = (static_cast<size_t>(v6688) + static_cast<size_t>(1));
                                                                                    const float v6753 = (v6729 + v6748);
                                                                                    state.m_transform.m_synthesis.m_real[v6752][v5417] = v6753;
                                                                                    state.m_transform.m_synthesis.m_imag[v6750][v5417] = v6751;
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
                                                                    const double v6754 = static_cast<double>(v5451);
                                                                    const double v6755 = static_cast<double>(v5452);
                                                                    const double v6756 = (v6754 / v6755);
                                                                    const size_t v6764 = state.m_graph.m_size[v5417];
                                                                    struct loop_v6765_Type
                                                                    {
                                                                    };

                                                                    [[maybe_unused]] loop_v6765_Type loop_v6765;
                                                                    for (std::size_t v6766 = 0; v6766 < v6764; ++v6766)
                                                                    {
                                                                        const size_t v6775 = state.m_graph.m_bins[v5417][v6766];
                                                                        const bool v6776 = (0 < v6775);
                                                                        size_t v6780;
                                                                        if (v6776)
                                                                        {
                                                                            const size_t v6778 = state.m_graph.m_bins[v5417][v6766];
                                                                            const size_t v6779 = (static_cast<size_t>(v6778) - static_cast<size_t>(1));
                                                                            v6780 = v6779;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6780 = 0;
                                                                        }

                                                                        const size_t v6782 = state.m_graph.m_roots[v5417][v6766];
                                                                        const bool v6783 = (0 < v6782);
                                                                        size_t v6787;
                                                                        if (v6783)
                                                                        {
                                                                            const size_t v6785 = state.m_graph.m_roots[v5417][v6766];
                                                                            const size_t v6786 = (static_cast<size_t>(v6785) - static_cast<size_t>(1));
                                                                            v6787 = v6786;
                                                                        }
                                                                        else
                                                                        {
                                                                            v6787 = 0;
                                                                        }

                                                                        const double v6789 = state.m_graph.m_deltas[v5417][v6766];
                                                                        const bool v6791 = state.m_graph.m_small[v5417][v6766];
                                                                        const bool v6792 = (v6791 == true);
                                                                        if (v6792)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v6826 = (static_cast<size_t>(v6787) + static_cast<size_t>(1));
                                                                            const double v6828 = state.m_omega[v6826][v5417];
                                                                            const double v6829 = (v6828 * v6756);
                                                                            const double v6830 = (v6829 * 0x10000000000000p-40);
                                                                            const double v6831 = (-0x10000000000000p-40);
                                                                            const bool v6832 = (v6830 < v6831);
                                                                            double v6835;
                                                                            if (v6832)
                                                                            {
                                                                                const double v6833 = (-0x10000000000000p-40);
                                                                                v6835 = v6833;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6834 = (v6829 * 0x10000000000000p-40);
                                                                                v6835 = v6834;
                                                                            }

                                                                            const bool v6836 = (0x10000000000000p-40 < v6835);
                                                                            double v6843;
                                                                            if (v6836)
                                                                            {
                                                                                v6843 = 0x10000000000000p-40;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6837 = (v6829 * 0x10000000000000p-40);
                                                                                const double v6838 = (-0x10000000000000p-40);
                                                                                const bool v6839 = (v6837 < v6838);
                                                                                double v6842;
                                                                                if (v6839)
                                                                                {
                                                                                    const double v6840 = (-0x10000000000000p-40);
                                                                                    v6842 = v6840;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const double v6841 = (v6829 * 0x10000000000000p-40);
                                                                                    v6842 = v6841;
                                                                                }

                                                                                v6843 = v6842;
                                                                            }

                                                                            const bool v6844 = (v6843 < 0.0);
                                                                            double v6846;
                                                                            if (v6844)
                                                                            {
                                                                                const double v6845 = (-v6843);
                                                                                v6846 = v6845;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6846 = v6843;
                                                                            }

                                                                            const double v6847 = std::floor(v6846);
                                                                            const double v6848 = (v6846 - v6847);
                                                                            const bool v6849 = (0x10000000000000p-53 <= v6848);
                                                                            double v6851;
                                                                            if (v6849)
                                                                            {
                                                                                const double v6850 = (v6847 + 1.0);
                                                                                v6851 = v6850;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6851 = v6847;
                                                                            }

                                                                            const bool v6852 = (v6843 < 0.0);
                                                                            double v6854;
                                                                            if (v6852)
                                                                            {
                                                                                const double v6853 = (-v6851);
                                                                                v6854 = v6853;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6854 = v6851;
                                                                            }

                                                                            const std::int64_t v6855 = CodegenInteger::SaturatingFromFloat(v6854);
                                                                            const bool v6856 = (static_cast<std::int64_t>(1LL) <= v6855);
                                                                            std::int64_t v6857;
                                                                            if (v6856)
                                                                            {
                                                                                v6857 = v6855;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6857 = static_cast<std::int64_t>(1LL);
                                                                            }

                                                                            const bool v6858 = (v6857 <= static_cast<std::int64_t>(4095LL));
                                                                            std::int64_t v6861;
                                                                            if (v6858)
                                                                            {
                                                                                const bool v6859 = (static_cast<std::int64_t>(1LL) <= v6855);
                                                                                std::int64_t v6860;
                                                                                if (v6859)
                                                                                {
                                                                                    v6860 = v6855;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6860 = static_cast<std::int64_t>(1LL);
                                                                                }

                                                                                v6861 = v6860;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6861 = static_cast<std::int64_t>(4095LL);
                                                                            }

                                                                            const size_t v6896 = (static_cast<size_t>(v6787) + static_cast<size_t>(1));
                                                                            const double v6898 = state.m_oscillatorPhase[v5673][v6896][v5417];
                                                                            const double v6899 = (v6898 * v6756);
                                                                            const bool v6900 = (v6787 == v6780);
                                                                            const bool v6901 = (v6900 == true);
                                                                            std::int64_t v6908;
                                                                            if (v6901)
                                                                            {
                                                                                v6908 = v6861;
                                                                            }
                                                                            else
                                                                            {
                                                                                const size_t v6902 = (static_cast<size_t>(v6787) + static_cast<size_t>(1));
                                                                                const std::int64_t v6903 = static_cast<std::int64_t>(v6902);
                                                                                const size_t v6904 = (static_cast<size_t>(v6780) + static_cast<size_t>(1));
                                                                                const std::int64_t v6905 = static_cast<std::int64_t>(v6904);
                                                                                const std::int64_t v6906 = (static_cast<std::int64_t>(v6861) - static_cast<std::int64_t>(v6903));
                                                                                const std::int64_t v6907 = (static_cast<std::int64_t>(v6906) + static_cast<std::int64_t>(v6905));
                                                                                v6908 = v6907;
                                                                            }

                                                                            const bool v6909 = (v6787 == v6780);
                                                                            const bool v6910 = (v6909 == true);
                                                                            double v6912;
                                                                            if (v6910)
                                                                            {
                                                                                v6912 = v6899;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v6911 = (v6899 + v6789);
                                                                                v6912 = v6911;
                                                                            }

                                                                            const bool v6913 = (static_cast<std::int64_t>(0LL) < v6908);
                                                                            bool v6914;
                                                                            if (v6913)
                                                                            {
                                                                                v6914 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6914 = false;
                                                                            }

                                                                            bool v6934;
                                                                            size_t v6935;
                                                                            if (v6914)
                                                                            {
                                                                                const bool v6915 = (v6908 < static_cast<std::int64_t>(2048LL));
                                                                                bool v6916;
                                                                                if (v6915)
                                                                                {
                                                                                    v6916 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6916 = false;
                                                                                }

                                                                                bool v6932;
                                                                                size_t v6933;
                                                                                if (v6916)
                                                                                {
                                                                                    const size_t v6917 = static_cast<size_t>(v6908);
                                                                                    const size_t v6918 = (static_cast<size_t>(v6917) - static_cast<size_t>(1));
                                                                                    const size_t v6919 = (static_cast<size_t>(v6918) + static_cast<size_t>(1));
                                                                                    const float v6920 = static_cast<float>(v6919);
                                                                                    const float v6921 = (v6920 / 0x800000p-11f);
                                                                                    const double v6922 = static_cast<double>(v6921);
                                                                                    const double v6923 = (v6829 - v6922);
                                                                                    const double v6924 = (0x10000000000000p-53 / 0x10000000000000p-42);
                                                                                    const bool v6925 = (v6924 < v6923);
                                                                                    bool v6930;
                                                                                    size_t v6931;
                                                                                    if (v6925)
                                                                                    {
                                                                                        v6930 = false;
                                                                                        v6931 = size_t{};
                                                                                    }
                                                                                    else
                                                                                    {
                                                                                        const double v6926 = (-v6923);
                                                                                        const bool v6927 = (v6924 < v6926);
                                                                                        bool v6928;
                                                                                        size_t v6929;
                                                                                        if (v6927)
                                                                                        {
                                                                                            v6928 = false;
                                                                                            v6929 = size_t{};
                                                                                        }
                                                                                        else
                                                                                        {
                                                                                            v6928 = true;
                                                                                            v6929 = v6918;
                                                                                        }

                                                                                        v6930 = v6928;
                                                                                        v6931 = v6929;
                                                                                    }

                                                                                    v6932 = v6930;
                                                                                    v6933 = v6931;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6932 = false;
                                                                                    v6933 = size_t{};
                                                                                }

                                                                                v6934 = v6932;
                                                                                v6935 = v6933;
                                                                            }
                                                                            else
                                                                            {
                                                                                v6934 = false;
                                                                                v6935 = size_t{};
                                                                            }

                                                                            if (v6934)
                                                                            {
                                                                                const size_t v6969 = (static_cast<size_t>(v6780) + static_cast<size_t>(1));
                                                                                const float v6971 = state.m_synthesisMagnitude[v6969][v5417];
                                                                                const size_t v6974 = (static_cast<size_t>(v6935) + static_cast<size_t>(1));
                                                                                const float v6976 = state.m_transform.m_synthesis.m_real[v6974][v5417];
                                                                                const size_t v6977 = (static_cast<size_t>(v6935) + static_cast<size_t>(1));
                                                                                const float v6979 = state.m_transform.m_synthesis.m_imag[v6977][v5417];
                                                                                const double v6980 = std::floor(v6912);
                                                                                const double v6981 = (v6912 - v6980);
                                                                                const float v6982 = static_cast<float>(v6981);
                                                                                const float v6983 = (v5690 * v6971);
                                                                                const bool v6984 = (0.0f <= v6982);
                                                                                bool v6985;
                                                                                if (v6984)
                                                                                {
                                                                                    v6985 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6985 = false;
                                                                                }

                                                                                const bool v6986 = (v6982 <= 1.0f);
                                                                                bool v6987;
                                                                                if (v6986)
                                                                                {
                                                                                    v6987 = true;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6987 = false;
                                                                                }

                                                                                bool v6988;
                                                                                if (v6985)
                                                                                {
                                                                                    v6988 = v6987;
                                                                                }
                                                                                else
                                                                                {
                                                                                    v6988 = false;
                                                                                }

                                                                                const bool v6989 = (v6988 == true);
                                                                                float v6995;
                                                                                float v6996;
                                                                                if (v6989)
                                                                                {
                                                                                    const float v6990 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v6982))[0];
                                                                                    const float v6991 = (v6983 * v6990);
                                                                                    const float v6992 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v6982))[0];
                                                                                    const float v6993 = (v6983 * v6992);
                                                                                    v6995 = v6991;
                                                                                    v6996 = v6993;
                                                                                }
                                                                                else
                                                                                {
                                                                                    const float v6994 = (v6983 * 0.0f);
                                                                                    v6995 = v6983;
                                                                                    v6996 = v6994;
                                                                                }

                                                                                const size_t v6997 = (static_cast<size_t>(v6935) + static_cast<size_t>(1));
                                                                                const float v6998 = (v6979 + v6996);
                                                                                const size_t v6999 = (static_cast<size_t>(v6935) + static_cast<size_t>(1));
                                                                                const float v7000 = (v6976 + v6995);
                                                                                state.m_transform.m_synthesis.m_real[v6999][v5417] = v7000;
                                                                                state.m_transform.m_synthesis.m_imag[v6997][v5417] = v6998;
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
                                                const size_t v7001 = input.m_frame.m_frameSize;
                                                struct loop_v7002_Type
                                                {
                                                };

                                                [[maybe_unused]] loop_v7002_Type loop_v7002;
                                                for (std::size_t v7003 = 0; v7003 < v7001; ++v7003)
                                                {
                                                    const float v7037 = state.m_windowCosine[v7003];
                                                    const float v7038 = (1.0f - v7037);
                                                    const float v7039 = (0x800000p-24f * v7038);
                                                    const size_t v7040 = input.m_frame.m_count;
                                                    struct loop_v7041_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v7041_Type loop_v7041;
                                                    for (std::size_t v7042 = 0; v7042 < v7040; ++v7042)
                                                    {
                                                        const float v7045 = state.m_transform.m_output.m_table[v7003][v7042];
                                                        const float v7046 = (v7045 * v7039);
                                                        state.m_transform.m_output.m_table[v7003][v7042] = v7046;
                                                    }

                                                }

                                            }
                                            else
                                            {
                                                if (input.m_frame.m_stage == 10u)
                                                {
                                                    const size_t v7047 = input.m_frame.m_count;
                                                    struct loop_v7048_Type
                                                    {
                                                    };

                                                    [[maybe_unused]] loop_v7048_Type loop_v7048;
                                                    for (std::size_t v7049 = 0; v7049 < v7047; ++v7049)
                                                    {
                                                        const size_t v7050 = 0;
                                                        state.m_graph.m_size[v7049] = v7050;
                                                        [[maybe_unused]] float loop_v7051;
                                                        loop_v7051 = 0.0f;
                                                        for (std::size_t v7052 = 0; v7052 < 2047; ++v7052)
                                                        {
                                                            const size_t v7086 = (static_cast<size_t>(v7052) + static_cast<size_t>(1));
                                                            const float v7088 = state.m_analysisMagnitude[v7086][v7049];
                                                            const size_t v7122 = (static_cast<size_t>(v7052) + static_cast<size_t>(1));
                                                            const float v7124 = state.m_previousMagnitude[v7122][v7049];
                                                            const bool v7125 = (loop_v7051 <= v7088);
                                                            float v7126;
                                                            if (v7125)
                                                            {
                                                                v7126 = v7088;
                                                            }
                                                            else
                                                            {
                                                                v7126 = loop_v7051;
                                                            }

                                                            const bool v7127 = (v7126 <= v7124);
                                                            float v7130;
                                                            if (v7127)
                                                            {
                                                                v7130 = v7124;
                                                            }
                                                            else
                                                            {
                                                                const bool v7128 = (loop_v7051 <= v7088);
                                                                float v7129;
                                                                if (v7128)
                                                                {
                                                                    v7129 = v7088;
                                                                }
                                                                else
                                                                {
                                                                    v7129 = loop_v7051;
                                                                }

                                                                v7130 = v7129;
                                                            }

                                                            loop_v7051 = v7130;
                                                        }

                                                        const bool v7131 = (input.m_schmitt == true);
                                                        double v7132;
                                                        if (v7131)
                                                        {
                                                            v7132 = 0x10763f01e8e5aep-64;
                                                        }
                                                        else
                                                        {
                                                            v7132 = input.m_fixedFloor;
                                                        }

                                                        const double v7133 = static_cast<double>(loop_v7051);
                                                        const double v7134 = (v7133 * v7132);
                                                        const float v7135 = static_cast<float>(v7134);
                                                        const double v7136 = static_cast<double>(loop_v7051);
                                                        const double v7137 = (v7136 * 0x10624dd2f1a9fcp-62);
                                                        const float v7138 = static_cast<float>(v7137);
                                                        struct loop_v7139_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v7139_Type loop_v7139;
                                                        for (std::size_t v7140 = 0; v7140 < 2047; ++v7140)
                                                        {
                                                            const size_t v7174 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                            const float v7176 = state.m_analysisMagnitude[v7174][v7049];
                                                            const size_t v7185 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                            const unsigned v7186 = state.m_graph.m_gates[v7049][v7185];
                                                            const size_t v7187 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                            const bool v7188 = (input.m_schmitt == true);
                                                            unsigned v7198;
                                                            if (v7188)
                                                            {
                                                                const bool v7189 = (v7176 <= 0.0f);
                                                                unsigned v7195;
                                                                if (v7189)
                                                                {
                                                                    v7195 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v7190 = (v7176 < v7135);
                                                                    unsigned v7194;
                                                                    if (v7190)
                                                                    {
                                                                        v7194 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v7193;
                                                                        if (v7186 == 0u)
                                                                        {
                                                                            const bool v7191 = (v7138 < v7176);
                                                                            unsigned v7192;
                                                                            if (v7191)
                                                                            {
                                                                                v7192 = 1u;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7192 = 0u;
                                                                            }

                                                                            v7193 = v7192;
                                                                        }
                                                                        else
                                                                        {
                                                                            if (v7186 == 1u)
                                                                            {
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            v7193 = 2u;
                                                                        }

                                                                        v7194 = v7193;
                                                                    }

                                                                    v7195 = v7194;
                                                                }

                                                                v7198 = v7195;
                                                            }
                                                            else
                                                            {
                                                                const bool v7196 = (v7176 < v7135);
                                                                unsigned v7197;
                                                                if (v7196)
                                                                {
                                                                    v7197 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    v7197 = 2u;
                                                                }

                                                                v7198 = v7197;
                                                            }

                                                            state.m_graph.m_gates[v7049][v7187] = v7198;
                                                            const bool v7199 = (input.m_schmitt == true);
                                                            unsigned v7209;
                                                            if (v7199)
                                                            {
                                                                const bool v7200 = (v7176 <= 0.0f);
                                                                unsigned v7206;
                                                                if (v7200)
                                                                {
                                                                    v7206 = 0u;
                                                                }
                                                                else
                                                                {
                                                                    const bool v7201 = (v7176 < v7135);
                                                                    unsigned v7205;
                                                                    if (v7201)
                                                                    {
                                                                        v7205 = 0u;
                                                                    }
                                                                    else
                                                                    {
                                                                        unsigned v7204;
                                                                        if (v7186 == 0u)
                                                                        {
                                                                            const bool v7202 = (v7138 < v7176);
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
                                                                            if (v7186 == 1u)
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
                                                                const bool v7207 = (v7176 < v7135);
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

                                                            if (v7209 == 0u)
                                                            {
                                                                const std::uint64_t v7210 = (state.m_rng[v7049] + static_cast<std::uint64_t>(11400714819323198485ULL));
                                                                const std::uint64_t v7211 = (v7210 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                                                                const std::uint64_t v7212 = (v7210 ^ v7211);
                                                                const std::uint64_t v7213 = (v7212 * static_cast<std::uint64_t>(13787848793156543929ULL));
                                                                const std::uint64_t v7214 = (v7213 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                                                                const std::uint64_t v7215 = (v7213 ^ v7214);
                                                                const std::uint64_t v7216 = (v7215 * static_cast<std::uint64_t>(10723151780598845931ULL));
                                                                const std::uint64_t v7217 = (v7216 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                                                                const std::uint64_t v7218 = (v7216 ^ v7217);
                                                                const std::uint64_t v7219 = (v7218 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                                                                const double v7220 = static_cast<double>(v7219);
                                                                const float v7221 = static_cast<float>(v7220);
                                                                const float v7222 = (1.0f / 0x800000p1f);
                                                                const float v7223 = (v7221 * v7222);
                                                                const float v7224 = (v7223 - 0x800000p-24f);
                                                                state.m_rng[v7049] = v7210;
                                                                const size_t v7232 = state.m_graph.m_size[v7049];
                                                                const bool v7233 = (v7232 < 2047);
                                                                if (v7233)
                                                                {
                                                                    const size_t v7234 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                                    const size_t v7235 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                                    const size_t v7236 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                                    const double v7237 = static_cast<double>(v7224);
                                                                    const bool v7238 = true;
                                                                    const size_t v7239 = (static_cast<size_t>(v7232) + static_cast<size_t>(1));
                                                                    state.m_graph.m_size[v7049] = v7239;
                                                                    state.m_graph.m_lookup[v7049][v7234] = v7232;
                                                                    state.m_graph.m_bins[v7049][v7232] = v7235;
                                                                    state.m_graph.m_roots[v7049][v7232] = v7236;
                                                                    state.m_graph.m_deltas[v7049][v7232] = v7237;
                                                                    state.m_graph.m_small[v7049][v7232] = v7238;
                                                                }
                                                                else
                                                                {
                                                                }

                                                            }
                                                            else
                                                            {
                                                                if (v7209 == 1u)
                                                                {
                                                                    const size_t v7273 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                                    const float v7275 = state.m_previousMagnitude[v7273][v7049];
                                                                    const size_t v7276 = (static_cast<size_t>(v7140) + static_cast<size_t>(2047));
                                                                    const size_t v7277 = state.m_queue.m_size;
                                                                    const bool v7278 = (v7277 < 4096);
                                                                    if (v7278)
                                                                    {
                                                                        state.m_queue.Push(v7275, v7276);
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v7312 = (static_cast<size_t>(v7140) + static_cast<size_t>(1));
                                                                    const float v7314 = state.m_previousMagnitude[v7312][v7049];
                                                                    const size_t v7315 = (static_cast<size_t>(v7140) + static_cast<size_t>(2047));
                                                                    const size_t v7316 = state.m_queue.m_size;
                                                                    const bool v7317 = (v7316 < 4096);
                                                                    if (v7317)
                                                                    {
                                                                        state.m_queue.Push(v7314, v7315);
                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                }

                                                            }

                                                        }

                                                        struct loop_v7318_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v7318_Type loop_v7318;
                                                        for (std::size_t v7319 = 0; v7319 < 4094; ++v7319)
                                                        {
                                                            [[maybe_unused]] const auto v7320 = state.m_queue.TryPop();
                                                            bool v7325;
                                                            size_t v7326;
                                                            bool v7327;
                                                            if (v7320.m_present)
                                                            {
                                                                const bool v7321 = (2047 <= v7320.m_value.m_payload);
                                                                size_t v7323;
                                                                bool v7324;
                                                                if (v7321)
                                                                {
                                                                    const size_t v7322 = (static_cast<size_t>(v7320.m_value.m_payload) - static_cast<size_t>(2047));
                                                                    v7323 = v7322;
                                                                    v7324 = true;
                                                                }
                                                                else
                                                                {
                                                                    v7323 = v7320.m_value.m_payload;
                                                                    v7324 = false;
                                                                }

                                                                v7325 = true;
                                                                v7326 = v7323;
                                                                v7327 = v7324;
                                                            }
                                                            else
                                                            {
                                                                v7325 = false;
                                                                v7326 = size_t{};
                                                                v7327 = bool{};
                                                            }

                                                            bool v7807;
                                                            if (v7325)
                                                            {
                                                                const bool v7329 = (v7327 == true);
                                                                if (v7329)
                                                                {
                                                                    const size_t v7338 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                    const size_t v7339 = state.m_graph.m_lookup[v7049][v7338];
                                                                    const size_t v7340 = state.m_graph.m_size[v7049];
                                                                    const bool v7341 = (v7339 < v7340);
                                                                    bool v7342;
                                                                    if (v7341)
                                                                    {
                                                                        v7342 = true;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7342 = false;
                                                                    }

                                                                    bool v7348;
                                                                    if (v7342)
                                                                    {
                                                                        const size_t v7344 = state.m_graph.m_bins[v7049][v7339];
                                                                        const size_t v7345 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                        const bool v7346 = (v7344 == v7345);
                                                                        bool v7347;
                                                                        if (v7346)
                                                                        {
                                                                            v7347 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7347 = false;
                                                                        }

                                                                        v7348 = v7347;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7348 = false;
                                                                    }

                                                                    const bool v7349 = (v7348 == true);
                                                                    if (v7349)
                                                                    {
                                                                    }
                                                                    else
                                                                    {
                                                                        const size_t v7383 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                        const double v7385 = state.m_omega[v7383][v7049];
                                                                        const size_t v7393 = state.m_graph.m_size[v7049];
                                                                        const bool v7394 = (v7393 < 2047);
                                                                        if (v7394)
                                                                        {
                                                                            const size_t v7395 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const size_t v7396 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const size_t v7397 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const double v7398 = (v7385 * 0x10000000000000p-42);
                                                                            const bool v7399 = false;
                                                                            const size_t v7400 = (static_cast<size_t>(v7393) + static_cast<size_t>(1));
                                                                            state.m_graph.m_size[v7049] = v7400;
                                                                            state.m_graph.m_lookup[v7049][v7395] = v7393;
                                                                            state.m_graph.m_bins[v7049][v7393] = v7396;
                                                                            state.m_graph.m_roots[v7049][v7393] = v7397;
                                                                            state.m_graph.m_deltas[v7049][v7393] = v7398;
                                                                            state.m_graph.m_small[v7049][v7393] = v7399;
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                        const size_t v7434 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                        const float v7436 = state.m_analysisMagnitude[v7434][v7049];
                                                                        const size_t v7437 = state.m_queue.m_size;
                                                                        const bool v7438 = (v7437 < 4096);
                                                                        if (v7438)
                                                                        {
                                                                            state.m_queue.Push(v7436, v7326);
                                                                        }
                                                                        else
                                                                        {
                                                                        }

                                                                    }

                                                                }
                                                                else
                                                                {
                                                                    const size_t v7439 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                    const bool v7440 = (v7439 < 2047);
                                                                    bool v7441;
                                                                    size_t v7442;
                                                                    if (v7440)
                                                                    {
                                                                        v7441 = true;
                                                                        v7442 = v7439;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7441 = false;
                                                                        v7442 = size_t{};
                                                                    }

                                                                    if (v7441)
                                                                    {
                                                                        const size_t v7451 = (static_cast<size_t>(v7442) + static_cast<size_t>(1));
                                                                        const size_t v7452 = state.m_graph.m_lookup[v7049][v7451];
                                                                        const size_t v7453 = state.m_graph.m_size[v7049];
                                                                        const bool v7454 = (v7452 < v7453);
                                                                        bool v7455;
                                                                        if (v7454)
                                                                        {
                                                                            v7455 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7455 = false;
                                                                        }

                                                                        bool v7461;
                                                                        if (v7455)
                                                                        {
                                                                            const size_t v7457 = state.m_graph.m_bins[v7049][v7452];
                                                                            const size_t v7458 = (static_cast<size_t>(v7442) + static_cast<size_t>(1));
                                                                            const bool v7459 = (v7457 == v7458);
                                                                            bool v7460;
                                                                            if (v7459)
                                                                            {
                                                                                v7460 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7460 = false;
                                                                            }

                                                                            v7461 = v7460;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7461 = false;
                                                                        }

                                                                        const bool v7462 = (v7461 == true);
                                                                        if (v7462)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v7472 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const size_t v7473 = state.m_graph.m_lookup[v7049][v7472];
                                                                            const size_t v7474 = state.m_graph.m_roots[v7049][v7473];
                                                                            const bool v7475 = (0 < v7474);
                                                                            size_t v7482;
                                                                            if (v7475)
                                                                            {
                                                                                const size_t v7478 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                                const size_t v7479 = state.m_graph.m_lookup[v7049][v7478];
                                                                                const size_t v7480 = state.m_graph.m_roots[v7049][v7479];
                                                                                const size_t v7481 = (static_cast<size_t>(v7480) - static_cast<size_t>(1));
                                                                                v7482 = v7481;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7482 = 0;
                                                                            }

                                                                            const size_t v7485 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const size_t v7486 = state.m_graph.m_lookup[v7049][v7485];
                                                                            const double v7487 = state.m_graph.m_deltas[v7049][v7486];
                                                                            const size_t v7526 = (static_cast<size_t>(v7442) + static_cast<size_t>(1));
                                                                            const float v7528 = state.m_analysisPhase[v7526][v7049];
                                                                            const size_t v7562 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const float v7564 = state.m_analysisPhase[v7562][v7049];
                                                                            const float v7565 = (v7528 - v7564);
                                                                            const double v7566 = static_cast<double>(v7565);
                                                                            const bool v7567 = (v7482 == v7326);
                                                                            const bool v7568 = (v7567 == true);
                                                                            double v7570;
                                                                            if (v7568)
                                                                            {
                                                                                v7570 = v7566;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v7569 = (v7566 + v7487);
                                                                                v7570 = v7569;
                                                                            }

                                                                            const size_t v7578 = state.m_graph.m_size[v7049];
                                                                            const bool v7579 = (v7578 < 2047);
                                                                            if (v7579)
                                                                            {
                                                                                const size_t v7580 = (static_cast<size_t>(v7442) + static_cast<size_t>(1));
                                                                                const size_t v7581 = (static_cast<size_t>(v7442) + static_cast<size_t>(1));
                                                                                const size_t v7582 = (static_cast<size_t>(v7482) + static_cast<size_t>(1));
                                                                                const bool v7583 = false;
                                                                                const size_t v7584 = (static_cast<size_t>(v7578) + static_cast<size_t>(1));
                                                                                state.m_graph.m_size[v7049] = v7584;
                                                                                state.m_graph.m_lookup[v7049][v7580] = v7578;
                                                                                state.m_graph.m_bins[v7049][v7578] = v7581;
                                                                                state.m_graph.m_roots[v7049][v7578] = v7582;
                                                                                state.m_graph.m_deltas[v7049][v7578] = v7570;
                                                                                state.m_graph.m_small[v7049][v7578] = v7583;
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            const size_t v7618 = (static_cast<size_t>(v7442) + static_cast<size_t>(1));
                                                                            const float v7620 = state.m_analysisMagnitude[v7618][v7049];
                                                                            const size_t v7621 = state.m_queue.m_size;
                                                                            const bool v7622 = (v7621 < 4096);
                                                                            if (v7622)
                                                                            {
                                                                                state.m_queue.Push(v7620, v7442);
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                        }

                                                                    }
                                                                    else
                                                                    {
                                                                    }

                                                                    const bool v7623 = (0 < v7326);
                                                                    bool v7625;
                                                                    size_t v7626;
                                                                    if (v7623)
                                                                    {
                                                                        const size_t v7624 = (static_cast<size_t>(v7326) - static_cast<size_t>(1));
                                                                        v7625 = true;
                                                                        v7626 = v7624;
                                                                    }
                                                                    else
                                                                    {
                                                                        v7625 = false;
                                                                        v7626 = size_t{};
                                                                    }

                                                                    if (v7625)
                                                                    {
                                                                        const size_t v7635 = (static_cast<size_t>(v7626) + static_cast<size_t>(1));
                                                                        const size_t v7636 = state.m_graph.m_lookup[v7049][v7635];
                                                                        const size_t v7637 = state.m_graph.m_size[v7049];
                                                                        const bool v7638 = (v7636 < v7637);
                                                                        bool v7639;
                                                                        if (v7638)
                                                                        {
                                                                            v7639 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7639 = false;
                                                                        }

                                                                        bool v7645;
                                                                        if (v7639)
                                                                        {
                                                                            const size_t v7641 = state.m_graph.m_bins[v7049][v7636];
                                                                            const size_t v7642 = (static_cast<size_t>(v7626) + static_cast<size_t>(1));
                                                                            const bool v7643 = (v7641 == v7642);
                                                                            bool v7644;
                                                                            if (v7643)
                                                                            {
                                                                                v7644 = true;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7644 = false;
                                                                            }

                                                                            v7645 = v7644;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7645 = false;
                                                                        }

                                                                        const bool v7646 = (v7645 == true);
                                                                        if (v7646)
                                                                        {
                                                                        }
                                                                        else
                                                                        {
                                                                            const size_t v7656 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const size_t v7657 = state.m_graph.m_lookup[v7049][v7656];
                                                                            const size_t v7658 = state.m_graph.m_roots[v7049][v7657];
                                                                            const bool v7659 = (0 < v7658);
                                                                            size_t v7666;
                                                                            if (v7659)
                                                                            {
                                                                                const size_t v7662 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                                const size_t v7663 = state.m_graph.m_lookup[v7049][v7662];
                                                                                const size_t v7664 = state.m_graph.m_roots[v7049][v7663];
                                                                                const size_t v7665 = (static_cast<size_t>(v7664) - static_cast<size_t>(1));
                                                                                v7666 = v7665;
                                                                            }
                                                                            else
                                                                            {
                                                                                v7666 = 0;
                                                                            }

                                                                            const size_t v7669 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const size_t v7670 = state.m_graph.m_lookup[v7049][v7669];
                                                                            const double v7671 = state.m_graph.m_deltas[v7049][v7670];
                                                                            const size_t v7710 = (static_cast<size_t>(v7626) + static_cast<size_t>(1));
                                                                            const float v7712 = state.m_analysisPhase[v7710][v7049];
                                                                            const size_t v7746 = (static_cast<size_t>(v7326) + static_cast<size_t>(1));
                                                                            const float v7748 = state.m_analysisPhase[v7746][v7049];
                                                                            const float v7749 = (v7712 - v7748);
                                                                            const double v7750 = static_cast<double>(v7749);
                                                                            const bool v7751 = (v7666 == v7326);
                                                                            const bool v7752 = (v7751 == true);
                                                                            double v7754;
                                                                            if (v7752)
                                                                            {
                                                                                v7754 = v7750;
                                                                            }
                                                                            else
                                                                            {
                                                                                const double v7753 = (v7750 + v7671);
                                                                                v7754 = v7753;
                                                                            }

                                                                            const size_t v7762 = state.m_graph.m_size[v7049];
                                                                            const bool v7763 = (v7762 < 2047);
                                                                            if (v7763)
                                                                            {
                                                                                const size_t v7764 = (static_cast<size_t>(v7626) + static_cast<size_t>(1));
                                                                                const size_t v7765 = (static_cast<size_t>(v7626) + static_cast<size_t>(1));
                                                                                const size_t v7766 = (static_cast<size_t>(v7666) + static_cast<size_t>(1));
                                                                                const bool v7767 = false;
                                                                                const size_t v7768 = (static_cast<size_t>(v7762) + static_cast<size_t>(1));
                                                                                state.m_graph.m_size[v7049] = v7768;
                                                                                state.m_graph.m_lookup[v7049][v7764] = v7762;
                                                                                state.m_graph.m_bins[v7049][v7762] = v7765;
                                                                                state.m_graph.m_roots[v7049][v7762] = v7766;
                                                                                state.m_graph.m_deltas[v7049][v7762] = v7754;
                                                                                state.m_graph.m_small[v7049][v7762] = v7767;
                                                                            }
                                                                            else
                                                                            {
                                                                            }

                                                                            const size_t v7802 = (static_cast<size_t>(v7626) + static_cast<size_t>(1));
                                                                            const float v7804 = state.m_analysisMagnitude[v7802][v7049];
                                                                            const size_t v7805 = state.m_queue.m_size;
                                                                            const bool v7806 = (v7805 < 4096);
                                                                            if (v7806)
                                                                            {
                                                                                state.m_queue.Push(v7804, v7626);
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

                                                                v7807 = false;
                                                            }
                                                            else
                                                            {
                                                                v7807 = true;
                                                            }

                                                            if (v7807)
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
                                                        const size_t v7808 = input.m_frame.m_count;
                                                        struct loop_v7809_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v7809_Type loop_v7809;
                                                        for (std::size_t v7810 = 0; v7810 < v7808; ++v7810)
                                                        {
                                                            const float v7844 = state.m_drive[v7810];
                                                            const size_t v7852 = state.m_graph.m_size[v7810];
                                                            struct loop_v7853_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v7853_Type loop_v7853;
                                                            for (std::size_t v7854 = 0; v7854 < v7852; ++v7854)
                                                            {
                                                                const size_t v7863 = state.m_graph.m_bins[v7810][v7854];
                                                                const bool v7864 = (0 < v7863);
                                                                size_t v7868;
                                                                if (v7864)
                                                                {
                                                                    const size_t v7866 = state.m_graph.m_bins[v7810][v7854];
                                                                    const size_t v7867 = (static_cast<size_t>(v7866) - static_cast<size_t>(1));
                                                                    v7868 = v7867;
                                                                }
                                                                else
                                                                {
                                                                    v7868 = 0;
                                                                }

                                                                const size_t v7870 = state.m_graph.m_roots[v7810][v7854];
                                                                const bool v7871 = (0 < v7870);
                                                                size_t v7875;
                                                                if (v7871)
                                                                {
                                                                    const size_t v7873 = state.m_graph.m_roots[v7810][v7854];
                                                                    const size_t v7874 = (static_cast<size_t>(v7873) - static_cast<size_t>(1));
                                                                    v7875 = v7874;
                                                                }
                                                                else
                                                                {
                                                                    v7875 = 0;
                                                                }

                                                                const double v7877 = state.m_graph.m_deltas[v7810][v7854];
                                                                const bool v7880 = (v7875 == v7868);
                                                                const bool v7881 = (v7880 == true);
                                                                if (v7881)
                                                                {
                                                                    const size_t v7916 = (static_cast<size_t>(v7868) + static_cast<size_t>(1));
                                                                    const double v7918 = state.m_oscillatorPhase[input.m_oscillator][v7916][v7810];
                                                                    const size_t v7952 = (static_cast<size_t>(v7868) + static_cast<size_t>(1));
                                                                    const float v7954 = state.m_analysisPhase[v7952][v7810];
                                                                    const size_t v7963 = (static_cast<size_t>(v7868) + static_cast<size_t>(1));
                                                                    const unsigned v7964 = state.m_graph.m_gates[v7810][v7963];
                                                                    bool v7966;
                                                                    if (v7964 == 0u)
                                                                    {
                                                                        v7966 = false;
                                                                    }
                                                                    else
                                                                    {
                                                                        bool v7965;
                                                                        if (v7964 == 1u)
                                                                        {
                                                                            v7965 = true;
                                                                        }
                                                                        else
                                                                        {
                                                                            v7965 = false;
                                                                        }

                                                                        v7966 = v7965;
                                                                    }

                                                                    const size_t v7967 = (static_cast<size_t>(v7868) + static_cast<size_t>(1));
                                                                    const bool v7968 = (v7966 == true);
                                                                    double v7973;
                                                                    if (v7968)
                                                                    {
                                                                        const double v7969 = static_cast<double>(v7954);
                                                                        v7973 = v7969;
                                                                    }
                                                                    else
                                                                    {
                                                                        const double v7970 = static_cast<double>(v7844);
                                                                        const double v7971 = (v7877 * v7970);
                                                                        const double v7972 = (v7918 + v7971);
                                                                        v7973 = v7972;
                                                                    }

                                                                    const size_t v7974 = input.m_oscillator;
                                                                    state.m_oscillatorPhase[v7974][v7967][v7810] = v7973;
                                                                }
                                                                else
                                                                {
                                                                    const size_t v8009 = (static_cast<size_t>(v7875) + static_cast<size_t>(1));
                                                                    const double v8011 = state.m_oscillatorPhase[input.m_oscillator][v8009][v7810];
                                                                    const size_t v8045 = (static_cast<size_t>(v7875) + static_cast<size_t>(1));
                                                                    const double v8047 = state.m_omega[v8045][v7810];
                                                                    const size_t v8048 = (static_cast<size_t>(v7868) + static_cast<size_t>(1));
                                                                    state.m_omega[v8048][v7810] = v8047;
                                                                    const size_t v8049 = (static_cast<size_t>(v7868) + static_cast<size_t>(1));
                                                                    const double v8050 = (v8011 + v7877);
                                                                    const size_t v8051 = input.m_oscillator;
                                                                    state.m_oscillatorPhase[v8051][v8049][v7810] = v8050;
                                                                }

                                                            }

                                                        }

                                                    }
                                                    else
                                                    {
                                                        const size_t v8052 = input.m_frame.m_count;
                                                        struct loop_v8053_Type
                                                        {
                                                        };

                                                        [[maybe_unused]] loop_v8053_Type loop_v8053;
                                                        for (std::size_t v8054 = 0; v8054 < v8052; ++v8054)
                                                        {
                                                            const float v8088 = state.m_drive[v8054];
                                                            struct loop_v8089_Type
                                                            {
                                                            };

                                                            [[maybe_unused]] loop_v8089_Type loop_v8089;
                                                            for (std::size_t v8090 = 0; v8090 < 2047; ++v8090)
                                                            {
                                                                const size_t v8124 = (static_cast<size_t>(v8090) + static_cast<size_t>(1));
                                                                const float v8126 = state.m_synthesisMagnitude[v8124][v8054];
                                                                const size_t v8161 = (static_cast<size_t>(v8090) + static_cast<size_t>(1));
                                                                const double v8163 = state.m_oscillatorPhase[input.m_oscillator][v8161][v8054];
                                                                const size_t v8166 = (static_cast<size_t>(v8090) + static_cast<size_t>(1));
                                                                const float v8168 = state.m_transform.m_synthesis.m_real[v8166][v8054];
                                                                const size_t v8169 = (static_cast<size_t>(v8090) + static_cast<size_t>(1));
                                                                const float v8171 = state.m_transform.m_synthesis.m_imag[v8169][v8054];
                                                                const double v8172 = std::floor(v8163);
                                                                const double v8173 = (v8163 - v8172);
                                                                const float v8174 = static_cast<float>(v8173);
                                                                const float v8175 = (v8088 * v8126);
                                                                const bool v8176 = (0.0f <= v8174);
                                                                bool v8177;
                                                                if (v8176)
                                                                {
                                                                    v8177 = true;
                                                                }
                                                                else
                                                                {
                                                                    v8177 = false;
                                                                }

                                                                const bool v8178 = (v8174 <= 1.0f);
                                                                bool v8179;
                                                                if (v8178)
                                                                {
                                                                    v8179 = true;
                                                                }
                                                                else
                                                                {
                                                                    v8179 = false;
                                                                }

                                                                bool v8180;
                                                                if (v8177)
                                                                {
                                                                    v8180 = v8179;
                                                                }
                                                                else
                                                                {
                                                                    v8180 = false;
                                                                }

                                                                const bool v8181 = (v8180 == true);
                                                                float v8187;
                                                                float v8188;
                                                                if (v8181)
                                                                {
                                                                    const float v8182 = Math4096::Cos2piUnit(MultiChannelNumber<float, 1>::Splat(v8174))[0];
                                                                    const float v8183 = (v8175 * v8182);
                                                                    const float v8184 = Math4096::Sin2piUnit(MultiChannelNumber<float, 1>::Splat(v8174))[0];
                                                                    const float v8185 = (v8175 * v8184);
                                                                    v8187 = v8183;
                                                                    v8188 = v8185;
                                                                }
                                                                else
                                                                {
                                                                    const float v8186 = (v8175 * 0.0f);
                                                                    v8187 = v8175;
                                                                    v8188 = v8186;
                                                                }

                                                                const size_t v8189 = (static_cast<size_t>(v8090) + static_cast<size_t>(1));
                                                                const float v8190 = (v8171 + v8188);
                                                                const size_t v8191 = (static_cast<size_t>(v8090) + static_cast<size_t>(1));
                                                                const float v8192 = (v8168 + v8187);
                                                                state.m_transform.m_synthesis.m_real[v8191][v8054] = v8192;
                                                                state.m_transform.m_synthesis.m_imag[v8189][v8054] = v8190;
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
