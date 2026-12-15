#pragma once

// Generated from DSP.SourceMixer.initBank. Do not edit.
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
struct SourceMixerInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_minCutoff;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        struct loop_v0_Type
        {
        };

        [[maybe_unused]] loop_v0_Type loop_v0;
        for (std::size_t v1 = 0; v1 < 4; ++v1)
        {
            const Vector v2 = input.m_minCutoff;
            const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            const Vector v4 = input.m_minCutoff;
            const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            state.m_processor.m_sources[v1].m_state.m_minimum = v2;
            state.m_processor.m_sources[v1].m_state.m_highPass.m_previous = v3;
            state.m_processor.m_sources[v1].m_state.m_highPass.m_mapped = v4;
            state.m_processor.m_sources[v1].m_state.m_lowPass.m_previous = v5;
            state.m_processor.m_sources[v1].m_state.m_lowPass.m_mapped = v6;
            const Vector v7 = Math4096::TanPi(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56)));
            const Vector v13 = (v7 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v14 = Vector::FusedMultiplyAdd(v7, v13, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v15 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v14);
            const Vector v17 = (v7 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v18 = Vector::FusedMultiplyAdd(v7, v17, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v19 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v18);
            const Vector v20 = (v7 * v19);
            const Vector v21 = (v7 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v22 = Vector::FusedMultiplyAdd(v7, v21, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v23 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v22);
            const Vector v24 = (v7 * v23);
            const Vector v25 = (v7 * v24);
            const Vector v34 = Math4096::TanPi(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xcccccdp-27f : 0x1999999999999ap-56)));
            const Vector v40 = (v34 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v41 = Vector::FusedMultiplyAdd(v34, v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v42 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v41);
            const Vector v44 = (v34 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v45 = Vector::FusedMultiplyAdd(v34, v44, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v46 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v45);
            const Vector v47 = (v34 * v46);
            const Vector v48 = (v34 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v49 = Vector::FusedMultiplyAdd(v34, v48, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v50 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v49);
            const Vector v51 = (v34 * v50);
            const Vector v52 = (v34 * v51);
            const Vector v61 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
            const Vector v62 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51));
            const Vector v63 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            const Vector v64 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
            const Vector v65 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            const Vector v66 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
            const Vector v67 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            const Vector v68 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
            state.m_processor.m_sources[v1].m_state.m_strip.m_highPass.m_k = v61;
            state.m_processor.m_sources[v1].m_state.m_strip.m_highPass.m_a1 = v15;
            state.m_processor.m_sources[v1].m_state.m_strip.m_highPass.m_a2 = v20;
            state.m_processor.m_sources[v1].m_state.m_strip.m_highPass.m_a3 = v25;
            state.m_processor.m_sources[v1].m_state.m_strip.m_lowPass.m_k = v62;
            state.m_processor.m_sources[v1].m_state.m_strip.m_lowPass.m_a1 = v42;
            state.m_processor.m_sources[v1].m_state.m_strip.m_lowPass.m_a2 = v47;
            state.m_processor.m_sources[v1].m_state.m_strip.m_lowPass.m_a3 = v52;
            state.m_processor.m_sources[v1].m_state.m_strip.m_highQ.m_previous = v63;
            state.m_processor.m_sources[v1].m_state.m_strip.m_highQ.m_mapped = v64;
            state.m_processor.m_sources[v1].m_state.m_strip.m_lowQ.m_previous = v65;
            state.m_processor.m_sources[v1].m_state.m_strip.m_lowQ.m_mapped = v66;
            state.m_processor.m_sources[v1].m_state.m_strip.m_gain.m_previous = v67;
            state.m_processor.m_sources[v1].m_state.m_strip.m_gain.m_mapped = v68;
        }

    }

};
