#pragma once

// Generated from SmartGridOne.Shape.initializeSVF. Do not edit.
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

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct SVFShapeInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_lowPass;

        struct
        {
            Vector m_cutoff;
            Vector m_q;
        } m_highPass;

        Vector m_rate;
        Vector m_gain;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v15 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        state.m_processor.m_knobs.m_lowCutoff.m_previous = v0;
        state.m_processor.m_knobs.m_lowCutoff.m_mapped = v1;
        state.m_processor.m_knobs.m_highCutoff.m_previous = v2;
        state.m_processor.m_knobs.m_highCutoff.m_mapped = v3;
        state.m_processor.m_knobs.m_lowResonance.m_previous = v4;
        state.m_processor.m_knobs.m_lowResonance.m_mapped = v5;
        state.m_processor.m_knobs.m_highResonance.m_previous = v6;
        state.m_processor.m_knobs.m_highResonance.m_mapped = v7;
        state.m_processor.m_knobs.m_drive.m_previous = v8;
        state.m_processor.m_knobs.m_drive.m_mapped = v9;
        state.m_processor.m_knobs.m_reducer.m_previous = v10;
        state.m_processor.m_knobs.m_reducer.m_mapped = v11;
        state.m_processor.m_highQ.m_previous = v12;
        state.m_processor.m_highQ.m_mapped = v13;
        state.m_processor.m_lowQ.m_previous = v14;
        state.m_processor.m_lowQ.m_mapped = v15;
        const Vector v16 = Math4096::TanPi(input.m_lowPass.m_cutoff);
        const Vector v17 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_lowPass.m_q);
        const Vector v22 = (v16 + v17);
        const Vector v23 = Vector::FusedMultiplyAdd(v16, v22, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v24 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v23);
        const Vector v26 = (v16 + v17);
        const Vector v27 = Vector::FusedMultiplyAdd(v16, v26, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v28 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v27);
        const Vector v29 = (v16 * v28);
        const Vector v30 = (v16 + v17);
        const Vector v31 = Vector::FusedMultiplyAdd(v16, v30, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v32 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v31);
        const Vector v33 = (v16 * v32);
        const Vector v34 = (v16 * v33);
        state.m_processor.m_core.m_lowPass.m_k = v17;
        state.m_processor.m_core.m_lowPass.m_a1 = v24;
        state.m_processor.m_core.m_lowPass.m_a2 = v29;
        state.m_processor.m_core.m_lowPass.m_a3 = v34;
        const Vector v43 = Math4096::TanPi(input.m_highPass.m_cutoff);
        const Vector v44 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_highPass.m_q);
        const Vector v49 = (v43 + v44);
        const Vector v50 = Vector::FusedMultiplyAdd(v43, v49, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v51 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v50);
        const Vector v53 = (v43 + v44);
        const Vector v54 = Vector::FusedMultiplyAdd(v43, v53, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v55 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v54);
        const Vector v56 = (v43 * v55);
        const Vector v57 = (v43 + v44);
        const Vector v58 = Vector::FusedMultiplyAdd(v43, v57, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v59 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v58);
        const Vector v60 = (v43 * v59);
        const Vector v61 = (v43 * v60);
        state.m_processor.m_core.m_highPass.m_k = v44;
        state.m_processor.m_core.m_highPass.m_a1 = v51;
        state.m_processor.m_core.m_highPass.m_a2 = v56;
        state.m_processor.m_core.m_highPass.m_a3 = v61;
        const Vector v70 = state.m_processor.m_core.m_saturation.m_gain;
        const bool v72 = (input.m_gain != v70);
        const bool v73 = (v72 == true);
        if (v73)
        {
            const Vector v74 = (input.m_gain * input.m_gain);
            const Vector v75 = (input.m_gain * (v74 + Vector::Splat(27)));
            const Vector v76 = Vector::FusedMultiplyAdd(input.m_gain * Vector::Splat(9), input.m_gain, Vector::Splat(27));
            const Vector v77 = (v75 / v76);
            const Vector v78 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v77));
            const Vector v79 = input.m_gain;
            state.m_processor.m_core.m_saturation.m_gain = v79;
            state.m_processor.m_core.m_saturation.m_tanhGain = v78;
        }
        else
        {
        }

        const Vector v80 = input.m_rate;
        state.m_processor.m_core.m_reducer.m_freq = v80;
    }

};
