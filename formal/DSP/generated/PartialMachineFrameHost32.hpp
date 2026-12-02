#pragma once

// Generated from DSP.SpectralModel.frame1. Do not edit.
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

#include "SpectralModel32.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PartialMachineFrameHost32
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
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

        } m_model;

        struct
        {
            struct
            {
                std::array<float, 4> m_base;
                std::array<float, 4> m_width;
                std::array<float, 4> m_volume;
                std::array<float, 4> m_bassCutoff;
                std::array<float, 4> m_azimuthFactor;
                std::array<float, 4> m_feedback;
                std::array<float, 4> m_unison;
                std::array<float, 4> m_pitchDepth;
                std::array<float, 4> m_pitch;
                double m_azimuthOffset;
            } m_controls;

            std::array<float, 4> m_linearFrequency;
        } m_synthesis;

    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = state.m_capture.m_clock.m_hostIndex;
        struct loop_v34_Type
        {
        };

        [[maybe_unused]] loop_v34_Type loop_v34;
        for (std::size_t v35 = 0; v35 < 4096; ++v35)
        {
            const size_t v36 = (static_cast<size_t>(v0) + static_cast<size_t>(v35));
            const bool v37 = (v36 < 4096);
            size_t v39;
            if (v37)
            {
                v39 = v36;
            }
            else
            {
                const size_t v38 = (static_cast<size_t>(v36) - static_cast<size_t>(4096));
                v39 = v38;
            }

            const float v74 = state.m_capture.m_history[v39];
            const float v75 = state.m_hann[v35];
            const float v76 = (v74 * v75);
            state.m_machine.m_model.m_extraction.m_transform.m_input.m_table[v35] = v76;
        }

        state.m_machine.m_model.m_extraction.m_transform.FFT();
        SpectralModel32::Input v77;
        v77.m_extraction.m_threshold = input.m_model.m_extraction.m_threshold;
        v77.m_tracking.m_budget = input.m_model.m_tracking.m_budget;
        v77.m_tracking.m_linearFrequency = input.m_model.m_tracking.m_linearFrequency;
        v77.m_tracking.m_attack = input.m_model.m_tracking.m_attack;
        v77.m_tracking.m_decay = input.m_model.m_tracking.m_decay;
        v77.m_tracking.m_portamento = input.m_model.m_tracking.m_portamento;
        v77.m_tracking.m_density = input.m_model.m_tracking.m_density;
        SpectralModel32::Process(state.m_machine.m_model, v77);
        struct loop_v78_Type
        {
        };

        [[maybe_unused]] loop_v78_Type loop_v78;
        for (std::size_t v79 = 0; v79 < 2048; ++v79)
        {
            const Vector v80 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_machine.m_transform.m_synthesis.m_real[v79] = v80;
            const Vector v81 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_machine.m_transform.m_synthesis.m_imag[v79] = v81;
        }

        const size_t v99 = state.m_machine.m_model.m_count;
        struct loop_v110_Type
        {
        };

        [[maybe_unused]] loop_v110_Type loop_v110;
        for (std::size_t v111 = 0; v111 < v99; ++v111)
        {
            const float v140 = std::get<0>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const float v141 = std::get<1>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const float v142 = std::get<2>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const float v143 = std::get<3>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const float v144 = std::get<0>(std::get<4>(state.m_machine.m_model.m_atoms.m_entries[v111]));
            const size_t v145 = std::get<1>(std::get<4>(state.m_machine.m_model.m_atoms.m_entries[v111]));
            const float v146 = std::get<5>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const float v147 = std::get<6>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const double v148 = std::get<7>(state.m_machine.m_model.m_atoms.m_entries[v111]);
            const double v149 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v145]);
            const bool v150 = (0x119799812dea11p-92 <= v149);
            double v152;
            if (v150)
            {
                const double v151 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v145]);
                v152 = v151;
            }
            else
            {
                v152 = 0x119799812dea11p-92;
            }

            const bool v153 = (v145 < 3);
            size_t v155;
            if (v153)
            {
                const size_t v154 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v155 = v154;
            }
            else
            {
                v155 = 0;
            }

            const double v156 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v155]);
            const bool v157 = (0x119799812dea11p-92 <= v156);
            double v162;
            if (v157)
            {
                const bool v158 = (v145 < 3);
                size_t v160;
                if (v158)
                {
                    const size_t v159 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                    v160 = v159;
                }
                else
                {
                    v160 = 0;
                }

                const double v161 = static_cast<double>(input.m_synthesis.m_controls.m_pitchDepth[v160]);
                v162 = v161;
            }
            else
            {
                v162 = 0x119799812dea11p-92;
            }

            const bool v163 = (v152 == v162);
            const bool v164 = (v163 == true);
            float v173;
            if (v164)
            {
                const float v165 = static_cast<float>(v152);
                v173 = v165;
            }
            else
            {
                const double v166 = static_cast<double>(v144);
                const double v167 = (v162 / v152);
                const double v168 = std::log(v167);
                const double v169 = (v166 * v168);
                const double v170 = std::exp(v169);
                const double v171 = (v152 * v170);
                const float v172 = static_cast<float>(v171);
                v173 = v172;
            }

            const double v174 = static_cast<double>(v173);
            const double v175 = std::log(v174);
            const bool v176 = (v145 < 3);
            size_t v178;
            if (v176)
            {
                const size_t v177 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v178 = v177;
            }
            else
            {
                v178 = 0;
            }

            const float v179 = (input.m_synthesis.m_controls.m_pitch[v178] - input.m_synthesis.m_controls.m_pitch[v145]);
            const float v180 = (v179 * v144);
            const float v181 = (input.m_synthesis.m_controls.m_pitch[v145] + v180);
            const double v182 = static_cast<double>(v181);
            const double v183 = (v175 * v182);
            const double v184 = std::exp(v183);
            const float v185 = static_cast<float>(v184);
            const float v186 = (v146 * v185);
            const double v187 = static_cast<double>(input.m_synthesis.m_controls.m_base[v145]);
            const bool v188 = (0x119799812dea11p-92 <= v187);
            double v190;
            if (v188)
            {
                const double v189 = static_cast<double>(input.m_synthesis.m_controls.m_base[v145]);
                v190 = v189;
            }
            else
            {
                v190 = 0x119799812dea11p-92;
            }

            const bool v191 = (v145 < 3);
            size_t v193;
            if (v191)
            {
                const size_t v192 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v193 = v192;
            }
            else
            {
                v193 = 0;
            }

            const double v194 = static_cast<double>(input.m_synthesis.m_controls.m_base[v193]);
            const bool v195 = (0x119799812dea11p-92 <= v194);
            double v200;
            if (v195)
            {
                const bool v196 = (v145 < 3);
                size_t v198;
                if (v196)
                {
                    const size_t v197 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                    v198 = v197;
                }
                else
                {
                    v198 = 0;
                }

                const double v199 = static_cast<double>(input.m_synthesis.m_controls.m_base[v198]);
                v200 = v199;
            }
            else
            {
                v200 = 0x119799812dea11p-92;
            }

            const bool v201 = (v190 == v200);
            const bool v202 = (v201 == true);
            float v211;
            if (v202)
            {
                const float v203 = static_cast<float>(v190);
                v211 = v203;
            }
            else
            {
                const double v204 = static_cast<double>(v144);
                const double v205 = (v200 / v190);
                const double v206 = std::log(v205);
                const double v207 = (v204 * v206);
                const double v208 = std::exp(v207);
                const double v209 = (v190 * v208);
                const float v210 = static_cast<float>(v209);
                v211 = v210;
            }

            const double v212 = static_cast<double>(input.m_synthesis.m_controls.m_width[v145]);
            const bool v213 = (0x119799812dea11p-92 <= v212);
            double v215;
            if (v213)
            {
                const double v214 = static_cast<double>(input.m_synthesis.m_controls.m_width[v145]);
                v215 = v214;
            }
            else
            {
                v215 = 0x119799812dea11p-92;
            }

            const bool v216 = (v145 < 3);
            size_t v218;
            if (v216)
            {
                const size_t v217 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v218 = v217;
            }
            else
            {
                v218 = 0;
            }

            const double v219 = static_cast<double>(input.m_synthesis.m_controls.m_width[v218]);
            const bool v220 = (0x119799812dea11p-92 <= v219);
            double v225;
            if (v220)
            {
                const bool v221 = (v145 < 3);
                size_t v223;
                if (v221)
                {
                    const size_t v222 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                    v223 = v222;
                }
                else
                {
                    v223 = 0;
                }

                const double v224 = static_cast<double>(input.m_synthesis.m_controls.m_width[v223]);
                v225 = v224;
            }
            else
            {
                v225 = 0x119799812dea11p-92;
            }

            const bool v226 = (v215 == v225);
            const bool v227 = (v226 == true);
            float v236;
            if (v227)
            {
                const float v228 = static_cast<float>(v215);
                v236 = v228;
            }
            else
            {
                const double v229 = static_cast<double>(v144);
                const double v230 = (v225 / v215);
                const double v231 = std::log(v230);
                const double v232 = (v229 * v231);
                const double v233 = std::exp(v232);
                const double v234 = (v215 * v233);
                const float v235 = static_cast<float>(v234);
                v236 = v235;
            }

            const float v237 = (v211 * v236);
            const bool v238 = (v146 < v211);
            float v252;
            if (v238)
            {
                const double v239 = static_cast<double>(0xa00000p-20f);
                const double v240 = std::log(v239);
                const float v241 = (-0xc00000p-20f);
                const float v242 = (v211 / v146);
                const double v243 = static_cast<double>(v242);
                const double v244 = std::log2(v243);
                const float v245 = static_cast<float>(v244);
                const float v246 = (v241 * v245);
                const float v247 = (v246 / 0xa00000p-19f);
                const double v248 = static_cast<double>(v247);
                const double v249 = (v240 * v248);
                const double v250 = std::exp(v249);
                const float v251 = static_cast<float>(v250);
                v252 = v251;
            }
            else
            {
                v252 = 1.0f;
            }

            const bool v253 = (v237 < v146);
            float v267;
            if (v253)
            {
                const double v254 = static_cast<double>(0xa00000p-20f);
                const double v255 = std::log(v254);
                const float v256 = (-0xc00000p-20f);
                const float v257 = (v146 / v237);
                const double v258 = static_cast<double>(v257);
                const double v259 = std::log2(v258);
                const float v260 = static_cast<float>(v259);
                const float v261 = (v256 * v260);
                const float v262 = (v261 / 0xa00000p-19f);
                const double v263 = static_cast<double>(v262);
                const double v264 = (v255 * v263);
                const double v265 = std::exp(v264);
                const float v266 = static_cast<float>(v265);
                v267 = v266;
            }
            else
            {
                v267 = 1.0f;
            }

            const float v268 = (v252 * v267);
            const double v269 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v145]);
            const bool v270 = (0x119799812dea11p-92 <= v269);
            double v272;
            if (v270)
            {
                const double v271 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v145]);
                v272 = v271;
            }
            else
            {
                v272 = 0x119799812dea11p-92;
            }

            const bool v273 = (v145 < 3);
            size_t v275;
            if (v273)
            {
                const size_t v274 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v275 = v274;
            }
            else
            {
                v275 = 0;
            }

            const double v276 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v275]);
            const bool v277 = (0x119799812dea11p-92 <= v276);
            double v282;
            if (v277)
            {
                const bool v278 = (v145 < 3);
                size_t v280;
                if (v278)
                {
                    const size_t v279 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                    v280 = v279;
                }
                else
                {
                    v280 = 0;
                }

                const double v281 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v280]);
                v282 = v281;
            }
            else
            {
                v282 = 0x119799812dea11p-92;
            }

            const bool v283 = (v272 == v282);
            const bool v284 = (v283 == true);
            float v293;
            if (v284)
            {
                const float v285 = static_cast<float>(v272);
                v293 = v285;
            }
            else
            {
                const double v286 = static_cast<double>(v144);
                const double v287 = (v282 / v272);
                const double v288 = std::log(v287);
                const double v289 = (v286 * v288);
                const double v290 = std::exp(v289);
                const double v291 = (v272 * v290);
                const float v292 = static_cast<float>(v291);
                v293 = v292;
            }

            const float v294 = (v268 * v293);
            const float v295 = (v147 * v294);
            const double v296 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v145]);
            const bool v297 = (0x119799812dea11p-92 <= v296);
            double v299;
            if (v297)
            {
                const double v298 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v145]);
                v299 = v298;
            }
            else
            {
                v299 = 0x119799812dea11p-92;
            }

            const bool v300 = (v145 < 3);
            size_t v302;
            if (v300)
            {
                const size_t v301 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v302 = v301;
            }
            else
            {
                v302 = 0;
            }

            const double v303 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v302]);
            const bool v304 = (0x119799812dea11p-92 <= v303);
            double v309;
            if (v304)
            {
                const bool v305 = (v145 < 3);
                size_t v307;
                if (v305)
                {
                    const size_t v306 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                    v307 = v306;
                }
                else
                {
                    v307 = 0;
                }

                const double v308 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v307]);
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
                const double v313 = static_cast<double>(v144);
                const double v314 = (v309 / v299);
                const double v315 = std::log(v314);
                const double v316 = (v313 * v315);
                const double v317 = std::exp(v316);
                const double v318 = (v299 * v317);
                const float v319 = static_cast<float>(v318);
                v320 = v319;
            }

            const bool v321 = (v146 < v320);
            float v330;
            if (v321)
            {
                v330 = 0.0f;
            }
            else
            {
                const float v322 = (v320 * 0x800000p-20f);
                const bool v323 = (v322 < v146);
                float v329;
                if (v323)
                {
                    v329 = 1.0f;
                }
                else
                {
                    const float v324 = (v146 / v320);
                    const double v325 = static_cast<double>(v324);
                    const double v326 = std::log2(v325);
                    const float v327 = static_cast<float>(v326);
                    const float v328 = (v327 / 0xc00000p-22f);
                    v329 = v328;
                }

                v330 = v329;
            }

            const double v331 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v145]);
            const bool v332 = (0x119799812dea11p-92 <= v331);
            double v334;
            if (v332)
            {
                const double v333 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v145]);
                v334 = v333;
            }
            else
            {
                v334 = 0x119799812dea11p-92;
            }

            const bool v335 = (v145 < 3);
            size_t v337;
            if (v335)
            {
                const size_t v336 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v337 = v336;
            }
            else
            {
                v337 = 0;
            }

            const double v338 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v337]);
            const bool v339 = (0x119799812dea11p-92 <= v338);
            double v344;
            if (v339)
            {
                const bool v340 = (v145 < 3);
                size_t v342;
                if (v340)
                {
                    const size_t v341 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                    v342 = v341;
                }
                else
                {
                    v342 = 0;
                }

                const double v343 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v342]);
                v344 = v343;
            }
            else
            {
                v344 = 0x119799812dea11p-92;
            }

            const bool v345 = (v334 == v344);
            const bool v346 = (v345 == true);
            float v355;
            if (v346)
            {
                const float v347 = static_cast<float>(v334);
                v355 = v347;
            }
            else
            {
                const double v348 = static_cast<double>(v144);
                const double v349 = (v344 / v334);
                const double v350 = std::log(v349);
                const double v351 = (v348 * v350);
                const double v352 = std::exp(v351);
                const double v353 = (v334 * v352);
                const float v354 = static_cast<float>(v353);
                v355 = v354;
            }

            const double v356 = static_cast<double>(v355);
            const double v357 = static_cast<double>(v146);
            const double v358 = std::log2(v357);
            const float v359 = static_cast<float>(v358);
            const float v360 = (v359 + 0xa00000p-20f);
            const double v361 = static_cast<double>(v360);
            const double v362 = (v356 * v361);
            const double v363 = (v362 + input.m_synthesis.m_controls.m_azimuthOffset);
            const double v364 = std::floor(v363);
            const double v365 = (v363 - v364);
            const float v366 = static_cast<float>(v365);
            const bool v367 = (v145 < 3);
            size_t v369;
            if (v367)
            {
                const size_t v368 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v369 = v368;
            }
            else
            {
                v369 = 0;
            }

            const float v370 = (input.m_synthesis.m_controls.m_unison[v369] - input.m_synthesis.m_controls.m_unison[v145]);
            const float v371 = (v370 * v144);
            const float v372 = (input.m_synthesis.m_controls.m_unison[v145] + v371);
            const float v373 = (0x800000p-22f * v372);
            const bool v374 = (1.0f <= v373);
            float v376;
            if (v374)
            {
                v376 = 1.0f;
            }
            else
            {
                const float v375 = (0x800000p-22f * v372);
                v376 = v375;
            }

            const bool v377 = (1.0f <= v372);
            float v378;
            if (v377)
            {
                v378 = 1.0f;
            }
            else
            {
                v378 = v372;
            }

            const float v379 = (v376 * 0x800000p-22f);
            const float v380 = MultiChannelNumber<float, 1>::Splat(v379).Exp2()[0];
            const float v381 = (v380 - 1.0f);
            const float v382 = (v381 / 0xc00000p-22f);
            const float v383 = (v378 * 0x800000p-22f);
            const float v384 = MultiChannelNumber<float, 1>::Splat(v383).Exp2()[0];
            const float v385 = (v384 - 1.0f);
            const float v386 = (v385 / 0xc00000p-22f);
            const float v387 = (v382 * v382);
            const float v388 = (1.0f + v387);
            const float v389 = (v382 * v382);
            const float v390 = (v388 + v389);
            const float v391 = (v386 * v386);
            const float v392 = (v390 + v391);
            const float v393 = (v386 * v386);
            const float v394 = (v392 + v393);
            const float v395 = std::sqrt(v394);
            struct loop_v396_Type
            {
            };

            [[maybe_unused]] loop_v396_Type loop_v396;
            for (std::size_t v397 = 0; v397 < 5; ++v397)
            {
                const bool v398 = (v397 == 0);
                bool v399;
                if (v398)
                {
                    v399 = true;
                }
                else
                {
                    v399 = false;
                }

                const bool v400 = (v399 == true);
                float v403;
                if (v400)
                {
                    v403 = 1.0f;
                }
                else
                {
                    const bool v401 = (v397 <= 2);
                    float v402;
                    if (v401)
                    {
                        v402 = v382;
                    }
                    else
                    {
                        v402 = v386;
                    }

                    v403 = v402;
                }

                const bool v404 = (v403 == 0.0f);
                const bool v405 = !v404;
                const bool v406 = (v405 == true);
                if (v406)
                {
                    const bool v407 = (v397 == 0);
                    bool v408;
                    if (v407)
                    {
                        v408 = true;
                    }
                    else
                    {
                        v408 = false;
                    }

                    const bool v409 = (v408 == true);
                    float v412;
                    if (v409)
                    {
                        v412 = 0.0f;
                    }
                    else
                    {
                        const bool v410 = (v397 <= 2);
                        float v411;
                        if (v410)
                        {
                            v411 = v376;
                        }
                        else
                        {
                            v411 = v378;
                        }

                        v412 = v411;
                    }

                    const bool v413 = (v397 == 1);
                    bool v414;
                    if (v413)
                    {
                        v414 = true;
                    }
                    else
                    {
                        v414 = false;
                    }

                    bool v417;
                    if (v414)
                    {
                        v417 = true;
                    }
                    else
                    {
                        const bool v415 = (v397 == 3);
                        bool v416;
                        if (v415)
                        {
                            v416 = true;
                        }
                        else
                        {
                            v416 = false;
                        }

                        v417 = v416;
                    }

                    const bool v418 = (v417 == true);
                    float v420;
                    if (v418)
                    {
                        const float v419 = (-v412);
                        v420 = v419;
                    }
                    else
                    {
                        v420 = v412;
                    }

                    const bool v421 = (v397 <= 2);
                    float v422;
                    if (v421)
                    {
                        v422 = 0x800000p-20f;
                    }
                    else
                    {
                        v422 = 0x800000p-21f;
                    }

                    const float v423 = (v420 / v422);
                    const double v424 = static_cast<double>(0x87ae14p-23f);
                    const double v425 = std::log(v424);
                    const double v426 = static_cast<double>(v420);
                    const double v427 = (v425 * v426);
                    const double v428 = std::exp(v427);
                    const float v429 = static_cast<float>(v428);
                    const double v430 = static_cast<double>(v429);
                    const double v431 = (v148 * v430);
                    const double v432 = static_cast<double>(v185);
                    const double v433 = (v431 * v432);
                    const float v434 = static_cast<float>(v433);
                    const float v435 = (v366 + v423);
                    const float v436 = (v366 + v423);
                    const float v437 = std::floor(v436);
                    const float v438 = (v435 - v437);
                    const float v439 = (0x800000p-22f * v330);
                    const float v440 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v438))[0];
                    const float v441 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v438))[0];
                    const float v442 = (v439 * v440);
                    const float v443 = (v439 * v441);
                    const float v444 = (v442 * v442);
                    const float v445 = (v444 + 0xd80000p-19f);
                    const float v446 = (v442 * v445);
                    const float v447 = (v442 * 0x900000p-20f);
                    const float v448 = std::fma(v447, v442, 0xd80000p-19f);
                    const float v449 = (v446 / v448);
                    const float v450 = (-1.0f);
                    const bool v451 = (v450 < v449);
                    float v453;
                    if (v451)
                    {
                        v453 = v449;
                    }
                    else
                    {
                        const float v452 = (-1.0f);
                        v453 = v452;
                    }

                    const bool v454 = (v453 < 1.0f);
                    float v459;
                    if (v454)
                    {
                        const float v455 = (-1.0f);
                        const bool v456 = (v455 < v449);
                        float v458;
                        if (v456)
                        {
                            v458 = v449;
                        }
                        else
                        {
                            const float v457 = (-1.0f);
                            v458 = v457;
                        }

                        v459 = v458;
                    }
                    else
                    {
                        v459 = 1.0f;
                    }

                    const float v460 = (0x800000p-24f * v459);
                    const float v461 = (0x800000p-24f + v460);
                    const float v462 = (v443 * v443);
                    const float v463 = (v462 + 0xd80000p-19f);
                    const float v464 = (v443 * v463);
                    const float v465 = (v443 * 0x900000p-20f);
                    const float v466 = std::fma(v465, v443, 0xd80000p-19f);
                    const float v467 = (v464 / v466);
                    const float v468 = (-1.0f);
                    const bool v469 = (v468 < v467);
                    float v471;
                    if (v469)
                    {
                        v471 = v467;
                    }
                    else
                    {
                        const float v470 = (-1.0f);
                        v471 = v470;
                    }

                    const bool v472 = (v471 < 1.0f);
                    float v477;
                    if (v472)
                    {
                        const float v473 = (-1.0f);
                        const bool v474 = (v473 < v467);
                        float v476;
                        if (v474)
                        {
                            v476 = v467;
                        }
                        else
                        {
                            const float v475 = (-1.0f);
                            v476 = v475;
                        }

                        v477 = v476;
                    }
                    else
                    {
                        v477 = 1.0f;
                    }

                    const float v478 = (0x800000p-24f * v477);
                    const float v479 = (0x800000p-24f + v478);
                    const float v480 = (1.0f - v461);
                    const float v481 = (1.0f - v479);
                    const float v482 = (v480 * v479);
                    const float v483 = (v482 / 0x800000p-21f);
                    const float v484 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v483))[0];
                    const float v485 = (v461 * v479);
                    const float v486 = (v485 / 0x800000p-21f);
                    const float v487 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v486))[0];
                    const float v488 = (v461 * v481);
                    const float v489 = (v488 / 0x800000p-21f);
                    const float v490 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v489))[0];
                    const float v491 = (v480 * v481);
                    const float v492 = (v491 / 0x800000p-21f);
                    const float v493 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v492))[0];
                    static_assert(Size == 4);
                    Vector v494{};
                    for (std::size_t v495 = 0; v495 < 4; ++v495)
                    {
                        const bool v496 = (v495 == 0);
                        bool v497;
                        if (v496)
                        {
                            v497 = true;
                        }
                        else
                        {
                            v497 = false;
                        }

                        const bool v498 = (v497 == true);
                        float v507;
                        if (v498)
                        {
                            v507 = v484;
                        }
                        else
                        {
                            const bool v499 = (v495 == 1);
                            bool v500;
                            if (v499)
                            {
                                v500 = true;
                            }
                            else
                            {
                                v500 = false;
                            }

                            const bool v501 = (v500 == true);
                            float v506;
                            if (v501)
                            {
                                v506 = v487;
                            }
                            else
                            {
                                const bool v502 = (v495 == 2);
                                bool v503;
                                if (v502)
                                {
                                    v503 = true;
                                }
                                else
                                {
                                    v503 = false;
                                }

                                const bool v504 = (v503 == true);
                                float v505;
                                if (v504)
                                {
                                    v505 = v490;
                                }
                                else
                                {
                                    v505 = v493;
                                }

                                v506 = v505;
                            }

                            v507 = v506;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v494[v495] = v507;
                    }

                    const float v508 = (v186 * v429);
                    const float v509 = (v508 * 0x800000p-11f);
                    const float v510 = std::floor(v509);
                    const double v511 = static_cast<double>(v510);
                    const std::int64_t v512 = CodegenInteger::SaturatingFromFloat(v511);
                    const float v513 = (v403 / v395);
                    const float v514 = (v295 * v513);
                    const float v515 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v434))[0];
                    const float v516 = (v514 * v515);
                    const float v517 = (v403 / v395);
                    const float v518 = (v295 * v517);
                    const float v519 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v434))[0];
                    const float v520 = (v518 * v519);
                    struct loop_v521_Type
                    {
                    };

                    [[maybe_unused]] loop_v521_Type loop_v521;
                    for (std::size_t v522 = 0; v522 < 17; ++v522)
                    {
                        const bool v523 = (static_cast<std::int64_t>(-8LL) <= v512);
                        bool v524;
                        if (v523)
                        {
                            v524 = true;
                        }
                        else
                        {
                            v524 = false;
                        }

                        bool v539;
                        size_t v540;
                        if (v524)
                        {
                            const bool v525 = (v512 <= static_cast<std::int64_t>(2055LL));
                            bool v526;
                            if (v525)
                            {
                                v526 = true;
                            }
                            else
                            {
                                v526 = false;
                            }

                            bool v537;
                            size_t v538;
                            if (v526)
                            {
                                const std::int64_t v527 = static_cast<std::int64_t>(v522);
                                const std::int64_t v528 = (static_cast<std::int64_t>(v512) + static_cast<std::int64_t>(v527));
                                const std::int64_t v529 = (static_cast<std::int64_t>(v528) - static_cast<std::int64_t>(static_cast<std::int64_t>(8LL)));
                                const bool v530 = (static_cast<std::int64_t>(0LL) < v529);
                                bool v535;
                                size_t v536;
                                if (v530)
                                {
                                    const bool v531 = (v529 < static_cast<std::int64_t>(2048LL));
                                    bool v533;
                                    size_t v534;
                                    if (v531)
                                    {
                                        const size_t v532 = static_cast<size_t>(v529);
                                        v533 = true;
                                        v534 = v532;
                                    }
                                    else
                                    {
                                        v533 = false;
                                        v534 = size_t{};
                                    }

                                    v535 = v533;
                                    v536 = v534;
                                }
                                else
                                {
                                    v535 = false;
                                    v536 = size_t{};
                                }

                                v537 = v535;
                                v538 = v536;
                            }
                            else
                            {
                                v537 = false;
                                v538 = size_t{};
                            }

                            v539 = v537;
                            v540 = v538;
                        }
                        else
                        {
                            v539 = false;
                            v540 = size_t{};
                        }

                        if (v539)
                        {
                            const float v569 = static_cast<float>(v540);
                            const float v570 = (v509 - v569);
                            const float v571 = (v570 + 0x800000p-20f);
                            const float v572 = (v571 * 0x800000p-11f);
                            const float v573 = (v572 / 0x880000p-19f);
                            const double v574 = static_cast<double>(v573);
                            const std::int64_t v575 = CodegenInteger::SaturatingFromFloat(v574);
                            const bool v576 = (v573 <= 0.0f);
                            float v605;
                            float v606;
                            if (v576)
                            {
                                const float v577 = state.m_machine.m_model.m_extraction.m_hann.m_real[0];
                                const float v578 = state.m_machine.m_model.m_extraction.m_hann.m_imag[0];
                                v605 = v577;
                                v606 = v578;
                            }
                            else
                            {
                                const bool v579 = (static_cast<std::int64_t>(0LL) <= v575);
                                float v603;
                                float v604;
                                if (v579)
                                {
                                    const size_t v580 = static_cast<size_t>(v575);
                                    const bool v581 = (v580 < 4096);
                                    float v599;
                                    float v600;
                                    if (v581)
                                    {
                                        const size_t v582 = (static_cast<size_t>(v580) + static_cast<size_t>(1));
                                        const float v583 = static_cast<float>(v580);
                                        const float v584 = (v573 - v583);
                                        const float v585 = state.m_machine.m_model.m_extraction.m_hann.m_real[v580];
                                        const float v586 = (1.0f - v584);
                                        const float v587 = (v585 * v586);
                                        const float v588 = state.m_machine.m_model.m_extraction.m_hann.m_real[v582];
                                        const float v589 = (v588 * v584);
                                        const float v590 = (v587 + v589);
                                        const float v591 = state.m_machine.m_model.m_extraction.m_hann.m_imag[v580];
                                        const float v592 = (1.0f - v584);
                                        const float v593 = (v591 * v592);
                                        const float v594 = state.m_machine.m_model.m_extraction.m_hann.m_imag[v582];
                                        const float v595 = (v594 * v584);
                                        const float v596 = (v593 + v595);
                                        v599 = v590;
                                        v600 = v596;
                                    }
                                    else
                                    {
                                        const float v597 = state.m_machine.m_model.m_extraction.m_hann.m_real[4096];
                                        const float v598 = state.m_machine.m_model.m_extraction.m_hann.m_imag[4096];
                                        v599 = v597;
                                        v600 = v598;
                                    }

                                    v603 = v599;
                                    v604 = v600;
                                }
                                else
                                {
                                    const float v601 = state.m_machine.m_model.m_extraction.m_hann.m_real[0];
                                    const float v602 = state.m_machine.m_model.m_extraction.m_hann.m_imag[0];
                                    v603 = v601;
                                    v604 = v602;
                                }

                                v605 = v603;
                                v606 = v604;
                            }

                            static_assert(Size == 4);
                            Vector v607{};
                            for (std::size_t v608 = 0; v608 < 4; ++v608)
                            {
                                const float v609 = (v516 * v605);
                                const float v610 = (v520 * v606);
                                const float v611 = (v609 - v610);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v607[v608] = v611;
                            }

                            static_assert(Size == 4);
                            Vector v612{};
                            for (std::size_t v613 = 0; v613 < 4; ++v613)
                            {
                                const float v614 = (v516 * v606);
                                const float v615 = (v520 * v605);
                                const float v616 = (v614 + v615);
                                static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                                v612[v613] = v616;
                            }

                            const Vector v617 = (v607 * v494);
                            const Vector v618 = (v612 * v494);
                            const Vector v619 = (state.m_machine.m_transform.m_synthesis.m_real[v540] + v617);
                            state.m_machine.m_transform.m_synthesis.m_real[v540] = v619;
                            const Vector v620 = (state.m_machine.m_transform.m_synthesis.m_imag[v540] + v618);
                            state.m_machine.m_transform.m_synthesis.m_imag[v540] = v620;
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

            const bool v621 = (v145 < 3);
            size_t v623;
            if (v621)
            {
                const size_t v622 = (static_cast<size_t>(v145) + static_cast<size_t>(1));
                v623 = v622;
            }
            else
            {
                v623 = 0;
            }

            const float v624 = (input.m_synthesis.m_controls.m_feedback[v623] - input.m_synthesis.m_controls.m_feedback[v145]);
            const float v625 = (v624 * v144);
            const float v626 = (input.m_synthesis.m_controls.m_feedback[v145] + v625);
            const bool v627 = (0xa7c5acp-40f <= v295);
            float v628;
            if (v627)
            {
                v628 = v295;
            }
            else
            {
                v628 = 0xa7c5acp-40f;
            }

            const float v629 = (v628 / v147);
            const double v630 = static_cast<double>(v629);
            const double v631 = std::log2(v630);
            const float v632 = static_cast<float>(v631);
            const float v633 = (v626 * v632);
            const float v634 = MultiChannelNumber<float, 1>::Splat(v633).Exp2()[0];
            const float v635 = (v147 * v634);
            const float v636 = (0x800000p-13f * v146);
            const double v637 = static_cast<double>(v636);
            const double v638 = (v148 + v637);
            std::get<0>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v140;
            std::get<1>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v141;
            std::get<2>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v142;
            std::get<3>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v143;
            std::get<0>(std::get<4>(state.m_machine.m_model.m_atoms.m_entries[v111])) = v144;
            std::get<1>(std::get<4>(state.m_machine.m_model.m_atoms.m_entries[v111])) = v145;
            std::get<5>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v146;
            std::get<6>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v635;
            std::get<7>(state.m_machine.m_model.m_atoms.m_entries[v111]) = v638;
        }

        struct loop_v639_Type
        {
        };

        [[maybe_unused]] loop_v639_Type loop_v639;
        for (std::size_t v640 = 0; v640 < 2047; ++v640)
        {
            const size_t v641 = (static_cast<size_t>(v640) + static_cast<size_t>(1));
            const float v670 = state.m_machine.m_model.m_residual[v641];
            const bool v671 = (0.0f < v670);
            if (v671)
            {
                const float v672 = static_cast<float>(v641);
                const float v673 = (v672 / 0x800000p-11f);
                const float v702 = state.m_machine.m_model.m_binLogFrequencies[v641];
                const bool v703 = (v702 <= 0.0f);
                float v752;
                if (v703)
                {
                    const double v704 = static_cast<double>(input.m_synthesis.m_linearFrequency[0]);
                    const bool v705 = (0x119799812dea11p-92 <= v704);
                    double v707;
                    if (v705)
                    {
                        const double v706 = static_cast<double>(input.m_synthesis.m_linearFrequency[0]);
                        v707 = v706;
                    }
                    else
                    {
                        v707 = 0x119799812dea11p-92;
                    }

                    const float v708 = static_cast<float>(v707);
                    v752 = v708;
                }
                else
                {
                    const bool v709 = (0xc00000p-21f < v702);
                    float v751;
                    if (v709)
                    {
                        const double v710 = static_cast<double>(input.m_synthesis.m_linearFrequency[3]);
                        const bool v711 = (0x119799812dea11p-92 <= v710);
                        double v713;
                        if (v711)
                        {
                            const double v712 = static_cast<double>(input.m_synthesis.m_linearFrequency[3]);
                            v713 = v712;
                        }
                        else
                        {
                            v713 = 0x119799812dea11p-92;
                        }

                        const float v714 = static_cast<float>(v713);
                        v751 = v714;
                    }
                    else
                    {
                        const bool v715 = (v702 <= 0x800000p-22f);
                        float v724;
                        size_t v725;
                        if (v715)
                        {
                            const float v716 = (v702 / 0x800000p-22f);
                            v724 = v716;
                            v725 = 0;
                        }
                        else
                        {
                            const bool v717 = (v702 <= 0x800000p-21f);
                            float v722;
                            size_t v723;
                            if (v717)
                            {
                                const float v718 = (v702 - 0x800000p-22f);
                                const float v719 = (v718 / 0x800000p-22f);
                                v722 = v719;
                                v723 = 1;
                            }
                            else
                            {
                                const float v720 = (v702 - 0x800000p-21f);
                                const float v721 = (v720 / 0x800000p-22f);
                                v722 = v721;
                                v723 = 2;
                            }

                            v724 = v722;
                            v725 = v723;
                        }

                        const double v726 = static_cast<double>(input.m_synthesis.m_linearFrequency[v725]);
                        const bool v727 = (0x119799812dea11p-92 <= v726);
                        double v729;
                        if (v727)
                        {
                            const double v728 = static_cast<double>(input.m_synthesis.m_linearFrequency[v725]);
                            v729 = v728;
                        }
                        else
                        {
                            v729 = 0x119799812dea11p-92;
                        }

                        const bool v730 = (v725 < 3);
                        size_t v732;
                        if (v730)
                        {
                            const size_t v731 = (static_cast<size_t>(v725) + static_cast<size_t>(1));
                            v732 = v731;
                        }
                        else
                        {
                            v732 = 0;
                        }

                        const double v733 = static_cast<double>(input.m_synthesis.m_linearFrequency[v732]);
                        const bool v734 = (0x119799812dea11p-92 <= v733);
                        double v739;
                        if (v734)
                        {
                            const bool v735 = (v725 < 3);
                            size_t v737;
                            if (v735)
                            {
                                const size_t v736 = (static_cast<size_t>(v725) + static_cast<size_t>(1));
                                v737 = v736;
                            }
                            else
                            {
                                v737 = 0;
                            }

                            const double v738 = static_cast<double>(input.m_synthesis.m_linearFrequency[v737]);
                            v739 = v738;
                        }
                        else
                        {
                            v739 = 0x119799812dea11p-92;
                        }

                        const bool v740 = (v729 == v739);
                        const bool v741 = (v740 == true);
                        float v750;
                        if (v741)
                        {
                            const float v742 = static_cast<float>(v729);
                            v750 = v742;
                        }
                        else
                        {
                            const double v743 = static_cast<double>(v724);
                            const double v744 = (v739 / v729);
                            const double v745 = std::log(v744);
                            const double v746 = (v743 * v745);
                            const double v747 = std::exp(v746);
                            const double v748 = (v729 * v747);
                            const float v749 = static_cast<float>(v748);
                            v750 = v749;
                        }

                        v751 = v750;
                    }

                    v752 = v751;
                }

                const float v753 = (v702 * v752);
                const float v754 = (v753 * 0x800000p-21f);
                const float v755 = std::floor(v754);
                const double v756 = static_cast<double>(v755);
                const std::int64_t v757 = CodegenInteger::SaturatingFromFloat(v756);
                const std::int64_t v758 = CodegenInteger::FloorMod(v757, static_cast<std::int64_t>(4LL));
                const float v759 = (v754 - v755);
                const size_t v760 = static_cast<size_t>(v758);
                const double v761 = static_cast<double>(input.m_synthesis.m_controls.m_base[v760]);
                const bool v762 = (0x119799812dea11p-92 <= v761);
                double v764;
                if (v762)
                {
                    const double v763 = static_cast<double>(input.m_synthesis.m_controls.m_base[v760]);
                    v764 = v763;
                }
                else
                {
                    v764 = 0x119799812dea11p-92;
                }

                const bool v765 = (v760 < 3);
                size_t v767;
                if (v765)
                {
                    const size_t v766 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                    v767 = v766;
                }
                else
                {
                    v767 = 0;
                }

                const double v768 = static_cast<double>(input.m_synthesis.m_controls.m_base[v767]);
                const bool v769 = (0x119799812dea11p-92 <= v768);
                double v774;
                if (v769)
                {
                    const bool v770 = (v760 < 3);
                    size_t v772;
                    if (v770)
                    {
                        const size_t v771 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                        v772 = v771;
                    }
                    else
                    {
                        v772 = 0;
                    }

                    const double v773 = static_cast<double>(input.m_synthesis.m_controls.m_base[v772]);
                    v774 = v773;
                }
                else
                {
                    v774 = 0x119799812dea11p-92;
                }

                const bool v775 = (v764 == v774);
                const bool v776 = (v775 == true);
                float v785;
                if (v776)
                {
                    const float v777 = static_cast<float>(v764);
                    v785 = v777;
                }
                else
                {
                    const double v778 = static_cast<double>(v759);
                    const double v779 = (v774 / v764);
                    const double v780 = std::log(v779);
                    const double v781 = (v778 * v780);
                    const double v782 = std::exp(v781);
                    const double v783 = (v764 * v782);
                    const float v784 = static_cast<float>(v783);
                    v785 = v784;
                }

                const double v786 = static_cast<double>(input.m_synthesis.m_controls.m_width[v760]);
                const bool v787 = (0x119799812dea11p-92 <= v786);
                double v789;
                if (v787)
                {
                    const double v788 = static_cast<double>(input.m_synthesis.m_controls.m_width[v760]);
                    v789 = v788;
                }
                else
                {
                    v789 = 0x119799812dea11p-92;
                }

                const bool v790 = (v760 < 3);
                size_t v792;
                if (v790)
                {
                    const size_t v791 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                    v792 = v791;
                }
                else
                {
                    v792 = 0;
                }

                const double v793 = static_cast<double>(input.m_synthesis.m_controls.m_width[v792]);
                const bool v794 = (0x119799812dea11p-92 <= v793);
                double v799;
                if (v794)
                {
                    const bool v795 = (v760 < 3);
                    size_t v797;
                    if (v795)
                    {
                        const size_t v796 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                        v797 = v796;
                    }
                    else
                    {
                        v797 = 0;
                    }

                    const double v798 = static_cast<double>(input.m_synthesis.m_controls.m_width[v797]);
                    v799 = v798;
                }
                else
                {
                    v799 = 0x119799812dea11p-92;
                }

                const bool v800 = (v789 == v799);
                const bool v801 = (v800 == true);
                float v810;
                if (v801)
                {
                    const float v802 = static_cast<float>(v789);
                    v810 = v802;
                }
                else
                {
                    const double v803 = static_cast<double>(v759);
                    const double v804 = (v799 / v789);
                    const double v805 = std::log(v804);
                    const double v806 = (v803 * v805);
                    const double v807 = std::exp(v806);
                    const double v808 = (v789 * v807);
                    const float v809 = static_cast<float>(v808);
                    v810 = v809;
                }

                const float v811 = (v785 * v810);
                const bool v812 = (v673 < v785);
                float v826;
                if (v812)
                {
                    const double v813 = static_cast<double>(0xa00000p-20f);
                    const double v814 = std::log(v813);
                    const float v815 = (-0xc00000p-20f);
                    const float v816 = (v785 / v673);
                    const double v817 = static_cast<double>(v816);
                    const double v818 = std::log2(v817);
                    const float v819 = static_cast<float>(v818);
                    const float v820 = (v815 * v819);
                    const float v821 = (v820 / 0xa00000p-19f);
                    const double v822 = static_cast<double>(v821);
                    const double v823 = (v814 * v822);
                    const double v824 = std::exp(v823);
                    const float v825 = static_cast<float>(v824);
                    v826 = v825;
                }
                else
                {
                    v826 = 1.0f;
                }

                const bool v827 = (v811 < v673);
                float v841;
                if (v827)
                {
                    const double v828 = static_cast<double>(0xa00000p-20f);
                    const double v829 = std::log(v828);
                    const float v830 = (-0xc00000p-20f);
                    const float v831 = (v673 / v811);
                    const double v832 = static_cast<double>(v831);
                    const double v833 = std::log2(v832);
                    const float v834 = static_cast<float>(v833);
                    const float v835 = (v830 * v834);
                    const float v836 = (v835 / 0xa00000p-19f);
                    const double v837 = static_cast<double>(v836);
                    const double v838 = (v829 * v837);
                    const double v839 = std::exp(v838);
                    const float v840 = static_cast<float>(v839);
                    v841 = v840;
                }
                else
                {
                    v841 = 1.0f;
                }

                const float v842 = (v826 * v841);
                const double v843 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v760]);
                const bool v844 = (0x119799812dea11p-92 <= v843);
                double v846;
                if (v844)
                {
                    const double v845 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v760]);
                    v846 = v845;
                }
                else
                {
                    v846 = 0x119799812dea11p-92;
                }

                const bool v847 = (v760 < 3);
                size_t v849;
                if (v847)
                {
                    const size_t v848 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                    v849 = v848;
                }
                else
                {
                    v849 = 0;
                }

                const double v850 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v849]);
                const bool v851 = (0x119799812dea11p-92 <= v850);
                double v856;
                if (v851)
                {
                    const bool v852 = (v760 < 3);
                    size_t v854;
                    if (v852)
                    {
                        const size_t v853 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                        v854 = v853;
                    }
                    else
                    {
                        v854 = 0;
                    }

                    const double v855 = static_cast<double>(input.m_synthesis.m_controls.m_volume[v854]);
                    v856 = v855;
                }
                else
                {
                    v856 = 0x119799812dea11p-92;
                }

                const bool v857 = (v846 == v856);
                const bool v858 = (v857 == true);
                float v867;
                if (v858)
                {
                    const float v859 = static_cast<float>(v846);
                    v867 = v859;
                }
                else
                {
                    const double v860 = static_cast<double>(v759);
                    const double v861 = (v856 / v846);
                    const double v862 = std::log(v861);
                    const double v863 = (v860 * v862);
                    const double v864 = std::exp(v863);
                    const double v865 = (v846 * v864);
                    const float v866 = static_cast<float>(v865);
                    v867 = v866;
                }

                const float v868 = (v842 * v867);
                const float v869 = (v670 * v868);
                const double v870 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v760]);
                const bool v871 = (0x119799812dea11p-92 <= v870);
                double v873;
                if (v871)
                {
                    const double v872 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v760]);
                    v873 = v872;
                }
                else
                {
                    v873 = 0x119799812dea11p-92;
                }

                const bool v874 = (v760 < 3);
                size_t v876;
                if (v874)
                {
                    const size_t v875 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                    v876 = v875;
                }
                else
                {
                    v876 = 0;
                }

                const double v877 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v876]);
                const bool v878 = (0x119799812dea11p-92 <= v877);
                double v883;
                if (v878)
                {
                    const bool v879 = (v760 < 3);
                    size_t v881;
                    if (v879)
                    {
                        const size_t v880 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                        v881 = v880;
                    }
                    else
                    {
                        v881 = 0;
                    }

                    const double v882 = static_cast<double>(input.m_synthesis.m_controls.m_azimuthFactor[v881]);
                    v883 = v882;
                }
                else
                {
                    v883 = 0x119799812dea11p-92;
                }

                const bool v884 = (v873 == v883);
                const bool v885 = (v884 == true);
                float v894;
                if (v885)
                {
                    const float v886 = static_cast<float>(v873);
                    v894 = v886;
                }
                else
                {
                    const double v887 = static_cast<double>(v759);
                    const double v888 = (v883 / v873);
                    const double v889 = std::log(v888);
                    const double v890 = (v887 * v889);
                    const double v891 = std::exp(v890);
                    const double v892 = (v873 * v891);
                    const float v893 = static_cast<float>(v892);
                    v894 = v893;
                }

                const double v895 = static_cast<double>(v894);
                const double v896 = static_cast<double>(v702);
                const double v897 = (v895 * v896);
                const double v898 = (v897 + input.m_synthesis.m_controls.m_azimuthOffset);
                const double v899 = std::floor(v898);
                const double v900 = (v898 - v899);
                const float v901 = static_cast<float>(v900);
                const double v902 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v760]);
                const bool v903 = (0x119799812dea11p-92 <= v902);
                double v905;
                if (v903)
                {
                    const double v904 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v760]);
                    v905 = v904;
                }
                else
                {
                    v905 = 0x119799812dea11p-92;
                }

                const bool v906 = (v760 < 3);
                size_t v908;
                if (v906)
                {
                    const size_t v907 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                    v908 = v907;
                }
                else
                {
                    v908 = 0;
                }

                const double v909 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v908]);
                const bool v910 = (0x119799812dea11p-92 <= v909);
                double v915;
                if (v910)
                {
                    const bool v911 = (v760 < 3);
                    size_t v913;
                    if (v911)
                    {
                        const size_t v912 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                        v913 = v912;
                    }
                    else
                    {
                        v913 = 0;
                    }

                    const double v914 = static_cast<double>(input.m_synthesis.m_controls.m_bassCutoff[v913]);
                    v915 = v914;
                }
                else
                {
                    v915 = 0x119799812dea11p-92;
                }

                const bool v916 = (v905 == v915);
                const bool v917 = (v916 == true);
                float v926;
                if (v917)
                {
                    const float v918 = static_cast<float>(v905);
                    v926 = v918;
                }
                else
                {
                    const double v919 = static_cast<double>(v759);
                    const double v920 = (v915 / v905);
                    const double v921 = std::log(v920);
                    const double v922 = (v919 * v921);
                    const double v923 = std::exp(v922);
                    const double v924 = (v905 * v923);
                    const float v925 = static_cast<float>(v924);
                    v926 = v925;
                }

                const bool v927 = (v673 < v926);
                float v936;
                if (v927)
                {
                    v936 = 0.0f;
                }
                else
                {
                    const float v928 = (v926 * 0x800000p-20f);
                    const bool v929 = (v928 < v673);
                    float v935;
                    if (v929)
                    {
                        v935 = 1.0f;
                    }
                    else
                    {
                        const float v930 = (v673 / v926);
                        const double v931 = static_cast<double>(v930);
                        const double v932 = std::log2(v931);
                        const float v933 = static_cast<float>(v932);
                        const float v934 = (v933 / 0xc00000p-22f);
                        v935 = v934;
                    }

                    v936 = v935;
                }

                const float v937 = (0x800000p-22f * v936);
                const float v938 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v901))[0];
                const float v939 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v901))[0];
                const float v940 = (v937 * v938);
                const float v941 = (v937 * v939);
                const float v942 = (v940 * v940);
                const float v943 = (v942 + 0xd80000p-19f);
                const float v944 = (v940 * v943);
                const float v945 = (v940 * 0x900000p-20f);
                const float v946 = std::fma(v945, v940, 0xd80000p-19f);
                const float v947 = (v944 / v946);
                const float v948 = (-1.0f);
                const bool v949 = (v948 < v947);
                float v951;
                if (v949)
                {
                    v951 = v947;
                }
                else
                {
                    const float v950 = (-1.0f);
                    v951 = v950;
                }

                const bool v952 = (v951 < 1.0f);
                float v957;
                if (v952)
                {
                    const float v953 = (-1.0f);
                    const bool v954 = (v953 < v947);
                    float v956;
                    if (v954)
                    {
                        v956 = v947;
                    }
                    else
                    {
                        const float v955 = (-1.0f);
                        v956 = v955;
                    }

                    v957 = v956;
                }
                else
                {
                    v957 = 1.0f;
                }

                const float v958 = (0x800000p-24f * v957);
                const float v959 = (0x800000p-24f + v958);
                const float v960 = (v941 * v941);
                const float v961 = (v960 + 0xd80000p-19f);
                const float v962 = (v941 * v961);
                const float v963 = (v941 * 0x900000p-20f);
                const float v964 = std::fma(v963, v941, 0xd80000p-19f);
                const float v965 = (v962 / v964);
                const float v966 = (-1.0f);
                const bool v967 = (v966 < v965);
                float v969;
                if (v967)
                {
                    v969 = v965;
                }
                else
                {
                    const float v968 = (-1.0f);
                    v969 = v968;
                }

                const bool v970 = (v969 < 1.0f);
                float v975;
                if (v970)
                {
                    const float v971 = (-1.0f);
                    const bool v972 = (v971 < v965);
                    float v974;
                    if (v972)
                    {
                        v974 = v965;
                    }
                    else
                    {
                        const float v973 = (-1.0f);
                        v974 = v973;
                    }

                    v975 = v974;
                }
                else
                {
                    v975 = 1.0f;
                }

                const float v976 = (0x800000p-24f * v975);
                const float v977 = (0x800000p-24f + v976);
                const float v978 = (1.0f - v959);
                const float v979 = (1.0f - v977);
                const float v980 = (v978 * v977);
                const float v981 = (v980 / 0x800000p-21f);
                const float v982 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v981))[0];
                const float v983 = (v959 * v977);
                const float v984 = (v983 / 0x800000p-21f);
                const float v985 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v984))[0];
                const float v986 = (v959 * v979);
                const float v987 = (v986 / 0x800000p-21f);
                const float v988 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v987))[0];
                const float v989 = (v978 * v979);
                const float v990 = (v989 / 0x800000p-21f);
                const float v991 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v990))[0];
                static_assert(Size == 4);
                Vector v992{};
                for (std::size_t v993 = 0; v993 < 4; ++v993)
                {
                    const bool v994 = (v993 == 0);
                    bool v995;
                    if (v994)
                    {
                        v995 = true;
                    }
                    else
                    {
                        v995 = false;
                    }

                    const bool v996 = (v995 == true);
                    float v1005;
                    if (v996)
                    {
                        v1005 = v982;
                    }
                    else
                    {
                        const bool v997 = (v993 == 1);
                        bool v998;
                        if (v997)
                        {
                            v998 = true;
                        }
                        else
                        {
                            v998 = false;
                        }

                        const bool v999 = (v998 == true);
                        float v1004;
                        if (v999)
                        {
                            v1004 = v985;
                        }
                        else
                        {
                            const bool v1000 = (v993 == 2);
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
                            float v1003;
                            if (v1002)
                            {
                                v1003 = v988;
                            }
                            else
                            {
                                v1003 = v991;
                            }

                            v1004 = v1003;
                        }

                        v1005 = v1004;
                    }

                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v992[v993] = v1005;
                }

                const std::uint64_t v1006 = (state.m_machine.m_residualSeed + static_cast<std::uint64_t>(11400714819323198485ULL));
                const std::uint64_t v1007 = (v1006 >> (static_cast<std::uint64_t>(30ULL) & 63ULL));
                const std::uint64_t v1008 = (v1006 ^ v1007);
                const std::uint64_t v1009 = (v1008 * static_cast<std::uint64_t>(13787848793156543929ULL));
                const std::uint64_t v1010 = (v1009 >> (static_cast<std::uint64_t>(27ULL) & 63ULL));
                const std::uint64_t v1011 = (v1009 ^ v1010);
                const std::uint64_t v1012 = (v1011 * static_cast<std::uint64_t>(10723151780598845931ULL));
                const std::uint64_t v1013 = (v1012 >> (static_cast<std::uint64_t>(31ULL) & 63ULL));
                const std::uint64_t v1014 = (v1012 ^ v1013);
                const std::uint64_t v1015 = (v1014 >> (static_cast<std::uint64_t>(40ULL) & 63ULL));
                const double v1016 = static_cast<double>(v1015);
                const float v1017 = static_cast<float>(v1016);
                const float v1018 = (1.0f / 0x800000p1f);
                const float v1019 = (v1017 * v1018);
                state.m_machine.m_residualSeed = v1006;
                const float v1020 = Math4096::Cos2pi(MultiChannelNumber<float, 1>::Splat(v1019))[0];
                const float v1021 = (v869 * v1020);
                const float v1022 = Math4096::Sin2pi(MultiChannelNumber<float, 1>::Splat(v1019))[0];
                const float v1023 = (v869 * v1022);
                static_assert(Size == 4);
                Vector v1024{};
                for (std::size_t v1025 = 0; v1025 < 4; ++v1025)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v1024[v1025] = v1021;
                }

                static_assert(Size == 4);
                Vector v1026{};
                for (std::size_t v1027 = 0; v1027 < 4; ++v1027)
                {
                    static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                    v1026[v1027] = v1023;
                }

                const Vector v1028 = (v1024 * v992);
                const Vector v1029 = (v1026 * v992);
                const Vector v1030 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v1028);
                const Vector v1031 = (state.m_machine.m_transform.m_synthesis.m_real[v641] + v1030);
                state.m_machine.m_transform.m_synthesis.m_real[v641] = v1031;
                const Vector v1032 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) * v1029);
                const Vector v1033 = (state.m_machine.m_transform.m_synthesis.m_imag[v641] + v1032);
                state.m_machine.m_transform.m_synthesis.m_imag[v641] = v1033;
                const Vector v1035 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v1028);
                const Vector v1037 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-25f : -0x10000000000000p-54)) * v1029);
                const bool v1038 = (1 < v641);
                if (v1038)
                {
                    const size_t v1039 = (static_cast<size_t>(v641) - static_cast<size_t>(1));
                    const size_t v1040 = (static_cast<size_t>(v641) - static_cast<size_t>(1));
                    const Vector v1041 = (state.m_machine.m_transform.m_synthesis.m_real[v1040] + v1035);
                    state.m_machine.m_transform.m_synthesis.m_real[v1039] = v1041;
                    const size_t v1042 = (static_cast<size_t>(v641) - static_cast<size_t>(1));
                    const size_t v1043 = (static_cast<size_t>(v641) - static_cast<size_t>(1));
                    const Vector v1044 = (state.m_machine.m_transform.m_synthesis.m_imag[v1043] + v1037);
                    state.m_machine.m_transform.m_synthesis.m_imag[v1042] = v1044;
                    const bool v1045 = (v641 < 2047);
                    if (v1045)
                    {
                        const size_t v1046 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const size_t v1047 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const Vector v1048 = (state.m_machine.m_transform.m_synthesis.m_real[v1047] + v1035);
                        state.m_machine.m_transform.m_synthesis.m_real[v1046] = v1048;
                        const size_t v1049 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const size_t v1050 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const Vector v1051 = (state.m_machine.m_transform.m_synthesis.m_imag[v1050] + v1037);
                        state.m_machine.m_transform.m_synthesis.m_imag[v1049] = v1051;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const bool v1052 = (v641 < 2047);
                    if (v1052)
                    {
                        const size_t v1053 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const size_t v1054 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const Vector v1055 = (state.m_machine.m_transform.m_synthesis.m_real[v1054] + v1035);
                        state.m_machine.m_transform.m_synthesis.m_real[v1053] = v1055;
                        const size_t v1056 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const size_t v1057 = (static_cast<size_t>(v641) + static_cast<size_t>(1));
                        const Vector v1058 = (state.m_machine.m_transform.m_synthesis.m_imag[v1057] + v1037);
                        state.m_machine.m_transform.m_synthesis.m_imag[v1056] = v1058;
                    }
                    else
                    {
                    }

                }

                const bool v1059 = (0xa7c5acp-40f <= v670);
                float v1060;
                if (v1059)
                {
                    v1060 = 0xa7c5acp-40f;
                }
                else
                {
                    v1060 = v670;
                }

                const bool v1061 = (v760 < 3);
                size_t v1063;
                if (v1061)
                {
                    const size_t v1062 = (static_cast<size_t>(v760) + static_cast<size_t>(1));
                    v1063 = v1062;
                }
                else
                {
                    v1063 = 0;
                }

                const float v1064 = (input.m_synthesis.m_controls.m_feedback[v1063] - input.m_synthesis.m_controls.m_feedback[v760]);
                const float v1065 = (v1064 * v759);
                const float v1066 = (input.m_synthesis.m_controls.m_feedback[v760] + v1065);
                const bool v1067 = (v1060 <= v869);
                float v1068;
                if (v1067)
                {
                    v1068 = v869;
                }
                else
                {
                    v1068 = v1060;
                }

                const float v1069 = (v1068 / v670);
                const double v1070 = static_cast<double>(v1069);
                const double v1071 = std::log2(v1070);
                const float v1072 = static_cast<float>(v1071);
                const float v1073 = (v1066 * v1072);
                const float v1074 = MultiChannelNumber<float, 1>::Splat(v1073).Exp2()[0];
                const float v1075 = (v670 * v1074);
                state.m_machine.m_model.m_residual[v641] = v1075;
            }
            else
            {
            }

        }

        state.m_machine.m_transform.IFFT();
        const size_t v1109 = state.m_ola.m_index;
        const size_t v1110 = (static_cast<size_t>(4096) - static_cast<size_t>(v1109));
        const bool v1111 = (v1110 < 4096);
        size_t v1112;
        if (v1111)
        {
            v1112 = v1110;
        }
        else
        {
            v1112 = 4096;
        }

        struct loop_v1113_Type
        {
        };

        [[maybe_unused]] loop_v1113_Type loop_v1113;
        for (std::size_t v1114 = 0; v1114 < v1112; ++v1114)
        {
            const size_t v1115 = (static_cast<size_t>(v1109) + static_cast<size_t>(v1114));
            const Vector v1150 = state.m_machine.m_transform.m_output.m_table[v1114];
            const Vector v1151 = (state.m_ola.m_buffer[v1115] + v1150);
            state.m_ola.m_buffer[v1115] = v1151;
        }

        const size_t v1152 = (static_cast<size_t>(4096) - static_cast<size_t>(v1112));
        struct loop_v1153_Type
        {
        };

        [[maybe_unused]] loop_v1153_Type loop_v1153;
        for (std::size_t v1154 = 0; v1154 < v1152; ++v1154)
        {
            const size_t v1155 = (static_cast<size_t>(v1112) + static_cast<size_t>(v1154));
            const Vector v1190 = state.m_machine.m_transform.m_output.m_table[v1155];
            const Vector v1191 = (state.m_ola.m_buffer[v1154] + v1190);
            state.m_ola.m_buffer[v1154] = v1191;
        }

    }

};
