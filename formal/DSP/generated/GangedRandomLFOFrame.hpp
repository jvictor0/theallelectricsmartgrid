#pragma once

// Generated from DSP.GangedRandomLFO.renewFrame. Do not edit.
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
struct GangedRandomLFOFrame
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    static_assert(std::numeric_limits<std::size_t>::digits >= 64);

    struct Input
    {
        double m_period;
    };

    template<typename State, typename InputView>
    static bool Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v0 = state.m_source;
        const Vector v1 = state.m_target;
        const Vector v2 = state.m_shape;
        const WideVector v3 = state.m_waitingSamples;
        const WideVector v4 = state.m_movingIncrement;
        const Vector v6 = state.m_frameEnd;
        const size_t v10 = state.m_frameStartSamples;
        const double v11 = state.m_roundSamples;
        const bool v13 = state.m_hasRound;
        const size_t v14 = (static_cast<size_t>(v10) + static_cast<size_t>(32));
        const double v15 = (1.0 / input.m_period);
        const bool v16 = (v14 < 9007199254740961);
        bool v43;
        if (v16)
        {
            const bool v17 = (v13 == true);
            bool v42;
            if (v17)
            {
                const double v18 = static_cast<double>(v14);
                const bool v19 = (v18 < v11);
                bool v41;
                if (v19)
                {
                    const size_t v20 = (static_cast<size_t>(v14) + static_cast<size_t>(32));
                    const WideVector v21 = WideVector::Splat(static_cast<double>(v20));
                    const WideVector v22 = (v21 - v3);
                    const WideVector v23 = WideVector::IfLess(v22, WideVector::Splat(0.0), WideVector::Splat(0.0), v22);
                    const WideVector v24 = (v23 * v4);
                    const WideVector v25 = WideVector::IfLess(WideVector::Splat(1.0), v24, WideVector::Splat(1.0), v24);
                    const Vector v26 = v25.template Convert<Number>();
                    const Vector v27 = (v26 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v28 = Math4096::Cos2pi(v27);
                    const Vector v29 = (v28 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
                    const Vector v30 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)) - v29);
                    const Vector v31 = (v2 * v30);
                    const Vector v32 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v2);
                    const Vector v33 = (v32 * v26);
                    const Vector v34 = (v31 + v33);
                    const Vector v35 = (v1 * v34);
                    const Vector v36 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v34);
                    const Vector v37 = (v0 * v36);
                    const Vector v38 = (v35 + v37);
                    const Vector v39 = (v38 - v6);
                    const size_t v40 = 0;
                    state.m_frameStart = v6;
                    state.m_frameEnd = v38;
                    state.m_frameDelta = v39;
                    state.m_framePosition = v40;
                    state.m_frameStartSamples = v14;
                    state.m_sampleRate = v15;
                    v41 = false;
                }
                else
                {
                    state.m_sampleRate = v15;
                    v41 = true;
                }

                v42 = v41;
            }
            else
            {
                state.m_sampleRate = v15;
                v42 = true;
            }

            v43 = v42;
        }
        else
        {
            state.m_sampleRate = v15;
            v43 = true;
        }

        return v43;
    }

};
