#pragma once

// Generated from DSP.SquiggleBoyQuadReverb.Runtime.initializeFramed64. Do not edit.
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
#include "WanderingRandomLFOFramedInit64.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct SquiggleBoyQuadReverbInitFramed64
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
        WanderingRandomLFOFramedInit64::Input v3;
        v3.m_lambdaSamples = 0x1d4c0000000000p-32;
        v3.m_seed = v2;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_fst.m_clock.m_lane0, v3);
        const std::uint64_t v4 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v5 = (static_cast<std::uint64_t>(1ULL) + v4);
        const std::uint64_t v6 = (input.m_seedBase + v5);
        WanderingRandomLFOFramedInit64::Input v7;
        v7.m_lambdaSamples = 0x1d4c0000000000p-32;
        v7.m_seed = v6;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_fst.m_clock.m_lane1, v7);
        const std::uint64_t v8 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v9 = (static_cast<std::uint64_t>(1ULL) + v8);
        const std::uint64_t v10 = (input.m_seedBase + v9);
        WanderingRandomLFOFramedInit64::Input v11;
        v11.m_lambdaSamples = 0x1d4c0000000000p-32;
        v11.m_seed = v10;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_fst.m_clock.m_lane2, v11);
        const std::uint64_t v12 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v13 = (static_cast<std::uint64_t>(1ULL) + v12);
        const std::uint64_t v14 = (input.m_seedBase + v13);
        WanderingRandomLFOFramedInit64::Input v15;
        v15.m_lambdaSamples = 0x1d4c0000000000p-32;
        v15.m_seed = v14;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_fst.m_clock.m_lane3, v15);
        state.m_diffusion.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v16 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v17 = (static_cast<std::uint64_t>(2ULL) + v16);
        const std::uint64_t v18 = (input.m_seedBase + v17);
        WanderingRandomLFOFramedInit64::Input v19;
        v19.m_lambdaSamples = 0x1d4c0000000000p-32;
        v19.m_seed = v18;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane0, v19);
        const std::uint64_t v20 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v21 = (static_cast<std::uint64_t>(2ULL) + v20);
        const std::uint64_t v22 = (input.m_seedBase + v21);
        WanderingRandomLFOFramedInit64::Input v23;
        v23.m_lambdaSamples = 0x1d4c0000000000p-32;
        v23.m_seed = v22;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane1, v23);
        const std::uint64_t v24 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v25 = (static_cast<std::uint64_t>(2ULL) + v24);
        const std::uint64_t v26 = (input.m_seedBase + v25);
        WanderingRandomLFOFramedInit64::Input v27;
        v27.m_lambdaSamples = 0x1d4c0000000000p-32;
        v27.m_seed = v26;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane2, v27);
        const std::uint64_t v28 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v29 = (static_cast<std::uint64_t>(2ULL) + v28);
        const std::uint64_t v30 = (input.m_seedBase + v29);
        WanderingRandomLFOFramedInit64::Input v31;
        v31.m_lambdaSamples = 0x1d4c0000000000p-32;
        v31.m_seed = v30;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane3, v31);
        state.m_diffusion.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v32 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v33 = (static_cast<std::uint64_t>(3ULL) + v32);
        const std::uint64_t v34 = (input.m_seedBase + v33);
        WanderingRandomLFOFramedInit64::Input v35;
        v35.m_lambdaSamples = 0x1d4c0000000000p-32;
        v35.m_seed = v34;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane0, v35);
        const std::uint64_t v36 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v37 = (static_cast<std::uint64_t>(3ULL) + v36);
        const std::uint64_t v38 = (input.m_seedBase + v37);
        WanderingRandomLFOFramedInit64::Input v39;
        v39.m_lambdaSamples = 0x1d4c0000000000p-32;
        v39.m_seed = v38;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane1, v39);
        const std::uint64_t v40 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v41 = (static_cast<std::uint64_t>(3ULL) + v40);
        const std::uint64_t v42 = (input.m_seedBase + v41);
        WanderingRandomLFOFramedInit64::Input v43;
        v43.m_lambdaSamples = 0x1d4c0000000000p-32;
        v43.m_seed = v42;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane2, v43);
        const std::uint64_t v44 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v45 = (static_cast<std::uint64_t>(3ULL) + v44);
        const std::uint64_t v46 = (input.m_seedBase + v45);
        WanderingRandomLFOFramedInit64::Input v47;
        v47.m_lambdaSamples = 0x1d4c0000000000p-32;
        v47.m_seed = v46;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane3, v47);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v48 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v49 = (static_cast<std::uint64_t>(4ULL) + v48);
        const std::uint64_t v50 = (input.m_seedBase + v49);
        WanderingRandomLFOFramedInit64::Input v51;
        v51.m_lambdaSamples = 0x1d4c0000000000p-32;
        v51.m_seed = v50;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v51);
        const std::uint64_t v52 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v53 = (static_cast<std::uint64_t>(4ULL) + v52);
        const std::uint64_t v54 = (input.m_seedBase + v53);
        WanderingRandomLFOFramedInit64::Input v55;
        v55.m_lambdaSamples = 0x1d4c0000000000p-32;
        v55.m_seed = v54;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v55);
        const std::uint64_t v56 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v57 = (static_cast<std::uint64_t>(4ULL) + v56);
        const std::uint64_t v58 = (input.m_seedBase + v57);
        WanderingRandomLFOFramedInit64::Input v59;
        v59.m_lambdaSamples = 0x1d4c0000000000p-32;
        v59.m_seed = v58;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v59);
        const std::uint64_t v60 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v61 = (static_cast<std::uint64_t>(4ULL) + v60);
        const std::uint64_t v62 = (input.m_seedBase + v61);
        WanderingRandomLFOFramedInit64::Input v63;
        v63.m_lambdaSamples = 0x1d4c0000000000p-32;
        v63.m_seed = v62;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v63);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v64 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v65 = (static_cast<std::uint64_t>(5ULL) + v64);
        const std::uint64_t v66 = (input.m_seedBase + v65);
        WanderingRandomLFOFramedInit64::Input v67;
        v67.m_lambdaSamples = 0x1d4c0000000000p-32;
        v67.m_seed = v66;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v67);
        const std::uint64_t v68 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v69 = (static_cast<std::uint64_t>(5ULL) + v68);
        const std::uint64_t v70 = (input.m_seedBase + v69);
        WanderingRandomLFOFramedInit64::Input v71;
        v71.m_lambdaSamples = 0x1d4c0000000000p-32;
        v71.m_seed = v70;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v71);
        const std::uint64_t v72 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v73 = (static_cast<std::uint64_t>(5ULL) + v72);
        const std::uint64_t v74 = (input.m_seedBase + v73);
        WanderingRandomLFOFramedInit64::Input v75;
        v75.m_lambdaSamples = 0x1d4c0000000000p-32;
        v75.m_seed = v74;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v75);
        const std::uint64_t v76 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v77 = (static_cast<std::uint64_t>(5ULL) + v76);
        const std::uint64_t v78 = (input.m_seedBase + v77);
        WanderingRandomLFOFramedInit64::Input v79;
        v79.m_lambdaSamples = 0x1d4c0000000000p-32;
        v79.m_seed = v78;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v79);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v80 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v81 = (static_cast<std::uint64_t>(6ULL) + v80);
        const std::uint64_t v82 = (input.m_seedBase + v81);
        WanderingRandomLFOFramedInit64::Input v83;
        v83.m_lambdaSamples = 0x1d4c0000000000p-32;
        v83.m_seed = v82;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v83);
        const std::uint64_t v84 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v85 = (static_cast<std::uint64_t>(6ULL) + v84);
        const std::uint64_t v86 = (input.m_seedBase + v85);
        WanderingRandomLFOFramedInit64::Input v87;
        v87.m_lambdaSamples = 0x1d4c0000000000p-32;
        v87.m_seed = v86;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v87);
        const std::uint64_t v88 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v89 = (static_cast<std::uint64_t>(6ULL) + v88);
        const std::uint64_t v90 = (input.m_seedBase + v89);
        WanderingRandomLFOFramedInit64::Input v91;
        v91.m_lambdaSamples = 0x1d4c0000000000p-32;
        v91.m_seed = v90;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v91);
        const std::uint64_t v92 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v93 = (static_cast<std::uint64_t>(6ULL) + v92);
        const std::uint64_t v94 = (input.m_seedBase + v93);
        WanderingRandomLFOFramedInit64::Input v95;
        v95.m_lambdaSamples = 0x1d4c0000000000p-32;
        v95.m_seed = v94;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v95);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v96 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v97 = (static_cast<std::uint64_t>(7ULL) + v96);
        const std::uint64_t v98 = (input.m_seedBase + v97);
        WanderingRandomLFOFramedInit64::Input v99;
        v99.m_lambdaSamples = 0x1d4c0000000000p-32;
        v99.m_seed = v98;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v99);
        const std::uint64_t v100 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v101 = (static_cast<std::uint64_t>(7ULL) + v100);
        const std::uint64_t v102 = (input.m_seedBase + v101);
        WanderingRandomLFOFramedInit64::Input v103;
        v103.m_lambdaSamples = 0x1d4c0000000000p-32;
        v103.m_seed = v102;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v103);
        const std::uint64_t v104 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v105 = (static_cast<std::uint64_t>(7ULL) + v104);
        const std::uint64_t v106 = (input.m_seedBase + v105);
        WanderingRandomLFOFramedInit64::Input v107;
        v107.m_lambdaSamples = 0x1d4c0000000000p-32;
        v107.m_seed = v106;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v107);
        const std::uint64_t v108 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v109 = (static_cast<std::uint64_t>(7ULL) + v108);
        const std::uint64_t v110 = (input.m_seedBase + v109);
        WanderingRandomLFOFramedInit64::Input v111;
        v111.m_lambdaSamples = 0x1d4c0000000000p-32;
        v111.m_seed = v110;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v111);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v112 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v113 = (static_cast<std::uint64_t>(8ULL) + v112);
        const std::uint64_t v114 = (input.m_seedBase + v113);
        WanderingRandomLFOFramedInit64::Input v115;
        v115.m_lambdaSamples = 0x1d4c0000000000p-32;
        v115.m_seed = v114;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v115);
        const std::uint64_t v116 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v117 = (static_cast<std::uint64_t>(8ULL) + v116);
        const std::uint64_t v118 = (input.m_seedBase + v117);
        WanderingRandomLFOFramedInit64::Input v119;
        v119.m_lambdaSamples = 0x1d4c0000000000p-32;
        v119.m_seed = v118;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v119);
        const std::uint64_t v120 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v121 = (static_cast<std::uint64_t>(8ULL) + v120);
        const std::uint64_t v122 = (input.m_seedBase + v121);
        WanderingRandomLFOFramedInit64::Input v123;
        v123.m_lambdaSamples = 0x1d4c0000000000p-32;
        v123.m_seed = v122;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v123);
        const std::uint64_t v124 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v125 = (static_cast<std::uint64_t>(8ULL) + v124);
        const std::uint64_t v126 = (input.m_seedBase + v125);
        WanderingRandomLFOFramedInit64::Input v127;
        v127.m_lambdaSamples = 0x1d4c0000000000p-32;
        v127.m_seed = v126;
        WanderingRandomLFOFramedInit64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v127);
        state.m_delay.Clear();
        state.m_first.m_history.Clear();
        const std::uint64_t v128 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v129 = (static_cast<std::uint64_t>(9ULL) + v128);
        const std::uint64_t v130 = (input.m_seedBase + v129);
        WanderingRandomLFOFramedInit64::Input v131;
        v131.m_lambdaSamples = 0x1d4c0000000000p-32;
        v131.m_seed = v130;
        WanderingRandomLFOFramedInit64::Process(state.m_first.m_clock.m_lane0, v131);
        const std::uint64_t v132 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v133 = (static_cast<std::uint64_t>(9ULL) + v132);
        const std::uint64_t v134 = (input.m_seedBase + v133);
        WanderingRandomLFOFramedInit64::Input v135;
        v135.m_lambdaSamples = 0x1d4c0000000000p-32;
        v135.m_seed = v134;
        WanderingRandomLFOFramedInit64::Process(state.m_first.m_clock.m_lane1, v135);
        const std::uint64_t v136 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v137 = (static_cast<std::uint64_t>(9ULL) + v136);
        const std::uint64_t v138 = (input.m_seedBase + v137);
        WanderingRandomLFOFramedInit64::Input v139;
        v139.m_lambdaSamples = 0x1d4c0000000000p-32;
        v139.m_seed = v138;
        WanderingRandomLFOFramedInit64::Process(state.m_first.m_clock.m_lane2, v139);
        const std::uint64_t v140 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v141 = (static_cast<std::uint64_t>(9ULL) + v140);
        const std::uint64_t v142 = (input.m_seedBase + v141);
        WanderingRandomLFOFramedInit64::Input v143;
        v143.m_lambdaSamples = 0x1d4c0000000000p-32;
        v143.m_seed = v142;
        WanderingRandomLFOFramedInit64::Process(state.m_first.m_clock.m_lane3, v143);
        state.m_second.m_history.Clear();
        const std::uint64_t v144 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v145 = (static_cast<std::uint64_t>(10ULL) + v144);
        const std::uint64_t v146 = (input.m_seedBase + v145);
        WanderingRandomLFOFramedInit64::Input v147;
        v147.m_lambdaSamples = 0x1d4c0000000000p-32;
        v147.m_seed = v146;
        WanderingRandomLFOFramedInit64::Process(state.m_second.m_clock.m_lane0, v147);
        const std::uint64_t v148 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v149 = (static_cast<std::uint64_t>(10ULL) + v148);
        const std::uint64_t v150 = (input.m_seedBase + v149);
        WanderingRandomLFOFramedInit64::Input v151;
        v151.m_lambdaSamples = 0x1d4c0000000000p-32;
        v151.m_seed = v150;
        WanderingRandomLFOFramedInit64::Process(state.m_second.m_clock.m_lane1, v151);
        const std::uint64_t v152 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v153 = (static_cast<std::uint64_t>(10ULL) + v152);
        const std::uint64_t v154 = (input.m_seedBase + v153);
        WanderingRandomLFOFramedInit64::Input v155;
        v155.m_lambdaSamples = 0x1d4c0000000000p-32;
        v155.m_seed = v154;
        WanderingRandomLFOFramedInit64::Process(state.m_second.m_clock.m_lane2, v155);
        const std::uint64_t v156 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v157 = (static_cast<std::uint64_t>(10ULL) + v156);
        const std::uint64_t v158 = (input.m_seedBase + v157);
        WanderingRandomLFOFramedInit64::Input v159;
        v159.m_lambdaSamples = 0x1d4c0000000000p-32;
        v159.m_seed = v158;
        WanderingRandomLFOFramedInit64::Process(state.m_second.m_clock.m_lane3, v159);
        const Vector v160 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_wet = v160;
        const Vector v161 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v162 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v163 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v164 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v165 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v166 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_damping.m_filter.m_highPass.m_lowPass.m_G = v161;
        state.m_damping.m_filter.m_highPass.m_lowPass.m_s = v162;
        state.m_damping.m_filter.m_lowPass.m_G = v163;
        state.m_damping.m_filter.m_lowPass.m_s = v164;
        state.m_damping.m_snapshot.m_highPass.m_g = v165;
        state.m_damping.m_snapshot.m_lowPass.m_g = v166;
        const Vector v167 = input.m_spec.m_delaySamples;
        const Vector v168 = input.m_spec.m_feedback;
        const Vector v169 = input.m_spec.m_saturatorGain;
        state.m_settings.m_delaySamples = v167;
        state.m_settings.m_feedback = v168;
        state.m_settings.m_saturatorGain = v169;
        const Vector v170 = Vector::IfLess(input.m_spec.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_spec.m_dampingBase, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v171 = Math4096::TanPi(v170);
        const Vector v172 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v171);
        const Vector v173 = (v171 / v172);
        const Vector v174 = (input.m_spec.m_dampingBase * input.m_spec.m_dampingWidth);
        const Vector v175 = (input.m_spec.m_dampingBase * input.m_spec.m_dampingWidth);
        const Vector v176 = Vector::IfLess(v174, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v175, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v177 = Math4096::TanPi(v176);
        const Vector v178 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v177);
        const Vector v179 = (v177 / v178);
        state.m_damping.m_filter.m_highPass.m_lowPass.m_G = v173;
        state.m_damping.m_filter.m_lowPass.m_G = v179;
        state.m_damping.m_snapshot.m_highPass.m_g = v171;
        state.m_damping.m_snapshot.m_lowPass.m_g = v177;
    }

};
