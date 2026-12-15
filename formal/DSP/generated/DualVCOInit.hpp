#pragma once

// Generated from SmartGridOne.DualVCO.init. Do not edit.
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

#include "AdaptiveWaveTableBank.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct DualVCOInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        std::uint64_t m_firstSeed;
        std::uint64_t m_secondSeed;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_mapping.m_offset.m_previous = v0;
        state.m_mapping.m_offset.m_mapped = v1;
        state.m_mapping.m_detune.m_previous = v2;
        state.m_mapping.m_detune.m_mapped = v3;
        state.m_mapping.m_crossModFirst.m_previous = v4;
        state.m_mapping.m_crossModFirst.m_mapped = v5;
        state.m_mapping.m_crossModSecond.m_previous = v6;
        state.m_mapping.m_crossModSecond.m_mapped = v7;
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_core.m_first.m_sample = v8;
        state.m_processor.m_core.m_core.m_first.m_frequency = v9;
        state.m_processor.m_core.m_core.m_first.m_phaseMod = v10;
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const WideVector v13 = WideVector::Splat(0.0);
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        state.m_processor.m_core.m_core.m_first.m_core.m_clock.m_phase = v11;
        state.m_processor.m_core.m_core.m_first.m_core.m_top.m_crossed = v12;
        state.m_processor.m_core.m_core.m_first.m_core.m_top.m_offset = v13;
        state.m_processor.m_core.m_core.m_first.m_core.m_dutyScale = v14;
        const Vector v15 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v16 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v17 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v18 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob = v15;
        state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d = v16;
        state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v17;
        state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v18;
        const Vector v19 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob;
        const Vector v21 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob;
        const bool v23 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) != v19);
        const bool v24 = (v23 == true);
        [[maybe_unused]] Vector v44;
        if (v24)
        {
            const Vector v26 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(2)));
            const Vector v27 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v26);
            const Vector v28 = (v27 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v29 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
            state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_dKnob = v29;
            state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d = v28;
            const bool v30 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) != v21);
            const bool v31 = (v30 == true);
            if (v31)
            {
                const Vector v33 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
                const Vector v34 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v33;
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v34;
            }
            else
            {
            }

            v44 = v28;
        }
        else
        {
            const Vector v36 = state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_d;
            const bool v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) != v21);
            const bool v40 = (v39 == true);
            if (v40)
            {
                const Vector v42 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
                const Vector v43 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_vKnob = v42;
                state.m_processor.m_core.m_core.m_first.m_core.m_controls.m_v = v43;
            }
            else
            {
            }

            v44 = v36;
        }

        const Vector v45 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v46 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v47 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_core.m_second.m_sample = v45;
        state.m_processor.m_core.m_core.m_second.m_frequency = v46;
        state.m_processor.m_core.m_core.m_second.m_phaseMod = v47;
        const Vector v48 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v49 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const WideVector v50 = WideVector::Splat(0.0);
        const Vector v51 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        state.m_processor.m_core.m_core.m_second.m_core.m_clock.m_phase = v48;
        state.m_processor.m_core.m_core.m_second.m_core.m_top.m_crossed = v49;
        state.m_processor.m_core.m_core.m_second.m_core.m_top.m_offset = v50;
        state.m_processor.m_core.m_core.m_second.m_core.m_dutyScale = v51;
        const Vector v52 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v53 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v54 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v55 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob = v52;
        state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d = v53;
        state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v54;
        state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v55;
        const Vector v56 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob;
        const Vector v58 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob;
        const bool v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) != v56);
        const bool v61 = (v60 == true);
        [[maybe_unused]] Vector v81;
        if (v61)
        {
            const Vector v63 = Vector::Splat(static_cast<Number>(Math4096::CosEighth(2)));
            const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v63);
            const Vector v65 = (v64 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v66 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
            state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_dKnob = v66;
            state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d = v65;
            const bool v67 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) != v58);
            const bool v68 = (v67 == true);
            if (v68)
            {
                const Vector v70 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
                const Vector v71 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v70;
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v71;
            }
            else
            {
            }

            v81 = v65;
        }
        else
        {
            const Vector v73 = state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_d;
            const bool v76 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) != v58);
            const bool v77 = (v76 == true);
            if (v77)
            {
                const Vector v79 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
                const Vector v80 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_vKnob = v79;
                state.m_processor.m_core.m_core.m_second.m_core.m_controls.m_v = v80;
            }
            else
            {
            }

            v81 = v73;
        }

        const Vector v82 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v83 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_core.m_reducer.m_amount = v82;
        state.m_processor.m_core.m_core.m_reducer.m_steps = v83;
        std::array<float, 4> v84;
        for (std::size_t v85 = 0; v85 < 4; ++v85)
        {
            v84[v85] = 0.0f;
        }

        std::array<double, 4> v86;
        for (std::size_t v87 = 0; v87 < 4; ++v87)
        {
            v86[v87] = 0.0;
        }

        const Vector v88 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v89 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v90 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const WideVector v91 = WideVector::Splat(0.0);
        const WideVector v92 = WideVector::Splat(0.0);
        const Vector v93 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v94 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v95 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v96 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const size_t v97 = 32;
        const size_t v98 = 0;
        const double v99 = 0.0;
        const double v100 = 0.0;
        const bool v101 = false;
        const std::uint64_t v102 = input.m_firstSeed;
        const double v103 = 0.0;
        const size_t v104 = 0;
        const size_t v105 = 0;
        state.m_processor.m_core.m_firstMorph.m_round.m_seed = v102;
        state.m_processor.m_core.m_firstMorph.m_round.m_source = v84;
        state.m_processor.m_core.m_firstMorph.m_round.m_target = v84;
        state.m_processor.m_core.m_firstMorph.m_round.m_shape = v84;
        state.m_processor.m_core.m_firstMorph.m_round.m_waitingIncrement = v86;
        state.m_processor.m_core.m_firstMorph.m_round.m_movingIncrement = v86;
        state.m_processor.m_core.m_firstMorph.m_round.m_waitingSamples = v86;
        state.m_processor.m_core.m_firstMorph.m_round.m_laneEndSamples = v86;
        state.m_processor.m_core.m_firstMorph.m_round.m_roundSamples = v103;
        state.m_processor.m_core.m_firstMorph.m_round.m_initialFrameStart = v104;
        state.m_processor.m_core.m_firstMorph.m_round.m_initialPosition = v105;
        state.m_processor.m_core.m_firstMorph.m_playback.m_source = v88;
        state.m_processor.m_core.m_firstMorph.m_playback.m_target = v89;
        state.m_processor.m_core.m_firstMorph.m_playback.m_shape = v90;
        state.m_processor.m_core.m_firstMorph.m_playback.m_waitingSamples = v91;
        state.m_processor.m_core.m_firstMorph.m_playback.m_movingIncrement = v92;
        state.m_processor.m_core.m_firstMorph.m_playback.m_frameStart = v93;
        state.m_processor.m_core.m_firstMorph.m_playback.m_frameEnd = v94;
        state.m_processor.m_core.m_firstMorph.m_playback.m_frameDelta = v95;
        state.m_processor.m_core.m_firstMorph.m_playback.m_output = v96;
        state.m_processor.m_core.m_firstMorph.m_playback.m_framePosition = v97;
        state.m_processor.m_core.m_firstMorph.m_playback.m_frameStartSamples = v98;
        state.m_processor.m_core.m_firstMorph.m_playback.m_roundSamples = v99;
        state.m_processor.m_core.m_firstMorph.m_playback.m_sampleRate = v100;
        state.m_processor.m_core.m_firstMorph.m_playback.m_hasRound = v101;
        std::array<float, 4> v106;
        for (std::size_t v107 = 0; v107 < 4; ++v107)
        {
            v106[v107] = 0.0f;
        }

        std::array<double, 4> v108;
        for (std::size_t v109 = 0; v109 < 4; ++v109)
        {
            v108[v109] = 0.0;
        }

        const Vector v110 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v111 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v112 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const WideVector v113 = WideVector::Splat(0.0);
        const WideVector v114 = WideVector::Splat(0.0);
        const Vector v115 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v116 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v117 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v118 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const size_t v119 = 32;
        const size_t v120 = 0;
        const double v121 = 0.0;
        const double v122 = 0.0;
        const bool v123 = false;
        const std::uint64_t v124 = input.m_secondSeed;
        const double v125 = 0.0;
        const size_t v126 = 0;
        const size_t v127 = 0;
        state.m_processor.m_core.m_secondMorph.m_round.m_seed = v124;
        state.m_processor.m_core.m_secondMorph.m_round.m_source = v106;
        state.m_processor.m_core.m_secondMorph.m_round.m_target = v106;
        state.m_processor.m_core.m_secondMorph.m_round.m_shape = v106;
        state.m_processor.m_core.m_secondMorph.m_round.m_waitingIncrement = v108;
        state.m_processor.m_core.m_secondMorph.m_round.m_movingIncrement = v108;
        state.m_processor.m_core.m_secondMorph.m_round.m_waitingSamples = v108;
        state.m_processor.m_core.m_secondMorph.m_round.m_laneEndSamples = v108;
        state.m_processor.m_core.m_secondMorph.m_round.m_roundSamples = v125;
        state.m_processor.m_core.m_secondMorph.m_round.m_initialFrameStart = v126;
        state.m_processor.m_core.m_secondMorph.m_round.m_initialPosition = v127;
        state.m_processor.m_core.m_secondMorph.m_playback.m_source = v110;
        state.m_processor.m_core.m_secondMorph.m_playback.m_target = v111;
        state.m_processor.m_core.m_secondMorph.m_playback.m_shape = v112;
        state.m_processor.m_core.m_secondMorph.m_playback.m_waitingSamples = v113;
        state.m_processor.m_core.m_secondMorph.m_playback.m_movingIncrement = v114;
        state.m_processor.m_core.m_secondMorph.m_playback.m_frameStart = v115;
        state.m_processor.m_core.m_secondMorph.m_playback.m_frameEnd = v116;
        state.m_processor.m_core.m_secondMorph.m_playback.m_frameDelta = v117;
        state.m_processor.m_core.m_secondMorph.m_playback.m_output = v118;
        state.m_processor.m_core.m_secondMorph.m_playback.m_framePosition = v119;
        state.m_processor.m_core.m_secondMorph.m_playback.m_frameStartSamples = v120;
        state.m_processor.m_core.m_secondMorph.m_playback.m_roundSamples = v121;
        state.m_processor.m_core.m_secondMorph.m_playback.m_sampleRate = v122;
        state.m_processor.m_core.m_secondMorph.m_playback.m_hasRound = v123;
    }

};
