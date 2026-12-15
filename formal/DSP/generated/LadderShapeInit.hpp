#pragma once

// Generated from SmartGridOne.Shape.initializeLadder. Do not edit.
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
struct LadderShapeInit
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct Input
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
    };

    template<typename State, typename InputView>
    static void Process(State& state, [[maybe_unused]] const InputView& input)
    {
        const Vector v2 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v3 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x932226p-24f : 0x126444bba4828ap-53));
        const Vector v4 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v5 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v6 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v7 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v8 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v9 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v10 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v11 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-25f : 0x10000000000000p-54));
        const Vector v12 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v13 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
        const Vector v14 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0.0f : 0.0));
        const Vector v15 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53));
        state.m_processor.m_knobs.m_lowCutoff.m_previous = v2;
        state.m_processor.m_knobs.m_lowCutoff.m_mapped = v3;
        state.m_processor.m_knobs.m_highCutoff.m_previous = v4;
        state.m_processor.m_knobs.m_highCutoff.m_mapped = v5;
        state.m_processor.m_knobs.m_lowResonance.m_previous = v6;
        state.m_processor.m_knobs.m_lowResonance.m_mapped = v7;
        state.m_processor.m_knobs.m_highResonance.m_previous = v8;
        state.m_processor.m_knobs.m_highResonance.m_mapped = v9;
        state.m_processor.m_knobs.m_drive.m_previous = v10;
        state.m_processor.m_knobs.m_drive.m_mapped = v11;
        state.m_processor.m_knobs.m_reducer.m_previous = v12;
        state.m_processor.m_knobs.m_reducer.m_mapped = v13;
        state.m_processor.m_highQ.m_previous = v14;
        state.m_processor.m_highQ.m_mapped = v15;
        const Vector v16 = Vector::IfLess(input.m_lowPass.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), input.m_lowPass.m_cutoff, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v18 = state.m_processor.m_core.m_lowPass.m_saturation.m_gain;
        const Vector v55 = state.m_processor.m_core.m_lowPass.m_cutoff;
        const Vector v56 = state.m_processor.m_core.m_lowPass.m_requestedResonance;
        const bool v57 = (v16 != v55);
        bool v59;
        if (v57)
        {
            v59 = true;
        }
        else
        {
            const bool v58 = (input.m_lowPass.m_resonance != v56);
            v59 = v58;
        }

        bool v61;
        if (v59)
        {
            v61 = true;
        }
        else
        {
            const bool v60 = (input.m_lowPass.m_gain != v18);
            v61 = v60;
        }

        const bool v62 = (v61 == true);
        if (v62)
        {
            const Vector v63 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v64 = (v63 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v65 = Math4096::Sin2pi(v64);
            const Vector v66 = (v65 * v65);
            const Vector v67 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v66);
            const Vector v68 = v67.Sqrt();
            const Vector v69 = (v65 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v70 = (v68 - v65);
            const Vector v71 = (v69 * v70);
            const Vector v169 = (input.m_lowPass.m_gain * input.m_lowPass.m_gain);
            const Vector v170 = (input.m_lowPass.m_gain * (v169 + Vector::Splat(27)));
            const Vector v171 = Vector::FusedMultiplyAdd(input.m_lowPass.m_gain * Vector::Splat(9), input.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v172 = (v170 / v171);
            const Vector v173 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v172));
            const Vector v443 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v444 = (v443 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v445 = Math4096::Sin2pi(v444);
            const Vector v446 = (v445 * v445);
            const Vector v447 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v446);
            const Vector v448 = v447.Sqrt();
            const Vector v452 = (v445 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v453 = (v448 + v445);
            const Vector v454 = (v452 * v453);
            const Vector v463 = (v454 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v464 = (v454 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v465 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v463, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v464);
            const Vector v466 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v465);
            const Vector v467 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v465);
            const Vector v468 = (v466 * v467);
            const Vector v471 = (v465 * v465);
            const Vector v472 = (v471 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v473 = Vector::IfLess(v468, v472, v472, v468);
            const Vector v474 = v473.Sqrt();
            const Vector v475 = (v465 / v474);
            const Vector v496 = (v475 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v497 = Vector::FusedMultiplyAdd(v475, v496, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v498 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v497);
            const Vector v500 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v501 = (v500 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v502 = Math4096::Sin2pi(v501);
            const Vector v503 = (v502 * v502);
            const Vector v504 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v503);
            const Vector v505 = v504.Sqrt();
            const Vector v509 = (v502 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v510 = (v505 + v502);
            const Vector v511 = (v509 * v510);
            const Vector v520 = (v511 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v521 = (v511 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v522 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v520, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v521);
            const Vector v523 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v522);
            const Vector v524 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v522);
            const Vector v525 = (v523 * v524);
            const Vector v528 = (v522 * v522);
            const Vector v529 = (v528 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v530 = Vector::IfLess(v525, v529, v529, v525);
            const Vector v531 = v530.Sqrt();
            const Vector v532 = (v522 / v531);
            const Vector v553 = (v532 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v554 = Vector::FusedMultiplyAdd(v532, v553, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v555 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v554);
            const Vector v556 = (v532 * v555);
            const Vector v557 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v558 = (v557 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v559 = Math4096::Sin2pi(v558);
            const Vector v560 = (v559 * v559);
            const Vector v561 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v560);
            const Vector v562 = v561.Sqrt();
            const Vector v566 = (v559 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v567 = (v562 + v559);
            const Vector v568 = (v566 * v567);
            const Vector v577 = (v568 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v578 = (v568 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v579 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v577, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v578);
            const Vector v580 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v579);
            const Vector v581 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v579);
            const Vector v582 = (v580 * v581);
            const Vector v585 = (v579 * v579);
            const Vector v586 = (v585 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v587 = Vector::IfLess(v582, v586, v586, v582);
            const Vector v588 = v587.Sqrt();
            const Vector v589 = (v579 / v588);
            const Vector v610 = (v589 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v611 = Vector::FusedMultiplyAdd(v589, v610, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v612 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v611);
            const Vector v613 = (v589 * v612);
            const Vector v614 = (v589 * v613);
            const Vector v786 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v787 = (v786 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v788 = Math4096::Sin2pi(v787);
            const Vector v789 = (v788 * v788);
            const Vector v790 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v789);
            const Vector v791 = v790.Sqrt();
            const Vector v795 = (v788 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v796 = (v791 + v788);
            const Vector v797 = (v795 * v796);
            const Vector v806 = (v797 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v807 = (v797 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v808 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v806, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v807);
            const Vector v809 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v808);
            const Vector v810 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v808);
            const Vector v811 = (v809 * v810);
            const Vector v814 = (v808 * v808);
            const Vector v815 = (v814 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v816 = Vector::IfLess(v811, v815, v815, v811);
            const Vector v817 = v816.Sqrt();
            const Vector v818 = (v808 / v817);
            const Vector v839 = (v818 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v840 = Vector::FusedMultiplyAdd(v818, v839, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v841 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v840);
            const Vector v843 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v844 = (v843 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v845 = Math4096::Sin2pi(v844);
            const Vector v846 = (v845 * v845);
            const Vector v847 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v846);
            const Vector v848 = v847.Sqrt();
            const Vector v852 = (v845 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v853 = (v848 + v845);
            const Vector v854 = (v852 * v853);
            const Vector v863 = (v854 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v864 = (v854 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v865 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v863, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v864);
            const Vector v866 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v865);
            const Vector v867 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v865);
            const Vector v868 = (v866 * v867);
            const Vector v871 = (v865 * v865);
            const Vector v872 = (v871 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v873 = Vector::IfLess(v868, v872, v872, v868);
            const Vector v874 = v873.Sqrt();
            const Vector v875 = (v865 / v874);
            const Vector v896 = (v875 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v897 = Vector::FusedMultiplyAdd(v875, v896, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v898 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v897);
            const Vector v899 = (v875 * v898);
            const Vector v900 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v901 = (v900 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v902 = Math4096::Sin2pi(v901);
            const Vector v903 = (v902 * v902);
            const Vector v904 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v903);
            const Vector v905 = v904.Sqrt();
            const Vector v909 = (v902 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v910 = (v905 + v902);
            const Vector v911 = (v909 * v910);
            const Vector v920 = (v911 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v921 = (v911 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v922 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v920, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v921);
            const Vector v923 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v922);
            const Vector v924 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v922);
            const Vector v925 = (v923 * v924);
            const Vector v928 = (v922 * v922);
            const Vector v929 = (v928 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v930 = Vector::IfLess(v925, v929, v929, v925);
            const Vector v931 = v930.Sqrt();
            const Vector v932 = (v922 / v931);
            const Vector v953 = (v932 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v954 = Vector::FusedMultiplyAdd(v932, v953, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v955 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v954);
            const Vector v956 = (v932 * v955);
            const Vector v957 = (v932 * v956);
            const Vector v1125 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1126 = (v1125 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1127 = Math4096::Sin2pi(v1126);
            const Vector v1159 = (v1127 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1235 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1236 = (v1235 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1237 = Math4096::Sin2pi(v1236);
            const Vector v1238 = (v1237 * v1237);
            const Vector v1239 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1238);
            const Vector v1240 = v1239.Sqrt();
            const Vector v1244 = (v1237 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1245 = (v1240 + v1237);
            const Vector v1246 = (v1244 * v1245);
            const Vector v1255 = (v1246 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1256 = (v1246 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1257 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1255, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1256);
            const Vector v1258 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1257);
            const Vector v1259 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1257);
            const Vector v1260 = (v1258 * v1259);
            const Vector v1263 = (v1257 * v1257);
            const Vector v1264 = (v1263 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1265 = Vector::IfLess(v1260, v1264, v1264, v1260);
            const Vector v1266 = v1265.Sqrt();
            const Vector v1267 = (v1257 / v1266);
            const Vector v1288 = (v1267 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1289 = Vector::FusedMultiplyAdd(v1267, v1288, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1290 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1289);
            const Vector v1292 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1293 = (v1292 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1294 = Math4096::Sin2pi(v1293);
            const Vector v1295 = (v1294 * v1294);
            const Vector v1296 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1295);
            const Vector v1297 = v1296.Sqrt();
            const Vector v1301 = (v1294 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1302 = (v1297 + v1294);
            const Vector v1303 = (v1301 * v1302);
            const Vector v1312 = (v1303 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1313 = (v1303 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1314 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1312, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1313);
            const Vector v1315 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1314);
            const Vector v1316 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1314);
            const Vector v1317 = (v1315 * v1316);
            const Vector v1320 = (v1314 * v1314);
            const Vector v1321 = (v1320 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1322 = Vector::IfLess(v1317, v1321, v1321, v1317);
            const Vector v1323 = v1322.Sqrt();
            const Vector v1324 = (v1314 / v1323);
            const Vector v1345 = (v1324 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1346 = Vector::FusedMultiplyAdd(v1324, v1345, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1347 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1346);
            const Vector v1348 = (v1324 * v1347);
            const Vector v1349 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1350 = (v1349 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1351 = Math4096::Sin2pi(v1350);
            const Vector v1352 = (v1351 * v1351);
            const Vector v1353 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1352);
            const Vector v1354 = v1353.Sqrt();
            const Vector v1358 = (v1351 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1359 = (v1354 + v1351);
            const Vector v1360 = (v1358 * v1359);
            const Vector v1369 = (v1360 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1370 = (v1360 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1371 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1369, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1370);
            const Vector v1372 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1371);
            const Vector v1373 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1371);
            const Vector v1374 = (v1372 * v1373);
            const Vector v1377 = (v1371 * v1371);
            const Vector v1378 = (v1377 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1379 = Vector::IfLess(v1374, v1378, v1378, v1374);
            const Vector v1380 = v1379.Sqrt();
            const Vector v1381 = (v1371 / v1380);
            const Vector v1402 = (v1381 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1403 = Vector::FusedMultiplyAdd(v1381, v1402, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1404 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1403);
            const Vector v1405 = (v1381 * v1404);
            const Vector v1406 = (v1381 * v1405);
            const Vector v1578 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1579 = (v1578 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1580 = Math4096::Sin2pi(v1579);
            const Vector v1581 = (v1580 * v1580);
            const Vector v1582 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1581);
            const Vector v1583 = v1582.Sqrt();
            const Vector v1587 = (v1580 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1588 = (v1583 + v1580);
            const Vector v1589 = (v1587 * v1588);
            const Vector v1598 = (v1589 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1599 = (v1589 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1600 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1598, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1599);
            const Vector v1601 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1600);
            const Vector v1602 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1600);
            const Vector v1603 = (v1601 * v1602);
            const Vector v1606 = (v1600 * v1600);
            const Vector v1607 = (v1606 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1608 = Vector::IfLess(v1603, v1607, v1607, v1603);
            const Vector v1609 = v1608.Sqrt();
            const Vector v1610 = (v1600 / v1609);
            const Vector v1631 = (v1610 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1632 = Vector::FusedMultiplyAdd(v1610, v1631, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1633 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1632);
            const Vector v1635 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1636 = (v1635 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1637 = Math4096::Sin2pi(v1636);
            const Vector v1638 = (v1637 * v1637);
            const Vector v1639 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1638);
            const Vector v1640 = v1639.Sqrt();
            const Vector v1644 = (v1637 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1645 = (v1640 + v1637);
            const Vector v1646 = (v1644 * v1645);
            const Vector v1655 = (v1646 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1656 = (v1646 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1657 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1655, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1656);
            const Vector v1658 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1657);
            const Vector v1659 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1657);
            const Vector v1660 = (v1658 * v1659);
            const Vector v1663 = (v1657 * v1657);
            const Vector v1664 = (v1663 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1665 = Vector::IfLess(v1660, v1664, v1664, v1660);
            const Vector v1666 = v1665.Sqrt();
            const Vector v1667 = (v1657 / v1666);
            const Vector v1688 = (v1667 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1689 = Vector::FusedMultiplyAdd(v1667, v1688, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1690 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1689);
            const Vector v1691 = (v1667 * v1690);
            const Vector v1692 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1693 = (v1692 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1694 = Math4096::Sin2pi(v1693);
            const Vector v1695 = (v1694 * v1694);
            const Vector v1696 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1695);
            const Vector v1697 = v1696.Sqrt();
            const Vector v1701 = (v1694 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1702 = (v1697 + v1694);
            const Vector v1703 = (v1701 * v1702);
            const Vector v1712 = (v1703 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1713 = (v1703 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1714 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1712, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v1713);
            const Vector v1715 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) - v1714);
            const Vector v1716 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1714);
            const Vector v1717 = (v1715 * v1716);
            const Vector v1720 = (v1714 * v1714);
            const Vector v1721 = (v1720 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xa595e8p-40f : 0x14b2bd067b69cdp-69)));
            const Vector v1722 = Vector::IfLess(v1717, v1721, v1721, v1717);
            const Vector v1723 = v1722.Sqrt();
            const Vector v1724 = (v1714 / v1723);
            const Vector v1745 = (v1724 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1746 = Vector::FusedMultiplyAdd(v1724, v1745, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
            const Vector v1747 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v1746);
            const Vector v1748 = (v1724 * v1747);
            const Vector v1749 = (v1724 * v1748);
            const Vector v1917 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1918 = (v1917 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1919 = Math4096::Sin2pi(v1918);
            const Vector v1951 = (v1919 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x8dc800p-27f : 0x11b9000a2c1cafp-56)));
            const Vector v1970 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1971 = (v1970 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v1972 = Math4096::Sin2pi(v1971);
            const Vector v1973 = (v1972 * v1972);
            const Vector v1974 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v1973);
            const Vector v1975 = v1974.Sqrt();
            const Vector v1976 = (v1972 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v1977 = (v1975 - v1972);
            const Vector v1978 = (v1976 * v1977);
            const Vector v2005 = (input.m_lowPass.m_gain * input.m_lowPass.m_gain);
            const Vector v2006 = (input.m_lowPass.m_gain * (v2005 + Vector::Splat(27)));
            const Vector v2007 = Vector::FusedMultiplyAdd(input.m_lowPass.m_gain * Vector::Splat(9), input.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2008 = (v2006 / v2007);
            const Vector v2009 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2008));
            const Vector v2010 = (input.m_lowPass.m_gain / v2009);
            const Vector v2011 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v1978);
            const Vector v2012 = (v1978 / v2011);
            const Vector v2013 = (v2012 * v2010);
            const Vector v2014 = (v2013 * v2013);
            const Vector v2015 = (v2014 * v2014);
            const Vector v2016 = (v2015 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2017 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2016);
            const Vector v2018 = (input.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2019 = (input.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2020 = Vector::IfLess(v2017, v2018, v2017, v2019);
            const Vector v2023 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2024 = (v2023 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2025 = Math4096::Sin2pi(v2024);
            const Vector v2026 = (v2025 * v2025);
            const Vector v2027 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2026);
            const Vector v2028 = v2027.Sqrt();
            const Vector v2029 = (v2025 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2030 = (v2028 - v2025);
            const Vector v2031 = (v2029 * v2030);
            const Vector v2032 = (v2025 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2033 = (v2028 + v2025);
            const Vector v2034 = (v2032 * v2033);
            const Vector v2035 = (v2034 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)));
            const Vector v2036 = Vector::IfLess(v2034, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2034);
            const Vector v2037 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) / v2036);
            const Vector v2038 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v2037);
            const Vector v2039 = (v2038 * v2038);
            const Vector v2040 = (v2035 * v2035);
            const Vector v2041 = (v2039 * v2039);
            const Vector v2042 = Vector::IfLess(v2034, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v2040, v2041);
            const Vector v2058 = (input.m_lowPass.m_gain * input.m_lowPass.m_gain);
            const Vector v2059 = (input.m_lowPass.m_gain * (v2058 + Vector::Splat(27)));
            const Vector v2060 = Vector::FusedMultiplyAdd(input.m_lowPass.m_gain * Vector::Splat(9), input.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2061 = (v2059 / v2060);
            const Vector v2062 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2061));
            const Vector v2063 = (input.m_lowPass.m_gain / v2062);
            const Vector v2064 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)) - v2031);
            const Vector v2065 = (v2031 / v2064);
            const Vector v2066 = (v2065 * v2063);
            const Vector v2067 = (v2066 * v2066);
            const Vector v2068 = (v2067 * v2067);
            const Vector v2069 = (v2068 + Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xabcc77p-50f : 0x15798ee2308c3ap-79)));
            const Vector v2070 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xe66666p-24f : 0x1ccccccccccccdp-53)) / v2069);
            const Vector v2071 = (input.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2072 = (input.m_lowPass.m_resonance * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xf9999ap-22f : 0x1f333333333333p-51)));
            const Vector v2073 = Vector::IfLess(v2070, v2071, v2070, v2072);
            const Vector v2074 = (v2042 - v2073);
            const Vector v2075 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2074);
            const Vector v2076 = (v2075 * v2075);
            const Vector v2112 = (input.m_lowPass.m_gain * input.m_lowPass.m_gain);
            const Vector v2113 = (input.m_lowPass.m_gain * (v2112 + Vector::Splat(27)));
            const Vector v2114 = Vector::FusedMultiplyAdd(input.m_lowPass.m_gain * Vector::Splat(9), input.m_lowPass.m_gain, Vector::Splat(27));
            const Vector v2115 = (v2113 / v2114);
            const Vector v2116 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v2115));
            const Vector v2117 = (input.m_lowPass.m_gain / v2116);
            const Vector v2130 = (v2117 * v2117);
            const Vector v2131 = (v2130 * v2117);
            const Vector v2132 = (v2131 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd1b717p-37f : 0x1a36e2e0000000p-66)));
            const Vector v2133 = Vector::IfLess(v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)), v16, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
            const Vector v2239 = input.m_lowPass.m_gain;
            const Vector v2240 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2241 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2242 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2243 = Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0));
            const Vector v2244 = input.m_lowPass.m_resonance;
            state.m_processor.m_core.m_lowPass.m_alpha = v71;
            state.m_processor.m_core.m_lowPass.m_saturation.m_gain = v2239;
            state.m_processor.m_core.m_lowPass.m_saturation.m_tanhGain = v173;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_k = v2240;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a1 = v498;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a2 = v556;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage1.m_a3 = v614;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_k = v2241;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a1 = v841;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a2 = v899;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_stage2.m_a3 = v957;
            state.m_processor.m_core.m_lowPass.m_inputEnvelope.m_powerAlpha = v1159;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_k = v2242;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a1 = v1290;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a2 = v1348;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage1.m_a3 = v1406;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_k = v2243;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a1 = v1633;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a2 = v1691;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_stage2.m_a3 = v1749;
            state.m_processor.m_core.m_lowPass.m_feedbackEnvelope.m_powerAlpha = v1951;
            state.m_processor.m_core.m_lowPass.m_baseFeedback = v2020;
            state.m_processor.m_core.m_lowPass.m_referencePowerGain = v2076;
            state.m_processor.m_core.m_lowPass.m_dampingScale = v2132;
            state.m_processor.m_core.m_lowPass.m_cutoff = v2133;
            state.m_processor.m_core.m_lowPass.m_requestedResonance = v2244;
        }
        else
        {
        }

        const Vector v2245 = Math4096::TanPi(input.m_highPass.m_cutoff);
        const Vector v2246 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_highPass.m_q);
        const Vector v2251 = (v2245 + v2246);
        const Vector v2252 = Vector::FusedMultiplyAdd(v2245, v2251, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2253 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2252);
        const Vector v2255 = (v2245 + v2246);
        const Vector v2256 = Vector::FusedMultiplyAdd(v2245, v2255, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2257 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2256);
        const Vector v2258 = (v2245 * v2257);
        const Vector v2259 = (v2245 + v2246);
        const Vector v2260 = Vector::FusedMultiplyAdd(v2245, v2259, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2261 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2260);
        const Vector v2262 = (v2245 * v2261);
        const Vector v2263 = (v2245 * v2262);
        state.m_processor.m_core.m_highPass.m_stage1.m_k = v2246;
        state.m_processor.m_core.m_highPass.m_stage1.m_a1 = v2253;
        state.m_processor.m_core.m_highPass.m_stage1.m_a2 = v2258;
        state.m_processor.m_core.m_highPass.m_stage1.m_a3 = v2263;
        const Vector v2272 = Math4096::TanPi(input.m_highPass.m_cutoff);
        const Vector v2273 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / input.m_highPass.m_q);
        const Vector v2278 = (v2272 + v2273);
        const Vector v2279 = Vector::FusedMultiplyAdd(v2272, v2278, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2280 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2279);
        const Vector v2282 = (v2272 + v2273);
        const Vector v2283 = Vector::FusedMultiplyAdd(v2272, v2282, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2284 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2283);
        const Vector v2285 = (v2272 * v2284);
        const Vector v2286 = (v2272 + v2273);
        const Vector v2287 = Vector::FusedMultiplyAdd(v2272, v2286, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v2288 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) / v2287);
        const Vector v2289 = (v2272 * v2288);
        const Vector v2290 = (v2272 * v2289);
        state.m_processor.m_core.m_highPass.m_stage2.m_k = v2273;
        state.m_processor.m_core.m_highPass.m_stage2.m_a1 = v2280;
        state.m_processor.m_core.m_highPass.m_stage2.m_a2 = v2285;
        state.m_processor.m_core.m_highPass.m_stage2.m_a3 = v2290;
        const Vector v2299 = input.m_rate;
        state.m_processor.m_core.m_reducer.m_freq = v2299;
    }

};
