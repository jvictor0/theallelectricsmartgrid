#pragma once

// Generated from DSP.TunedDecayComb.Runtime.processFrame. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "CircularBuffer.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct TunedDecayCombProcess
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        CircularBufferGeneric<Number, Size, 16384> m_ring;
        struct
        {
            struct
            {
                WideVector m_frequency;
                WideVector m_feedbackSign;
                WideVector m_log2DecaySeconds;
                WideVector m_dampOctaves;
                double m_sampleRate;
            } m_requested;

            struct
            {
                WideVector m_frequency;
                WideVector m_feedbackSign;
                WideVector m_log2DecaySeconds;
                WideVector m_dampOctaves;
                double m_sampleRate;
            } m_accepted;

            struct
            {
                struct
                {
                    struct
                    {
                        WideVector m_delay;
                        WideVector m_a;
                        WideVector m_b;
                        WideVector m_r;
                        WideVector m_delayGain;
                        WideVector m_g;
                        WideVector m_k;
                        WideVector m_h;
                        WideVector m_gain;
                        WideVector m_sign;
                        WideVector m_bypass;
                    } m_coefficients;

                    struct
                    {
                        WideVector m_allpass;
                        WideVector m_ic1;
                        WideVector m_ic2;
                    } m_memory;

                } m_core;

                MultiChannelNumber<std::uint32_t, Size> m_ages;
            } m_first;

            struct
            {
                struct
                {
                    struct
                    {
                        WideVector m_delay;
                        WideVector m_a;
                        WideVector m_b;
                        WideVector m_r;
                        WideVector m_delayGain;
                        WideVector m_g;
                        WideVector m_k;
                        WideVector m_h;
                        WideVector m_gain;
                        WideVector m_sign;
                        WideVector m_bypass;
                    } m_coefficients;

                    struct
                    {
                        WideVector m_allpass;
                        WideVector m_ic1;
                        WideVector m_ic2;
                    } m_memory;

                } m_core;

                MultiChannelNumber<std::uint32_t, Size> m_ages;
            } m_second;

            double m_mix;
            double m_increment;
            bool m_initialized;
            bool m_pending;
            bool m_active;
        } m_controller;

    };

    using Input = Vector;

    template<typename State, typename InputView>
    static Vector Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const MultiChannelNumber<std::uint32_t, Size> v24 = state.m_controller.m_first.m_ages;
        const bool v44 = state.m_controller.m_active;
        [[maybe_unused]] const auto v45 = state.m_ring.ReadAgeOffsets(v24, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
        const WideVector v46 = (state.m_controller.m_first.m_core.m_coefficients.m_r * state.m_controller.m_first.m_core.m_memory.m_allpass);
        const WideVector v47 = v45[0].template Convert<double>();
        const WideVector v48 = (v47 * state.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v49 = (state.m_controller.m_first.m_core.m_coefficients.m_a * v48);
        const WideVector v50 = (state.m_controller.m_first.m_core.m_coefficients.m_b * v46);
        const WideVector v51 = (v49 + v50);
        const WideVector v52 = v45[0].template Convert<double>();
        const WideVector v53 = (v52 * state.m_controller.m_first.m_core.m_coefficients.m_delayGain);
        const WideVector v54 = (state.m_controller.m_first.m_core.m_coefficients.m_b * v53);
        const WideVector v55 = (state.m_controller.m_first.m_core.m_coefficients.m_a * v46);
        const WideVector v56 = (v54 - v55);
        const WideVector v57 = input.template Convert<double>();
        const WideVector v58 = (state.m_controller.m_first.m_core.m_coefficients.m_sign * v51);
        const WideVector v59 = (v57 + v58);
        const WideVector v60 = (state.m_controller.m_first.m_core.m_coefficients.m_r * state.m_controller.m_first.m_core.m_memory.m_ic1);
        const WideVector v61 = (state.m_controller.m_first.m_core.m_coefficients.m_r * state.m_controller.m_first.m_core.m_memory.m_ic2);
        const WideVector v62 = (v59 - v61);
        const WideVector v63 = (state.m_controller.m_first.m_core.m_coefficients.m_g * v62);
        const WideVector v64 = (v60 + v63);
        const WideVector v65 = (state.m_controller.m_first.m_core.m_coefficients.m_h * v64);
        const WideVector v66 = (state.m_controller.m_first.m_core.m_coefficients.m_g * v65);
        const WideVector v67 = (v61 + v66);
        const WideVector v68 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v69 = (v65 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v70 = (v69 - v60);
        const WideVector v71 = WideVector::IfLess(state.m_controller.m_first.m_core.m_coefficients.m_bypass, v68, v70, WideVector::Splat(0.0));
        const WideVector v72 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v73 = (v67 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v74 = (v73 - v61);
        const WideVector v75 = WideVector::IfLess(state.m_controller.m_first.m_core.m_coefficients.m_bypass, v72, v74, WideVector::Splat(0.0));
        const WideVector v76 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
        const WideVector v77 = (state.m_controller.m_first.m_core.m_coefficients.m_gain * v67);
        const WideVector v78 = WideVector::IfLess(state.m_controller.m_first.m_core.m_coefficients.m_bypass, v76, v77, v59);
        state.m_controller.m_first.m_core.m_memory.m_allpass = v56;
        state.m_controller.m_first.m_core.m_memory.m_ic1 = v71;
        state.m_controller.m_first.m_core.m_memory.m_ic2 = v75;
        const bool v79 = (v44 == true);
        Vector v234;
        if (v79)
        {
            const MultiChannelNumber<std::uint32_t, Size> v119 = state.m_controller.m_second.m_ages;
            [[maybe_unused]] const auto v125 = state.m_ring.ReadAgeOffsets(v119, std::array<std::uint64_t, 1>{{static_cast<std::uint64_t>(0ULL)}});
            const WideVector v126 = (state.m_controller.m_second.m_core.m_coefficients.m_r * state.m_controller.m_second.m_core.m_memory.m_allpass);
            const WideVector v127 = v125[0].template Convert<double>();
            const WideVector v128 = (v127 * state.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v129 = (state.m_controller.m_second.m_core.m_coefficients.m_a * v128);
            const WideVector v130 = (state.m_controller.m_second.m_core.m_coefficients.m_b * v126);
            const WideVector v131 = (v129 + v130);
            const WideVector v132 = v125[0].template Convert<double>();
            const WideVector v133 = (v132 * state.m_controller.m_second.m_core.m_coefficients.m_delayGain);
            const WideVector v134 = (state.m_controller.m_second.m_core.m_coefficients.m_b * v133);
            const WideVector v135 = (state.m_controller.m_second.m_core.m_coefficients.m_a * v126);
            const WideVector v136 = (v134 - v135);
            const WideVector v137 = input.template Convert<double>();
            const WideVector v138 = (state.m_controller.m_second.m_core.m_coefficients.m_sign * v131);
            const WideVector v139 = (v137 + v138);
            const WideVector v140 = (state.m_controller.m_second.m_core.m_coefficients.m_r * state.m_controller.m_second.m_core.m_memory.m_ic1);
            const WideVector v141 = (state.m_controller.m_second.m_core.m_coefficients.m_r * state.m_controller.m_second.m_core.m_memory.m_ic2);
            const WideVector v142 = (v139 - v141);
            const WideVector v143 = (state.m_controller.m_second.m_core.m_coefficients.m_g * v142);
            const WideVector v144 = (v140 + v143);
            const WideVector v145 = (state.m_controller.m_second.m_core.m_coefficients.m_h * v144);
            const WideVector v146 = (state.m_controller.m_second.m_core.m_coefficients.m_g * v145);
            const WideVector v147 = (v141 + v146);
            const WideVector v148 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v149 = (v145 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v150 = (v149 - v140);
            const WideVector v151 = WideVector::IfLess(state.m_controller.m_second.m_core.m_coefficients.m_bypass, v148, v150, WideVector::Splat(0.0));
            const WideVector v152 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v153 = (v147 * WideVector::Splat(0x10000000000000p-51));
            const WideVector v154 = (v153 - v141);
            const WideVector v155 = WideVector::IfLess(state.m_controller.m_second.m_core.m_coefficients.m_bypass, v152, v154, WideVector::Splat(0.0));
            const WideVector v156 = (WideVector::Splat(1.0) / WideVector::Splat(0x10000000000000p-51));
            const WideVector v157 = (state.m_controller.m_second.m_core.m_coefficients.m_gain * v147);
            const WideVector v158 = WideVector::IfLess(state.m_controller.m_second.m_core.m_coefficients.m_bypass, v156, v157, v139);
            state.m_controller.m_second.m_core.m_memory.m_allpass = v136;
            state.m_controller.m_second.m_core.m_memory.m_ic1 = v151;
            state.m_controller.m_second.m_core.m_memory.m_ic2 = v155;
            const double v199 = state.m_controller.m_mix;
            const double v200 = state.m_controller.m_increment;
            const WideVector v204 = (v158 - v78);
            const WideVector v205 = WideVector::Splat(v199);
            const WideVector v206 = (v204 * v205);
            const WideVector v207 = (v78 + v206);
            const double v208 = (v199 + v200);
            const WideVector v209 = WideVector::Splat(v208);
            const WideVector v210 = WideVector::Splat(1.0);
            const WideVector v211 = WideVector::IfLess(v209, v210, WideVector::Splat(1.0), WideVector::Splat(0.0));
            const bool v212 = (v211 != WideVector::Splat(0.0));
            const bool v213 = !v212;
            const bool v214 = (v213 == true);
            if (v214)
            {
                const WideVector v215 = state.m_controller.m_second.m_core.m_coefficients.m_delay;
                const WideVector v216 = state.m_controller.m_second.m_core.m_coefficients.m_a;
                const WideVector v217 = state.m_controller.m_second.m_core.m_coefficients.m_b;
                const WideVector v218 = state.m_controller.m_second.m_core.m_coefficients.m_r;
                const WideVector v219 = state.m_controller.m_second.m_core.m_coefficients.m_delayGain;
                const WideVector v220 = state.m_controller.m_second.m_core.m_coefficients.m_g;
                const WideVector v221 = state.m_controller.m_second.m_core.m_coefficients.m_k;
                const WideVector v222 = state.m_controller.m_second.m_core.m_coefficients.m_h;
                const WideVector v223 = state.m_controller.m_second.m_core.m_coefficients.m_gain;
                const WideVector v224 = state.m_controller.m_second.m_core.m_coefficients.m_sign;
                const WideVector v225 = state.m_controller.m_second.m_core.m_coefficients.m_bypass;
                const WideVector v226 = state.m_controller.m_second.m_core.m_memory.m_allpass;
                const WideVector v227 = state.m_controller.m_second.m_core.m_memory.m_ic1;
                const WideVector v228 = state.m_controller.m_second.m_core.m_memory.m_ic2;
                const MultiChannelNumber<std::uint32_t, Size> v229 = state.m_controller.m_second.m_ages;
                const double v230 = 0.0;
                const bool v231 = false;
                state.m_controller.m_first.m_core.m_coefficients.m_delay = v215;
                state.m_controller.m_first.m_core.m_coefficients.m_a = v216;
                state.m_controller.m_first.m_core.m_coefficients.m_b = v217;
                state.m_controller.m_first.m_core.m_coefficients.m_r = v218;
                state.m_controller.m_first.m_core.m_coefficients.m_delayGain = v219;
                state.m_controller.m_first.m_core.m_coefficients.m_g = v220;
                state.m_controller.m_first.m_core.m_coefficients.m_k = v221;
                state.m_controller.m_first.m_core.m_coefficients.m_h = v222;
                state.m_controller.m_first.m_core.m_coefficients.m_gain = v223;
                state.m_controller.m_first.m_core.m_coefficients.m_sign = v224;
                state.m_controller.m_first.m_core.m_coefficients.m_bypass = v225;
                state.m_controller.m_first.m_core.m_memory.m_allpass = v226;
                state.m_controller.m_first.m_core.m_memory.m_ic1 = v227;
                state.m_controller.m_first.m_core.m_memory.m_ic2 = v228;
                state.m_controller.m_first.m_ages = v229;
                state.m_controller.m_mix = v230;
                state.m_controller.m_active = v231;
            }
            else
            {
                state.m_controller.m_mix = v208;
            }

            const Vector v232 = v207.template Convert<Number>();
            state.m_ring.Push(v232);
            v234 = v232;
        }
        else
        {
            const Vector v233 = v78.template Convert<Number>();
            state.m_ring.Push(v233);
            v234 = v233;
        }

        return v234;
    }

};
