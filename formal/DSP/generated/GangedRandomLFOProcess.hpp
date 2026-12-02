#pragma once

// Generated from DSP.GangedRandomLFO.process. Do not edit.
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

#include "GangedRandomLFORound.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct GangedRandomLFOProcess
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        struct
        {
            struct
            {
                double m_muSeconds;
                double m_sigmaSeconds;
                double m_internalSigmaHz;
            } m_waiting;

            struct
            {
                double m_muSeconds;
                double m_sigmaSeconds;
                double m_internalSigmaHz;
            } m_moving;

            float m_targetInternalSigma;
        } m_parameters;

        double m_period;
        size_t m_count;
    };

    template<typename State, typename InputView>
    static bool Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = std::isfinite(input.m_period);
        const bool v1 = !v0;
        bool v4;
        if (v1)
        {
            v4 = true;
        }
        else
        {
            const bool v2 = (input.m_period <= 0.0);
            bool v3;
            if (v2)
            {
                v3 = true;
            }
            else
            {
                v3 = false;
            }

            v4 = v3;
        }

        const bool v5 = (v4 == true);
        bool v269;
        if (v5)
        {
            v269 = false;
        }
        else
        {
            const size_t v15 = state.m_playback.m_framePosition;
            const bool v20 = (v15 < 32);
            bool v26;
            if (v20)
            {
                const Vector v21 = Vector::Splat(static_cast<Number>(v15));
                const Vector v22 = (v21 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                const size_t v23 = (static_cast<size_t>(v15) + static_cast<size_t>(1));
                const Vector v24 = (state.m_playback.m_frameDelta * v22);
                const Vector v25 = (state.m_playback.m_frameStart + v24);
                state.m_playback.m_output = v25;
                state.m_playback.m_framePosition = v23;
                v26 = true;
            }
            else
            {
                v26 = false;
            }

            const bool v27 = (v26 == true);
            bool v268;
            if (v27)
            {
                v268 = false;
            }
            else
            {
                const Vector v28 = state.m_playback.m_source;
                const Vector v29 = state.m_playback.m_target;
                const Vector v30 = state.m_playback.m_shape;
                const WideVector v31 = state.m_playback.m_waitingSamples;
                const WideVector v32 = state.m_playback.m_movingIncrement;
                const Vector v34 = state.m_playback.m_frameEnd;
                const size_t v38 = state.m_playback.m_frameStartSamples;
                const double v39 = state.m_playback.m_roundSamples;
                const bool v41 = state.m_playback.m_hasRound;
                const size_t v42 = (static_cast<size_t>(v38) + static_cast<size_t>(32));
                const double v43 = (1.0 / input.m_period);
                const bool v44 = (v42 < 9007199254740961);
                bool v71;
                if (v44)
                {
                    const bool v45 = (v41 == true);
                    bool v70;
                    if (v45)
                    {
                        const double v46 = static_cast<double>(v42);
                        const bool v47 = (v46 < v39);
                        bool v69;
                        if (v47)
                        {
                            const size_t v48 = (static_cast<size_t>(v42) + static_cast<size_t>(32));
                            const WideVector v49 = WideVector::Splat(static_cast<double>(v48));
                            const WideVector v50 = (v49 - v31);
                            const WideVector v51 = WideVector::IfLess(v50, WideVector::Splat(0.0), WideVector::Splat(0.0), v50);
                            const WideVector v52 = (v51 * v32);
                            const WideVector v53 = WideVector::IfLess(WideVector::Splat(1.0), v52, WideVector::Splat(1.0), v52);
                            const Vector v54 = v53.template Convert<Number>();
                            const Vector v55 = (v54 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v56 = Math4096::Cos2pi(v55);
                            const Vector v57 = (v56 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                            const Vector v58 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v57);
                            const Vector v59 = (v30 * v58);
                            const Vector v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v30);
                            const Vector v61 = (v60 * v54);
                            const Vector v62 = (v59 + v61);
                            const Vector v63 = (v29 * v62);
                            const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v62);
                            const Vector v65 = (v28 * v64);
                            const Vector v66 = (v63 + v65);
                            const Vector v67 = (v66 - v34);
                            const size_t v68 = 0;
                            state.m_playback.m_frameStart = v34;
                            state.m_playback.m_frameEnd = v66;
                            state.m_playback.m_frameDelta = v67;
                            state.m_playback.m_framePosition = v68;
                            state.m_playback.m_frameStartSamples = v42;
                            state.m_playback.m_sampleRate = v43;
                            v69 = false;
                        }
                        else
                        {
                            state.m_playback.m_sampleRate = v43;
                            v69 = true;
                        }

                        v70 = v69;
                    }
                    else
                    {
                        state.m_playback.m_sampleRate = v43;
                        v70 = true;
                    }

                    v71 = v70;
                }
                else
                {
                    state.m_playback.m_sampleRate = v43;
                    v71 = true;
                }

                const bool v72 = (v71 == true);
                if (v72)
                {
                    const double v85 = state.m_playback.m_sampleRate;
                    const bool v86 = state.m_playback.m_hasRound;
                    const bool v98 = !v86;
                    GangedRandomLFORound::Input v99;
                    v99.m_parameters.m_waiting.m_muSeconds = input.m_parameters.m_waiting.m_muSeconds;
                    v99.m_parameters.m_waiting.m_sigmaSeconds = input.m_parameters.m_waiting.m_sigmaSeconds;
                    v99.m_parameters.m_waiting.m_internalSigmaHz = input.m_parameters.m_waiting.m_internalSigmaHz;
                    v99.m_parameters.m_moving.m_muSeconds = input.m_parameters.m_moving.m_muSeconds;
                    v99.m_parameters.m_moving.m_sigmaSeconds = input.m_parameters.m_moving.m_sigmaSeconds;
                    v99.m_parameters.m_moving.m_internalSigmaHz = input.m_parameters.m_moving.m_internalSigmaHz;
                    v99.m_parameters.m_targetInternalSigma = input.m_parameters.m_targetInternalSigma;
                    v99.m_sampleRate = v85;
                    v99.m_count = input.m_count;
                    v99.m_initial = v98;
                    GangedRandomLFORound::Process(state.m_round, v99);
                    const double v122 = state.m_round.m_roundSamples;
                    const size_t v123 = state.m_round.m_initialFrameStart;
                    const size_t v124 = state.m_round.m_initialPosition;
                    Vector v139{};
                    for (std::size_t v140 = 0; v140 < Size; ++v140)
                    {
                        const bool v141 = (v140 < 4);
                        float v143;
                        if (v141)
                        {
                            const float v142 = state.m_round.m_source[v140];
                            v143 = v142;
                        }
                        else
                        {
                            v143 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v139[v140] = v143;
                    }

                    Vector v144{};
                    for (std::size_t v145 = 0; v145 < Size; ++v145)
                    {
                        const bool v146 = (v145 < 4);
                        float v148;
                        if (v146)
                        {
                            const float v147 = state.m_round.m_target[v145];
                            v148 = v147;
                        }
                        else
                        {
                            v148 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v144[v145] = v148;
                    }

                    Vector v149{};
                    for (std::size_t v150 = 0; v150 < Size; ++v150)
                    {
                        const bool v151 = (v150 < 4);
                        float v153;
                        if (v151)
                        {
                            const float v152 = state.m_round.m_shape[v150];
                            v153 = v152;
                        }
                        else
                        {
                            v153 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v149[v150] = v153;
                    }

                    WideVector v154{};
                    for (std::size_t v155 = 0; v155 < Size; ++v155)
                    {
                        const bool v156 = (v155 < 4);
                        double v158;
                        if (v156)
                        {
                            const double v157 = state.m_round.m_waitingSamples[v155];
                            v158 = v157;
                        }
                        else
                        {
                            v158 = 0.0;
                        }

                        v154[v155] = v158;
                    }

                    WideVector v159{};
                    for (std::size_t v160 = 0; v160 < Size; ++v160)
                    {
                        const bool v161 = (v160 < 4);
                        double v163;
                        if (v161)
                        {
                            const double v162 = state.m_round.m_movingIncrement[v160];
                            v163 = v162;
                        }
                        else
                        {
                            v163 = 0.0;
                        }

                        v159[v160] = v163;
                    }

                    const WideVector v164 = WideVector::Splat(static_cast<double>(v123));
                    const WideVector v165 = (v164 - v154);
                    const WideVector v166 = WideVector::IfLess(v165, WideVector::Splat(0.0), WideVector::Splat(0.0), v165);
                    const WideVector v167 = (v166 * v159);
                    const WideVector v168 = WideVector::IfLess(WideVector::Splat(1.0), v167, WideVector::Splat(1.0), v167);
                    const Vector v169 = v168.template Convert<Number>();
                    const Vector v170 = (v169 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v171 = Math4096::Cos2pi(v170);
                    const Vector v172 = (v171 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v173 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v172);
                    const Vector v174 = (v149 * v173);
                    const Vector v175 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v149);
                    const Vector v176 = (v175 * v169);
                    const Vector v177 = (v174 + v176);
                    const Vector v178 = (v144 * v177);
                    const Vector v179 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v177);
                    const Vector v180 = (v139 * v179);
                    const Vector v181 = (v178 + v180);
                    const size_t v182 = (static_cast<size_t>(v123) + static_cast<size_t>(32));
                    const WideVector v183 = WideVector::Splat(static_cast<double>(v182));
                    const WideVector v184 = (v183 - v154);
                    const WideVector v185 = WideVector::IfLess(v184, WideVector::Splat(0.0), WideVector::Splat(0.0), v184);
                    const WideVector v186 = (v185 * v159);
                    const WideVector v187 = WideVector::IfLess(WideVector::Splat(1.0), v186, WideVector::Splat(1.0), v186);
                    const Vector v188 = v187.template Convert<Number>();
                    const Vector v189 = (v188 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v190 = Math4096::Cos2pi(v189);
                    const Vector v191 = (v190 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v192 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v191);
                    const Vector v193 = (v149 * v192);
                    const Vector v194 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v149);
                    const Vector v195 = (v194 * v188);
                    const Vector v196 = (v193 + v195);
                    const Vector v197 = (v144 * v196);
                    const Vector v198 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v196);
                    const Vector v199 = (v139 * v198);
                    const Vector v200 = (v197 + v199);
                    Vector v201{};
                    for (std::size_t v202 = 0; v202 < Size; ++v202)
                    {
                        const bool v203 = (v202 < 4);
                        float v205;
                        if (v203)
                        {
                            const float v204 = state.m_round.m_source[v202];
                            v205 = v204;
                        }
                        else
                        {
                            v205 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v201[v202] = v205;
                    }

                    Vector v206{};
                    for (std::size_t v207 = 0; v207 < Size; ++v207)
                    {
                        const bool v208 = (v207 < 4);
                        float v210;
                        if (v208)
                        {
                            const float v209 = state.m_round.m_target[v207];
                            v210 = v209;
                        }
                        else
                        {
                            v210 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v206[v207] = v210;
                    }

                    Vector v211{};
                    for (std::size_t v212 = 0; v212 < Size; ++v212)
                    {
                        const bool v213 = (v212 < 4);
                        float v215;
                        if (v213)
                        {
                            const float v214 = state.m_round.m_shape[v212];
                            v215 = v214;
                        }
                        else
                        {
                            v215 = 0.0f;
                        }

                        static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
                        v211[v212] = v215;
                    }

                    WideVector v216{};
                    for (std::size_t v217 = 0; v217 < Size; ++v217)
                    {
                        const bool v218 = (v217 < 4);
                        double v220;
                        if (v218)
                        {
                            const double v219 = state.m_round.m_waitingSamples[v217];
                            v220 = v219;
                        }
                        else
                        {
                            v220 = 0.0;
                        }

                        v216[v217] = v220;
                    }

                    WideVector v221{};
                    for (std::size_t v222 = 0; v222 < Size; ++v222)
                    {
                        const bool v223 = (v222 < 4);
                        double v225;
                        if (v223)
                        {
                            const double v224 = state.m_round.m_movingIncrement[v222];
                            v225 = v224;
                        }
                        else
                        {
                            v225 = 0.0;
                        }

                        v221[v222] = v225;
                    }

                    const Vector v226 = (v200 - v181);
                    const bool v227 = true;
                    state.m_playback.m_source = v201;
                    state.m_playback.m_target = v206;
                    state.m_playback.m_shape = v211;
                    state.m_playback.m_waitingSamples = v216;
                    state.m_playback.m_movingIncrement = v221;
                    state.m_playback.m_frameStart = v181;
                    state.m_playback.m_frameEnd = v200;
                    state.m_playback.m_frameDelta = v226;
                    state.m_playback.m_output = v181;
                    state.m_playback.m_framePosition = v124;
                    state.m_playback.m_frameStartSamples = v123;
                    state.m_playback.m_roundSamples = v122;
                    state.m_playback.m_hasRound = v227;
                    const size_t v237 = state.m_playback.m_framePosition;
                    const bool v242 = (v237 < 32);
                    if (v242)
                    {
                        const Vector v243 = Vector::Splat(static_cast<Number>(v237));
                        const Vector v244 = (v243 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v245 = (static_cast<size_t>(v237) + static_cast<size_t>(1));
                        const Vector v246 = (state.m_playback.m_frameDelta * v244);
                        const Vector v247 = (state.m_playback.m_frameStart + v246);
                        state.m_playback.m_output = v247;
                        state.m_playback.m_framePosition = v245;
                    }
                    else
                    {
                    }

                }
                else
                {
                    const size_t v257 = state.m_playback.m_framePosition;
                    const bool v262 = (v257 < 32);
                    if (v262)
                    {
                        const Vector v263 = Vector::Splat(static_cast<Number>(v257));
                        const Vector v264 = (v263 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57)));
                        const size_t v265 = (static_cast<size_t>(v257) + static_cast<size_t>(1));
                        const Vector v266 = (state.m_playback.m_frameDelta * v264);
                        const Vector v267 = (state.m_playback.m_frameStart + v266);
                        state.m_playback.m_output = v267;
                        state.m_playback.m_framePosition = v265;
                    }
                    else
                    {
                    }

                }

                v268 = v71;
            }

            v269 = v268;
        }

        return v269;
    }

};
