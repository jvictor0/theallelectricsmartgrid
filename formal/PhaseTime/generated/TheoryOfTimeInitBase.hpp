#pragma once

// Generated from PhaseTime.TheoryOfTimeRuntime.initBase. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
struct TheoryOfTimeInitBase
{
    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        double m_period;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        std::array<std::tuple<size_t, size_t>, 5> v0;
        for (std::size_t v1 = 0; v1 < 5; ++v1)
        {
            const bool v2 = (v1 < 5);
            size_t v4;
            if (v2)
            {
                const size_t v3 = (static_cast<size_t>(v1) + static_cast<size_t>(1));
                v4 = v3;
            }
            else
            {
                v4 = 0;
            }

            std::get<0>(v0[v1]) = v4;
            std::get<1>(v0[v1]) = 2;
        }

        std::array<std::tuple<std::int64_t, std::int64_t, std::array<bool, 16>>, 6> v5;
        for (std::size_t v6 = 0; v6 < 6; ++v6)
        {
            std::array<bool, 16> v7;
            for (std::size_t v8 = 0; v8 < 16; ++v8)
            {
                const bool v9 = (v8 == 0);
                v7[v8] = v9;
            }

            std::get<0>(v5[v6]) = static_cast<std::int64_t>(-1LL);
            std::get<1>(v5[v6]) = static_cast<std::int64_t>(2LL);
            std::get<2>(v5[v6]) = v7;
        }

        const double v10 = 0.0;
        const double v11 = 0.0;
        const double v12 = 0.0;
        const double v13 = 0.0;
        const double v14 = 0.0;
        const bool v15 = false;
        const double v16 = 0.0;
        const double v17 = 0.0;
        const double v18 = 0.0;
        const double v19 = 0.0;
        const double v20 = 0.0;
        const bool v21 = false;
        const double v22 = input.m_period;
        const double v23 = 0.0;
        const double v24 = 0.0;
        const double v25 = 0.0;
        const bool v26 = false;
        const double v27 = double{};
        const std::int64_t v28 = static_cast<std::int64_t>(0LL);
        const std::int64_t v29 = static_cast<std::int64_t>(0LL);
        const std::int64_t v30 = static_cast<std::int64_t>(0LL);
        const bool v31 = false;
        const bool v32 = false;
        const bool v33 = false;
        const bool v34 = false;
        for (std::size_t v35 = 0; v35 < 6; ++v35)
        {
            const bool v36 = (v35 < 5);
            size_t v38;
            if (v36)
            {
                const size_t v37 = (static_cast<size_t>(v35) + static_cast<size_t>(1));
                v38 = v37;
            }
            else
            {
                v38 = 0;
            }

            std::array<bool, 16> v39;
            for (std::size_t v40 = 0; v40 < 16; ++v40)
            {
                const bool v41 = (v40 == 0);
                v39[v40] = v41;
            }

            std::get<0>(std::get<0>(state.m_sample.m_loops[v35])) = v38;
            std::get<1>(std::get<0>(state.m_sample.m_loops[v35])) = 1;
            std::get<0>(std::get<1>(state.m_sample.m_loops[v35])) = static_cast<std::int64_t>(-1LL);
            std::get<1>(std::get<1>(state.m_sample.m_loops[v35])) = static_cast<std::int64_t>(2LL);
            std::get<2>(std::get<1>(state.m_sample.m_loops[v35])) = v39;
            std::get<2>(state.m_sample.m_loops[v35]) = 1;
            std::get<3>(state.m_sample.m_loops[v35]) = 1;
            std::get<4>(state.m_sample.m_loops[v35]) = false;
            std::get<5>(state.m_sample.m_loops[v35]) = false;
            std::get<6>(state.m_sample.m_loops[v35]) = false;
        }

        state.m_sample.m_unmodulatedPhase = v23;
        state.m_sample.m_modulatedPhase = v24;
        state.m_sample.m_modulatedPhaseIncrement = v25;
        state.m_sample.m_turnaroundPhase.m_present = v26;
        state.m_sample.m_turnaroundPhase.m_value = v27;
        state.m_sample.m_unmodulatedGlobalTickPosition = v28;
        state.m_sample.m_modulatedGlobalTickPosition = v29;
        state.m_sample.m_previousModulatedGlobalTickPosition = v30;
        state.m_sample.m_running = v31;
        state.m_sample.m_anyChange = v32;
        state.m_sample.m_started = v33;
        state.m_sample.m_rebased = v34;
        state.m_phaseClock.m_phase = v10;
        state.m_phaseClock.m_musicalPhase = v11;
        state.m_phaseClock.m_offset = v12;
        state.m_phaseClock.m_transportOrigin = v13;
        state.m_phaseClock.m_increment = v14;
        state.m_phaseClock.m_running = v15;
        state.m_unmodulatedPhaseClock.m_phase = v16;
        state.m_unmodulatedPhaseClock.m_musicalPhase = v17;
        state.m_unmodulatedPhaseClock.m_offset = v18;
        state.m_unmodulatedPhaseClock.m_transportOrigin = v19;
        state.m_unmodulatedPhaseClock.m_increment = v20;
        state.m_unmodulatedPhaseClock.m_running = v21;
        state.m_globalPeriodSamples = v22;
        state.m_requested.m_edges = v0;
        state.m_requested.m_rhythms = v5;
    }

};
