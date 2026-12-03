#pragma once

// Generated from DSP.SubOscillator.process. Do not edit.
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
struct SubOscillatorVoice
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
                struct
                {
                    Vector m_alpha;
                    Vector m_output;
                    Vector m_prevInput;
                } m_dcBlocker;

            } m_wavefolder;

            WideVector m_envelope;
        } m_core;

        struct
        {
            std::array<std::tuple<float, float>, 1792> m_segments;
        } m_table;

    };

    struct Input
    {
        Vector m_sine;
        Vector m_gain;
        Vector m_drive;
        Vector m_shape;
        Vector m_running;
        Vector m_ampEnvelope;
        Vector m_samplePeriod;
        Vector m_riseSeconds;
        Vector m_fallSeconds;
        Vector m_frequencyGain;
        Vector m_volume;
        Vector m_voiceGain;
    };

    struct Output
    {
        Vector m_modulation;
        Vector m_audio;
    };

    template<typename State, typename InputView>
    static Output Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v5 = (input.m_drive * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v6 = v5.Floor();
        const Vector v7 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v6, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v6);
        const Vector v8 = (input.m_drive * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v9 = (v8 - v7);
        const Vector v10 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v11 = v10.Floor();
        const Vector v12 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v11);
        const Vector v13 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v14 = (v13 - v12);
        const MultiChannelNumber<std::uint32_t, Size> v15 = v7.template Convert<std::uint32_t>();
        const MultiChannelNumber<std::uint32_t, Size> v16 = v12.template Convert<std::uint32_t>();
        Vector v17{};
        Vector v18{};
        Vector v19{};
        Vector v20{};
        for (std::size_t v21 = 0; v21 < Size; ++v21)
        {
            const size_t v22 = (static_cast<size_t>(v16[v21]) + static_cast<size_t>(1));
            const size_t v23 = (static_cast<size_t>(v15[v21]) * static_cast<size_t>(7));
            const size_t v24 = (static_cast<size_t>(v23) + static_cast<size_t>(v16[v21]));
            const float v25 = std::get<0>(state.m_table.m_segments[v24]);
            const float v26 = std::get<1>(state.m_table.m_segments[v24]);
            const size_t v27 = (static_cast<size_t>(v15[v21]) * static_cast<size_t>(7));
            const size_t v28 = (static_cast<size_t>(v27) + static_cast<size_t>(v22));
            const float v29 = std::get<0>(state.m_table.m_segments[v28]);
            const float v30 = std::get<1>(state.m_table.m_segments[v28]);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v17[v21] = v25;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v18[v21] = v26;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v19[v21] = v29;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v20[v21] = v30;
        }

        const Vector v31 = Vector::FusedMultiplyAdd(v9, v18, v17);
        const Vector v32 = Vector::FusedMultiplyAdd(v9, v20, v19);
        const Vector v33 = (v32 - v31);
        const Vector v34 = (v14 * v33);
        const Vector v35 = (v31 + v34);
        const Vector v36 = (input.m_sine * input.m_gain);
        const Vector v37 = (v36 * v36);
        const Vector v38 = (v36 * (v37 + Vector::Splat(27)));
        const Vector v39 = Vector::FusedMultiplyAdd(v36 * Vector::Splat(9), v36, Vector::Splat(27));
        const Vector v40 = (v38 / v39);
        const Vector v41 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v40));
        const Vector v42 = (v36 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa2f983p-26f : 0x145f306dc9c883p-55)));
        const Vector v43 = Math4096::Sin2pi(v42);
        const Vector v47 = (v41 * v41);
        const Vector v50 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v47);
        const Vector v51 = (v41 * v50);
        const Vector v52 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v41, v51);
        const Vector v53 = (v41 * v41);
        const Vector v56 = (v53 * v43);
        const Vector v57 = (v41 - v56);
        const Vector v58 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v52, v57);
        const Vector v60 = (v43 * v43);
        const Vector v61 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v60);
        const Vector v62 = (v41 * v61);
        const Vector v64 = (v43 * v43);
        const Vector v66 = (v64 * v43);
        const Vector v67 = (v41 - v66);
        const Vector v68 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v62, v67);
        const Vector v70 = (v43 * v43);
        const Vector v71 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v70);
        const Vector v72 = (v43 * v71);
        const Vector v73 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v68, v72);
        const Vector v74 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v58, v73);
        const Vector v75 = (v41 * v41);
        const Vector v78 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v75);
        const Vector v79 = (v41 * v78);
        const Vector v80 = (v41 * v41);
        const Vector v83 = (v80 * v43);
        const Vector v84 = (v41 - v83);
        const Vector v85 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v79, v84);
        const Vector v87 = (v43 * v43);
        const Vector v88 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v87);
        const Vector v89 = (v41 * v88);
        const Vector v90 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v85, v89);
        const Vector v92 = (v43 * v43);
        const Vector v94 = (v92 * v43);
        const Vector v95 = (v41 - v94);
        const Vector v97 = (v43 * v43);
        const Vector v98 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v97);
        const Vector v99 = (v43 * v98);
        const Vector v100 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v95, v99);
        const Vector v104 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v100, v43);
        const Vector v105 = Vector::IfLess(v12, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v90, v104);
        const Vector v106 = (v105 - v74);
        const Vector v107 = (v14 * v106);
        const Vector v108 = (v74 + v107);
        const Vector v109 = (v35 * input.m_sine);
        const Vector v110 = (v108 - v109);
        const Vector v111 = (input.m_sine + v110);
        const Vector v112 = state.m_core.m_wavefolder.m_dcBlocker.m_alpha;
        const Vector v113 = state.m_core.m_wavefolder.m_dcBlocker.m_output;
        const Vector v114 = state.m_core.m_wavefolder.m_dcBlocker.m_prevInput;
        const Vector v115 = (v113 + v111);
        const Vector v116 = (v115 - v114);
        const Vector v117 = (v112 * v116);
        state.m_core.m_wavefolder.m_dcBlocker.m_output = v117;
        state.m_core.m_wavefolder.m_dcBlocker.m_prevInput = v111;
        const Vector v118 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), input.m_running, input.m_ampEnvelope, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const WideVector v119 = v118.template Convert<double>();
        const WideVector v123 = state.m_core.m_envelope;
        const Vector v124 = (input.m_samplePeriod / input.m_riseSeconds);
        const Vector v125 = (input.m_samplePeriod / input.m_fallSeconds);
        const Vector v127 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v124);
        const Vector v128 = (v127 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
        const Vector v129 = (v128 * v124);
        const Vector v130 = (v129 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v131 = (v130 * v124);
        const Vector v132 = (v131 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v133 = (v124 * v132);
        const WideVector v134 = v133.template Convert<double>();
        const Vector v136 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xaaaaabp-28f : -0x15555555555555p-57)) * v125);
        const Vector v137 = (v136 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xaaaaabp-26f : 0x15555555555555p-55)));
        const Vector v138 = (v137 * v125);
        const Vector v139 = (v138 - Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v140 = (v139 * v125);
        const Vector v141 = (v140 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v142 = (v125 * v141);
        const WideVector v143 = v142.template Convert<double>();
        const WideVector v144 = WideVector::IfLess(v123, v119, v134, v143);
        const WideVector v145 = (v119 - v123);
        const WideVector v146 = (v144 * v145);
        const WideVector v147 = (v123 + v146);
        state.m_core.m_envelope = v147;
        const Vector v148 = v147.template Convert<Number>();
        const Vector v149 = (v117 * v148);
        const Vector v150 = (input.m_frequencyGain * v149);
        const Vector v151 = (v150 * input.m_volume);
        const Vector v152 = (v151 * input.m_voiceGain);
        Output output;
        output.m_modulation = v149;
        output.m_audio = v152;
        return output;
    }

};
