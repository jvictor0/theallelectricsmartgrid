#pragma once

// Generated from SmartGridOne.TrackPitch.process. Do not edit.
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
struct TrackPitchControls
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                Vector m_previous;
                Vector m_mapped;
            } m_cutoff;

            WideVector m_pitch;
            WideVector m_alpha;
        } m_processor;

    };

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            size_t m_trio;
            Vector m_target;
            Vector m_minCutoff;
        } m_live;

    };

    template<typename EncoderReader>
    static Vector Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const size_t v0 = (static_cast<size_t>(141) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_encoders.m_getValue[v0]);
        const bool v2 = (state.m_processor.m_cutoff.m_previous != v1);
        const bool v3 = (v2 == true);
        Vector v8;
        if (v3)
        {
            const Vector v4 = (v1 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbf73dap-20f : 0x17ee7b471b3a95p-49)));
            const Vector v5 = v4.Exp2();
            const Vector v6 = (v5 * input.m_live.m_minCutoff);
            state.m_processor.m_cutoff.m_previous = v1;
            state.m_processor.m_cutoff.m_mapped = v6;
            v8 = v6;
        }
        else
        {
            const Vector v7 = state.m_processor.m_cutoff.m_mapped;
            v8 = v7;
        }

        const Vector v9 = Vector::IfLess(v8, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v8, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v10 = (v9 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
        const Vector v11 = Vector::IfLess(v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)), v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-28f : 0x1999999999999ap-57)));
        const bool v12 = (v10 != v11);
        const bool v13 = (v12 == true);
        Vector v49;
        if (v13)
        {
            const Vector v14 = (v10 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-26f : 0x10000000000000p-55)));
            const Vector v16 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xb60b61p-33f : -0x16c16c16c16c17p-62)) * v14);
            const Vector v17 = (v16 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x888889p-30f : 0x11111111111111p-59)));
            const Vector v18 = (v17 * v14);
            const Vector v19 = (v18 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-28f : 0x15555555555555p-57)));
            const Vector v20 = (v19 * v14);
            const Vector v21 = (v20 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
            const Vector v22 = (v21 * v14);
            const Vector v23 = (v22 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v24 = (v23 * v14);
            const Vector v25 = (v24 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v26 = (v14 * v25);
            const Vector v27 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v26);
            const Vector v28 = (v26 * v27);
            const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v26);
            const Vector v30 = (v26 * v29);
            const Vector v31 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v30);
            const Vector v32 = (v28 * v31);
            const Vector v33 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v26);
            const Vector v34 = (v26 * v33);
            const Vector v35 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v26);
            const Vector v36 = (v26 * v35);
            const Vector v37 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v36);
            const Vector v38 = (v34 * v37);
            const Vector v39 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v38);
            const Vector v40 = (v32 * v39);
            v49 = v40;
        }
        else
        {
            const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v10);
            const Vector v43 = (v42 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
            const Vector v44 = (v43 * v10);
            const Vector v45 = (v44 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v46 = (v45 * v10);
            const Vector v47 = (v46 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v48 = (v10 * v47);
            v49 = v48;
        }

        const WideVector v50 = v49.template Convert<double>();
        state.m_processor.m_alpha = v50;
        const WideVector v53 = state.m_processor.m_pitch;
        const WideVector v54 = state.m_processor.m_alpha;
        const WideVector v55 = input.m_live.m_target.template Convert<double>();
        const WideVector v56 = (WideVector::Splat(1.0) - v54);
        const WideVector v57 = (v56 * v53);
        const WideVector v58 = WideVector::FusedMultiplyAdd(v54, v55, v57);
        state.m_processor.m_pitch = v58;
        const Vector v59 = v58.template Convert<Number>();
        return v59;
    }

};
