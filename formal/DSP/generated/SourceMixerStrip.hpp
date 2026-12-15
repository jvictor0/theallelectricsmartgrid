#pragma once

// Generated from DSP.SourceMixer.strip. Do not edit.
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
struct SourceMixerStrip
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_sample;
        Vector m_gain;
        Vector m_hpCutoff;
        Vector m_lpFactor;
    };

    struct Output
    {
        Vector m_preFilter;
        Vector m_postFilter;
    };

    template<typename State>
    static Output Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = Vector::IfLess(input.m_hpCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_hpCutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v1 = (input.m_hpCutoff * input.m_lpFactor);
        const Vector v2 = (input.m_hpCutoff * input.m_lpFactor);
        const Vector v3 = Vector::IfLess(v1, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v2, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v4 = (input.m_sample * input.m_gain);
        const bool v5 = (state.m_strip.m_highQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v6 = (v5 == true);
        Vector v12;
        if (v6)
        {
            const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v9 = (v8 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_strip.m_highQ.m_previous = v10;
            state.m_strip.m_highQ.m_mapped = v9;
            v12 = v9;
        }
        else
        {
            const Vector v11 = state.m_strip.m_highQ.m_mapped;
            v12 = v11;
        }

        const Vector v13 = Math4096::TanPi(v0);
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v12);
        const Vector v19 = (v13 + v14);
        const Vector v20 = Vector::FusedMultiplyAdd(v13, v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v21 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v20);
        const Vector v23 = (v13 + v14);
        const Vector v24 = Vector::FusedMultiplyAdd(v13, v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v24);
        const Vector v26 = (v13 * v25);
        const Vector v27 = (v13 + v14);
        const Vector v28 = Vector::FusedMultiplyAdd(v13, v27, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v28);
        const Vector v30 = (v13 * v29);
        const Vector v31 = (v13 * v30);
        state.m_strip.m_highPass.m_k = v14;
        state.m_strip.m_highPass.m_a1 = v21;
        state.m_strip.m_highPass.m_a2 = v26;
        state.m_strip.m_highPass.m_a3 = v31;
        const bool v40 = (state.m_strip.m_lowQ.m_previous != Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const bool v41 = (v40 == true);
        Vector v47;
        if (v41)
        {
            const Vector v43 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)).Exp2();
            const Vector v44 = (v43 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v45 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_strip.m_lowQ.m_previous = v45;
            state.m_strip.m_lowQ.m_mapped = v44;
            v47 = v44;
        }
        else
        {
            const Vector v46 = state.m_strip.m_lowQ.m_mapped;
            v47 = v46;
        }

        const Vector v48 = Math4096::TanPi(v3);
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v47);
        const Vector v54 = (v48 + v49);
        const Vector v55 = Vector::FusedMultiplyAdd(v48, v54, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v56 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v55);
        const Vector v58 = (v48 + v49);
        const Vector v59 = Vector::FusedMultiplyAdd(v48, v58, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v59);
        const Vector v61 = (v48 * v60);
        const Vector v62 = (v48 + v49);
        const Vector v63 = Vector::FusedMultiplyAdd(v48, v62, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v63);
        const Vector v65 = (v48 * v64);
        const Vector v66 = (v48 * v65);
        state.m_strip.m_lowPass.m_k = v49;
        state.m_strip.m_lowPass.m_a1 = v56;
        state.m_strip.m_lowPass.m_a2 = v61;
        state.m_strip.m_lowPass.m_a3 = v66;
        const Vector v75 = (v4 - state.m_strip.m_lowPass.m_ic2);
        const Vector v76 = (state.m_strip.m_lowPass.m_a1 * state.m_strip.m_lowPass.m_ic1);
        const Vector v77 = Vector::FusedMultiplyAdd(state.m_strip.m_lowPass.m_a2, v75, v76);
        const Vector v78 = Vector::FusedMultiplyAdd(state.m_strip.m_lowPass.m_a2, state.m_strip.m_lowPass.m_ic1, state.m_strip.m_lowPass.m_ic2);
        const Vector v79 = Vector::FusedMultiplyAdd(state.m_strip.m_lowPass.m_a3, v75, v78);
        const Vector v83 = (-state.m_strip.m_lowPass.m_ic1);
        const Vector v84 = Vector::FusedMultiplyAdd(v77, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v83);
        const Vector v85 = (-state.m_strip.m_lowPass.m_ic2);
        const Vector v86 = Vector::FusedMultiplyAdd(v79, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v85);
        state.m_strip.m_lowPass.m_ic1 = v84;
        state.m_strip.m_lowPass.m_ic2 = v86;
        const Vector v91 = (v79 - state.m_strip.m_highPass.m_ic2);
        const Vector v92 = (state.m_strip.m_highPass.m_a1 * state.m_strip.m_highPass.m_ic1);
        const Vector v93 = Vector::FusedMultiplyAdd(state.m_strip.m_highPass.m_a2, v91, v92);
        const Vector v94 = Vector::FusedMultiplyAdd(state.m_strip.m_highPass.m_a2, state.m_strip.m_highPass.m_ic1, state.m_strip.m_highPass.m_ic2);
        const Vector v95 = Vector::FusedMultiplyAdd(state.m_strip.m_highPass.m_a3, v91, v94);
        const Vector v96 = (-state.m_strip.m_highPass.m_k);
        const Vector v97 = Vector::FusedMultiplyAdd(v96, v93, v79);
        const Vector v98 = (v97 - v95);
        const Vector v99 = (-state.m_strip.m_highPass.m_ic1);
        const Vector v100 = Vector::FusedMultiplyAdd(v93, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v99);
        const Vector v101 = (-state.m_strip.m_highPass.m_ic2);
        const Vector v102 = Vector::FusedMultiplyAdd(v95, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v101);
        state.m_strip.m_highPass.m_ic1 = v100;
        state.m_strip.m_highPass.m_ic2 = v102;
        Output output;
        output.m_preFilter = v4;
        output.m_postFilter = v98;
        return output;
    }

};
