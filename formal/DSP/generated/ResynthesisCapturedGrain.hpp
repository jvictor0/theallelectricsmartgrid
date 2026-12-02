#pragma once

// Generated from DSP.Resynthesis.FrameStorage.renderCaptured. Do not edit.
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

    template<typename State, typename Input>
    static bool Process(State& state, [[maybe_unused]] const Input& input)
    {
        const size_t v0 = input.m_runtime.m_frame.m_count;
        [[maybe_unused]] bool loop_v1;
        loop_v1 = false;
        for (std::size_t v2 = 0; v2 < v0; ++v2)
        {
            const bool v3 = (input.m_present[v2] == true);
            bool v6;
            if (v3)
            {
                v6 = true;
            }
            else
            {
                state.ClearAnalysisMagnitude(v2);
                state.ClearPreviousMagnitude(v2);
                state.ClearAnalysisPhase(v2);
                state.ClearPreviousPhase(v2);
                state.ClearOmega(v2);
                struct loop_v4_Type
                {
                };

                [[maybe_unused]] loop_v4_Type loop_v4;
                for (std::size_t v5 = 0; v5 < 3; ++v5)
                {
                    state.ClearOscillatorPhase(v2, v5);
                }

                state.ClearGates(v2);
                state.ClearOrder(v2);
                state.ClearMagnitude(v2);
                state.SetSlewCutoff(v2, 0.0f);
                v6 = loop_v1;
            }

            loop_v1 = v6;
        }

        const bool v7 = (loop_v1 == true);
        bool v9;
        if (v7)
        {
            ResynthesisFrame32::Input v8;
            v8.m_frame.m_stage = input.m_runtime.m_frame.m_stage;
            v8.m_frame.m_count = input.m_runtime.m_frame.m_count;
            v8.m_frame.m_frameSize = input.m_runtime.m_frame.m_frameSize;
            v8.m_frame.m_lane = input.m_runtime.m_frame.m_lane;
            v8.m_frame.m_bin = input.m_runtime.m_frame.m_bin;
            v8.m_slewUp = input.m_runtime.m_slewUp;
            v8.m_oscillator = input.m_runtime.m_oscillator;
            v8.m_schmitt = input.m_runtime.m_schmitt;
            v8.m_fixedFloor = input.m_runtime.m_fixedFloor;
            ResynthesisFrame32::Process(state, v8);
            v9 = loop_v1;
        }
        else
        {
            v9 = loop_v1;
        }

        return v9;
    }

};
