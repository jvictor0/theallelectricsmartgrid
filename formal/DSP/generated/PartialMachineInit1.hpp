#pragma once

// Generated from SmartGridOne.PartialMachine.init1. Do not edit.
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
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct PartialMachineInit1
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        std::uint64_t m_seed;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_knobs.m_parameterLinearFrequency = v0;
        state.m_knobs.m_attack = v1;
        state.m_knobs.m_decay = v2;
        state.m_knobs.m_portamento = v3;
        state.m_knobs.m_density = v4;
        state.m_knobs.m_bwBaseFrequency = v5;
        state.m_knobs.m_bwWidth = v6;
        state.m_knobs.m_bassCutoff = v7;
        state.m_knobs.m_azimuthFactor = v8;
        state.m_knobs.m_reductionFeedback = v9;
        state.m_knobs.m_unison = v10;
        state.m_knobs.m_pitchShiftDepth = v11;
        state.m_knobs.m_pitchShift = v12;
        std::array<float, 4> v13;
        for (std::size_t v14 = 0; v14 < 4; ++v14)
        {
            v13[v14] = 0.0f;
        }

        std::array<float, 4> v15;
        for (std::size_t v16 = 0; v16 < 4; ++v16)
        {
            v15[v16] = 1.0f;
        }

        std::array<float, 4> v17;
        for (std::size_t v18 = 0; v18 < 4; ++v18)
        {
            const float v19 = (1.0f / 0x960000p-13f);
            v17[v18] = v19;
        }

        const float v20 = 0x83126fp-33f;
        const size_t v21 = 64;
        const double v22 = 0.0;
        const Vector v24 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v25 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56));
        const Vector v26 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v27 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59));
        const Vector v28 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v29 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59));
        const Vector v30 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v31 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa3d70ap-30f : 0x147ae147ae147bp-59));
        const Vector v32 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v33 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xda740ep-34f : 0x1b4e81b4e81b4fp-63));
        const Vector v34 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v35 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63));
        const Vector v36 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v37 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v38 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v39 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63));
        const Vector v40 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v41 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-28f : 0x10000000000000p-57));
        const Vector v42 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v43 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        state.m_processor.m_spec.m_model.m_extraction.m_threshold = v20;
        state.m_processor.m_spec.m_model.m_tracking.m_budget = v21;
        state.m_processor.m_spec.m_model.m_tracking.m_linearFrequency = v13;
        state.m_processor.m_spec.m_model.m_tracking.m_attack = v15;
        state.m_processor.m_spec.m_model.m_tracking.m_decay = v15;
        state.m_processor.m_spec.m_model.m_tracking.m_portamento = v15;
        state.m_processor.m_spec.m_model.m_tracking.m_density = v17;
        state.m_processor.m_spec.m_synthesis.m_controls.m_base = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_width = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_volume = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_bassCutoff = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_azimuthFactor = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_feedback = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_unison = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_pitchDepth = v15;
        state.m_processor.m_spec.m_synthesis.m_controls.m_pitch = v13;
        state.m_processor.m_spec.m_synthesis.m_controls.m_azimuthOffset = v22;
        state.m_processor.m_spec.m_synthesis.m_linearFrequency = v13;
        state.m_processor.m_mapping.m_frequency.m_previous = v24;
        state.m_processor.m_mapping.m_frequency.m_mapped = v25;
        state.m_processor.m_mapping.m_attack.m_previous = v26;
        state.m_processor.m_mapping.m_attack.m_mapped = v27;
        state.m_processor.m_mapping.m_decay.m_previous = v28;
        state.m_processor.m_mapping.m_decay.m_mapped = v29;
        state.m_processor.m_mapping.m_portamento.m_previous = v30;
        state.m_processor.m_mapping.m_portamento.m_mapped = v31;
        state.m_processor.m_mapping.m_density.m_previous = v32;
        state.m_processor.m_mapping.m_density.m_mapped = v33;
        state.m_processor.m_mapping.m_bwBase.m_previous = v34;
        state.m_processor.m_mapping.m_bwBase.m_mapped = v35;
        state.m_processor.m_mapping.m_bwWidth.m_previous = v36;
        state.m_processor.m_mapping.m_bwWidth.m_mapped = v37;
        state.m_processor.m_mapping.m_bassCutoff.m_previous = v38;
        state.m_processor.m_mapping.m_bassCutoff.m_mapped = v39;
        state.m_processor.m_mapping.m_azimuth.m_previous = v40;
        state.m_processor.m_mapping.m_azimuth.m_mapped = v41;
        state.m_processor.m_mapping.m_pitchDepth.m_previous = v42;
        state.m_processor.m_mapping.m_pitchDepth.m_mapped = v43;
        const size_t v44 = 0;
        const size_t v45 = 0;
        for (std::size_t v46 = 0; v46 < 4096; ++v46)
        {
            state.m_processor.m_core.m_stream.m_capture.m_history[v46] = 0.0f;
        }

        state.m_processor.m_core.m_stream.m_capture.m_clock.m_hostIndex = v44;
        state.m_processor.m_core.m_stream.m_capture.m_clock.m_subSample = v45;
        const size_t v47 = 0;
        state.m_processor.m_core.m_stream.m_ola.m_index = v47;
        const std::uint64_t v48 = input.m_seed;
        state.m_processor.m_core.m_stream.m_machine.m_residualSeed = v48;
        const size_t v49 = 0;
        std::array<float, 2048> v50;
        for (std::size_t v51 = 0; v51 < 2048; ++v51)
        {
            v50[v51] = 0.0f;
        }

        state.m_processor.m_core.m_stream.m_machine.m_model.m_count = v49;
        state.m_processor.m_core.m_stream.m_machine.m_model.m_residual = v50;
    }

};
