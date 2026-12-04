#pragma once

// Generated from DSP.VoiceShape.ladder. Do not edit.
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
struct VoiceShapeLadder
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            Vector m_alpha;
            struct
            {
                Vector m_gain;
                Vector m_tanhGain;
            } m_saturation;

            Vector m_stage1;
            Vector m_stage2;
            Vector m_stage3;
            Vector m_stage4;
            struct
            {
                struct
                {
                    Vector m_k;
                    Vector m_a1;
                    Vector m_a2;
                    Vector m_a3;
                    Vector m_ic1;
                    Vector m_ic2;
                } m_stage1;

                struct
                {
                    Vector m_k;
                    Vector m_a1;
                    Vector m_a2;
                    Vector m_a3;
                    Vector m_ic1;
                    Vector m_ic2;
                } m_stage2;

                Vector m_power;
                Vector m_powerAlpha;
            } m_inputEnvelope;

            struct
            {
                struct
                {
                    Vector m_k;
                    Vector m_a1;
                    Vector m_a2;
                    Vector m_a3;
                    Vector m_ic1;
                    Vector m_ic2;
                } m_stage1;

                struct
                {
                    Vector m_k;
                    Vector m_a1;
                    Vector m_a2;
                    Vector m_a3;
                    Vector m_ic1;
                    Vector m_ic2;
                } m_stage2;

                Vector m_power;
                Vector m_powerAlpha;
            } m_feedbackEnvelope;

            Vector m_baseFeedback;
            Vector m_referencePowerGain;
            Vector m_dampingScale;
            Vector m_cutoff;
            Vector m_requestedResonance;
        } m_lowPass;

        struct
        {
            struct
            {
                Vector m_k;
                Vector m_a1;
                Vector m_a2;
                Vector m_a3;
                Vector m_ic1;
                Vector m_ic2;
            } m_stage1;

            struct
            {
                Vector m_k;
                Vector m_a1;
                Vector m_a2;
                Vector m_a3;
                Vector m_ic1;
                Vector m_ic2;
            } m_stage2;

        } m_highPass;

        struct
        {
            Vector m_phase;
            Vector m_output;
            Vector m_freq;
        } m_reducer;

    };

    struct Input
    {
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
        } m_controls;

        Vector m_sample;
    };

    template<typename State, typename InputView>
    static Vector Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v1 = state.m_lowPass.m_saturation.m_gain;
        const Vector v38 = state.m_lowPass.m_cutoff;
        const Vector v39 = state.m_lowPass.m_requestedResonance;
        const Vector v40 = Vector::IfLess(input.m_controls.m_lowPass.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), input.m_controls.m_lowPass.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const bool v41 = (v40 != v38);
        bool v43;
        if (v41)
        {
            v43 = true;
        }
        else
        {
            const bool v42 = (input.m_controls.m_lowPass.m_resonance != v39);
            v43 = v42;
        }

        bool v45;
        if (v43)
        {
            v45 = true;
        }
        else
        {
            const bool v44 = (input.m_controls.m_lowPass.m_gain != v1);
            v45 = v44;
        }

        const bool v46 = (v45 == true);
        if (v46)
        {
            const Vector v47 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v48 = (v47 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v49 = Math4096::Sin2pi(v48);
            const Vector v50 = (v49 * v49);
            const Vector v51 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v50);
            const Vector v52 = v51.Sqrt();
            const Vector v53 = (v49 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v54 = (v52 - v49);
            const Vector v55 = (v53 * v54);
            const Vector v153 = (input.m_controls.m_lowPass.m_gain * input.m_controls.m_lowPass.m_gain);
            const Vector v154 = (input.m_controls.m_lowPass.m_gain * (v153 + Vector::Splat(27)));
            const Vector v155 = Vector::FusedMultiplyAdd(input.m_controls.m_lowPass.m_gain * Vector::Splat(9), input.m_controls.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v156 = (v154 / v155);
            const Vector v157 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v156));
            const Vector v427 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v428 = (v427 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v429 = Math4096::Sin2pi(v428);
            const Vector v430 = (v429 * v429);
            const Vector v431 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v430);
            const Vector v432 = v431.Sqrt();
            const Vector v436 = (v429 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v437 = (v432 + v429);
            const Vector v438 = (v436 * v437);
            const Vector v447 = (v438 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v448 = (v438 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v449 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v447, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v448);
            const Vector v450 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v449);
            const Vector v451 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v449);
            const Vector v452 = (v450 * v451);
            const Vector v455 = (v449 * v449);
            const Vector v456 = (v455 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v457 = Vector::IfLess(v452, v456, v456, v452);
            const Vector v458 = v457.Sqrt();
            const Vector v459 = (v449 / v458);
            const Vector v480 = (v459 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v481 = Vector::FusedMultiplyAdd(v459, v480, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v482 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v481);
            const Vector v484 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v485 = (v484 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v486 = Math4096::Sin2pi(v485);
            const Vector v487 = (v486 * v486);
            const Vector v488 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v487);
            const Vector v489 = v488.Sqrt();
            const Vector v493 = (v486 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v494 = (v489 + v486);
            const Vector v495 = (v493 * v494);
            const Vector v504 = (v495 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v505 = (v495 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v506 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v504, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v505);
            const Vector v507 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v506);
            const Vector v508 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v506);
            const Vector v509 = (v507 * v508);
            const Vector v512 = (v506 * v506);
            const Vector v513 = (v512 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v514 = Vector::IfLess(v509, v513, v513, v509);
            const Vector v515 = v514.Sqrt();
            const Vector v516 = (v506 / v515);
            const Vector v537 = (v516 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v538 = Vector::FusedMultiplyAdd(v516, v537, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v539 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v538);
            const Vector v540 = (v516 * v539);
            const Vector v541 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v542 = (v541 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v543 = Math4096::Sin2pi(v542);
            const Vector v544 = (v543 * v543);
            const Vector v545 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v544);
            const Vector v546 = v545.Sqrt();
            const Vector v550 = (v543 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v551 = (v546 + v543);
            const Vector v552 = (v550 * v551);
            const Vector v561 = (v552 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v562 = (v552 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v563 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v561, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v562);
            const Vector v564 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v563);
            const Vector v565 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v563);
            const Vector v566 = (v564 * v565);
            const Vector v569 = (v563 * v563);
            const Vector v570 = (v569 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v571 = Vector::IfLess(v566, v570, v570, v566);
            const Vector v572 = v571.Sqrt();
            const Vector v573 = (v563 / v572);
            const Vector v594 = (v573 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v595 = Vector::FusedMultiplyAdd(v573, v594, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v596 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v595);
            const Vector v597 = (v573 * v596);
            const Vector v598 = (v573 * v597);
            const Vector v770 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v771 = (v770 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v772 = Math4096::Sin2pi(v771);
            const Vector v773 = (v772 * v772);
            const Vector v774 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v773);
            const Vector v775 = v774.Sqrt();
            const Vector v779 = (v772 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v780 = (v775 + v772);
            const Vector v781 = (v779 * v780);
            const Vector v790 = (v781 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v791 = (v781 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v792 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v790, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v791);
            const Vector v793 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v792);
            const Vector v794 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v792);
            const Vector v795 = (v793 * v794);
            const Vector v798 = (v792 * v792);
            const Vector v799 = (v798 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v800 = Vector::IfLess(v795, v799, v799, v795);
            const Vector v801 = v800.Sqrt();
            const Vector v802 = (v792 / v801);
            const Vector v823 = (v802 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v824 = Vector::FusedMultiplyAdd(v802, v823, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v825 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v824);
            const Vector v827 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v828 = (v827 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v829 = Math4096::Sin2pi(v828);
            const Vector v830 = (v829 * v829);
            const Vector v831 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v830);
            const Vector v832 = v831.Sqrt();
            const Vector v836 = (v829 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v837 = (v832 + v829);
            const Vector v838 = (v836 * v837);
            const Vector v847 = (v838 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v848 = (v838 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v849 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v847, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v848);
            const Vector v850 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v849);
            const Vector v851 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v849);
            const Vector v852 = (v850 * v851);
            const Vector v855 = (v849 * v849);
            const Vector v856 = (v855 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v857 = Vector::IfLess(v852, v856, v856, v852);
            const Vector v858 = v857.Sqrt();
            const Vector v859 = (v849 / v858);
            const Vector v880 = (v859 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v881 = Vector::FusedMultiplyAdd(v859, v880, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v882 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v881);
            const Vector v883 = (v859 * v882);
            const Vector v884 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v885 = (v884 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v886 = Math4096::Sin2pi(v885);
            const Vector v887 = (v886 * v886);
            const Vector v888 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v887);
            const Vector v889 = v888.Sqrt();
            const Vector v893 = (v886 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v894 = (v889 + v886);
            const Vector v895 = (v893 * v894);
            const Vector v904 = (v895 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v905 = (v895 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v906 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v904, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v905);
            const Vector v907 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v906);
            const Vector v908 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v906);
            const Vector v909 = (v907 * v908);
            const Vector v912 = (v906 * v906);
            const Vector v913 = (v912 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v914 = Vector::IfLess(v909, v913, v913, v909);
            const Vector v915 = v914.Sqrt();
            const Vector v916 = (v906 / v915);
            const Vector v937 = (v916 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v938 = Vector::FusedMultiplyAdd(v916, v937, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v939 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v938);
            const Vector v940 = (v916 * v939);
            const Vector v941 = (v916 * v940);
            const Vector v1109 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1110 = (v1109 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1111 = Math4096::Sin2pi(v1110);
            const Vector v1143 = (v1111 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1219 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1220 = (v1219 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1221 = Math4096::Sin2pi(v1220);
            const Vector v1222 = (v1221 * v1221);
            const Vector v1223 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1222);
            const Vector v1224 = v1223.Sqrt();
            const Vector v1228 = (v1221 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1229 = (v1224 + v1221);
            const Vector v1230 = (v1228 * v1229);
            const Vector v1239 = (v1230 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1240 = (v1230 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1241 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1239, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1240);
            const Vector v1242 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1241);
            const Vector v1243 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1241);
            const Vector v1244 = (v1242 * v1243);
            const Vector v1247 = (v1241 * v1241);
            const Vector v1248 = (v1247 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1249 = Vector::IfLess(v1244, v1248, v1248, v1244);
            const Vector v1250 = v1249.Sqrt();
            const Vector v1251 = (v1241 / v1250);
            const Vector v1272 = (v1251 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1273 = Vector::FusedMultiplyAdd(v1251, v1272, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1274 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1273);
            const Vector v1276 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1277 = (v1276 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1278 = Math4096::Sin2pi(v1277);
            const Vector v1279 = (v1278 * v1278);
            const Vector v1280 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1279);
            const Vector v1281 = v1280.Sqrt();
            const Vector v1285 = (v1278 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1286 = (v1281 + v1278);
            const Vector v1287 = (v1285 * v1286);
            const Vector v1296 = (v1287 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1297 = (v1287 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1298 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1296, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1297);
            const Vector v1299 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1298);
            const Vector v1300 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1298);
            const Vector v1301 = (v1299 * v1300);
            const Vector v1304 = (v1298 * v1298);
            const Vector v1305 = (v1304 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1306 = Vector::IfLess(v1301, v1305, v1305, v1301);
            const Vector v1307 = v1306.Sqrt();
            const Vector v1308 = (v1298 / v1307);
            const Vector v1329 = (v1308 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1330 = Vector::FusedMultiplyAdd(v1308, v1329, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1331 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1330);
            const Vector v1332 = (v1308 * v1331);
            const Vector v1333 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1334 = (v1333 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1335 = Math4096::Sin2pi(v1334);
            const Vector v1336 = (v1335 * v1335);
            const Vector v1337 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1336);
            const Vector v1338 = v1337.Sqrt();
            const Vector v1342 = (v1335 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1343 = (v1338 + v1335);
            const Vector v1344 = (v1342 * v1343);
            const Vector v1353 = (v1344 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1354 = (v1344 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1355 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1353, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1354);
            const Vector v1356 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1355);
            const Vector v1357 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1355);
            const Vector v1358 = (v1356 * v1357);
            const Vector v1361 = (v1355 * v1355);
            const Vector v1362 = (v1361 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1363 = Vector::IfLess(v1358, v1362, v1362, v1358);
            const Vector v1364 = v1363.Sqrt();
            const Vector v1365 = (v1355 / v1364);
            const Vector v1386 = (v1365 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1387 = Vector::FusedMultiplyAdd(v1365, v1386, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1388 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1387);
            const Vector v1389 = (v1365 * v1388);
            const Vector v1390 = (v1365 * v1389);
            const Vector v1562 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1563 = (v1562 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1564 = Math4096::Sin2pi(v1563);
            const Vector v1565 = (v1564 * v1564);
            const Vector v1566 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1565);
            const Vector v1567 = v1566.Sqrt();
            const Vector v1571 = (v1564 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1572 = (v1567 + v1564);
            const Vector v1573 = (v1571 * v1572);
            const Vector v1582 = (v1573 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1583 = (v1573 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1584 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1582, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1583);
            const Vector v1585 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1584);
            const Vector v1586 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1584);
            const Vector v1587 = (v1585 * v1586);
            const Vector v1590 = (v1584 * v1584);
            const Vector v1591 = (v1590 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1592 = Vector::IfLess(v1587, v1591, v1591, v1587);
            const Vector v1593 = v1592.Sqrt();
            const Vector v1594 = (v1584 / v1593);
            const Vector v1615 = (v1594 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1616 = Vector::FusedMultiplyAdd(v1594, v1615, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1617 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1616);
            const Vector v1619 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1620 = (v1619 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1621 = Math4096::Sin2pi(v1620);
            const Vector v1622 = (v1621 * v1621);
            const Vector v1623 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1622);
            const Vector v1624 = v1623.Sqrt();
            const Vector v1628 = (v1621 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1629 = (v1624 + v1621);
            const Vector v1630 = (v1628 * v1629);
            const Vector v1639 = (v1630 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1640 = (v1630 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1641 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1639, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1640);
            const Vector v1642 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1641);
            const Vector v1643 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1641);
            const Vector v1644 = (v1642 * v1643);
            const Vector v1647 = (v1641 * v1641);
            const Vector v1648 = (v1647 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1649 = Vector::IfLess(v1644, v1648, v1648, v1644);
            const Vector v1650 = v1649.Sqrt();
            const Vector v1651 = (v1641 / v1650);
            const Vector v1672 = (v1651 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1673 = Vector::FusedMultiplyAdd(v1651, v1672, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1674 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1673);
            const Vector v1675 = (v1651 * v1674);
            const Vector v1676 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1677 = (v1676 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1678 = Math4096::Sin2pi(v1677);
            const Vector v1679 = (v1678 * v1678);
            const Vector v1680 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1679);
            const Vector v1681 = v1680.Sqrt();
            const Vector v1685 = (v1678 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1686 = (v1681 + v1678);
            const Vector v1687 = (v1685 * v1686);
            const Vector v1696 = (v1687 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1697 = (v1687 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1698 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1696, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1697);
            const Vector v1699 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1698);
            const Vector v1700 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1698);
            const Vector v1701 = (v1699 * v1700);
            const Vector v1704 = (v1698 * v1698);
            const Vector v1705 = (v1704 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1706 = Vector::IfLess(v1701, v1705, v1705, v1701);
            const Vector v1707 = v1706.Sqrt();
            const Vector v1708 = (v1698 / v1707);
            const Vector v1729 = (v1708 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1730 = Vector::FusedMultiplyAdd(v1708, v1729, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1731 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1730);
            const Vector v1732 = (v1708 * v1731);
            const Vector v1733 = (v1708 * v1732);
            const Vector v1901 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1902 = (v1901 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1903 = Math4096::Sin2pi(v1902);
            const Vector v1935 = (v1903 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1954 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1955 = (v1954 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1956 = Math4096::Sin2pi(v1955);
            const Vector v1957 = (v1956 * v1956);
            const Vector v1958 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1957);
            const Vector v1959 = v1958.Sqrt();
            const Vector v1960 = (v1956 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1961 = (v1959 - v1956);
            const Vector v1962 = (v1960 * v1961);
            const Vector v1989 = (input.m_controls.m_lowPass.m_gain * input.m_controls.m_lowPass.m_gain);
            const Vector v1990 = (input.m_controls.m_lowPass.m_gain * (v1989 + Vector::Splat(27)));
            const Vector v1991 = Vector::FusedMultiplyAdd(input.m_controls.m_lowPass.m_gain * Vector::Splat(9), input.m_controls.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v1992 = (v1990 / v1991);
            const Vector v1993 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v1992));
            const Vector v1994 = (input.m_controls.m_lowPass.m_gain / v1993);
            const Vector v1995 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1962);
            const Vector v1996 = (v1962 / v1995);
            const Vector v1997 = (v1996 * v1994);
            const Vector v1998 = (v1997 * v1997);
            const Vector v1999 = (v1998 * v1998);
            const Vector v2000 = (v1999 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2001 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2000);
            const Vector v2002 = (input.m_controls.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2003 = (input.m_controls.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2004 = Vector::IfLess(v2001, v2002, v2001, v2003);
            const Vector v2007 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2008 = (v2007 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2009 = Math4096::Sin2pi(v2008);
            const Vector v2010 = (v2009 * v2009);
            const Vector v2011 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2010);
            const Vector v2012 = v2011.Sqrt();
            const Vector v2013 = (v2009 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2014 = (v2012 - v2009);
            const Vector v2015 = (v2013 * v2014);
            const Vector v2016 = (v2009 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2017 = (v2012 + v2009);
            const Vector v2018 = (v2016 * v2017);
            const Vector v2019 = (v2018 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2020 = Vector::IfLess(v2018, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2018);
            const Vector v2021 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) / v2020);
            const Vector v2022 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2021);
            const Vector v2023 = (v2022 * v2022);
            const Vector v2024 = (v2019 * v2019);
            const Vector v2025 = (v2023 * v2023);
            const Vector v2026 = Vector::IfLess(v2018, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2024, v2025);
            const Vector v2042 = (input.m_controls.m_lowPass.m_gain * input.m_controls.m_lowPass.m_gain);
            const Vector v2043 = (input.m_controls.m_lowPass.m_gain * (v2042 + Vector::Splat(27)));
            const Vector v2044 = Vector::FusedMultiplyAdd(input.m_controls.m_lowPass.m_gain * Vector::Splat(9), input.m_controls.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2045 = (v2043 / v2044);
            const Vector v2046 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2045));
            const Vector v2047 = (input.m_controls.m_lowPass.m_gain / v2046);
            const Vector v2048 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2015);
            const Vector v2049 = (v2015 / v2048);
            const Vector v2050 = (v2049 * v2047);
            const Vector v2051 = (v2050 * v2050);
            const Vector v2052 = (v2051 * v2051);
            const Vector v2053 = (v2052 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2054 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2053);
            const Vector v2055 = (input.m_controls.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2056 = (input.m_controls.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2057 = Vector::IfLess(v2054, v2055, v2054, v2056);
            const Vector v2058 = (v2026 - v2057);
            const Vector v2059 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2058);
            const Vector v2060 = (v2059 * v2059);
            const Vector v2096 = (input.m_controls.m_lowPass.m_gain * input.m_controls.m_lowPass.m_gain);
            const Vector v2097 = (input.m_controls.m_lowPass.m_gain * (v2096 + Vector::Splat(27)));
            const Vector v2098 = Vector::FusedMultiplyAdd(input.m_controls.m_lowPass.m_gain * Vector::Splat(9), input.m_controls.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2099 = (v2097 / v2098);
            const Vector v2100 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2099));
            const Vector v2101 = (input.m_controls.m_lowPass.m_gain / v2100);
            const Vector v2114 = (v2101 * v2101);
            const Vector v2115 = (v2114 * v2101);
            const Vector v2116 = (v2115 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2e0000000p-66)));
            const Vector v2117 = Vector::IfLess(v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v40, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2223 = input.m_controls.m_lowPass.m_gain;
            const Vector v2224 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2225 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2226 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2227 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2228 = input.m_controls.m_lowPass.m_resonance;
            state.m_lowPass.m_alpha = v55;
            state.m_lowPass.m_saturation.m_gain = v2223;
            state.m_lowPass.m_saturation.m_tanhGain = v157;
            state.m_lowPass.m_inputEnvelope.m_stage1.m_k = v2224;
            state.m_lowPass.m_inputEnvelope.m_stage1.m_a1 = v482;
            state.m_lowPass.m_inputEnvelope.m_stage1.m_a2 = v540;
            state.m_lowPass.m_inputEnvelope.m_stage1.m_a3 = v598;
            state.m_lowPass.m_inputEnvelope.m_stage2.m_k = v2225;
            state.m_lowPass.m_inputEnvelope.m_stage2.m_a1 = v825;
            state.m_lowPass.m_inputEnvelope.m_stage2.m_a2 = v883;
            state.m_lowPass.m_inputEnvelope.m_stage2.m_a3 = v941;
            state.m_lowPass.m_inputEnvelope.m_powerAlpha = v1143;
            state.m_lowPass.m_feedbackEnvelope.m_stage1.m_k = v2226;
            state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 = v1274;
            state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2 = v1332;
            state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3 = v1390;
            state.m_lowPass.m_feedbackEnvelope.m_stage2.m_k = v2227;
            state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 = v1617;
            state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2 = v1675;
            state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3 = v1733;
            state.m_lowPass.m_feedbackEnvelope.m_powerAlpha = v1935;
            state.m_lowPass.m_baseFeedback = v2004;
            state.m_lowPass.m_referencePowerGain = v2060;
            state.m_lowPass.m_dampingScale = v2116;
            state.m_lowPass.m_cutoff = v2117;
            state.m_lowPass.m_requestedResonance = v2228;
        }
        else
        {
        }

        const Vector v2229 = Math4096::TanPi(input.m_controls.m_highPass.m_cutoff);
        const Vector v2230 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_controls.m_highPass.m_q);
        const Vector v2235 = (v2229 + v2230);
        const Vector v2236 = Vector::FusedMultiplyAdd(v2229, v2235, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2237 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2236);
        const Vector v2239 = (v2229 + v2230);
        const Vector v2240 = Vector::FusedMultiplyAdd(v2229, v2239, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2241 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2240);
        const Vector v2242 = (v2229 * v2241);
        const Vector v2243 = (v2229 + v2230);
        const Vector v2244 = Vector::FusedMultiplyAdd(v2229, v2243, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2245 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2244);
        const Vector v2246 = (v2229 * v2245);
        const Vector v2247 = (v2229 * v2246);
        const Vector v2256 = Math4096::TanPi(input.m_controls.m_highPass.m_cutoff);
        const Vector v2257 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_controls.m_highPass.m_q);
        const Vector v2262 = (v2256 + v2257);
        const Vector v2263 = Vector::FusedMultiplyAdd(v2256, v2262, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2264 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2263);
        const Vector v2266 = (v2256 + v2257);
        const Vector v2267 = Vector::FusedMultiplyAdd(v2256, v2266, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2268 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2267);
        const Vector v2269 = (v2256 * v2268);
        const Vector v2270 = (v2256 + v2257);
        const Vector v2271 = Vector::FusedMultiplyAdd(v2256, v2270, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2272 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2271);
        const Vector v2273 = (v2256 * v2272);
        const Vector v2274 = (v2256 * v2273);
        state.m_highPass.m_stage1.m_k = v2230;
        state.m_highPass.m_stage1.m_a1 = v2237;
        state.m_highPass.m_stage1.m_a2 = v2242;
        state.m_highPass.m_stage1.m_a3 = v2247;
        state.m_highPass.m_stage2.m_k = v2257;
        state.m_highPass.m_stage2.m_a1 = v2264;
        state.m_highPass.m_stage2.m_a2 = v2269;
        state.m_highPass.m_stage2.m_a3 = v2274;
        const Vector v2283 = input.m_controls.m_rate;
        state.m_reducer.m_freq = v2283;
        const Vector v2284 = (state.m_lowPass.m_referencePowerGain * state.m_lowPass.m_inputEnvelope.m_power);
        const Vector v2285 = (state.m_lowPass.m_feedbackEnvelope.m_power - v2284);
        const Vector v2286 = (state.m_lowPass.m_referencePowerGain * state.m_lowPass.m_inputEnvelope.m_power);
        const Vector v2287 = (state.m_lowPass.m_feedbackEnvelope.m_power - v2286);
        const Vector v2288 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)), v2285, v2287, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v2289 = (state.m_lowPass.m_inputEnvelope.m_power + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc76p-50f : 0x15798ec0000000p-79)));
        const Vector v2290 = (v2288 / v2289);
        const Vector v2291 = (state.m_lowPass.m_dampingScale * v2290);
        const Vector v2292 = (v2291 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2293 = (state.m_lowPass.m_baseFeedback / v2292);
        const Vector v2294 = (v2293 * state.m_lowPass.m_stage4);
        const Vector v2295 = (input.m_sample - v2294);
        const Vector v2296 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_lowPass.m_alpha);
        const Vector v2297 = (v2296 * state.m_lowPass.m_stage1);
        const Vector v2298 = Vector::FusedMultiplyAdd(state.m_lowPass.m_alpha, v2295, v2297);
        const Vector v2299 = (v2298 * state.m_lowPass.m_saturation.m_gain);
        const Vector v2300 = (v2299 * v2299);
        const Vector v2301 = (v2299 * (v2300 + Vector::Splat(27)));
        const Vector v2302 = Vector::FusedMultiplyAdd(v2299 * Vector::Splat(9), v2299, Vector::Splat(27));
        const Vector v2303 = (v2301 / v2302);
        const Vector v2304 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2303));
        const Vector v2305 = (v2304 / state.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2306 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_lowPass.m_alpha);
        const Vector v2307 = (v2306 * state.m_lowPass.m_stage2);
        const Vector v2308 = Vector::FusedMultiplyAdd(state.m_lowPass.m_alpha, v2305, v2307);
        const Vector v2309 = (v2308 * state.m_lowPass.m_saturation.m_gain);
        const Vector v2310 = (v2309 * v2309);
        const Vector v2311 = (v2309 * (v2310 + Vector::Splat(27)));
        const Vector v2312 = Vector::FusedMultiplyAdd(v2309 * Vector::Splat(9), v2309, Vector::Splat(27));
        const Vector v2313 = (v2311 / v2312);
        const Vector v2314 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2313));
        const Vector v2315 = (v2314 / state.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2316 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_lowPass.m_alpha);
        const Vector v2317 = (v2316 * state.m_lowPass.m_stage3);
        const Vector v2318 = Vector::FusedMultiplyAdd(state.m_lowPass.m_alpha, v2315, v2317);
        const Vector v2319 = (v2318 * state.m_lowPass.m_saturation.m_gain);
        const Vector v2320 = (v2319 * v2319);
        const Vector v2321 = (v2319 * (v2320 + Vector::Splat(27)));
        const Vector v2322 = Vector::FusedMultiplyAdd(v2319 * Vector::Splat(9), v2319, Vector::Splat(27));
        const Vector v2323 = (v2321 / v2322);
        const Vector v2324 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2323));
        const Vector v2325 = (v2324 / state.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2326 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - state.m_lowPass.m_alpha);
        const Vector v2327 = (v2326 * state.m_lowPass.m_stage4);
        const Vector v2328 = Vector::FusedMultiplyAdd(state.m_lowPass.m_alpha, v2325, v2327);
        const Vector v2329 = (v2328 * state.m_lowPass.m_saturation.m_gain);
        const Vector v2330 = (v2329 * v2329);
        const Vector v2331 = (v2329 * (v2330 + Vector::Splat(27)));
        const Vector v2332 = Vector::FusedMultiplyAdd(v2329 * Vector::Splat(9), v2329, Vector::Splat(27));
        const Vector v2333 = (v2331 / v2332);
        const Vector v2334 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2333));
        const Vector v2335 = (v2334 / state.m_lowPass.m_saturation.m_tanhGain);
        const Vector v2336 = (v2293 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2337 = (v2335 * v2336);
        const Vector v2338 = (input.m_sample - state.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v2339 = (state.m_lowPass.m_inputEnvelope.m_stage1.m_a1 * state.m_lowPass.m_inputEnvelope.m_stage1.m_ic1);
        const Vector v2340 = Vector::FusedMultiplyAdd(state.m_lowPass.m_inputEnvelope.m_stage1.m_a2, v2338, v2339);
        const Vector v2341 = Vector::FusedMultiplyAdd(state.m_lowPass.m_inputEnvelope.m_stage1.m_a2, state.m_lowPass.m_inputEnvelope.m_stage1.m_ic1, state.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v2342 = Vector::FusedMultiplyAdd(state.m_lowPass.m_inputEnvelope.m_stage1.m_a3, v2338, v2341);
        const Vector v2346 = (-state.m_lowPass.m_inputEnvelope.m_stage1.m_ic1);
        const Vector v2347 = Vector::FusedMultiplyAdd(v2340, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2346);
        const Vector v2348 = (-state.m_lowPass.m_inputEnvelope.m_stage1.m_ic2);
        const Vector v2349 = Vector::FusedMultiplyAdd(v2342, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2348);
        const Vector v2354 = (v2340 - state.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v2355 = (state.m_lowPass.m_inputEnvelope.m_stage2.m_a1 * state.m_lowPass.m_inputEnvelope.m_stage2.m_ic1);
        const Vector v2356 = Vector::FusedMultiplyAdd(state.m_lowPass.m_inputEnvelope.m_stage2.m_a2, v2354, v2355);
        const Vector v2357 = Vector::FusedMultiplyAdd(state.m_lowPass.m_inputEnvelope.m_stage2.m_a2, state.m_lowPass.m_inputEnvelope.m_stage2.m_ic1, state.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v2358 = Vector::FusedMultiplyAdd(state.m_lowPass.m_inputEnvelope.m_stage2.m_a3, v2354, v2357);
        const Vector v2362 = (-state.m_lowPass.m_inputEnvelope.m_stage2.m_ic1);
        const Vector v2363 = Vector::FusedMultiplyAdd(v2356, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2362);
        const Vector v2364 = (-state.m_lowPass.m_inputEnvelope.m_stage2.m_ic2);
        const Vector v2365 = Vector::FusedMultiplyAdd(v2358, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2364);
        const Vector v2370 = (v2356 * v2356);
        const Vector v2371 = (v2370 - state.m_lowPass.m_inputEnvelope.m_power);
        const Vector v2372 = (state.m_lowPass.m_inputEnvelope.m_powerAlpha * v2371);
        const Vector v2373 = (state.m_lowPass.m_inputEnvelope.m_power + v2372);
        const Vector v2374 = (v2328 - state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v2375 = (state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 * state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1);
        const Vector v2376 = Vector::FusedMultiplyAdd(state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2, v2374, v2375);
        const Vector v2377 = Vector::FusedMultiplyAdd(state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2, state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1, state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v2378 = Vector::FusedMultiplyAdd(state.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3, v2374, v2377);
        const Vector v2382 = (-state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1);
        const Vector v2383 = Vector::FusedMultiplyAdd(v2376, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2382);
        const Vector v2384 = (-state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2);
        const Vector v2385 = Vector::FusedMultiplyAdd(v2378, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2384);
        const Vector v2390 = (v2376 - state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v2391 = (state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 * state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1);
        const Vector v2392 = Vector::FusedMultiplyAdd(state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2, v2390, v2391);
        const Vector v2393 = Vector::FusedMultiplyAdd(state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2, state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1, state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v2394 = Vector::FusedMultiplyAdd(state.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3, v2390, v2393);
        const Vector v2398 = (-state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1);
        const Vector v2399 = Vector::FusedMultiplyAdd(v2392, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2398);
        const Vector v2400 = (-state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2);
        const Vector v2401 = Vector::FusedMultiplyAdd(v2394, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2400);
        const Vector v2406 = (v2392 * v2392);
        const Vector v2407 = (v2406 - state.m_lowPass.m_feedbackEnvelope.m_power);
        const Vector v2408 = (state.m_lowPass.m_feedbackEnvelope.m_powerAlpha * v2407);
        const Vector v2409 = (state.m_lowPass.m_feedbackEnvelope.m_power + v2408);
        state.m_lowPass.m_stage1 = v2298;
        state.m_lowPass.m_stage2 = v2308;
        state.m_lowPass.m_stage3 = v2318;
        state.m_lowPass.m_stage4 = v2328;
        state.m_lowPass.m_inputEnvelope.m_stage1.m_ic1 = v2347;
        state.m_lowPass.m_inputEnvelope.m_stage1.m_ic2 = v2349;
        state.m_lowPass.m_inputEnvelope.m_stage2.m_ic1 = v2363;
        state.m_lowPass.m_inputEnvelope.m_stage2.m_ic2 = v2365;
        state.m_lowPass.m_inputEnvelope.m_power = v2373;
        state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic1 = v2383;
        state.m_lowPass.m_feedbackEnvelope.m_stage1.m_ic2 = v2385;
        state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic1 = v2399;
        state.m_lowPass.m_feedbackEnvelope.m_stage2.m_ic2 = v2401;
        state.m_lowPass.m_feedbackEnvelope.m_power = v2409;
        const Vector v2410 = Vector::IfLess(state.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0)));
        const Vector v2411 = (state.m_reducer.m_phase + v2410);
        const Vector v2412 = Vector::IfLess(v2411, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), state.m_reducer.m_output, v2337);
        const Vector v2413 = v2411.Floor();
        const Vector v2414 = (v2411 - v2413);
        const Vector v2415 = Vector::IfLess(v2411, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2411, v2414);
        const Vector v2416 = Vector::IfLess(state.m_reducer.m_freq, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v2412, v2337);
        state.m_reducer.m_phase = v2415;
        state.m_reducer.m_output = v2412;
        const Vector v2417 = (v2416 - state.m_highPass.m_stage1.m_ic2);
        const Vector v2418 = (state.m_highPass.m_stage1.m_a1 * state.m_highPass.m_stage1.m_ic1);
        const Vector v2419 = Vector::FusedMultiplyAdd(state.m_highPass.m_stage1.m_a2, v2417, v2418);
        const Vector v2420 = Vector::FusedMultiplyAdd(state.m_highPass.m_stage1.m_a2, state.m_highPass.m_stage1.m_ic1, state.m_highPass.m_stage1.m_ic2);
        const Vector v2421 = Vector::FusedMultiplyAdd(state.m_highPass.m_stage1.m_a3, v2417, v2420);
        const Vector v2422 = (-state.m_highPass.m_stage1.m_k);
        const Vector v2423 = Vector::FusedMultiplyAdd(v2422, v2419, v2416);
        const Vector v2424 = (v2423 - v2421);
        const Vector v2425 = (-state.m_highPass.m_stage1.m_ic1);
        const Vector v2426 = Vector::FusedMultiplyAdd(v2419, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2425);
        const Vector v2427 = (-state.m_highPass.m_stage1.m_ic2);
        const Vector v2428 = Vector::FusedMultiplyAdd(v2421, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2427);
        const Vector v2433 = (v2424 - state.m_highPass.m_stage2.m_ic2);
        const Vector v2434 = (state.m_highPass.m_stage2.m_a1 * state.m_highPass.m_stage2.m_ic1);
        const Vector v2435 = Vector::FusedMultiplyAdd(state.m_highPass.m_stage2.m_a2, v2433, v2434);
        const Vector v2436 = Vector::FusedMultiplyAdd(state.m_highPass.m_stage2.m_a2, state.m_highPass.m_stage2.m_ic1, state.m_highPass.m_stage2.m_ic2);
        const Vector v2437 = Vector::FusedMultiplyAdd(state.m_highPass.m_stage2.m_a3, v2433, v2436);
        const Vector v2438 = (-state.m_highPass.m_stage2.m_k);
        const Vector v2439 = Vector::FusedMultiplyAdd(v2438, v2435, v2424);
        const Vector v2440 = (v2439 - v2437);
        const Vector v2441 = (-state.m_highPass.m_stage2.m_ic1);
        const Vector v2442 = Vector::FusedMultiplyAdd(v2435, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2441);
        const Vector v2443 = (-state.m_highPass.m_stage2.m_ic2);
        const Vector v2444 = Vector::FusedMultiplyAdd(v2437, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2443);
        state.m_highPass.m_stage1.m_ic1 = v2426;
        state.m_highPass.m_stage1.m_ic2 = v2428;
        state.m_highPass.m_stage2.m_ic1 = v2442;
        state.m_highPass.m_stage2.m_ic2 = v2444;
        return v2440;
    }

};
