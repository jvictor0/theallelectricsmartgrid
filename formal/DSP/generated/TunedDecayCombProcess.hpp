#pragma once

// Generated from DSP.TunedDecayComb.Runtime.process. Do not edit.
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
#include "TunedDecayCombStartRetune.hpp"
#include "TunedDecayCombFrame.hpp"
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
        const bool v43 = state.m_controller.m_pending;
        const bool v44 = state.m_controller.m_active;
        const bool v45 = (v44 == true);
        bool v48;
        if (v45)
        {
            v48 = true;
        }
        else
        {
            const bool v46 = (v43 == true);
            bool v47;
            if (v46)
            {
                TunedDecayCombStartRetune<Number, Size>::Process(state);
                v47 = true;
            }
            else
            {
                v47 = false;
            }

            v48 = v47;
        }

        [[maybe_unused]] const auto v49 = TunedDecayCombFrame<Number, Size>::Process(state, input, v48);
        return v49;
    }

};
