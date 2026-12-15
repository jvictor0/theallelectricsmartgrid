#pragma once

// Generated from SmartGridOne.Reverb.init. Do not edit.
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
#include "WanderingRandomLFOFramedInit32.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct ReverbModuleInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;
    using WideVector = MultiChannelNumber<double, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        bool m_hostRate;
        std::uint64_t m_seed;
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const bool v0 = (input.m_hostRate == true);
        WideVector v1;
        if (v0)
        {
            v1 = WideVector::Splat(0x17700000000000p-37);
        }
        else
        {
            v1 = WideVector::Splat(0x17700000000000p-35);
        }

        const WideVector v2 = (WideVector::Splat(1.0) / v1);
        const WideVector v3 = (v2 * WideVector::Splat(0x1921fb54442d18p-50));
        const WideVector v4 = (-v3);
        const WideVector v5 = (v4 * WideVector::Splat(0x171547652b82fep-52));
        const WideVector v6 = v5.Exp2();
        const WideVector v7 = (WideVector::Splat(1.0) - v6);
        const bool v8 = (input.m_hostRate == true);
        Vector v9;
        if (v8)
        {
            v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf00000p-18f : 0x1e000000000000p-47));
        }
        else
        {
            v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf00000p-16f : 0x1e000000000000p-45));
        }

        const bool v10 = (input.m_hostRate == true);
        Vector v11;
        if (v10)
        {
            v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-34f : 0x10000000000000p-63));
        }
        else
        {
            v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-36f : 0x10000000000000p-65));
        }

        const bool v12 = (input.m_hostRate == true);
        Vector v13;
        if (v12)
        {
            v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc80000p-18f : 0x19000000000000p-47));
        }
        else
        {
            v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc80000p-16f : 0x19000000000000p-45));
        }

        const Number v14 = static_cast<Number>(std::is_same_v<Number, float> ? -0xff7abdp-29f : -0x1fef5a494ade34p-58);
        const Number v15 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v16 = static_cast<Number>(std::is_same_v<Number, float> ? -0x9d00bdp-29f : -0x13a018e6cf2063p-58);
        const Number v17 = static_cast<Number>(std::is_same_v<Number, float> ? -0xf4ad67p-30f : -0x1e95b11968d382p-59);
        const WideVector v18 = WideVector::Splat(0.0);
        const Vector v19 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v20 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v21 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v22 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v23 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v24 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v25 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v26 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Number v27 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v28 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v29 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v30 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v31 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v32 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        const Number v33 = static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0);
        const Number v34 = static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0);
        state.m_mapping.m_config.m_minimumDelay = v9;
        state.m_mapping.m_config.m_minimumDamping = v11;
        state.m_mapping.m_config.m_modulationSamples = v13;
        state.m_mapping.m_config.m_widenerLogRatios.m_first = v14;
        state.m_mapping.m_config.m_widenerLogRatios.m_second = v15;
        state.m_mapping.m_config.m_widenerLogRatios.m_third = v16;
        state.m_mapping.m_config.m_widenerLogRatios.m_fourth = v17;
        state.m_mapping.m_config.m_timeAlpha = v7;
        state.m_mapping.m_curves.m_smoothTime = v18;
        state.m_mapping.m_curves.m_delay.m_previous = v19;
        state.m_mapping.m_curves.m_delay.m_mapped = v9;
        state.m_mapping.m_curves.m_dampingBase.m_previous = v20;
        state.m_mapping.m_curves.m_dampingBase.m_mapped = v11;
        state.m_mapping.m_curves.m_dampingWidth.m_previous = v21;
        state.m_mapping.m_curves.m_dampingWidth.m_mapped = v22;
        state.m_mapping.m_curves.m_saturation.m_previous = v23;
        state.m_mapping.m_curves.m_saturation.m_mapped = v24;
        state.m_mapping.m_curves.m_feedback.m_previous = v25;
        state.m_mapping.m_curves.m_feedback.m_mapped = v26;
        state.m_mapping.m_curves.m_wideners.m_first.m_previous = v27;
        state.m_mapping.m_curves.m_wideners.m_first.m_mapped = v28;
        state.m_mapping.m_curves.m_wideners.m_second.m_previous = v29;
        state.m_mapping.m_curves.m_wideners.m_second.m_mapped = v30;
        state.m_mapping.m_curves.m_wideners.m_third.m_previous = v31;
        state.m_mapping.m_curves.m_wideners.m_third.m_mapped = v32;
        state.m_mapping.m_curves.m_wideners.m_fourth.m_previous = v33;
        state.m_mapping.m_curves.m_wideners.m_fourth.m_mapped = v34;
        state.m_processor.m_core.m_diffusion.m_fst.m_history.Clear();
        const std::uint64_t v35 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v36 = (static_cast<std::uint64_t>(1ULL) + v35);
        const std::uint64_t v37 = (input.m_seed + v36);
        WanderingRandomLFOFramedInit32::Input v38;
        v38.m_lambdaSamples = 0x1d4c0000000000p-32;
        v38.m_seed = v37;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane0, v38);
        const std::uint64_t v39 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v40 = (static_cast<std::uint64_t>(1ULL) + v39);
        const std::uint64_t v41 = (input.m_seed + v40);
        WanderingRandomLFOFramedInit32::Input v42;
        v42.m_lambdaSamples = 0x1d4c0000000000p-32;
        v42.m_seed = v41;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane1, v42);
        const std::uint64_t v43 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v44 = (static_cast<std::uint64_t>(1ULL) + v43);
        const std::uint64_t v45 = (input.m_seed + v44);
        WanderingRandomLFOFramedInit32::Input v46;
        v46.m_lambdaSamples = 0x1d4c0000000000p-32;
        v46.m_seed = v45;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane2, v46);
        const std::uint64_t v47 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v48 = (static_cast<std::uint64_t>(1ULL) + v47);
        const std::uint64_t v49 = (input.m_seed + v48);
        WanderingRandomLFOFramedInit32::Input v50;
        v50.m_lambdaSamples = 0x1d4c0000000000p-32;
        v50.m_seed = v49;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_fst.m_clock.m_lane3, v50);
        state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v51 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v52 = (static_cast<std::uint64_t>(2ULL) + v51);
        const std::uint64_t v53 = (input.m_seed + v52);
        WanderingRandomLFOFramedInit32::Input v54;
        v54.m_lambdaSamples = 0x1d4c0000000000p-32;
        v54.m_seed = v53;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane0, v54);
        const std::uint64_t v55 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v56 = (static_cast<std::uint64_t>(2ULL) + v55);
        const std::uint64_t v57 = (input.m_seed + v56);
        WanderingRandomLFOFramedInit32::Input v58;
        v58.m_lambdaSamples = 0x1d4c0000000000p-32;
        v58.m_seed = v57;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane1, v58);
        const std::uint64_t v59 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v60 = (static_cast<std::uint64_t>(2ULL) + v59);
        const std::uint64_t v61 = (input.m_seed + v60);
        WanderingRandomLFOFramedInit32::Input v62;
        v62.m_lambdaSamples = 0x1d4c0000000000p-32;
        v62.m_seed = v61;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane2, v62);
        const std::uint64_t v63 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v64 = (static_cast<std::uint64_t>(2ULL) + v63);
        const std::uint64_t v65 = (input.m_seed + v64);
        WanderingRandomLFOFramedInit32::Input v66;
        v66.m_lambdaSamples = 0x1d4c0000000000p-32;
        v66.m_seed = v65;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_fst.m_clock.m_lane3, v66);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v67 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v68 = (static_cast<std::uint64_t>(3ULL) + v67);
        const std::uint64_t v69 = (input.m_seed + v68);
        WanderingRandomLFOFramedInit32::Input v70;
        v70.m_lambdaSamples = 0x1d4c0000000000p-32;
        v70.m_seed = v69;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane0, v70);
        const std::uint64_t v71 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v72 = (static_cast<std::uint64_t>(3ULL) + v71);
        const std::uint64_t v73 = (input.m_seed + v72);
        WanderingRandomLFOFramedInit32::Input v74;
        v74.m_lambdaSamples = 0x1d4c0000000000p-32;
        v74.m_seed = v73;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane1, v74);
        const std::uint64_t v75 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v76 = (static_cast<std::uint64_t>(3ULL) + v75);
        const std::uint64_t v77 = (input.m_seed + v76);
        WanderingRandomLFOFramedInit32::Input v78;
        v78.m_lambdaSamples = 0x1d4c0000000000p-32;
        v78.m_seed = v77;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane2, v78);
        const std::uint64_t v79 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v80 = (static_cast<std::uint64_t>(3ULL) + v79);
        const std::uint64_t v81 = (input.m_seed + v80);
        WanderingRandomLFOFramedInit32::Input v82;
        v82.m_lambdaSamples = 0x1d4c0000000000p-32;
        v82.m_seed = v81;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane3, v82);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v83 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v84 = (static_cast<std::uint64_t>(4ULL) + v83);
        const std::uint64_t v85 = (input.m_seed + v84);
        WanderingRandomLFOFramedInit32::Input v86;
        v86.m_lambdaSamples = 0x1d4c0000000000p-32;
        v86.m_seed = v85;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v86);
        const std::uint64_t v87 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v88 = (static_cast<std::uint64_t>(4ULL) + v87);
        const std::uint64_t v89 = (input.m_seed + v88);
        WanderingRandomLFOFramedInit32::Input v90;
        v90.m_lambdaSamples = 0x1d4c0000000000p-32;
        v90.m_seed = v89;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v90);
        const std::uint64_t v91 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v92 = (static_cast<std::uint64_t>(4ULL) + v91);
        const std::uint64_t v93 = (input.m_seed + v92);
        WanderingRandomLFOFramedInit32::Input v94;
        v94.m_lambdaSamples = 0x1d4c0000000000p-32;
        v94.m_seed = v93;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v94);
        const std::uint64_t v95 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v96 = (static_cast<std::uint64_t>(4ULL) + v95);
        const std::uint64_t v97 = (input.m_seed + v96);
        WanderingRandomLFOFramedInit32::Input v98;
        v98.m_lambdaSamples = 0x1d4c0000000000p-32;
        v98.m_seed = v97;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v98);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v99 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v100 = (static_cast<std::uint64_t>(5ULL) + v99);
        const std::uint64_t v101 = (input.m_seed + v100);
        WanderingRandomLFOFramedInit32::Input v102;
        v102.m_lambdaSamples = 0x1d4c0000000000p-32;
        v102.m_seed = v101;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v102);
        const std::uint64_t v103 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v104 = (static_cast<std::uint64_t>(5ULL) + v103);
        const std::uint64_t v105 = (input.m_seed + v104);
        WanderingRandomLFOFramedInit32::Input v106;
        v106.m_lambdaSamples = 0x1d4c0000000000p-32;
        v106.m_seed = v105;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v106);
        const std::uint64_t v107 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v108 = (static_cast<std::uint64_t>(5ULL) + v107);
        const std::uint64_t v109 = (input.m_seed + v108);
        WanderingRandomLFOFramedInit32::Input v110;
        v110.m_lambdaSamples = 0x1d4c0000000000p-32;
        v110.m_seed = v109;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v110);
        const std::uint64_t v111 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v112 = (static_cast<std::uint64_t>(5ULL) + v111);
        const std::uint64_t v113 = (input.m_seed + v112);
        WanderingRandomLFOFramedInit32::Input v114;
        v114.m_lambdaSamples = 0x1d4c0000000000p-32;
        v114.m_seed = v113;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v114);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v115 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v116 = (static_cast<std::uint64_t>(6ULL) + v115);
        const std::uint64_t v117 = (input.m_seed + v116);
        WanderingRandomLFOFramedInit32::Input v118;
        v118.m_lambdaSamples = 0x1d4c0000000000p-32;
        v118.m_seed = v117;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v118);
        const std::uint64_t v119 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v120 = (static_cast<std::uint64_t>(6ULL) + v119);
        const std::uint64_t v121 = (input.m_seed + v120);
        WanderingRandomLFOFramedInit32::Input v122;
        v122.m_lambdaSamples = 0x1d4c0000000000p-32;
        v122.m_seed = v121;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v122);
        const std::uint64_t v123 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v124 = (static_cast<std::uint64_t>(6ULL) + v123);
        const std::uint64_t v125 = (input.m_seed + v124);
        WanderingRandomLFOFramedInit32::Input v126;
        v126.m_lambdaSamples = 0x1d4c0000000000p-32;
        v126.m_seed = v125;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v126);
        const std::uint64_t v127 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v128 = (static_cast<std::uint64_t>(6ULL) + v127);
        const std::uint64_t v129 = (input.m_seed + v128);
        WanderingRandomLFOFramedInit32::Input v130;
        v130.m_lambdaSamples = 0x1d4c0000000000p-32;
        v130.m_seed = v129;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v130);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v131 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v132 = (static_cast<std::uint64_t>(7ULL) + v131);
        const std::uint64_t v133 = (input.m_seed + v132);
        WanderingRandomLFOFramedInit32::Input v134;
        v134.m_lambdaSamples = 0x1d4c0000000000p-32;
        v134.m_seed = v133;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v134);
        const std::uint64_t v135 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v136 = (static_cast<std::uint64_t>(7ULL) + v135);
        const std::uint64_t v137 = (input.m_seed + v136);
        WanderingRandomLFOFramedInit32::Input v138;
        v138.m_lambdaSamples = 0x1d4c0000000000p-32;
        v138.m_seed = v137;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v138);
        const std::uint64_t v139 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v140 = (static_cast<std::uint64_t>(7ULL) + v139);
        const std::uint64_t v141 = (input.m_seed + v140);
        WanderingRandomLFOFramedInit32::Input v142;
        v142.m_lambdaSamples = 0x1d4c0000000000p-32;
        v142.m_seed = v141;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v142);
        const std::uint64_t v143 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v144 = (static_cast<std::uint64_t>(7ULL) + v143);
        const std::uint64_t v145 = (input.m_seed + v144);
        WanderingRandomLFOFramedInit32::Input v146;
        v146.m_lambdaSamples = 0x1d4c0000000000p-32;
        v146.m_seed = v145;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v146);
        state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Clear();
        const std::uint64_t v147 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v148 = (static_cast<std::uint64_t>(8ULL) + v147);
        const std::uint64_t v149 = (input.m_seed + v148);
        WanderingRandomLFOFramedInit32::Input v150;
        v150.m_lambdaSamples = 0x1d4c0000000000p-32;
        v150.m_seed = v149;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0, v150);
        const std::uint64_t v151 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v152 = (static_cast<std::uint64_t>(8ULL) + v151);
        const std::uint64_t v153 = (input.m_seed + v152);
        WanderingRandomLFOFramedInit32::Input v154;
        v154.m_lambdaSamples = 0x1d4c0000000000p-32;
        v154.m_seed = v153;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1, v154);
        const std::uint64_t v155 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v156 = (static_cast<std::uint64_t>(8ULL) + v155);
        const std::uint64_t v157 = (input.m_seed + v156);
        WanderingRandomLFOFramedInit32::Input v158;
        v158.m_lambdaSamples = 0x1d4c0000000000p-32;
        v158.m_seed = v157;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2, v158);
        const std::uint64_t v159 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v160 = (static_cast<std::uint64_t>(8ULL) + v159);
        const std::uint64_t v161 = (input.m_seed + v160);
        WanderingRandomLFOFramedInit32::Input v162;
        v162.m_lambdaSamples = 0x1d4c0000000000p-32;
        v162.m_seed = v161;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3, v162);
        state.m_processor.m_core.m_delay.Clear();
        state.m_processor.m_core.m_first.m_history.Clear();
        const std::uint64_t v163 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v164 = (static_cast<std::uint64_t>(9ULL) + v163);
        const std::uint64_t v165 = (input.m_seed + v164);
        WanderingRandomLFOFramedInit32::Input v166;
        v166.m_lambdaSamples = 0x1d4c0000000000p-32;
        v166.m_seed = v165;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_first.m_clock.m_lane0, v166);
        const std::uint64_t v167 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v168 = (static_cast<std::uint64_t>(9ULL) + v167);
        const std::uint64_t v169 = (input.m_seed + v168);
        WanderingRandomLFOFramedInit32::Input v170;
        v170.m_lambdaSamples = 0x1d4c0000000000p-32;
        v170.m_seed = v169;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_first.m_clock.m_lane1, v170);
        const std::uint64_t v171 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v172 = (static_cast<std::uint64_t>(9ULL) + v171);
        const std::uint64_t v173 = (input.m_seed + v172);
        WanderingRandomLFOFramedInit32::Input v174;
        v174.m_lambdaSamples = 0x1d4c0000000000p-32;
        v174.m_seed = v173;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_first.m_clock.m_lane2, v174);
        const std::uint64_t v175 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v176 = (static_cast<std::uint64_t>(9ULL) + v175);
        const std::uint64_t v177 = (input.m_seed + v176);
        WanderingRandomLFOFramedInit32::Input v178;
        v178.m_lambdaSamples = 0x1d4c0000000000p-32;
        v178.m_seed = v177;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_first.m_clock.m_lane3, v178);
        state.m_processor.m_core.m_second.m_history.Clear();
        const std::uint64_t v179 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(0ULL));
        const std::uint64_t v180 = (static_cast<std::uint64_t>(10ULL) + v179);
        const std::uint64_t v181 = (input.m_seed + v180);
        WanderingRandomLFOFramedInit32::Input v182;
        v182.m_lambdaSamples = 0x1d4c0000000000p-32;
        v182.m_seed = v181;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_second.m_clock.m_lane0, v182);
        const std::uint64_t v183 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(1ULL));
        const std::uint64_t v184 = (static_cast<std::uint64_t>(10ULL) + v183);
        const std::uint64_t v185 = (input.m_seed + v184);
        WanderingRandomLFOFramedInit32::Input v186;
        v186.m_lambdaSamples = 0x1d4c0000000000p-32;
        v186.m_seed = v185;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_second.m_clock.m_lane1, v186);
        const std::uint64_t v187 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(2ULL));
        const std::uint64_t v188 = (static_cast<std::uint64_t>(10ULL) + v187);
        const std::uint64_t v189 = (input.m_seed + v188);
        WanderingRandomLFOFramedInit32::Input v190;
        v190.m_lambdaSamples = 0x1d4c0000000000p-32;
        v190.m_seed = v189;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_second.m_clock.m_lane2, v190);
        const std::uint64_t v191 = (static_cast<std::uint64_t>(16ULL) * static_cast<std::uint64_t>(3ULL));
        const std::uint64_t v192 = (static_cast<std::uint64_t>(10ULL) + v191);
        const std::uint64_t v193 = (input.m_seed + v192);
        WanderingRandomLFOFramedInit32::Input v194;
        v194.m_lambdaSamples = 0x1d4c0000000000p-32;
        v194.m_seed = v193;
        WanderingRandomLFOFramedInit32::Process(state.m_processor.m_core.m_second.m_clock.m_lane3, v194);
        const Vector v195 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_wet = v195;
        const Vector v196 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v197 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v198 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v199 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_G = v196;
        state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_s = v197;
        state.m_processor.m_core.m_damping.m_lowPass.m_G = v198;
        state.m_processor.m_core.m_damping.m_lowPass.m_s = v199;
        const bool v200 = (input.m_hostRate == true);
        Vector v201;
        if (v200)
        {
            v201 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-17f : 0x10000000000000p-46));
        }
        else
        {
            v201 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-15f : 0x10000000000000p-44));
        }

        const Vector v202 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v203 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        state.m_processor.m_core.m_settings.m_delaySamples = v201;
        state.m_processor.m_core.m_settings.m_feedback = v202;
        state.m_processor.m_core.m_settings.m_saturatorGain = v203;
        const Vector v204 = Vector::IfLess(v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v11, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v205 = Math4096::TanPi(v204);
        const Vector v206 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v205);
        const Vector v207 = (v205 / v206);
        const Vector v210 = (v11 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v211 = (v11 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v212 = Vector::IfLess(v210, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), v211, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v213 = Math4096::TanPi(v212);
        const Vector v214 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v213);
        const Vector v215 = (v213 / v214);
        state.m_processor.m_core.m_damping.m_highPass.m_lowPass.m_G = v207;
        state.m_processor.m_core.m_damping.m_lowPass.m_G = v215;
    }

};
