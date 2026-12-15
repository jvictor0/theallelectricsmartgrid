#pragma once

// Generated from SmartGridOne.Nonagon.stepSequencerSteady. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct NonagonSequencerSteady
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        double m_phase;
        double m_modulatedIncrement;
        double m_nominalIncrement;
        bool m_running;
        bool m_clockRunning;
        bool m_started;
        struct
        {
            bool m_present;
            double m_value;
        } m_turnaround{};

        unsigned short m_muted;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (input.m_running == true);
        bool v62;
        double v63;
        unsigned char v64;
        if (v0)
        {
            bool v59;
            double v60;
            unsigned char v61;
            if (input.m_turnaround.m_present)
            {
                const bool v43 = state.m_packet.m_controls.m_transportRunning;
                const bool v44 = (v43 == true);
                bool v56;
                double v57;
                unsigned char v58;
                if (v44)
                {
                    unsigned char v45{};
                    for (std::size_t v46 = 0; v46 < 3; ++v46)
                    {
                        const bool v50 = state.m_packet.m_controls.m_ahd[v46].m_events.m_voiceCellCrossed;
                        v45 |= static_cast<unsigned char>(static_cast<unsigned long long>(v50) << v46);
                    }

                    v56 = true;
                    v57 = input.m_turnaround.m_value;
                    v58 = v45;
                }
                else
                {
                    v56 = false;
                    v57 = double{};
                    v58 = static_cast<unsigned char>(0);
                }

                v59 = v56;
                v60 = v57;
                v61 = v58;
            }
            else
            {
                v59 = false;
                v60 = double{};
                v61 = static_cast<unsigned char>(0);
            }

            v62 = v59;
            v63 = v60;
            v64 = v61;
        }
        else
        {
            v62 = false;
            v63 = double{};
            v64 = static_cast<unsigned char>(0);
        }

        const unsigned short v65 = input.m_muted;
        state.m_settings.m_routing.m_muted = v65;
        std::array<bool, 9> v308;
        for (std::size_t v309 = 0; v309 < 9; ++v309)
        {
            bool v318;
            if (input.m_clockRunning)
            {
                const bool v310 = state.m_core.m_gateBounds[v309].m_present;
                const double v311 = state.m_core.m_gateBounds[v309].m_value.m_start;
                const double v312 = state.m_core.m_gateBounds[v309].m_value.m_endExclusive;
                bool v317;
                if (v310)
                {
                    const bool v313 = (v311 <= input.m_phase);
                    bool v316;
                    if (v313)
                    {
                        const bool v314 = (input.m_phase < v312);
                        bool v315;
                        if (v314)
                        {
                            v315 = true;
                        }
                        else
                        {
                            v315 = false;
                        }

                        v316 = v315;
                    }
                    else
                    {
                        v316 = false;
                    }

                    v317 = v316;
                }
                else
                {
                    v317 = false;
                }

                v318 = v317;
            }
            else
            {
                v318 = false;
            }

            v308[v309] = v318;
        }

        unsigned short v319{};
        for (std::size_t v320 = 0; v320 < 9; ++v320)
        {
            v319 |= static_cast<unsigned short>(static_cast<unsigned long long>(v308[v320]) << v320);
        }

        unsigned short v321{};
        for (std::size_t v322 = 0; v322 < 9; ++v322)
        {
            bool v331;
            if (input.m_clockRunning)
            {
                const bool v323 = state.m_core.m_preGateBounds[v322].m_present;
                const double v324 = state.m_core.m_preGateBounds[v322].m_value.m_start;
                const double v325 = state.m_core.m_preGateBounds[v322].m_value.m_endExclusive;
                bool v330;
                if (v323)
                {
                    const bool v326 = (v324 <= input.m_phase);
                    bool v329;
                    if (v326)
                    {
                        const bool v327 = (input.m_phase < v325);
                        bool v328;
                        if (v327)
                        {
                            v328 = true;
                        }
                        else
                        {
                            v328 = false;
                        }

                        v329 = v328;
                    }
                    else
                    {
                        v329 = false;
                    }

                    v330 = v329;
                }
                else
                {
                    v330 = false;
                }

                v331 = v330;
            }
            else
            {
                v331 = false;
            }

            v321 |= static_cast<unsigned short>(static_cast<unsigned long long>(v331) << v322);
        }

        unsigned char v332{};
        for (std::size_t v333 = 0; v333 < 3; ++v333)
        {
            v332 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v333);
        }

        unsigned char v334{};
        for (std::size_t v335 = 0; v335 < 3; ++v335)
        {
            v334 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v335);
        }

        unsigned char v336{};
        for (std::size_t v337 = 0; v337 < 3; ++v337)
        {
            bool v346;
            if (((((v334) >> v337) & 1u) != 0))
            {
                v346 = true;
            }
            else
            {
                const size_t v338 = (static_cast<size_t>(3) * static_cast<size_t>(0));
                const size_t v339 = (static_cast<size_t>(v338) + static_cast<size_t>(v337));
                const bool v340 = !input.m_clockRunning;
                bool v345;
                if (v340)
                {
                    v345 = true;
                }
                else
                {
                    const bool v341 = !v308[v339];
                    bool v344;
                    if (v341)
                    {
                        const bool v342 = !input.m_running;
                        bool v343;
                        if (v342)
                        {
                            v343 = true;
                        }
                        else
                        {
                            v343 = ((((input.m_muted) >> v339) & 1u) != 0);
                        }

                        v344 = v343;
                    }
                    else
                    {
                        v344 = false;
                    }

                    v345 = v344;
                }

                v346 = v345;
            }

            v336 |= static_cast<unsigned char>(static_cast<unsigned long long>(v346) << v337);
        }

        bool v350;
        double v351;
        if (v62)
        {
            const bool v347 = (((((v64) >> 0) & 1u) != 0) == true);
            bool v348;
            double v349;
            if (v347)
            {
                v348 = false;
                v349 = double{};
            }
            else
            {
                v348 = true;
                v349 = v63;
            }

            v350 = v348;
            v351 = v349;
        }
        else
        {
            v350 = false;
            v351 = double{};
        }

        unsigned char v352{};
        for (std::size_t v353 = 0; v353 < 3; ++v353)
        {
            v352 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v353);
        }

        unsigned char v354{};
        for (std::size_t v355 = 0; v355 < 3; ++v355)
        {
            v354 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v355);
        }

        unsigned char v356{};
        for (std::size_t v357 = 0; v357 < 3; ++v357)
        {
            bool v366;
            if (((((v354) >> v357) & 1u) != 0))
            {
                v366 = true;
            }
            else
            {
                const size_t v358 = (static_cast<size_t>(3) * static_cast<size_t>(1));
                const size_t v359 = (static_cast<size_t>(v358) + static_cast<size_t>(v357));
                const bool v360 = !input.m_clockRunning;
                bool v365;
                if (v360)
                {
                    v365 = true;
                }
                else
                {
                    const bool v361 = !v308[v359];
                    bool v364;
                    if (v361)
                    {
                        const bool v362 = !input.m_running;
                        bool v363;
                        if (v362)
                        {
                            v363 = true;
                        }
                        else
                        {
                            v363 = ((((input.m_muted) >> v359) & 1u) != 0);
                        }

                        v364 = v363;
                    }
                    else
                    {
                        v364 = false;
                    }

                    v365 = v364;
                }

                v366 = v365;
            }

            v356 |= static_cast<unsigned char>(static_cast<unsigned long long>(v366) << v357);
        }

        bool v370;
        double v371;
        if (v62)
        {
            const bool v367 = (((((v64) >> 1) & 1u) != 0) == true);
            bool v368;
            double v369;
            if (v367)
            {
                v368 = false;
                v369 = double{};
            }
            else
            {
                v368 = true;
                v369 = v63;
            }

            v370 = v368;
            v371 = v369;
        }
        else
        {
            v370 = false;
            v371 = double{};
        }

        unsigned char v372{};
        for (std::size_t v373 = 0; v373 < 3; ++v373)
        {
            v372 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v373);
        }

        unsigned char v374{};
        for (std::size_t v375 = 0; v375 < 3; ++v375)
        {
            v374 |= static_cast<unsigned char>(static_cast<unsigned long long>(false) << v375);
        }

        unsigned char v376{};
        for (std::size_t v377 = 0; v377 < 3; ++v377)
        {
            bool v386;
            if (((((v374) >> v377) & 1u) != 0))
            {
                v386 = true;
            }
            else
            {
                const size_t v378 = (static_cast<size_t>(3) * static_cast<size_t>(2));
                const size_t v379 = (static_cast<size_t>(v378) + static_cast<size_t>(v377));
                const bool v380 = !input.m_clockRunning;
                bool v385;
                if (v380)
                {
                    v385 = true;
                }
                else
                {
                    const bool v381 = !v308[v379];
                    bool v384;
                    if (v381)
                    {
                        const bool v382 = !input.m_running;
                        bool v383;
                        if (v382)
                        {
                            v383 = true;
                        }
                        else
                        {
                            v383 = ((((input.m_muted) >> v379) & 1u) != 0);
                        }

                        v384 = v383;
                    }
                    else
                    {
                        v384 = false;
                    }

                    v385 = v384;
                }

                v386 = v385;
            }

            v376 |= static_cast<unsigned char>(static_cast<unsigned long long>(v386) << v377);
        }

        bool v390;
        double v391;
        if (v62)
        {
            const bool v387 = (((((v64) >> 2) & 1u) != 0) == true);
            bool v388;
            double v389;
            if (v387)
            {
                v388 = false;
                v389 = double{};
            }
            else
            {
                v388 = true;
                v389 = v63;
            }

            v390 = v388;
            v391 = v389;
        }
        else
        {
            v390 = false;
            v391 = double{};
        }

        const bool v392 = false;
        const unsigned short v393 = static_cast<unsigned short>(0);
        const bool v394 = false;
        const double v395 = double{};
        const unsigned v396 = unsigned{};
        const bool v397 = false;
        const double v398 = double{};
        const unsigned v399 = unsigned{};
        const bool v400 = false;
        const double v401 = double{};
        const unsigned v402 = unsigned{};
        const bool v403 = bool{};
        const double v404 = 1.0;
        const bool v405 = false;
        const double v406 = 0.0;
        const double v407 = input.m_modulatedIncrement;
        const double v408 = input.m_nominalIncrement;
        const double v409 = 1.0;
        const bool v410 = false;
        const double v411 = 0.0;
        const double v412 = input.m_modulatedIncrement;
        const double v413 = input.m_nominalIncrement;
        const double v414 = 1.0;
        const bool v415 = false;
        const double v416 = 0.0;
        const double v417 = input.m_modulatedIncrement;
        const double v418 = input.m_nominalIncrement;
        const double v419 = input.m_phase;
        const bool v420 = input.m_running;
        const bool v421 = input.m_running;
        const bool v422 = false;
        state.m_packet.m_change.m_present = v392;
        state.m_packet.m_change.m_value.m_noteStarted = v393;
        state.m_packet.m_change.m_value.m_crossings[0].m_present = v394;
        state.m_packet.m_change.m_value.m_crossings[0].m_value.m_phase = v395;
        state.m_packet.m_change.m_value.m_crossings[0].m_value.m_direction = v396;
        state.m_packet.m_change.m_value.m_crossings[1].m_present = v397;
        state.m_packet.m_change.m_value.m_crossings[1].m_value.m_phase = v398;
        state.m_packet.m_change.m_value.m_crossings[1].m_value.m_direction = v399;
        state.m_packet.m_change.m_value.m_crossings[2].m_present = v400;
        state.m_packet.m_change.m_value.m_crossings[2].m_value.m_phase = v401;
        state.m_packet.m_change.m_value.m_crossings[2].m_value.m_direction = v402;
        state.m_packet.m_change.m_value.m_started = v403;
        state.m_packet.m_controls.m_gate = v319;
        state.m_packet.m_controls.m_preGate = v321;
        state.m_packet.m_controls.m_ahd[0].m_events.m_trigger = v332;
        state.m_packet.m_controls.m_ahd[0].m_events.m_release = v336;
        state.m_packet.m_controls.m_ahd[0].m_events.m_holdFactor = v404;
        state.m_packet.m_controls.m_ahd[0].m_events.m_voiceCellCrossed = v405;
        state.m_packet.m_controls.m_ahd[0].m_events.m_subsampleTrigger = v406;
        state.m_packet.m_controls.m_ahd[0].m_deltas.m_deltaPhase = v407;
        state.m_packet.m_controls.m_ahd[0].m_deltas.m_releaseDelta = v408;
        state.m_packet.m_controls.m_ahd[0].m_turnaroundPhase.m_present = v350;
        state.m_packet.m_controls.m_ahd[0].m_turnaroundPhase.m_value = v351;
        state.m_packet.m_controls.m_ahd[1].m_events.m_trigger = v352;
        state.m_packet.m_controls.m_ahd[1].m_events.m_release = v356;
        state.m_packet.m_controls.m_ahd[1].m_events.m_holdFactor = v409;
        state.m_packet.m_controls.m_ahd[1].m_events.m_voiceCellCrossed = v410;
        state.m_packet.m_controls.m_ahd[1].m_events.m_subsampleTrigger = v411;
        state.m_packet.m_controls.m_ahd[1].m_deltas.m_deltaPhase = v412;
        state.m_packet.m_controls.m_ahd[1].m_deltas.m_releaseDelta = v413;
        state.m_packet.m_controls.m_ahd[1].m_turnaroundPhase.m_present = v370;
        state.m_packet.m_controls.m_ahd[1].m_turnaroundPhase.m_value = v371;
        state.m_packet.m_controls.m_ahd[2].m_events.m_trigger = v372;
        state.m_packet.m_controls.m_ahd[2].m_events.m_release = v376;
        state.m_packet.m_controls.m_ahd[2].m_events.m_holdFactor = v414;
        state.m_packet.m_controls.m_ahd[2].m_events.m_voiceCellCrossed = v415;
        state.m_packet.m_controls.m_ahd[2].m_events.m_subsampleTrigger = v416;
        state.m_packet.m_controls.m_ahd[2].m_deltas.m_deltaPhase = v417;
        state.m_packet.m_controls.m_ahd[2].m_deltas.m_releaseDelta = v418;
        state.m_packet.m_controls.m_ahd[2].m_turnaroundPhase.m_present = v390;
        state.m_packet.m_controls.m_ahd[2].m_turnaroundPhase.m_value = v391;
        state.m_packet.m_controls.m_phase = v419;
        state.m_packet.m_controls.m_transportRunning = v420;
        state.m_running = v421;
        state.m_changed = v422;
    }

};
