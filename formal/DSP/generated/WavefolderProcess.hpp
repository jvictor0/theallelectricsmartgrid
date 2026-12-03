#pragma once

// Generated from DSP.Wavefolder.processTable. Do not edit.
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
struct WavefolderProcess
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
                Vector m_alpha;
                Vector m_output;
                Vector m_prevInput;
            } m_dcBlocker;

        } m_core;

        struct
        {
            std::array<std::tuple<float, float>, 1792> m_segments;
        } m_table;

    };

    struct Input
    {
        Vector m_sample;
        Vector m_gain;
        Vector m_drive;
        Vector m_shape;
    };

    template<typename State, typename InputView>
    static Vector Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v4 = (input.m_drive * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v5 = v4.Floor();
        const Vector v6 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v5, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff0000p-16f : 0x1fe00000000000p-45)), v5);
        const Vector v7 = (input.m_drive * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44)));
        const Vector v8 = (v7 - v6);
        const Vector v9 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v10 = v9.Floor();
        const Vector v11 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v10, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v10);
        const Vector v12 = (input.m_shape * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-21f : 0x18000000000000p-50)));
        const Vector v13 = (v12 - v11);
        const MultiChannelNumber<std::uint32_t, Size> v14 = v6.template Convert<std::uint32_t>();
        const MultiChannelNumber<std::uint32_t, Size> v15 = v11.template Convert<std::uint32_t>();
        Vector v16{};
        Vector v17{};
        Vector v18{};
        Vector v19{};
        for (std::size_t v20 = 0; v20 < Size; ++v20)
        {
            const size_t v21 = (static_cast<size_t>(v15[v20]) + static_cast<size_t>(1));
            const size_t v22 = (static_cast<size_t>(v14[v20]) * static_cast<size_t>(7));
            const size_t v23 = (static_cast<size_t>(v22) + static_cast<size_t>(v15[v20]));
            const float v24 = std::get<0>(state.m_table.m_segments[v23]);
            const float v25 = std::get<1>(state.m_table.m_segments[v23]);
            const size_t v26 = (static_cast<size_t>(v14[v20]) * static_cast<size_t>(7));
            const size_t v27 = (static_cast<size_t>(v26) + static_cast<size_t>(v21));
            const float v28 = std::get<0>(state.m_table.m_segments[v27]);
            const float v29 = std::get<1>(state.m_table.m_segments[v27]);
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v16[v20] = v24;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v17[v20] = v25;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v18[v20] = v28;
            static_assert(std::is_same_v<Number, float>, "packed lanes must match the scalar precision");
            v19[v20] = v29;
        }

        const Vector v30 = Vector::FusedMultiplyAdd(v8, v17, v16);
        const Vector v31 = Vector::FusedMultiplyAdd(v8, v19, v18);
        const Vector v32 = (v31 - v30);
        const Vector v33 = (v13 * v32);
        const Vector v34 = (v30 + v33);
        const Vector v35 = (input.m_sample * input.m_gain);
        const Vector v36 = (v35 * v35);
        const Vector v37 = (v35 * (v36 + Vector::Splat(27)));
        const Vector v38 = Vector::FusedMultiplyAdd(v35 * Vector::Splat(9), v35, Vector::Splat(27));
        const Vector v39 = (v37 / v38);
        const Vector v40 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v39));
        const Vector v41 = (v35 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa2f983p-26f : 0x145f306dc9c883p-55)));
        const Vector v42 = Math4096::Sin2pi(v41);
        const Vector v46 = (v40 * v40);
        const Vector v49 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v46);
        const Vector v50 = (v40 * v49);
        const Vector v51 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v40, v50);
        const Vector v52 = (v40 * v40);
        const Vector v55 = (v52 * v42);
        const Vector v56 = (v40 - v55);
        const Vector v57 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v51, v56);
        const Vector v59 = (v42 * v42);
        const Vector v60 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v59);
        const Vector v61 = (v40 * v60);
        const Vector v63 = (v42 * v42);
        const Vector v65 = (v63 * v42);
        const Vector v66 = (v40 - v65);
        const Vector v67 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v61, v66);
        const Vector v69 = (v42 * v42);
        const Vector v70 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v69);
        const Vector v71 = (v42 * v70);
        const Vector v72 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v67, v71);
        const Vector v73 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v57, v72);
        const Vector v74 = (v40 * v40);
        const Vector v77 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v74);
        const Vector v78 = (v40 * v77);
        const Vector v79 = (v40 * v40);
        const Vector v82 = (v79 * v42);
        const Vector v83 = (v40 - v82);
        const Vector v84 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v78, v83);
        const Vector v86 = (v42 * v42);
        const Vector v87 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v86);
        const Vector v88 = (v40 * v87);
        const Vector v89 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v84, v88);
        const Vector v91 = (v42 * v42);
        const Vector v93 = (v91 * v42);
        const Vector v94 = (v40 - v93);
        const Vector v96 = (v42 * v42);
        const Vector v97 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v96);
        const Vector v98 = (v42 * v97);
        const Vector v99 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)), v94, v98);
        const Vector v103 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa00000p-21f : 0x14000000000000p-50)), v99, v42);
        const Vector v104 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v89, v103);
        const Vector v105 = (v104 - v73);
        const Vector v106 = (v13 * v105);
        const Vector v107 = (v73 + v106);
        const Vector v108 = (v34 * input.m_sample);
        const Vector v109 = (v107 - v108);
        const Vector v110 = (input.m_sample + v109);
        const Vector v111 = state.m_core.m_dcBlocker.m_alpha;
        const Vector v112 = state.m_core.m_dcBlocker.m_output;
        const Vector v113 = state.m_core.m_dcBlocker.m_prevInput;
        const Vector v114 = (v112 + v110);
        const Vector v115 = (v114 - v113);
        const Vector v116 = (v111 * v115);
        state.m_core.m_dcBlocker.m_output = v116;
        state.m_core.m_dcBlocker.m_prevInput = v110;
        return v116;
    }

};
