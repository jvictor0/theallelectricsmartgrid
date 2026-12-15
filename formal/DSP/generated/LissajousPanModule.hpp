#pragma once

// Generated from SmartGridOne.Pan.process. Do not edit.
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
struct LissajousPanModule
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct State
    {
        struct
        {
            struct
            {
                struct
                {
                    Vector m_x;
                    Vector m_y;
                } m_position;

            } m_core;

            struct
            {
                Vector m_multX;
                Vector m_multY;
                Vector m_centerX;
                Vector m_centerY;
                Vector m_phaseShift;
                Vector m_radius;
            } m_spec;

        } m_processor;

        struct
        {
            Vector m_previous;
            Vector m_mapped;
        } m_radius;

    };

    template<typename EncoderReader>
    struct Input
    {
        EncoderReader m_encoders;
        struct
        {
            Vector m_phase;
            size_t m_trio;
            Number m_trackDivisor;
        } m_live;

    };

    template<typename EncoderReader>
    [[gnu::always_inline]] static void Process(State& state, [[maybe_unused]] const Input<EncoderReader>& input)
    {
        const size_t v0 = (static_cast<size_t>(123) + static_cast<size_t>(input.m_live.m_trio));
        const bool v1 = (state.m_radius.m_previous != input.m_encoders.m_getValue[v0]);
        const bool v2 = (v1 == true);
        Vector v13;
        if (v2)
        {
            const size_t v3 = (static_cast<size_t>(123) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v4 = (input.m_encoders.m_getValue[v3] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
            const Vector v5 = v4.Exp2();
            const Vector v6 = (v5 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v8 = (v6 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf00000p-20f : 0x1e000000000000p-49)));
            const Vector v9 = (v8 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
            const size_t v10 = (static_cast<size_t>(123) + static_cast<size_t>(input.m_live.m_trio));
            const Vector v11 = input.m_encoders.m_getValue[v10];
            state.m_radius.m_previous = v11;
            state.m_radius.m_mapped = v9;
            v13 = v9;
        }
        else
        {
            const Vector v12 = state.m_radius.m_mapped;
            v13 = v12;
        }

        const Number v14 = static_cast<Number>(input.m_live.m_trio);
        const Number v15 = (v14 / input.m_live.m_trackDivisor);
        Vector v16{};
        for (std::size_t v17 = 0; v17 < Size; ++v17)
        {
            const Number v18 = static_cast<Number>(v17);
            const Number v19 = static_cast<Number>(Size);
            const Number v20 = (v18 / v19);
            v16[v17] = v20;
        }

        Vector v21{};
        for (std::size_t v22 = 0; v22 < Size; ++v22)
        {
            v21[v22] = v15;
        }

        const Vector v23 = (v16 + v21);
        const size_t v24 = (static_cast<size_t>(129) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v25 = (input.m_encoders.m_getValue[v24] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v26 = (v25 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const size_t v27 = (static_cast<size_t>(132) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v28 = (input.m_encoders.m_getValue[v27] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v29 = (v28 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const size_t v30 = (static_cast<size_t>(135) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v31 = (input.m_encoders.m_getValue[v30] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v32 = (v31 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const size_t v33 = (static_cast<size_t>(138) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v34 = (input.m_encoders.m_getValue[v33] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
        const Vector v35 = (v34 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const size_t v36 = (static_cast<size_t>(126) + static_cast<size_t>(input.m_live.m_trio));
        const Vector v37 = (v23 + input.m_encoders.m_getValue[v36]);
        state.m_processor.m_spec.m_multX = v26;
        state.m_processor.m_spec.m_multY = v29;
        state.m_processor.m_spec.m_centerX = v32;
        state.m_processor.m_spec.m_centerY = v35;
        state.m_processor.m_spec.m_phaseShift = v37;
        state.m_processor.m_spec.m_radius = v13;
        const Vector v38 = state.m_processor.m_spec.m_multX;
        const Vector v39 = state.m_processor.m_spec.m_multY;
        const Vector v40 = state.m_processor.m_spec.m_centerX;
        const Vector v41 = state.m_processor.m_spec.m_centerY;
        const Vector v42 = state.m_processor.m_spec.m_phaseShift;
        const Vector v43 = state.m_processor.m_spec.m_radius;
        const Vector v44 = (input.m_live.m_phase + v42);
        const Vector v45 = (v44 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v46 = (v43 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v46);
        const Vector v48 = v45.Floor();
        const Vector v49 = (v45 - v48);
        const Vector v50 = (v49 * v38);
        const Vector v51 = v38.Floor();
        const Vector v52 = (v38 - v51);
        const Vector v53 = Vector::IfLess(v51, v50, v52, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v54 = (v50 - v51);
        const Vector v55 = (v54 / v53);
        const Vector v56 = v50.Floor();
        const Vector v57 = (v50 - v56);
        const Vector v58 = Vector::IfLess(v51, v50, v55, v57);
        const Vector v59 = v44.Floor();
        const Vector v60 = (v44 - v59);
        const Vector v61 = (v60 * v39);
        const Vector v62 = v39.Floor();
        const Vector v63 = (v39 - v62);
        const Vector v64 = Vector::IfLess(v62, v61, v63, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v65 = (v61 - v62);
        const Vector v66 = (v65 / v64);
        const Vector v67 = v61.Floor();
        const Vector v68 = (v61 - v67);
        const Vector v69 = Vector::IfLess(v62, v61, v66, v68);
        const Vector v70 = (v43 * v53);
        const Vector v71 = Math4096::Sin2pi(v58);
        const Vector v72 = (v70 * v71);
        const Vector v73 = (v47 * v40);
        const Vector v74 = (v72 + v73);
        const Vector v75 = (v74 * v74);
        const Vector v76 = (v74 * (v75 + Vector::Splat(27)));
        const Vector v77 = Vector::FusedMultiplyAdd(v74 * Vector::Splat(9), v74, Vector::Splat(27));
        const Vector v78 = (v76 / v77);
        const Vector v79 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v78));
        const Vector v80 = (v43 * v64);
        const Vector v81 = Math4096::Sin2pi(v69);
        const Vector v82 = (v80 * v81);
        const Vector v83 = (v47 * v41);
        const Vector v84 = (v82 + v83);
        const Vector v85 = (v84 * v84);
        const Vector v86 = (v84 * (v85 + Vector::Splat(27)));
        const Vector v87 = Vector::FusedMultiplyAdd(v84 * Vector::Splat(9), v84, Vector::Splat(27));
        const Vector v88 = (v86 / v87);
        const Vector v89 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v88));
        const Vector v90 = (v79 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v91 = (v90 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v92 = (v89 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v93 = (v92 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        state.m_processor.m_core.m_position.m_x = v91;
        state.m_processor.m_core.m_position.m_y = v93;
    }

};
