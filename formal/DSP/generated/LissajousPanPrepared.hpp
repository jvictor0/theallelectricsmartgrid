#pragma once

// Generated from SmartGridOne.Pan.prepared. Do not edit.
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
struct LissajousPanPrepared
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_phase;
    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v1 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = state.m_processor.m_spec.m_radius;
        state.m_processor.m_spec.m_multX = v0;
        state.m_processor.m_spec.m_multY = v1;
        state.m_processor.m_spec.m_centerX = v2;
        state.m_processor.m_spec.m_centerY = v3;
        state.m_processor.m_spec.m_phaseShift = v4;
        state.m_processor.m_spec.m_radius = v5;
        const Vector v6 = state.m_processor.m_spec.m_multX;
        const Vector v7 = state.m_processor.m_spec.m_multY;
        const Vector v8 = state.m_processor.m_spec.m_centerX;
        const Vector v9 = state.m_processor.m_spec.m_centerY;
        const Vector v10 = state.m_processor.m_spec.m_phaseShift;
        const Vector v11 = state.m_processor.m_spec.m_radius;
        const Vector v12 = (input.m_phase + v10);
        const Vector v13 = (v12 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v14 = (v11 / Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)));
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v14);
        const Vector v16 = v13.Floor();
        const Vector v17 = (v13 - v16);
        const Vector v18 = (v17 * v6);
        const Vector v19 = v6.Floor();
        const Vector v20 = (v6 - v19);
        const Vector v21 = Vector::IfLess(v19, v18, v20, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v22 = (v18 - v19);
        const Vector v23 = (v22 / v21);
        const Vector v24 = v18.Floor();
        const Vector v25 = (v18 - v24);
        const Vector v26 = Vector::IfLess(v19, v18, v23, v25);
        const Vector v27 = v12.Floor();
        const Vector v28 = (v12 - v27);
        const Vector v29 = (v28 * v7);
        const Vector v30 = v7.Floor();
        const Vector v31 = (v7 - v30);
        const Vector v32 = Vector::IfLess(v30, v29, v31, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v33 = (v29 - v30);
        const Vector v34 = (v33 / v32);
        const Vector v35 = v29.Floor();
        const Vector v36 = (v29 - v35);
        const Vector v37 = Vector::IfLess(v30, v29, v34, v36);
        const Vector v38 = (v11 * v21);
        const Vector v39 = Math4096::Sin2pi(v26);
        const Vector v40 = (v38 * v39);
        const Vector v41 = (v15 * v8);
        const Vector v42 = (v40 + v41);
        const Vector v43 = (v42 * v42);
        const Vector v44 = (v42 * (v43 + Vector::Splat(27)));
        const Vector v45 = Vector::FusedMultiplyAdd(v42 * Vector::Splat(9), v42, Vector::Splat(27));
        const Vector v46 = (v44 / v45);
        const Vector v47 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v46));
        const Vector v48 = (v11 * v32);
        const Vector v49 = Math4096::Sin2pi(v37);
        const Vector v50 = (v48 * v49);
        const Vector v51 = (v15 * v9);
        const Vector v52 = (v50 + v51);
        const Vector v53 = (v52 * v52);
        const Vector v54 = (v52 * (v53 + Vector::Splat(27)));
        const Vector v55 = Vector::FusedMultiplyAdd(v52 * Vector::Splat(9), v52, Vector::Splat(27));
        const Vector v56 = (v54 / v55);
        const Vector v57 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v56));
        const Vector v58 = (v47 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v59 = (v58 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v60 = (v57 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v61 = (v60 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        state.m_processor.m_core.m_position.m_x = v59;
        state.m_processor.m_core.m_position.m_y = v61;
    }

};
