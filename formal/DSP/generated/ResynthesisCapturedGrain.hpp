#pragma once

// Generated from DSP.Resynthesis.FrameRuntime.renderCaptured. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "ResynthesisFrame32.hpp"
struct ResynthesisCapturedGrain
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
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
        } m_runtime;

        std::array<bool, 4> m_present;
    };

    template<typename State, typename InputView>
    static bool Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const size_t v0 = input.m_runtime.m_frame.m_count;
        [[maybe_unused]] bool loop_v1;
        loop_v1 = false;
        for (std::size_t v2 = 0; v2 < v0; ++v2)
        {
            const bool v3 = (input.m_present[v2] == true);
            bool v24;
            if (v3)
            {
                v24 = true;
            }
            else
            {
                struct loop_v4_Type
                {
                };

                [[maybe_unused]] loop_v4_Type loop_v4;
                for (std::size_t v5 = 0; v5 < 2048; ++v5)
                {
                    const float v6 = 0.0f;
                    const float v7 = 0.0f;
                    const float v8 = 0.0f;
                    const float v9 = 0.0f;
                    const double v10 = 0.0;
                    state.m_analysisMagnitude[v5][v2] = v6;
                    state.m_previousMagnitude[v5][v2] = v7;
                    state.m_analysisPhase[v5][v2] = v8;
                    state.m_previousPhase[v5][v2] = v9;
                    state.m_omega[v5][v2] = v10;
                }

                struct loop_v11_Type
                {
                };

                [[maybe_unused]] loop_v11_Type loop_v11;
                for (std::size_t v12 = 0; v12 < 3; ++v12)
                {
                    struct loop_v13_Type
                    {
                    };

                    [[maybe_unused]] loop_v13_Type loop_v13;
                    for (std::size_t v14 = 0; v14 < 2048; ++v14)
                    {
                        const double v15 = 0.0;
                        state.m_oscillatorPhase[v12][v14][v2] = v15;
                    }

                }

                struct loop_v16_Type
                {
                };

                [[maybe_unused]] loop_v16_Type loop_v16;
                for (std::size_t v17 = 0; v17 < 2048; ++v17)
                {
                    const unsigned v18 = 0u;
                    state.m_graph.m_gates[v2][v17] = v18;
                }

                const size_t v19 = 0;
                state.m_graph.m_size[v2] = v19;
                struct loop_v20_Type
                {
                };

                [[maybe_unused]] loop_v20_Type loop_v20;
                for (std::size_t v21 = 0; v21 < 2048; ++v21)
                {
                    const float v22 = 0.0f;
                    state.m_synthesisMagnitude[v21][v2] = v22;
                }

                const float v23 = 0.0f;
                state.m_slew[v2] = v23;
                v24 = loop_v1;
            }

            loop_v1 = v24;
        }

        const bool v25 = (loop_v1 == true);
        if (v25)
        {
            ResynthesisFrame32::Input v26;
            v26.m_frame.m_stage = input.m_runtime.m_frame.m_stage;
            v26.m_frame.m_count = input.m_runtime.m_frame.m_count;
            v26.m_frame.m_frameSize = input.m_runtime.m_frame.m_frameSize;
            v26.m_frame.m_lane = input.m_runtime.m_frame.m_lane;
            v26.m_frame.m_bin = input.m_runtime.m_frame.m_bin;
            v26.m_slewUp = input.m_runtime.m_slewUp;
            v26.m_oscillator = input.m_runtime.m_oscillator;
            v26.m_schmitt = input.m_runtime.m_schmitt;
            v26.m_fixedFloor = input.m_runtime.m_fixedFloor;
            ResynthesisFrame32::Process(state, v26);
        }
        else
        {
        }

        return loop_v1;
    }

};
