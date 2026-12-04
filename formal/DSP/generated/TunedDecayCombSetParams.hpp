#pragma once

// Generated from DSP.TunedDecayComb.Runtime.setParamsCertified. Do not edit.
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
#include "TunedDecayCombAcceptFirst.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct TunedDecayCombSetParams
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    template<typename State>
    static void Process(State& state, WideVector input_m_frequency, WideVector input_m_decay, WideVector input_m_damp, double input_m_sampleRate)
    {
        const WideVector v0 = WideVector::IfLess(input_m_decay, WideVector::Splat(0.0), WideVector::Splat(0.0), input_m_decay);
        const WideVector v1 = WideVector::IfLess(input_m_decay, WideVector::Splat(0.0), WideVector::Splat(0.0), input_m_decay);
        const WideVector v2 = WideVector::IfLess(WideVector::Splat(1.0), v0, WideVector::Splat(1.0), v1);
        const WideVector v3 = (-WideVector::Splat(1.0));
        const WideVector v4 = WideVector::IfLess(WideVector::Splat(0x10000000000000p-53), v2, WideVector::Splat(1.0), WideVector::Splat(0.0));
        const WideVector v5 = WideVector::IfLess(v2, WideVector::Splat(0x10000000000000p-53), v3, v4);
        const WideVector v6 = WideVector::Splat(static_cast<double>(16383));
        const WideVector v7 = (WideVector::Splat(0x10000000000000p-53) / v6);
        const WideVector v8 = (WideVector::Splat(1.0) / v6);
        const WideVector v9 = WideVector::IfLess(v5, WideVector::Splat(0.0), v7, v8);
        const WideVector v10 = WideVector::IfLess(input_m_damp, WideVector::Splat(0.0), WideVector::Splat(0.0), input_m_damp);
        const WideVector v11 = WideVector::IfLess(input_m_damp, WideVector::Splat(0.0), WideVector::Splat(0.0), input_m_damp);
        const WideVector v12 = WideVector::IfLess(WideVector::Splat(1.0), v10, WideVector::Splat(1.0), v11);
        const WideVector v13 = WideVector::IfLess(input_m_frequency, v9, v9, input_m_frequency);
        const WideVector v14 = WideVector::IfLess(input_m_frequency, v9, v9, input_m_frequency);
        const WideVector v15 = WideVector::IfLess(WideVector::Splat(0x10000000000000p-54), v13, WideVector::Splat(0x10000000000000p-54), v14);
        const WideVector v16 = (v2 * WideVector::Splat(0x10000000000000p-51));
        const WideVector v17 = (v16 - WideVector::Splat(1.0));
        const WideVector v18 = v17.Abs();
        const WideVector v19 = (v18 * WideVector::Splat(0x18934f0979a371p-49));
        const WideVector v20 = (v19 - WideVector::Splat(0x13ee7b471b3a95p-49));
        const WideVector v21 = (v12 * WideVector::Splat(0x18000000000000p-50));
        const WideVector v22 = (v21 + WideVector::Splat(1.0));
        const WideVector v23 = WideVector::Splat(1.0);
        const WideVector v24 = WideVector::Splat(input_m_sampleRate);
        const WideVector v25 = WideVector::IfLess(v23, v24, WideVector::Splat(1.0), WideVector::Splat(0.0));
        const bool v26 = (v25 != WideVector::Splat(0.0));
        const bool v27 = (v26 == true);
        double v28;
        if (v27)
        {
            v28 = input_m_sampleRate;
        }
        else
        {
            v28 = 1.0;
        }

        const bool v29 = !state.m_controller.m_initialized;
        bool v41;
        if (state.m_controller.m_initialized)
        {
            const WideVector v30 = WideVector::Splat(v28);
            const WideVector v31 = WideVector::Splat(state.m_controller.m_accepted.m_sampleRate);
            const bool v32 = (v30 != v31);
            bool v34;
            if (v32)
            {
                v34 = true;
            }
            else
            {
                const bool v33 = (v15 != state.m_controller.m_accepted.m_frequency);
                v34 = v33;
            }

            bool v36;
            if (v34)
            {
                v36 = true;
            }
            else
            {
                const bool v35 = (v5 != state.m_controller.m_accepted.m_feedbackSign);
                v36 = v35;
            }

            bool v38;
            if (v36)
            {
                v38 = true;
            }
            else
            {
                const bool v37 = (v20 != state.m_controller.m_accepted.m_log2DecaySeconds);
                v38 = v37;
            }

            bool v40;
            if (v38)
            {
                v40 = true;
            }
            else
            {
                const bool v39 = (v22 != state.m_controller.m_accepted.m_dampOctaves);
                v40 = v39;
            }

            v41 = v40;
        }
        else
        {
            v41 = false;
        }

        state.m_controller.m_requested.m_frequency = v15;
        state.m_controller.m_requested.m_feedbackSign = v5;
        state.m_controller.m_requested.m_log2DecaySeconds = v20;
        state.m_controller.m_requested.m_dampOctaves = v22;
        state.m_controller.m_requested.m_sampleRate = v28;
        state.m_controller.m_pending = v41;
        const bool v42 = (v29 == true);
        if (v42)
        {
            TunedDecayCombAcceptFirst<Number, Size>::Process(state);
        }
        else
        {
        }

    }

};
