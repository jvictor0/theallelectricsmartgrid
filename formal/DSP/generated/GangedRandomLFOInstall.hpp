#pragma once

// Generated from DSP.GangedRandomLFO.install. Do not edit.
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
struct GangedRandomLFOInstall
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        Vector m_source;
        Vector m_target;
        Vector m_shape;
        WideVector m_waitingSamples;
        WideVector m_movingIncrement;
        size_t m_frameStartSamples;
        size_t m_position;
        double m_roundSamples;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const WideVector v14 = WideVector::Splat(static_cast<double>(input.m_frameStartSamples));
        const WideVector v15 = (v14 - input.m_waitingSamples);
        const WideVector v16 = WideVector::IfLess(v15, WideVector::Splat(0.0), WideVector::Splat(0.0), v15);
        const WideVector v17 = (v16 * input.m_movingIncrement);
        const WideVector v18 = WideVector::IfLess(WideVector::Splat(1.0), v17, WideVector::Splat(1.0), v17);
        const Vector v19 = v18.template Convert<Number>();
        const Vector v20 = (v19 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v21 = Math4096::Cos2pi(v20);
        const Vector v22 = (v21 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v23 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v22);
        const Vector v24 = (input.m_shape * v23);
        const Vector v25 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_shape);
        const Vector v26 = (v25 * v19);
        const Vector v27 = (v24 + v26);
        const Vector v28 = (input.m_target * v27);
        const Vector v29 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v27);
        const Vector v30 = (input.m_source * v29);
        const Vector v31 = (v28 + v30);
        const size_t v32 = (static_cast<size_t>(input.m_frameStartSamples) + static_cast<size_t>(32));
        const WideVector v33 = WideVector::Splat(static_cast<double>(v32));
        const WideVector v34 = (v33 - input.m_waitingSamples);
        const WideVector v35 = WideVector::IfLess(v34, WideVector::Splat(0.0), WideVector::Splat(0.0), v34);
        const WideVector v36 = (v35 * input.m_movingIncrement);
        const WideVector v37 = WideVector::IfLess(WideVector::Splat(1.0), v36, WideVector::Splat(1.0), v36);
        const Vector v38 = v37.template Convert<Number>();
        const Vector v39 = (v38 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v40 = Math4096::Cos2pi(v39);
        const Vector v41 = (v40 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v41);
        const Vector v43 = (input.m_shape * v42);
        const Vector v44 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - input.m_shape);
        const Vector v45 = (v44 * v38);
        const Vector v46 = (v43 + v45);
        const Vector v47 = (input.m_target * v46);
        const Vector v48 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v46);
        const Vector v49 = (input.m_source * v48);
        const Vector v50 = (v47 + v49);
        const Vector v51 = (v50 - v31);
        const Vector v52 = input.m_source;
        const Vector v53 = input.m_target;
        const Vector v54 = input.m_shape;
        const WideVector v55 = input.m_waitingSamples;
        const WideVector v56 = input.m_movingIncrement;
        const size_t v57 = input.m_position;
        const size_t v58 = input.m_frameStartSamples;
        const double v59 = input.m_roundSamples;
        const bool v60 = true;
        state.m_source = v52;
        state.m_target = v53;
        state.m_shape = v54;
        state.m_waitingSamples = v55;
        state.m_movingIncrement = v56;
        state.m_frameStart = v31;
        state.m_frameEnd = v50;
        state.m_frameDelta = v51;
        state.m_output = v31;
        state.m_framePosition = v57;
        state.m_frameStartSamples = v58;
        state.m_roundSamples = v59;
        state.m_hasRound = v60;
    }

};
