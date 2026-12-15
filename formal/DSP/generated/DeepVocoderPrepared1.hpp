#pragma once

// Generated from SmartGridOne.DeepVocoder.prepared1. Do not edit.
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
#include "DeepVocoderPreparedHop1.hpp"
struct DeepVocoderPrepared1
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
        const size_t v1 = state.m_processor.m_stream.m_capture.m_clock.m_hostIndex;
        const size_t v2 = state.m_processor.m_stream.m_capture.m_clock.m_subSample;
        const bool v4 = (v2 < 0);
        bool v14;
        if (v4)
        {
            const size_t v5 = (static_cast<size_t>(v2) + static_cast<size_t>(1));
            state.m_processor.m_stream.m_capture.m_clock.m_subSample = v5;
            v14 = false;
        }
        else
        {
            const bool v6 = (v1 < 4095);
            size_t v8;
            if (v6)
            {
                const size_t v7 = (static_cast<size_t>(v1) + static_cast<size_t>(1));
                v8 = v7;
            }
            else
            {
                v8 = 0;
            }

            const size_t v9 = 0;
            const float v10 = input.m_signal.m_sample;
            state.m_processor.m_stream.m_capture.m_history[v1] = v10;
            state.m_processor.m_stream.m_capture.m_clock.m_hostIndex = v8;
            state.m_processor.m_stream.m_capture.m_clock.m_subSample = v9;
            const size_t v11 = (static_cast<size_t>(v8) % static_cast<size_t>(1024));
            const bool v12 = (v11 == 0);
            bool v13;
            if (v12)
            {
                v13 = true;
            }
            else
            {
                v13 = false;
            }

            v14 = v13;
        }

        const bool v15 = (v14 == true);
        if (v15)
        {
            DeepVocoderPreparedHop1::Process(state.m_processor, input);
        }
        else
        {
        }

    }

};
