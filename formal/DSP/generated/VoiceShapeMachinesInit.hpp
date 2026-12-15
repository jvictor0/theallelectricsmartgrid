#pragma once

// Generated from SmartGridOne.Shape.initializeMachines. Do not edit.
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
struct VoiceShapeMachinesInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
    {
        Vector m_dcFrequency;
        struct
        {
            struct
            {
                Vector m_cutoff;
                Vector m_resonance;
                Vector m_gain;
            } m_lowPass;

            struct
            {
                Vector m_cutoff;
                Vector m_q;
            } m_highPass;

            Vector m_rate;
        } m_ladder;

        struct
        {
            struct
            {
                Vector m_cutoff;
                Vector m_q;
            } m_lowPass;

            struct
            {
                Vector m_cutoff;
                Vector m_q;
            } m_highPass;

            Vector m_rate;
            Vector m_gain;
        } m_svf;

    };

    template<typename State>
    static void Process(State& state, [[maybe_unused]] const Input& input)
    {
        const Vector v0 = Vector::IfLess(input.m_dcFrequency, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)), input.m_dcFrequency, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xff7ceep-25f : 0x1fef9db22d0e56p-54)));
        const Vector v1 = (v0 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc90fdbp-21f : 0x1921fb54442d18p-50)));
        const Vector v2 = (-v1);
        const Vector v3 = (v2 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb8aa3bp-23f : 0x171547652b82fep-52)));
        const Vector v4 = v3.Exp2();
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        state.m_dc.m_processor.m_alpha = v4;
        state.m_dc.m_processor.m_output = v5;
        state.m_dc.m_processor.m_previous = v6;
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x932226p-24f : 0x126444bba4828ap-53));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v15 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v16 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v17 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v18 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v19 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v20 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v21 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v22 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        state.m_ladder.m_processor.m_knobs.m_lowCutoff.m_previous = v9;
        state.m_ladder.m_processor.m_knobs.m_lowCutoff.m_mapped = v10;
        state.m_ladder.m_processor.m_knobs.m_highCutoff.m_previous = v11;
        state.m_ladder.m_processor.m_knobs.m_highCutoff.m_mapped = v12;
        state.m_ladder.m_processor.m_knobs.m_lowResonance.m_previous = v13;
        state.m_ladder.m_processor.m_knobs.m_lowResonance.m_mapped = v14;
        state.m_ladder.m_processor.m_knobs.m_highResonance.m_previous = v15;
        state.m_ladder.m_processor.m_knobs.m_highResonance.m_mapped = v16;
        state.m_ladder.m_processor.m_knobs.m_drive.m_previous = v17;
        state.m_ladder.m_processor.m_knobs.m_drive.m_mapped = v18;
        state.m_ladder.m_processor.m_knobs.m_reducer.m_previous = v19;
        state.m_ladder.m_processor.m_knobs.m_reducer.m_mapped = v20;
        state.m_ladder.m_processor.m_highQ.m_previous = v21;
        state.m_ladder.m_processor.m_highQ.m_mapped = v22;
        const Vector v23 = Vector::IfLess(input.m_ladder.m_lowPass.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), input.m_ladder.m_lowPass.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v25 = state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain;
        const Vector v62 = state.m_ladder.m_processor.m_core.m_lowPass.m_cutoff;
        const Vector v63 = state.m_ladder.m_processor.m_core.m_lowPass.m_requestedResonance;
        const bool v64 = (v23 != v62);
        bool v66;
        if (v64)
        {
            v66 = true;
        }
        else
        {
            const bool v65 = (input.m_ladder.m_lowPass.m_resonance != v63);
            v66 = v65;
        }

        bool v68;
        if (v66)
        {
            v68 = true;
        }
        else
        {
            const bool v67 = (input.m_ladder.m_lowPass.m_gain != v25);
            v68 = v67;
        }

        const bool v69 = (v68 == true);
        if (v69)
        {
            const Vector v70 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v71 = (v70 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v72 = Math4096::Sin2pi(v71);
            const Vector v73 = (v72 * v72);
            const Vector v74 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v73);
            const Vector v75 = v74.Sqrt();
            const Vector v76 = (v72 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v77 = (v75 - v72);
            const Vector v78 = (v76 * v77);
            const Vector v176 = (input.m_ladder.m_lowPass.m_gain * input.m_ladder.m_lowPass.m_gain);
            const Vector v177 = (input.m_ladder.m_lowPass.m_gain * (v176 + Vector::Splat(27)));
            const Vector v178 = Vector::FusedMultiplyAdd(input.m_ladder.m_lowPass.m_gain * Vector::Splat(9), input.m_ladder.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v179 = (v177 / v178);
            const Vector v180 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v179));
            const Vector v450 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v451 = (v450 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v452 = Math4096::Sin2pi(v451);
            const Vector v453 = (v452 * v452);
            const Vector v454 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v453);
            const Vector v455 = v454.Sqrt();
            const Vector v459 = (v452 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v460 = (v455 + v452);
            const Vector v461 = (v459 * v460);
            const Vector v470 = (v461 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v471 = (v461 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v472 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v470, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v471);
            const Vector v473 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v472);
            const Vector v474 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v472);
            const Vector v475 = (v473 * v474);
            const Vector v478 = (v472 * v472);
            const Vector v479 = (v478 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v480 = Vector::IfLess(v475, v479, v479, v475);
            const Vector v481 = v480.Sqrt();
            const Vector v482 = (v472 / v481);
            const Vector v503 = (v482 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v504 = Vector::FusedMultiplyAdd(v482, v503, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v505 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v504);
            const Vector v507 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v508 = (v507 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v509 = Math4096::Sin2pi(v508);
            const Vector v510 = (v509 * v509);
            const Vector v511 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v510);
            const Vector v512 = v511.Sqrt();
            const Vector v516 = (v509 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v517 = (v512 + v509);
            const Vector v518 = (v516 * v517);
            const Vector v527 = (v518 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v528 = (v518 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v529 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v527, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v528);
            const Vector v530 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v529);
            const Vector v531 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v529);
            const Vector v532 = (v530 * v531);
            const Vector v535 = (v529 * v529);
            const Vector v536 = (v535 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v537 = Vector::IfLess(v532, v536, v536, v532);
            const Vector v538 = v537.Sqrt();
            const Vector v539 = (v529 / v538);
            const Vector v560 = (v539 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v561 = Vector::FusedMultiplyAdd(v539, v560, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v562 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v561);
            const Vector v563 = (v539 * v562);
            const Vector v564 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v565 = (v564 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v566 = Math4096::Sin2pi(v565);
            const Vector v567 = (v566 * v566);
            const Vector v568 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v567);
            const Vector v569 = v568.Sqrt();
            const Vector v573 = (v566 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v574 = (v569 + v566);
            const Vector v575 = (v573 * v574);
            const Vector v584 = (v575 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v585 = (v575 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v586 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v584, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v585);
            const Vector v587 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v586);
            const Vector v588 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v586);
            const Vector v589 = (v587 * v588);
            const Vector v592 = (v586 * v586);
            const Vector v593 = (v592 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v594 = Vector::IfLess(v589, v593, v593, v589);
            const Vector v595 = v594.Sqrt();
            const Vector v596 = (v586 / v595);
            const Vector v617 = (v596 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v618 = Vector::FusedMultiplyAdd(v596, v617, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v619 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v618);
            const Vector v620 = (v596 * v619);
            const Vector v621 = (v596 * v620);
            const Vector v793 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v794 = (v793 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v795 = Math4096::Sin2pi(v794);
            const Vector v796 = (v795 * v795);
            const Vector v797 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v796);
            const Vector v798 = v797.Sqrt();
            const Vector v802 = (v795 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v803 = (v798 + v795);
            const Vector v804 = (v802 * v803);
            const Vector v813 = (v804 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v814 = (v804 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v815 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v813, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v814);
            const Vector v816 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v815);
            const Vector v817 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v815);
            const Vector v818 = (v816 * v817);
            const Vector v821 = (v815 * v815);
            const Vector v822 = (v821 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v823 = Vector::IfLess(v818, v822, v822, v818);
            const Vector v824 = v823.Sqrt();
            const Vector v825 = (v815 / v824);
            const Vector v846 = (v825 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v847 = Vector::FusedMultiplyAdd(v825, v846, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v848 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v847);
            const Vector v850 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v851 = (v850 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v852 = Math4096::Sin2pi(v851);
            const Vector v853 = (v852 * v852);
            const Vector v854 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v853);
            const Vector v855 = v854.Sqrt();
            const Vector v859 = (v852 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v860 = (v855 + v852);
            const Vector v861 = (v859 * v860);
            const Vector v870 = (v861 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v871 = (v861 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v872 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v870, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v871);
            const Vector v873 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v872);
            const Vector v874 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v872);
            const Vector v875 = (v873 * v874);
            const Vector v878 = (v872 * v872);
            const Vector v879 = (v878 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v880 = Vector::IfLess(v875, v879, v879, v875);
            const Vector v881 = v880.Sqrt();
            const Vector v882 = (v872 / v881);
            const Vector v903 = (v882 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v904 = Vector::FusedMultiplyAdd(v882, v903, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v905 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v904);
            const Vector v906 = (v882 * v905);
            const Vector v907 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v908 = (v907 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v909 = Math4096::Sin2pi(v908);
            const Vector v910 = (v909 * v909);
            const Vector v911 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v910);
            const Vector v912 = v911.Sqrt();
            const Vector v916 = (v909 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v917 = (v912 + v909);
            const Vector v918 = (v916 * v917);
            const Vector v927 = (v918 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v928 = (v918 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v929 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v927, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v928);
            const Vector v930 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v929);
            const Vector v931 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v929);
            const Vector v932 = (v930 * v931);
            const Vector v935 = (v929 * v929);
            const Vector v936 = (v935 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v937 = Vector::IfLess(v932, v936, v936, v932);
            const Vector v938 = v937.Sqrt();
            const Vector v939 = (v929 / v938);
            const Vector v960 = (v939 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v961 = Vector::FusedMultiplyAdd(v939, v960, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v962 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v961);
            const Vector v963 = (v939 * v962);
            const Vector v964 = (v939 * v963);
            const Vector v1132 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1133 = (v1132 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1134 = Math4096::Sin2pi(v1133);
            const Vector v1166 = (v1134 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1242 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1243 = (v1242 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1244 = Math4096::Sin2pi(v1243);
            const Vector v1245 = (v1244 * v1244);
            const Vector v1246 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1245);
            const Vector v1247 = v1246.Sqrt();
            const Vector v1251 = (v1244 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1252 = (v1247 + v1244);
            const Vector v1253 = (v1251 * v1252);
            const Vector v1262 = (v1253 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1263 = (v1253 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1264 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1262, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1263);
            const Vector v1265 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1264);
            const Vector v1266 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1264);
            const Vector v1267 = (v1265 * v1266);
            const Vector v1270 = (v1264 * v1264);
            const Vector v1271 = (v1270 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1272 = Vector::IfLess(v1267, v1271, v1271, v1267);
            const Vector v1273 = v1272.Sqrt();
            const Vector v1274 = (v1264 / v1273);
            const Vector v1295 = (v1274 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1296 = Vector::FusedMultiplyAdd(v1274, v1295, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1297 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1296);
            const Vector v1299 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1300 = (v1299 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1301 = Math4096::Sin2pi(v1300);
            const Vector v1302 = (v1301 * v1301);
            const Vector v1303 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1302);
            const Vector v1304 = v1303.Sqrt();
            const Vector v1308 = (v1301 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1309 = (v1304 + v1301);
            const Vector v1310 = (v1308 * v1309);
            const Vector v1319 = (v1310 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1320 = (v1310 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1321 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1319, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1320);
            const Vector v1322 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1321);
            const Vector v1323 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1321);
            const Vector v1324 = (v1322 * v1323);
            const Vector v1327 = (v1321 * v1321);
            const Vector v1328 = (v1327 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1329 = Vector::IfLess(v1324, v1328, v1328, v1324);
            const Vector v1330 = v1329.Sqrt();
            const Vector v1331 = (v1321 / v1330);
            const Vector v1352 = (v1331 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1353 = Vector::FusedMultiplyAdd(v1331, v1352, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1354 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1353);
            const Vector v1355 = (v1331 * v1354);
            const Vector v1356 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1357 = (v1356 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1358 = Math4096::Sin2pi(v1357);
            const Vector v1359 = (v1358 * v1358);
            const Vector v1360 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1359);
            const Vector v1361 = v1360.Sqrt();
            const Vector v1365 = (v1358 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1366 = (v1361 + v1358);
            const Vector v1367 = (v1365 * v1366);
            const Vector v1376 = (v1367 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1377 = (v1367 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1378 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1376, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1377);
            const Vector v1379 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1378);
            const Vector v1380 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1378);
            const Vector v1381 = (v1379 * v1380);
            const Vector v1384 = (v1378 * v1378);
            const Vector v1385 = (v1384 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1386 = Vector::IfLess(v1381, v1385, v1385, v1381);
            const Vector v1387 = v1386.Sqrt();
            const Vector v1388 = (v1378 / v1387);
            const Vector v1409 = (v1388 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1410 = Vector::FusedMultiplyAdd(v1388, v1409, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1411 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1410);
            const Vector v1412 = (v1388 * v1411);
            const Vector v1413 = (v1388 * v1412);
            const Vector v1585 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1586 = (v1585 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1587 = Math4096::Sin2pi(v1586);
            const Vector v1588 = (v1587 * v1587);
            const Vector v1589 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1588);
            const Vector v1590 = v1589.Sqrt();
            const Vector v1594 = (v1587 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1595 = (v1590 + v1587);
            const Vector v1596 = (v1594 * v1595);
            const Vector v1605 = (v1596 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1606 = (v1596 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1607 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1605, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1606);
            const Vector v1608 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1607);
            const Vector v1609 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1607);
            const Vector v1610 = (v1608 * v1609);
            const Vector v1613 = (v1607 * v1607);
            const Vector v1614 = (v1613 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1615 = Vector::IfLess(v1610, v1614, v1614, v1610);
            const Vector v1616 = v1615.Sqrt();
            const Vector v1617 = (v1607 / v1616);
            const Vector v1638 = (v1617 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1639 = Vector::FusedMultiplyAdd(v1617, v1638, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1640 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1639);
            const Vector v1642 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1643 = (v1642 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1644 = Math4096::Sin2pi(v1643);
            const Vector v1645 = (v1644 * v1644);
            const Vector v1646 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1645);
            const Vector v1647 = v1646.Sqrt();
            const Vector v1651 = (v1644 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1652 = (v1647 + v1644);
            const Vector v1653 = (v1651 * v1652);
            const Vector v1662 = (v1653 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1663 = (v1653 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1664 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1662, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1663);
            const Vector v1665 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1664);
            const Vector v1666 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1664);
            const Vector v1667 = (v1665 * v1666);
            const Vector v1670 = (v1664 * v1664);
            const Vector v1671 = (v1670 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1672 = Vector::IfLess(v1667, v1671, v1671, v1667);
            const Vector v1673 = v1672.Sqrt();
            const Vector v1674 = (v1664 / v1673);
            const Vector v1695 = (v1674 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1696 = Vector::FusedMultiplyAdd(v1674, v1695, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1697 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1696);
            const Vector v1698 = (v1674 * v1697);
            const Vector v1699 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1700 = (v1699 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1701 = Math4096::Sin2pi(v1700);
            const Vector v1702 = (v1701 * v1701);
            const Vector v1703 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1702);
            const Vector v1704 = v1703.Sqrt();
            const Vector v1708 = (v1701 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1709 = (v1704 + v1701);
            const Vector v1710 = (v1708 * v1709);
            const Vector v1719 = (v1710 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1720 = (v1710 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1721 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1719, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1720);
            const Vector v1722 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1721);
            const Vector v1723 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1721);
            const Vector v1724 = (v1722 * v1723);
            const Vector v1727 = (v1721 * v1721);
            const Vector v1728 = (v1727 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1729 = Vector::IfLess(v1724, v1728, v1728, v1724);
            const Vector v1730 = v1729.Sqrt();
            const Vector v1731 = (v1721 / v1730);
            const Vector v1752 = (v1731 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1753 = Vector::FusedMultiplyAdd(v1731, v1752, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1754 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1753);
            const Vector v1755 = (v1731 * v1754);
            const Vector v1756 = (v1731 * v1755);
            const Vector v1924 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1925 = (v1924 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1926 = Math4096::Sin2pi(v1925);
            const Vector v1958 = (v1926 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1977 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1978 = (v1977 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1979 = Math4096::Sin2pi(v1978);
            const Vector v1980 = (v1979 * v1979);
            const Vector v1981 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1980);
            const Vector v1982 = v1981.Sqrt();
            const Vector v1983 = (v1979 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1984 = (v1982 - v1979);
            const Vector v1985 = (v1983 * v1984);
            const Vector v2012 = (input.m_ladder.m_lowPass.m_gain * input.m_ladder.m_lowPass.m_gain);
            const Vector v2013 = (input.m_ladder.m_lowPass.m_gain * (v2012 + Vector::Splat(27)));
            const Vector v2014 = Vector::FusedMultiplyAdd(input.m_ladder.m_lowPass.m_gain * Vector::Splat(9), input.m_ladder.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2015 = (v2013 / v2014);
            const Vector v2016 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2015));
            const Vector v2017 = (input.m_ladder.m_lowPass.m_gain / v2016);
            const Vector v2018 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1985);
            const Vector v2019 = (v1985 / v2018);
            const Vector v2020 = (v2019 * v2017);
            const Vector v2021 = (v2020 * v2020);
            const Vector v2022 = (v2021 * v2021);
            const Vector v2023 = (v2022 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2024 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2023);
            const Vector v2025 = (input.m_ladder.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2026 = (input.m_ladder.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2027 = Vector::IfLess(v2024, v2025, v2024, v2026);
            const Vector v2030 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2031 = (v2030 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2032 = Math4096::Sin2pi(v2031);
            const Vector v2033 = (v2032 * v2032);
            const Vector v2034 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2033);
            const Vector v2035 = v2034.Sqrt();
            const Vector v2036 = (v2032 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2037 = (v2035 - v2032);
            const Vector v2038 = (v2036 * v2037);
            const Vector v2039 = (v2032 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2040 = (v2035 + v2032);
            const Vector v2041 = (v2039 * v2040);
            const Vector v2042 = (v2041 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2043 = Vector::IfLess(v2041, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2041);
            const Vector v2044 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) / v2043);
            const Vector v2045 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2044);
            const Vector v2046 = (v2045 * v2045);
            const Vector v2047 = (v2042 * v2042);
            const Vector v2048 = (v2046 * v2046);
            const Vector v2049 = Vector::IfLess(v2041, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2047, v2048);
            const Vector v2065 = (input.m_ladder.m_lowPass.m_gain * input.m_ladder.m_lowPass.m_gain);
            const Vector v2066 = (input.m_ladder.m_lowPass.m_gain * (v2065 + Vector::Splat(27)));
            const Vector v2067 = Vector::FusedMultiplyAdd(input.m_ladder.m_lowPass.m_gain * Vector::Splat(9), input.m_ladder.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2068 = (v2066 / v2067);
            const Vector v2069 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2068));
            const Vector v2070 = (input.m_ladder.m_lowPass.m_gain / v2069);
            const Vector v2071 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2038);
            const Vector v2072 = (v2038 / v2071);
            const Vector v2073 = (v2072 * v2070);
            const Vector v2074 = (v2073 * v2073);
            const Vector v2075 = (v2074 * v2074);
            const Vector v2076 = (v2075 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2077 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2076);
            const Vector v2078 = (input.m_ladder.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2079 = (input.m_ladder.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2080 = Vector::IfLess(v2077, v2078, v2077, v2079);
            const Vector v2081 = (v2049 - v2080);
            const Vector v2082 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2081);
            const Vector v2083 = (v2082 * v2082);
            const Vector v2119 = (input.m_ladder.m_lowPass.m_gain * input.m_ladder.m_lowPass.m_gain);
            const Vector v2120 = (input.m_ladder.m_lowPass.m_gain * (v2119 + Vector::Splat(27)));
            const Vector v2121 = Vector::FusedMultiplyAdd(input.m_ladder.m_lowPass.m_gain * Vector::Splat(9), input.m_ladder.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2122 = (v2120 / v2121);
            const Vector v2123 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2122));
            const Vector v2124 = (input.m_ladder.m_lowPass.m_gain / v2123);
            const Vector v2137 = (v2124 * v2124);
            const Vector v2138 = (v2137 * v2124);
            const Vector v2139 = (v2138 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2e0000000p-66)));
            const Vector v2140 = Vector::IfLess(v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v23, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2246 = input.m_ladder.m_lowPass.m_gain;
            const Vector v2247 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2248 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2249 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2250 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2251 = input.m_ladder.m_lowPass.m_resonance;
            state.m_ladder.m_processor.m_core.m_lowPass.m_alpha = v78;
            state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_gain = v2246;
            state.m_ladder.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain = v180;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_k = v2247;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a1 = v505;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2 = v563;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a3 = v621;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_k = v2248;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a1 = v848;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2 = v906;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a3 = v964;
            state.m_ladder.m_processor.m_core.m_lowPass.m_inputEnvelope.m_powerAlpha = v1166;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_k = v2249;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 = v1297;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2 = v1355;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3 = v1413;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_k = v2250;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 = v1640;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2 = v1698;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3 = v1756;
            state.m_ladder.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_powerAlpha = v1958;
            state.m_ladder.m_processor.m_core.m_lowPass.m_baseFeedback = v2027;
            state.m_ladder.m_processor.m_core.m_lowPass.m_referencePowerGain = v2083;
            state.m_ladder.m_processor.m_core.m_lowPass.m_dampingScale = v2139;
            state.m_ladder.m_processor.m_core.m_lowPass.m_cutoff = v2140;
            state.m_ladder.m_processor.m_core.m_lowPass.m_requestedResonance = v2251;
        }
        else
        {
        }

        const Vector v2252 = Math4096::TanPi(input.m_ladder.m_highPass.m_cutoff);
        const Vector v2253 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_ladder.m_highPass.m_q);
        const Vector v2258 = (v2252 + v2253);
        const Vector v2259 = Vector::FusedMultiplyAdd(v2252, v2258, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2260 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2259);
        const Vector v2262 = (v2252 + v2253);
        const Vector v2263 = Vector::FusedMultiplyAdd(v2252, v2262, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2264 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2263);
        const Vector v2265 = (v2252 * v2264);
        const Vector v2266 = (v2252 + v2253);
        const Vector v2267 = Vector::FusedMultiplyAdd(v2252, v2266, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2268 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2267);
        const Vector v2269 = (v2252 * v2268);
        const Vector v2270 = (v2252 * v2269);
        state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_k = v2253;
        state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a1 = v2260;
        state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a2 = v2265;
        state.m_ladder.m_processor.m_core.m_highPass.m_stage1.m_a3 = v2270;
        const Vector v2279 = Math4096::TanPi(input.m_ladder.m_highPass.m_cutoff);
        const Vector v2280 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_ladder.m_highPass.m_q);
        const Vector v2285 = (v2279 + v2280);
        const Vector v2286 = Vector::FusedMultiplyAdd(v2279, v2285, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2287 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2286);
        const Vector v2289 = (v2279 + v2280);
        const Vector v2290 = Vector::FusedMultiplyAdd(v2279, v2289, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2291 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2290);
        const Vector v2292 = (v2279 * v2291);
        const Vector v2293 = (v2279 + v2280);
        const Vector v2294 = Vector::FusedMultiplyAdd(v2279, v2293, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2295 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2294);
        const Vector v2296 = (v2279 * v2295);
        const Vector v2297 = (v2279 * v2296);
        state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_k = v2280;
        state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a1 = v2287;
        state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a2 = v2292;
        state.m_ladder.m_processor.m_core.m_highPass.m_stage2.m_a3 = v2297;
        const Vector v2306 = input.m_ladder.m_rate;
        state.m_ladder.m_processor.m_core.m_reducer.m_freq = v2306;
        const Vector v2307 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2308 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v2309 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2310 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v2311 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2312 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2313 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2314 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2315 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2316 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v2317 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2318 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v2319 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2320 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        const Vector v2321 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v2322 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        state.m_svf.m_processor.m_knobs.m_lowCutoff.m_previous = v2307;
        state.m_svf.m_processor.m_knobs.m_lowCutoff.m_mapped = v2308;
        state.m_svf.m_processor.m_knobs.m_highCutoff.m_previous = v2309;
        state.m_svf.m_processor.m_knobs.m_highCutoff.m_mapped = v2310;
        state.m_svf.m_processor.m_knobs.m_lowResonance.m_previous = v2311;
        state.m_svf.m_processor.m_knobs.m_lowResonance.m_mapped = v2312;
        state.m_svf.m_processor.m_knobs.m_highResonance.m_previous = v2313;
        state.m_svf.m_processor.m_knobs.m_highResonance.m_mapped = v2314;
        state.m_svf.m_processor.m_knobs.m_drive.m_previous = v2315;
        state.m_svf.m_processor.m_knobs.m_drive.m_mapped = v2316;
        state.m_svf.m_processor.m_knobs.m_reducer.m_previous = v2317;
        state.m_svf.m_processor.m_knobs.m_reducer.m_mapped = v2318;
        state.m_svf.m_processor.m_highQ.m_previous = v2319;
        state.m_svf.m_processor.m_highQ.m_mapped = v2320;
        state.m_svf.m_processor.m_lowQ.m_previous = v2321;
        state.m_svf.m_processor.m_lowQ.m_mapped = v2322;
        const Vector v2323 = Math4096::TanPi(input.m_svf.m_lowPass.m_cutoff);
        const Vector v2324 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_svf.m_lowPass.m_q);
        const Vector v2329 = (v2323 + v2324);
        const Vector v2330 = Vector::FusedMultiplyAdd(v2323, v2329, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2331 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2330);
        const Vector v2333 = (v2323 + v2324);
        const Vector v2334 = Vector::FusedMultiplyAdd(v2323, v2333, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2335 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2334);
        const Vector v2336 = (v2323 * v2335);
        const Vector v2337 = (v2323 + v2324);
        const Vector v2338 = Vector::FusedMultiplyAdd(v2323, v2337, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2339 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2338);
        const Vector v2340 = (v2323 * v2339);
        const Vector v2341 = (v2323 * v2340);
        state.m_svf.m_processor.m_core.m_lowPass.m_k = v2324;
        state.m_svf.m_processor.m_core.m_lowPass.m_a1 = v2331;
        state.m_svf.m_processor.m_core.m_lowPass.m_a2 = v2336;
        state.m_svf.m_processor.m_core.m_lowPass.m_a3 = v2341;
        const Vector v2350 = Math4096::TanPi(input.m_svf.m_highPass.m_cutoff);
        const Vector v2351 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_svf.m_highPass.m_q);
        const Vector v2356 = (v2350 + v2351);
        const Vector v2357 = Vector::FusedMultiplyAdd(v2350, v2356, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2358 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2357);
        const Vector v2360 = (v2350 + v2351);
        const Vector v2361 = Vector::FusedMultiplyAdd(v2350, v2360, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2362 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2361);
        const Vector v2363 = (v2350 * v2362);
        const Vector v2364 = (v2350 + v2351);
        const Vector v2365 = Vector::FusedMultiplyAdd(v2350, v2364, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2366 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2365);
        const Vector v2367 = (v2350 * v2366);
        const Vector v2368 = (v2350 * v2367);
        state.m_svf.m_processor.m_core.m_highPass.m_k = v2351;
        state.m_svf.m_processor.m_core.m_highPass.m_a1 = v2358;
        state.m_svf.m_processor.m_core.m_highPass.m_a2 = v2363;
        state.m_svf.m_processor.m_core.m_highPass.m_a3 = v2368;
        const Vector v2377 = state.m_svf.m_processor.m_core.m_saturation.m_gain;
        const bool v2379 = (input.m_svf.m_gain != v2377);
        const bool v2380 = (v2379 == true);
        if (v2380)
        {
            const Vector v2381 = (input.m_svf.m_gain * input.m_svf.m_gain);
            const Vector v2382 = (input.m_svf.m_gain * (v2381 + Vector::Splat(27)));
            const Vector v2383 = Vector::FusedMultiplyAdd(input.m_svf.m_gain * Vector::Splat(9), input.m_svf.m_gain, Vector::Splat(27));
            const Vector v2384 = (v2382 / v2383);
            const Vector v2385 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2384));
            const Vector v2386 = input.m_svf.m_gain;
            state.m_svf.m_processor.m_core.m_saturation.m_gain = v2386;
            state.m_svf.m_processor.m_core.m_saturation.m_tanhGain = v2385;
        }
        else
        {
        }

        const Vector v2387 = input.m_svf.m_rate;
        state.m_svf.m_processor.m_core.m_reducer.m_freq = v2387;
    }

};
