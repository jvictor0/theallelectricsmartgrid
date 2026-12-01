#pragma once

// Generated from DSP.VectorPhaseShaper.warp. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct VectorPhaseWarp
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_phase;
        Vector m_height;
        Vector m_duty;
    };

    struct Prepared
    {
        Vector m_phase;
    };

    static Prepared Prepare(const Input& input)
    {
        const Vector v0 = (input.m_height / input.m_duty);
        const Vector v1 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_height);
        const Vector v2 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v3 = (v1 / v2);
        const Vector v4 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v5 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v6 = Vector::IfLess(v4, input.m_duty, v5, input.m_duty);
        const Vector v7 = (v6 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v9 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v10 = Vector::IfLess(v8, input.m_duty, v9, input.m_duty);
        const Vector v11 = (v10 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v12 = (input.m_duty - v11);
        const Vector v13 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v15 = Vector::IfLess(v13, input.m_duty, v14, input.m_duty);
        const Vector v16 = (v15 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v17 = (input.m_duty + v16);
        const Vector v18 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v19 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v20 = Vector::IfLess(v18, input.m_duty, v19, input.m_duty);
        const Vector v21 = (v20 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v22 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v21);
        const Vector v23 = (v0 * input.m_phase);
        const Vector v24 = (input.m_phase - input.m_duty);
        const Vector v25 = (v3 * v24);
        const Vector v26 = (input.m_height + v25);
        const Vector v27 = (input.m_phase - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v28 = Vector::IfLess(v17, input.m_phase, v27, input.m_phase);
        const Vector v29 = (v28 - input.m_duty);
        const Vector v30 = Vector::IfLess(v7, v28, v29, v28);
        const Vector v31 = Vector::IfLess(v7, v28, v0, v3);
        const Vector v32 = (v3 - v0);
        const Vector v33 = (-v32);
        const Vector v34 = Vector::IfLess(v7, v28, v32, v33);
        const Vector v35 = Vector::IfLess(v7, v28, input.m_height, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v36 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v37 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v38 = Vector::IfLess(v36, input.m_duty, v37, input.m_duty);
        const Vector v39 = (v38 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v40 = (v30 + v39);
        const Vector v41 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v43 = Vector::IfLess(v41, input.m_duty, v42, input.m_duty);
        const Vector v44 = (v43 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v45 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v46 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v47 = Vector::IfLess(v45, input.m_duty, v46, input.m_duty);
        const Vector v48 = (v47 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v49 = (v44 + v48);
        const Vector v50 = (v40 / v49);
        const Vector v51 = (v50 * v50);
        const Vector v52 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v53 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_duty);
        const Vector v54 = Vector::IfLess(v52, input.m_duty, v53, input.m_duty);
        const Vector v55 = (v54 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v56 = (v50 * v55);
        const Vector v57 = (v51 * v56);
        const Vector v58 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v50);
        const Vector v59 = (v57 * v58);
        const Vector v60 = Vector::FusedMultiplyAdd(v31, v30, v35);
        const Vector v61 = Vector::FusedMultiplyAdd(v34, v59, v60);
        const Vector v62 = (v61 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v63 = Vector::IfLess(v17, input.m_phase, v62, v61);
        const Vector v64 = Vector::IfLess(input.m_phase, v22, v26, v63);
        const Vector v65 = Vector::IfLess(v17, input.m_phase, v64, v63);
        const Vector v66 = Vector::IfLess(input.m_phase, v12, v23, v65);
        const Vector v67 = Vector::IfLess(v7, input.m_phase, v66, v63);
        Prepared result{};
        result.m_phase = v67;
        return result;
    }

};
