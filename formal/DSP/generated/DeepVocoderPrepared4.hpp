#pragma once

// Generated from SmartGridOne.DeepVocoder.prepared4. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "FourierStorage.hpp"
#include "DeepVocoderPreparedHop4.hpp"
struct DeepVocoderPrepared4
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    template<typename Borrowed0, typename Borrowed1, typename Borrowed2>
    struct Input
    {
        struct
        {
            float m_sample;
            bool m_enabled;
            struct
            {
                const Borrowed0& m_value;
            } m_window;

            struct
            {
                const Borrowed1& m_value;
            } m_kernel;

        } m_signal;

        struct
        {
            const Borrowed2& m_value;
        } m_controls;

        struct
        {
            size_t m_budget;
            float m_attackHops;
            float m_decayHops;
        } m_tracking;

    };

    template<typename State, typename Borrowed0, typename Borrowed1, typename Borrowed2>
    static void Process(State& state, [[maybe_unused]] const Input<Borrowed0, Borrowed1, Borrowed2>& input)
    {
        const bool v0 = input.m_signal.m_enabled;
        state.m_processor.m_enabled = v0;
        const float v1 = (state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_gain * input.m_signal.m_sample);
        const float v2 = (v1 + state.m_processor.m_decimator.m_first.m_first.m_delay1);
        const float v3 = (v1 + v1);
        const float v4 = (v3 + state.m_processor.m_decimator.m_first.m_first.m_delay2);
        const float v5 = std::fma(state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_feedback1, v2, v4);
        const float v6 = std::fma(state.m_processor.m_decimator.m_first.m_first.m_coefficients.m_feedback2, v2, v1);
        const float v7 = (state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_gain * v2);
        const float v8 = (v7 + state.m_processor.m_decimator.m_first.m_second.m_delay1);
        const float v9 = (v7 + v7);
        const float v10 = (v9 + state.m_processor.m_decimator.m_first.m_second.m_delay2);
        const float v11 = std::fma(state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_feedback1, v8, v10);
        const float v12 = std::fma(state.m_processor.m_decimator.m_first.m_second.m_coefficients.m_feedback2, v8, v7);
        const float v13 = (state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_gain * v8);
        const float v14 = (v13 + state.m_processor.m_decimator.m_second.m_first.m_delay1);
        const float v15 = (v13 + v13);
        const float v16 = (v15 + state.m_processor.m_decimator.m_second.m_first.m_delay2);
        const float v17 = std::fma(state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_feedback1, v14, v16);
        const float v18 = std::fma(state.m_processor.m_decimator.m_second.m_first.m_coefficients.m_feedback2, v14, v13);
        const float v19 = (state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_gain * v14);
        const float v20 = (v19 + state.m_processor.m_decimator.m_second.m_second.m_delay1);
        const float v21 = (v19 + v19);
        const float v22 = (v21 + state.m_processor.m_decimator.m_second.m_second.m_delay2);
        const float v23 = std::fma(state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_feedback1, v20, v22);
        const float v24 = std::fma(state.m_processor.m_decimator.m_second.m_second.m_coefficients.m_feedback2, v20, v19);
        state.m_processor.m_decimator.m_first.m_first.m_delay1 = v5;
        state.m_processor.m_decimator.m_first.m_first.m_delay2 = v6;
        state.m_processor.m_decimator.m_first.m_second.m_delay1 = v11;
        state.m_processor.m_decimator.m_first.m_second.m_delay2 = v12;
        state.m_processor.m_decimator.m_second.m_first.m_delay1 = v17;
        state.m_processor.m_decimator.m_second.m_first.m_delay2 = v18;
        state.m_processor.m_decimator.m_second.m_second.m_delay1 = v23;
        state.m_processor.m_decimator.m_second.m_second.m_delay2 = v24;
        const size_t v25 = state.m_processor.m_stream.m_capture.m_clock.m_hostIndex;
        const size_t v26 = state.m_processor.m_stream.m_capture.m_clock.m_subSample;
        const bool v28 = (v26 < 3);
        bool v37;
        if (v28)
        {
            const size_t v29 = (static_cast<size_t>(v26) + static_cast<size_t>(1));
            state.m_processor.m_stream.m_capture.m_clock.m_subSample = v29;
            v37 = false;
        }
        else
        {
            const bool v30 = (v25 < 4095);
            size_t v32;
            if (v30)
            {
                const size_t v31 = (static_cast<size_t>(v25) + static_cast<size_t>(1));
                v32 = v31;
            }
            else
            {
                v32 = 0;
            }

            const size_t v33 = 0;
            state.m_processor.m_stream.m_capture.m_history[v25] = v20;
            state.m_processor.m_stream.m_capture.m_clock.m_hostIndex = v32;
            state.m_processor.m_stream.m_capture.m_clock.m_subSample = v33;
            const size_t v34 = (static_cast<size_t>(v32) % static_cast<size_t>(1024));
            const bool v35 = (v34 == 0);
            bool v36;
            if (v35)
            {
                v36 = true;
            }
            else
            {
                v36 = false;
            }

            v37 = v36;
        }

        const bool v38 = (v37 == true);
        if (v38)
        {
            DeepVocoderPreparedHop4::Process(state.m_processor, input);
        }
        else
        {
        }

    }

};
