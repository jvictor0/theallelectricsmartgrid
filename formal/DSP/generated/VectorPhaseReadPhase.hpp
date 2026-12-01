#pragma once

// Generated from DSP.VectorPhaseShaper.readPhase. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "Math.hpp"

#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct VectorPhaseReadPhase
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_phase;
        Vector m_phaseMod;
        Vector m_height;
        Vector m_duty;
        Vector m_dutyScale;
    };

    struct Prepared
    {
        Vector m_phase;
    };

    static Prepared Prepare(const Input& input)
    {
        const Vector v0 = (input.m_duty - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v1 = (v0 * input.m_dutyScale);
        const Vector v2 = (v1 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v3 = (input.m_phase + input.m_phaseMod);
        const Vector v4 = v3.Floor();
        const Vector v5 = (v3 - v4);
        const Vector v6 = (input.m_height / v2);
        const Vector v7 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_height);
        const Vector v8 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v9 = (v7 / v8);
        const Vector v10 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v11 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v12 = Vector::IfLess(v10, v2, v11, v2);
        const Vector v13 = (v12 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v14 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v16 = Vector::IfLess(v14, v2, v15, v2);
        const Vector v17 = (v16 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v18 = (v2 - v17);
        const Vector v19 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v20 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v21 = Vector::IfLess(v19, v2, v20, v2);
        const Vector v22 = (v21 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v23 = (v2 + v22);
        const Vector v24 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v26 = Vector::IfLess(v24, v2, v25, v2);
        const Vector v27 = (v26 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v28 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v27);
        const Vector v29 = (v6 * v5);
        const Vector v30 = (v5 - v2);
        const Vector v31 = (v9 * v30);
        const Vector v32 = (input.m_height + v31);
        const Vector v33 = (v5 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v34 = Vector::IfLess(v23, v5, v33, v5);
        const Vector v35 = (v34 - v2);
        const Vector v36 = Vector::IfLess(v13, v34, v35, v34);
        const Vector v37 = Vector::IfLess(v13, v34, v6, v9);
        const Vector v38 = (v9 - v6);
        const Vector v39 = (-v38);
        const Vector v40 = Vector::IfLess(v13, v34, v38, v39);
        const Vector v41 = Vector::IfLess(v13, v34, input.m_height, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v43 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v44 = Vector::IfLess(v42, v2, v43, v2);
        const Vector v45 = (v44 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v46 = (v36 + v45);
        const Vector v47 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v48 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v49 = Vector::IfLess(v47, v2, v48, v2);
        const Vector v50 = (v49 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v51 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v52 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v53 = Vector::IfLess(v51, v2, v52, v2);
        const Vector v54 = (v53 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v55 = (v50 + v54);
        const Vector v56 = (v46 / v55);
        const Vector v57 = (v56 * v56);
        const Vector v58 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v59 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v60 = Vector::IfLess(v58, v2, v59, v2);
        const Vector v61 = (v60 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v62 = (v56 * v61);
        const Vector v63 = (v57 * v62);
        const Vector v64 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v56);
        const Vector v65 = (v63 * v64);
        const Vector v66 = Vector::FusedMultiplyAdd(v37, v36, v41);
        const Vector v67 = Vector::FusedMultiplyAdd(v40, v65, v66);
        const Vector v68 = (v67 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v69 = Vector::IfLess(v23, v5, v68, v67);
        const Vector v70 = Vector::IfLess(v5, v28, v32, v69);
        const Vector v71 = Vector::IfLess(v23, v5, v70, v69);
        const Vector v72 = Vector::IfLess(v5, v18, v29, v71);
        const Vector v73 = Vector::IfLess(v13, v5, v72, v69);
        const Vector v74 = v73.Floor();
        const Vector v75 = (v73 - v74);
        const Vector v76 = Vector::IfLess(v75, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v75, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        Prepared result{};
        result.m_phase = v76;
        return result;
    }

};
