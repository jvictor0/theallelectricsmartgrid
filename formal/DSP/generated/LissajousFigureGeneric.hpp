#pragma once

// Generated from DSP.LissajousLFO.evaluate. Do not edit.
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
struct LissajousFigureGeneric
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Snapshot
    {
        Vector m_multX;
        Vector m_multY;
        Vector m_centerX;
        Vector m_centerY;
        Vector m_phaseShift;
        Vector m_radius;
        Vector m_maxRadius;
    };

    struct Output
    {
        Vector m_x;
        Vector m_y;
    };

    static Output Evaluate(const Snapshot& snapshot, const Vector& input)
    {
        const Vector v0 = (input + snapshot.m_phaseShift);
        const Vector v1 = (v0 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54)));
        const Vector v2 = (snapshot.m_radius / snapshot.m_maxRadius);
        const Vector v3 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
        const Vector v4 = v1.Floor();
        const Vector v5 = (v1 - v4);
        const Vector v6 = (v5 * snapshot.m_multX);
        const Vector v7 = snapshot.m_multX.Floor();
        const Vector v8 = (snapshot.m_multX - v7);
        const Vector v9 = Vector::IfLess(v7, v6, v8, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v10 = (v6 - v7);
        const Vector v11 = (v10 / v9);
        const Vector v12 = v6.Floor();
        const Vector v13 = (v6 - v12);
        const Vector v14 = Vector::IfLess(v7, v6, v11, v13);
        const Vector v15 = v0.Floor();
        const Vector v16 = (v0 - v15);
        const Vector v17 = (v16 * snapshot.m_multY);
        const Vector v18 = snapshot.m_multY.Floor();
        const Vector v19 = (snapshot.m_multY - v18);
        const Vector v20 = Vector::IfLess(v18, v17, v19, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v21 = (v17 - v18);
        const Vector v22 = (v21 / v20);
        const Vector v23 = v17.Floor();
        const Vector v24 = (v17 - v23);
        const Vector v25 = Vector::IfLess(v18, v17, v22, v24);
        const Vector v26 = (snapshot.m_radius * v9);
        const Vector v27 = Math4096::Sin2pi(v14);
        const Vector v28 = (v26 * v27);
        const Vector v29 = (v3 * snapshot.m_centerX);
        const Vector v30 = (v28 + v29);
        const Vector v31 = (v30 * v30);
        const Vector v32 = (v30 * (v31 + Vector::Splat(27)));
        const Vector v33 = Vector::FusedMultiplyAdd(v30 * Vector::Splat(9), v30, Vector::Splat(27));
        const Vector v34 = (v32 / v33);
        const Vector v35 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v34));
        const Vector v36 = (snapshot.m_radius * v20);
        const Vector v37 = Math4096::Sin2pi(v25);
        const Vector v38 = (v36 * v37);
        const Vector v39 = (v3 * snapshot.m_centerY);
        const Vector v40 = (v38 + v39);
        const Vector v41 = (v40 * v40);
        const Vector v42 = (v40 * (v41 + Vector::Splat(27)));
        const Vector v43 = Vector::FusedMultiplyAdd(v40 * Vector::Splat(9), v40, Vector::Splat(27));
        const Vector v44 = (v42 / v43);
        const Vector v45 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v44));
        Output output;
        output.m_x = v35;
        output.m_y = v45;
        return output;
    }

};
