#pragma once

// Generated from DSP.SquiggleBoyQuadReverb.Runtime.initializeSample. Do not edit.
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

#include "CircularBuffer.hpp"
#include "WanderingRandomLFO.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct SquiggleBoyQuadReverbInitEverySample
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        struct
        {
            Vector m_delaySamples;
            Vector m_feedback;
            Vector m_dampingBase;
            Vector m_dampingWidth;
            Vector m_saturatorGain;
        } m_spec;

        std::uint64_t m_seedBase;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        state.m_diffusion.m_fst.m_history.Clear();
        const std::uint64_t v0 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v1 = (static_cast<std::uint64_t>(1ULL) + v0);
        const std::uint64_t v2 = (input.m_seedBase + v1);
        state.m_diffusion.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v2);
        const std::uint64_t v3 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v4 = (static_cast<std::uint64_t>(1ULL) + v3);
        const std::uint64_t v5 = (input.m_seedBase + v4);
        state.m_diffusion.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v5);
        const std::uint64_t v6 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v7 = (static_cast<std::uint64_t>(1ULL) + v6);
        const std::uint64_t v8 = (input.m_seedBase + v7);
        state.m_diffusion.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v8);
        const std::uint64_t v9 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v10 = (static_cast<std::uint64_t>(1ULL) + v9);
        const std::uint64_t v11 = (input.m_seedBase + v10);
        state.m_diffusion.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v11);
        state.m_diffusion.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v12 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v13 = (static_cast<std::uint64_t>(2ULL) + v12);
        const std::uint64_t v14 = (input.m_seedBase + v13);
        state.m_diffusion.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v14);
        const std::uint64_t v15 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v16 = (static_cast<std::uint64_t>(2ULL) + v15);
        const std::uint64_t v17 = (input.m_seedBase + v16);
        state.m_diffusion.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v17);
        const std::uint64_t v18 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v19 = (static_cast<std::uint64_t>(2ULL) + v18);
        const std::uint64_t v20 = (input.m_seedBase + v19);
        state.m_diffusion.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v20);
        const std::uint64_t v21 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v22 = (static_cast<std::uint64_t>(2ULL) + v21);
        const std::uint64_t v23 = (input.m_seedBase + v22);
        state.m_diffusion.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v23);
        state.m_diffusion.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v24 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v25 = (static_cast<std::uint64_t>(3ULL) + v24);
        const std::uint64_t v26 = (input.m_seedBase + v25);
        state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v26);
        const std::uint64_t v27 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v28 = (static_cast<std::uint64_t>(3ULL) + v27);
        const std::uint64_t v29 = (input.m_seedBase + v28);
        state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v29);
        const std::uint64_t v30 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v31 = (static_cast<std::uint64_t>(3ULL) + v30);
        const std::uint64_t v32 = (input.m_seedBase + v31);
        state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v32);
        const std::uint64_t v33 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v34 = (static_cast<std::uint64_t>(3ULL) + v33);
        const std::uint64_t v35 = (input.m_seedBase + v34);
        state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v35);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v36 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v37 = (static_cast<std::uint64_t>(4ULL) + v36);
        const std::uint64_t v38 = (input.m_seedBase + v37);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v38);
        const std::uint64_t v39 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v40 = (static_cast<std::uint64_t>(4ULL) + v39);
        const std::uint64_t v41 = (input.m_seedBase + v40);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v41);
        const std::uint64_t v42 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v43 = (static_cast<std::uint64_t>(4ULL) + v42);
        const std::uint64_t v44 = (input.m_seedBase + v43);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v44);
        const std::uint64_t v45 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v46 = (static_cast<std::uint64_t>(4ULL) + v45);
        const std::uint64_t v47 = (input.m_seedBase + v46);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v47);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v48 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v49 = (static_cast<std::uint64_t>(5ULL) + v48);
        const std::uint64_t v50 = (input.m_seedBase + v49);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v50);
        const std::uint64_t v51 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v52 = (static_cast<std::uint64_t>(5ULL) + v51);
        const std::uint64_t v53 = (input.m_seedBase + v52);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v53);
        const std::uint64_t v54 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v55 = (static_cast<std::uint64_t>(5ULL) + v54);
        const std::uint64_t v56 = (input.m_seedBase + v55);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v56);
        const std::uint64_t v57 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v58 = (static_cast<std::uint64_t>(5ULL) + v57);
        const std::uint64_t v59 = (input.m_seedBase + v58);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v59);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v60 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v61 = (static_cast<std::uint64_t>(6ULL) + v60);
        const std::uint64_t v62 = (input.m_seedBase + v61);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v62);
        const std::uint64_t v63 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v64 = (static_cast<std::uint64_t>(6ULL) + v63);
        const std::uint64_t v65 = (input.m_seedBase + v64);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v65);
        const std::uint64_t v66 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v67 = (static_cast<std::uint64_t>(6ULL) + v66);
        const std::uint64_t v68 = (input.m_seedBase + v67);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v68);
        const std::uint64_t v69 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v70 = (static_cast<std::uint64_t>(6ULL) + v69);
        const std::uint64_t v71 = (input.m_seedBase + v70);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v71);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v72 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v73 = (static_cast<std::uint64_t>(7ULL) + v72);
        const std::uint64_t v74 = (input.m_seedBase + v73);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v74);
        const std::uint64_t v75 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v76 = (static_cast<std::uint64_t>(7ULL) + v75);
        const std::uint64_t v77 = (input.m_seedBase + v76);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v77);
        const std::uint64_t v78 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v79 = (static_cast<std::uint64_t>(7ULL) + v78);
        const std::uint64_t v80 = (input.m_seedBase + v79);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v80);
        const std::uint64_t v81 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v82 = (static_cast<std::uint64_t>(7ULL) + v81);
        const std::uint64_t v83 = (input.m_seedBase + v82);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v83);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v84 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v85 = (static_cast<std::uint64_t>(8ULL) + v84);
        const std::uint64_t v86 = (input.m_seedBase + v85);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v86);
        const std::uint64_t v87 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v88 = (static_cast<std::uint64_t>(8ULL) + v87);
        const std::uint64_t v89 = (input.m_seedBase + v88);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v89);
        const std::uint64_t v90 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v91 = (static_cast<std::uint64_t>(8ULL) + v90);
        const std::uint64_t v92 = (input.m_seedBase + v91);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v92);
        const std::uint64_t v93 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v94 = (static_cast<std::uint64_t>(8ULL) + v93);
        const std::uint64_t v95 = (input.m_seedBase + v94);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v95);
        state.m_delay.Clear();
        state.m_first.m_history.Clear();
        const std::uint64_t v96 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v97 = (static_cast<std::uint64_t>(9ULL) + v96);
        const std::uint64_t v98 = (input.m_seedBase + v97);
        state.m_first.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v98);
        const std::uint64_t v99 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v100 = (static_cast<std::uint64_t>(9ULL) + v99);
        const std::uint64_t v101 = (input.m_seedBase + v100);
        state.m_first.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v101);
        const std::uint64_t v102 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v103 = (static_cast<std::uint64_t>(9ULL) + v102);
        const std::uint64_t v104 = (input.m_seedBase + v103);
        state.m_first.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v104);
        const std::uint64_t v105 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v106 = (static_cast<std::uint64_t>(9ULL) + v105);
        const std::uint64_t v107 = (input.m_seedBase + v106);
        state.m_first.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v107);
        state.m_second.m_history.Clear();
        const std::uint64_t v108 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v109 = (static_cast<std::uint64_t>(10ULL) + v108);
        const std::uint64_t v110 = (input.m_seedBase + v109);
        state.m_second.m_clock.m_lane0.Initialize(0x1d4c0000000000p-32, v110);
        const std::uint64_t v111 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v112 = (static_cast<std::uint64_t>(10ULL) + v111);
        const std::uint64_t v113 = (input.m_seedBase + v112);
        state.m_second.m_clock.m_lane1.Initialize(0x1d4c0000000000p-32, v113);
        const std::uint64_t v114 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v115 = (static_cast<std::uint64_t>(10ULL) + v114);
        const std::uint64_t v116 = (input.m_seedBase + v115);
        state.m_second.m_clock.m_lane2.Initialize(0x1d4c0000000000p-32, v116);
        const std::uint64_t v117 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v118 = (static_cast<std::uint64_t>(10ULL) + v117);
        const std::uint64_t v119 = (input.m_seedBase + v118);
        state.m_second.m_clock.m_lane3.Initialize(0x1d4c0000000000p-32, v119);
        const Vector v120 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_wet = v120;
        const Vector v121 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v122 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v123 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v124 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v125 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v126 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_damping.m_filter.m_highPass.m_lowPass.m_G = v121;
        state.m_damping.m_filter.m_highPass.m_lowPass.m_s = v122;
        state.m_damping.m_filter.m_lowPass.m_G = v123;
        state.m_damping.m_filter.m_lowPass.m_s = v124;
        state.m_damping.m_snapshot.m_highPass.m_g = v125;
        state.m_damping.m_snapshot.m_lowPass.m_g = v126;
        const Vector v127 = input.m_spec.m_delaySamples;
        const Vector v128 = input.m_spec.m_feedback;
        const Vector v129 = input.m_spec.m_saturatorGain;
        state.m_settings.m_delaySamples = v127;
        state.m_settings.m_feedback = v128;
        state.m_settings.m_saturatorGain = v129;
        const Vector v130 = Vector::IfLess(input.m_spec.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_spec.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v131 = Math4096::TanPi(v130);
        const Vector v132 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v131);
        const Vector v133 = (v131 / v132);
        const Vector v134 = (input.m_spec.m_dampingBase * input.m_spec.m_dampingWidth);
        const Vector v135 = (input.m_spec.m_dampingBase * input.m_spec.m_dampingWidth);
        const Vector v136 = Vector::IfLess(v134, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v135, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v137 = Math4096::TanPi(v136);
        const Vector v138 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v137);
        const Vector v139 = (v137 / v138);
        state.m_damping.m_filter.m_highPass.m_lowPass.m_G = v133;
        state.m_damping.m_filter.m_lowPass.m_G = v139;
        state.m_damping.m_snapshot.m_highPass.m_g = v131;
        state.m_damping.m_snapshot.m_lowPass.m_g = v137;
    }

};
