#include "PackedCopy.hpp"
#include "PolyXFaderCore.hpp"
#include "PolyXFaderMorph.hpp"
#include "TPTSVFLowPass.hpp"
#include "TPTSVFHighPass.hpp"
#include "TPTSVFBandPass.hpp"
#include "TPTSVFNotch.hpp"
#include "TPTSVFAllPass.hpp"
#include "OnePoleZOHLowPass.hpp"
#include "OnePoleTPTLowPass.hpp"
#include "OnePoleTPTHighPass.hpp"
#include "TPTBaseWidth.hpp"
#include "TPTSVF.hpp"
#include "MorphingTPTSVF.hpp"
#include "TPTSVF4PoleHighPass.hpp"
#include "TPTSVF4PoleLowPass.hpp"
#include "TPTSVF4PoleBandPass.hpp"
#include "TPTLadder.hpp"
#include "SwapProcessor.hpp"
#include "GainProcessor.hpp"
#include "FMAProcessor.hpp"
#include "FMAProcessor32.hpp"
#include "CoupledProcessor.hpp"
#include "CompactResetProbe.hpp"
#include "IndexedStateFold.hpp"
#include "BoundedEdit.hpp"
#include "BoundedExit.hpp"
#include "FiniteTableStep.hpp"
#include "OptionalStep.hpp"
#include "ClockArithmetic.hpp"
#include "BitArithmetic.hpp"
#include "CellCrossing.hpp"
#include "PreviousCell.hpp"
#include "NoteVoltage.hpp"
#include "RationalArithmetic.hpp"
#include "ReverseRationalOrder.hpp"
#include "Selector.hpp"
#include "VoiceIndex.hpp"
#include "NonagonSampleControls.hpp"
#include "ArpLookback.hpp"
#include "NonagonProcess.hpp"
#include "NonagonInit.hpp"
#include "AHDHistoryPlayback.hpp"
#include "NonagonRankedPitches.hpp"

// The standalone generated AHD has unused branch outputs. Limit the warning
// suppression to that header so the application adapter is checked strictly.
//
#if defined(__GNUC__)
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#include "AHDProcess.hpp"
#if defined(__GNUC__)
#pragma GCC diagnostic pop
#endif
#include "NonagonAHD.hpp"
#include "AHDPlaybackInput.hpp"
#include "NonagonMelodyWindow.hpp"
#include "NonagonVoicePoint.hpp"
#include "EnumTable.hpp"
#include "HarmonicRank.hpp"
#include "MatrixSection.hpp"
#include "RecordUpdate.hpp"
#include "TableUpdate.hpp"
#include "RotateSavedTable.hpp"
#include "ReadBorrowedSample.hpp"
#include "ReplaceBorrowedSample.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <limits>
#include <string>

struct BorrowedSampleStorage
{
    std::array<double, 2> m_samples{1.5, 2.75};
    mutable size_t m_reads = 0;

    double ReadWrappedAge(uint64_t age) const
    {
        ++m_reads;
        return m_samples[age % m_samples.size()];
    }

    void Push(double value)
    {
        m_samples[1] = m_samples[0];
        m_samples[0] = value;
    }
};

struct BorrowedSampleInput
{
    bool m_second;
    double m_replacement;
};

void VerifyBorrowedEffectReturns()
{
    const BorrowedSampleStorage readOnly;
    assert(ReadBorrowedSample::Process(readOnly, BorrowedSampleInput{false, 0}) == 1.5);
    assert(ReadBorrowedSample::Process(readOnly, BorrowedSampleInput{true, 0}) == 2.75);
    assert(readOnly.m_reads == 2);

    BorrowedSampleStorage writable;
    const auto result = ReplaceBorrowedSample::Process(writable, BorrowedSampleInput{false, 4.5});
    assert(result.m_previous == 1.5);
    assert(result.m_current == 4.5);
    assert(writable.m_samples[0] == 4.5);
    assert(writable.m_reads == 2);
}

void VerifyFiniteTables()
{
    FiniteTableStep processor{};
    static_assert(sizeof(processor.m_state.m_read) == 1);
    static_assert(sizeof(processor.m_state.m_wide) == 2 * sizeof(uint64_t));
    processor.m_state.m_read = 0x21;
    processor.m_state.m_wide = {uint64_t{1} << 63, 1};
    FiniteTableStep::Input input{5, 64, false, {10, 20, 30, 40, 50, 60}};
    processor.Process(input);
    assert(processor.m_output.m_oldRead && processor.m_output.m_oldWide);
    assert(processor.m_output.m_selected == 60);
    assert(processor.m_state.m_read == 1);
    assert(processor.m_state.m_wide[0] == (UINT64_MAX >> 1));
    assert(processor.m_state.m_wide[1] == 0 && processor.m_state.m_empty == 0);

    input.m_wideSlot = 63;
    input.m_replacement = true;
    processor.Process(input);
    assert(!processor.m_output.m_oldRead && !processor.m_output.m_oldWide);
    assert(processor.m_state.m_read == 0x21);
    assert(processor.m_state.m_wide[0] == (uint64_t{1} << 63));
    assert(processor.m_state.m_wide[1] == 1 && processor.m_state.m_empty == 0);
}

void VerifyOptions()
{
    OptionalStep processor;
    OptionalStep::Input input{1, {true, {2.5}}};
    processor.Process(input);
    assert(!processor.m_output.m_present);
    assert(!processor.m_state.m_slots[0].m_present);
    assert(processor.m_state.m_slots[1].m_present);
    assert(processor.m_state.m_slots[1].m_value.m_x == 3.5);

    input.m_slot = 0;
    input.m_replacement = {true, {7.25}};
    processor.Process(input);
    assert(!processor.m_output.m_present);

    input.m_slot = 1;
    input.m_replacement = {false, {}};
    processor.Process(input);
    assert(processor.m_output.m_present && processor.m_output.m_value.m_x == 3.5);
    assert(!processor.m_state.m_slots[1].m_present);
    assert(processor.m_state.m_slots[0].m_present && processor.m_state.m_slots[0].m_value.m_x == 8.25);
}

void VerifyClockArithmetic()
{
    struct Input
    {
        int64_t m_tick;
        int64_t m_divisor;
        size_t m_period;
        size_t m_reset;
    };

    const auto startup = ClockArithmetic::Evaluate(Input{-1, 12, 12, 36});
    assert(startup.m_cell == -1 && startup.m_offset == 11);
    assert(startup.m_startupCell == -1);
    assert(startup.m_resetCycles == 3 && startup.m_resetRemainder == 0 && startup.m_grid == 12);
    const auto reverse = ClockArithmetic::Evaluate(Input{-13, 12, 8, 18});
    assert(reverse.m_cell == -2 && reverse.m_offset == 11);
    assert(reverse.m_resetCycles == 2 && reverse.m_resetRemainder == 2 && reverse.m_grid == 2);
    constexpr auto x_smallestTick = std::numeric_limits<std::int64_t>::min();
    constexpr auto x_largestDivisor = std::numeric_limits<std::int64_t>::max();
    constexpr auto x_largestCount = std::numeric_limits<std::size_t>::max();
    const auto low = ClockArithmetic::Evaluate(Input{x_smallestTick, x_largestDivisor, 2, x_largestCount});
    assert(low.m_cell == -2 && low.m_offset == x_largestDivisor - 1);
    assert(low.m_resetCycles == x_largestCount / 2 && low.m_resetRemainder == 1 && low.m_grid == 1);
    const auto whole = ClockArithmetic::Evaluate(Input{x_smallestTick, 1, 1, 0});
    assert(whole.m_cell == x_smallestTick && whole.m_offset == 0);
    assert(whole.m_startupCell == -1);
    assert(whole.m_resetCycles == 0 && whole.m_resetRemainder == 0 && whole.m_grid == 1);
}

void VerifyRationalAndSelector()
{
    using CodegenRational::Value;
    struct Operands
    {
        Value m_left;
        Value m_right;
    };

    struct ArithmeticInput
    {
        Operands m_operands;
    };

    const auto result = RationalArithmetic::Evaluate(ArithmeticInput{{{-7, 6}, {2, 9}}});
    assert((result.m_sum == Value{-17, 18}));
    assert((result.m_difference == Value{-25, 18}));
    assert((result.m_product == Value{-7, 27}));
    assert(result.m_floor == -2 && result.m_less && result.m_lessEqual && !result.m_equal);
    assert(result.m_approximate == -7.0 / 6.0);

    const auto before = ReverseRationalOrder::Evaluate(Operands{{1, 1}, {2, 1}});
    const auto after = ReverseRationalOrder::Evaluate(Operands{{2, 1}, {1, 1}});
    const auto equal = ReverseRationalOrder::Evaluate(Operands{{2, 1}, {2, 1}});
    assert(!before.m_fst && !before.m_snd);
    assert(after.m_fst && after.m_snd);
    assert(!equal.m_fst && equal.m_snd);

    constexpr auto x_max = std::numeric_limits<int64_t>::max();
    const Value wide{1, x_max - 1};
    const auto scaled = RationalArithmetic::Evaluate(ArithmeticInput{{wide, {1, 1}}});
    assert((scaled.m_product == wide));
    assert(CodegenRational::Less({x_max - 2, x_max}, {x_max - 1, x_max}));

    struct Pitch
    {
        int64_t m_octave;
        double m_fractionOctaves;
    };

    struct SectionPitch
    {
        Pitch m_value;
    };

    struct Note
    {
        SectionPitch m_pitch;
        int64_t m_octave;
    };

    struct VoltageInput
    {
        Note m_note;
    };

    assert(NoteVoltage::Evaluate(VoltageInput{{{{2, 0.5849625007211562}}, 3}})
        == (2.0 + 0.5849625007211562) + 3.0);

    struct Settings
    {
        double m_min;
        double m_max;
        bool m_cycle;
        bool m_invert;
    };

    struct SelectorInput
    {
        Settings m_settings;
        double m_phase;
    };

    assert(Selector::Evaluate(SelectorInput{{0.0, 4.0, false, false}, -0.25}) == 3.0);
    assert(Selector::Evaluate(SelectorInput{{0.0, 4.0, true, true}, -0.25}) == 3.0);
}

void VerifyClockCrossings()
{
    struct Travel
    {
        int64_t m_previous;
        int64_t m_current;
    };

    struct Input
    {
        size_t m_width;
        Travel m_travel;
    };

    const auto startup = CellCrossing::Evaluate(Input{12, {-1, 0}});
    assert(startup.m_present && startup.m_value.m_tick == 0 && startup.m_value.m_direction == 0);
    const auto reverse = CellCrossing::Evaluate(Input{12, {-12, -13}});
    assert(reverse.m_present && reverse.m_value.m_tick == -12 && reverse.m_value.m_direction == 1);
    assert(!CellCrossing::Evaluate(Input{12, {-11, -10}}).m_present);

    constexpr auto x_min = std::numeric_limits<int64_t>::min();
    constexpr auto x_max = std::numeric_limits<int64_t>::max();
    const auto nearMin = CellCrossing::Evaluate(Input{12, {x_min + 9, x_min + 1}});
    const auto nearMax = CellCrossing::Evaluate(Input{1, {x_max, x_max - 1}});
    assert(nearMin.m_present && nearMin.m_value.m_tick == x_min + 8);
    assert(nearMax.m_present && nearMax.m_value.m_tick == x_max);

    struct Crossing
    {
        int64_t m_tick;
    };

    struct PreviousInput
    {
        size_t m_width;
        Crossing m_crossing;
    };

    const auto oldest = PreviousCell::Evaluate(PreviousInput{12, {x_min + 13}});
    assert(oldest.m_boundary == x_min + 1 && oldest.m_previous == x_min);

    struct ClockPoint
    {
        size_t m_reset;
        int64_t m_position;
    };

    struct LookbackInput
    {
        ClockPoint m_clock;
        size_t m_distance;
    };

    assert(ArpLookback::Evaluate(LookbackInput{{0, x_min + 15}, 15}) == x_min);
    assert(ArpLookback::Evaluate(LookbackInput{{12, 0}, 1}) == 11);

    struct VoiceInput
    {
        size_t m_trio;
        size_t m_channel;
    };

    assert(VoiceIndex::Evaluate(VoiceInput{2, 2}) == 8);
}

void VerifyNonagonSampleControls()
{
    NonagonSampleControls processor{};
    processor.m_state.m_bounds[0] = {true, {0.0, 0.5}};
    processor.m_state.m_bounds[3] = {true, {0.0, 0.25}};

    NonagonSampleControls::Input input{};
    input.m_sample = {0.25, {-0.03125, 0.0625}, true, true, false};
    input.m_muted = 0x12;
    input.m_events.m_present = true;
    input.m_events.m_value[0] = {0x5, 0x4, 0.125, true, -0.015625};
    processor.Process(input);

    const auto& output = processor.m_output;
    assert(output.m_gate == 0x1);
    assert(output.m_preGate == 0x1);
    const auto& first = output.m_ahd[0];
    assert(first.m_events.m_trigger == 0x5 && first.m_events.m_release == 0x6);
    assert(first.m_events.m_holdFactor == 0.125 && first.m_events.m_voiceCellCrossed);
    assert(first.m_events.m_subsampleTrigger == -0.015625);
    assert(first.m_deltas.m_deltaPhase == -0.03125 && first.m_deltas.m_releaseDelta == 0.0625);
    assert(output.m_ahd[1].m_events.m_release == 0x2);

    input.m_events.m_present = false;
    input.m_sample.m_deltas = {0.015625, 0.03125};
    input.m_sample.m_transportRunning = false;
    processor.Process(input);
    assert(output.m_gate == 0x1);
    assert(first.m_events.m_release == 0x6);
    for (const auto& control : output.m_ahd)
    {
        assert(control.m_events.m_trigger == 0 && !control.m_events.m_voiceCellCrossed);
        assert(control.m_events.m_holdFactor == 1.0);
        assert(control.m_events.m_subsampleTrigger == 0.0);
        assert(control.m_deltas.m_deltaPhase == 0.015625 && control.m_deltas.m_releaseDelta == 0.03125);
    }

    input.m_sample.m_modulatedPhase = 0.5;
    processor.Process(input);
    assert(output.m_gate == 0 && first.m_events.m_release == 0x7);

    input.m_sample.m_modulatedPhase = 0.25;
    input.m_sample.m_clockRunning = false;
    processor.Process(input);
    assert(output.m_gate == 0);
    for (const auto& control : output.m_ahd)
    {
        assert(control.m_events.m_release == 0x7);
    }
}

void VerifyEnumTable()
{
    struct Input
    {
        unsigned m_key;
        unsigned short m_enabled;
        std::array<uint8_t, 12> m_counts;
        size_t m_replacement;
    };

    Input input{11, 1, {}, 511};
    input.m_counts[11] = 254;
    const auto last = EnumTable::Evaluate(input);
    assert(last.m_enabled == 0x801 && last.m_count == 254 && last.m_replacement == 255);
    input.m_key = 0;
    const auto first = EnumTable::Evaluate(input);
    assert(first.m_enabled == 0 && first.m_count == 0);
}

void VerifyNonagonRankedPitches()
{
    NonagonRankedPitches::Input input{};
    for (size_t index = 0; index < 64; ++index)
    {
        input.m_harmonic.m_pitchOrder[index] = 63 - index;
        std::get<2>(std::get<1>(input.m_harmonic.m_entries[index])) = static_cast<double>(index / 2) / 64.0;
    }

    NonagonRankedPitches::State pitches{};
    input.m_slice = 45u;
    for (auto lens : {0u, 1u, 21u, 63u})
    {
        input.m_lens = static_cast<unsigned char>(lens);
        NonagonRankedPitches::Process(pitches, input);
        size_t expected = 0;
        for (size_t order = 0; order < 64; ++order)
        {
            const auto index = input.m_harmonic.m_pitchOrder[order];
            if ((index & lens) == (input.m_slice & lens))
            {
                assert(pitches.m_pitches[expected] == static_cast<float>(index / 2) / 64.0f);
                ++expected;
            }
        }

        assert(pitches.m_numPitches == expected);
    }

}

void VerifyNonagonMelodyWindow()
{
    NonagonVoicePoint::Input view{};
    auto& config = view.m_config;
    config.m_time.m_period.fill(1);
    config.m_time.m_period[5] = 6;
    for (auto& rhythm : config.m_time.m_rhythm)
    {
        rhythm.m_gates.m_size = 2;
        rhythm.m_gates.m_gate = 1u;
    }

    auto& arp = config.m_arp;
    arp.m_clock[0].m_present = true;
    arp.m_clock[0].m_value = 0;
    arp.m_reset[0].m_present = true;
    arp.m_reset[0].m_value = 5;
    arp.m_settings[0].m_rhythm.m_size = 4;
    struct Query
    {
        const decltype(config.m_time)& m_time;
        const decltype(config.m_arp)& m_arp;
        uint8_t m_lens;
        uint16_t m_visible;
        int64_t m_tick;
    };

    auto check = [&](uint16_t visible, int64_t start, int64_t end, size_t period)
    {
        const auto window = NonagonMelodyWindow::Evaluate(Query{config.m_time, config.m_arp, 1u, visible, -1});
        assert(window.m_start == start && window.m_endExclusive == end);
        assert(window.m_alignedPeriod.m_present == (period != 0));
        if (period != 0)
        {
            assert(window.m_alignedPeriod.m_value == period);
        }
    };

    check(1u, -6, 0, 6);
    arp.m_reset[0].m_present = false;
    arp.m_settings[0].m_pageInterval = 1.0;
    check(1u, -2, 0, 2);

    config.m_time.m_period[0] = 128;
    check(0u, -256, 0, 256);
    config.m_time.m_period[0] = 1ULL << 62;
    arp.m_settings[0].m_pageInterval = 0.0;
    arp.m_settings[0].m_rhythm.m_size = 8;
    check(1u, -129, 127, 0);
}

void VerifyNonagonProcess()
{

    NonagonProcess::Input input{};
    auto& settings = input.m_settings;
    for (auto& row : settings.m_matrix.m_operations)
    {
        row.m_inputs.fill(1u);
    }

    settings.m_matrix.m_operations[0].m_inputs[0] = 2u;
    settings.m_matrix.m_operations[0].m_rhs = 2u;
    settings.m_matrix.m_intervals.fill(1u);
    for (auto& chooser : settings.m_matrix.m_laneChooser)
    {
        chooser.m_lens = 1u;
        chooser.m_strategy = 1u;
    }

    for (auto& arp : settings.m_arp.m_settings)
    {
        arp.m_rhythm.m_size = 1;
        arp.m_rhythm.m_gate = 1u;
    }

    for (auto& clock : settings.m_arp.m_clock)
    {
        clock.m_present = true;
        clock.m_value = 0;
    }

    for (auto& reset : settings.m_arp.m_reset)
    {
        reset.m_present = true;
        reset.m_value = 5;
    }

    settings.m_routing.m_onSubTrigger = 7u;
    settings.m_routing.m_muted = 0x1feu;
    auto state = NonagonInit::Evaluate(settings);
    auto& time = input.m_change.m_time;
    time.m_period.fill(1);
    time.m_period[5] = 6;
    for (auto& rhythm : time.m_rhythm)
    {
        rhythm.m_gates.m_size = 2;
        rhythm.m_gates.m_gate = 1u;
    }

    time.m_rhythm[0].m_reset.m_present = true;
    time.m_rhythm[0].m_reset.m_value = 5;
    input.m_change.m_previousTick.m_present = true;
    input.m_change.m_previousTick.m_value = -1;
    input.m_change.m_currentTick = 0;
    input.m_anyChange = true;
    input.m_sample.m_transportRunning = true;
    input.m_sample.m_clockRunning = true;
    input.m_sample.m_started = true;

    const auto startup = NonagonProcess::Process(state, input);
    assert(startup.m_change.m_present && (startup.m_change.m_value.m_noteStarted & 1u));
    assert(startup.m_change.m_value.m_started);
    assert(startup.m_controls.m_gate & 1u);
    assert(startup.m_controls.m_ahd[0].m_events.m_trigger & 1u);
    assert((startup.m_controls.m_preGate & 2u) && !(startup.m_controls.m_gate & 2u));
    assert(!(startup.m_controls.m_ahd[0].m_events.m_trigger & 2u));

    input.m_sample.m_started = false;
    input.m_change.m_previousTick.m_value = 1;
    input.m_change.m_currentTick = 2;
    input.m_sample.m_modulatedPhase = 65.0 / 192.0;
    const auto forward = NonagonProcess::Process(state, input);
    assert(forward.m_change.m_present && (forward.m_change.m_value.m_noteStarted & 1u));
    assert(forward.m_controls.m_gate & 1u);
    assert(std::abs(forward.m_controls.m_ahd[0].m_events.m_subsampleTrigger - 1.0 / 192.0) < 1e-12);
    assert(state.m_heldNote[0].m_pitch.m_value.m_octave == 1);

    input.m_anyChange = false;
    input.m_sample.m_deltas.m_deltaPhase = -1.0 / 96.0;
    const auto steady = NonagonProcess::Process(state, input);
    assert(!steady.m_change.m_present);
    assert(steady.m_controls.m_ahd[0].m_deltas.m_deltaPhase == -1.0 / 96.0);
    assert(!(steady.m_controls.m_ahd[0].m_events.m_trigger & 1u));
    assert(steady.m_controls.m_ahd[0].m_events.m_subsampleTrigger == 0.0);
    assert(state.m_heldNote[0].m_pitch.m_value.m_octave == 1);

    input.m_anyChange = true;
    input.m_change.m_previousTick.m_value = 2;
    input.m_change.m_currentTick = 1;
    input.m_sample.m_modulatedPhase = 63.0 / 192.0;
    const auto backward = NonagonProcess::Process(state, input);
    assert(backward.m_change.m_present && (backward.m_change.m_value.m_noteStarted & 1u));
    assert(!(backward.m_controls.m_ahd[0].m_events.m_trigger & 1u));
    assert(backward.m_controls.m_ahd[0].m_events.m_voiceCellCrossed);
    assert(std::abs(backward.m_controls.m_ahd[0].m_events.m_subsampleTrigger + 1.0 / 192.0) < 1e-12);
    assert(state.m_heldNote[0].m_pitch.m_value.m_octave == 0);

    assert(backward.m_change.m_value.m_crossings[0].m_value.m_phase == 1.0 / 3.0);

    for (const double holdLoops : {0.25, 3.0})
    {
        auto envelope = std::make_unique<AHDHistoryPlayback::State>();
        envelope->m_voice.m_core.m_holdFactor = 1.0;
        NonagonProcess::Output packet{};
        const NonagonEnvelopeContext context{packet.m_change, packet.m_controls};
        AHD::Input settingsEnvelope;
        settingsEnvelope.m_attackIncrement = 24.0f;
        settingsEnvelope.m_holdLoops = holdLoops;
        settingsEnvelope.m_decayIncrement = 24.0f;
        double previousPhase = 0.0;
        auto playback = [&](int64_t previousTick, int64_t tick, double phase, bool changed)
        {
            input.m_change.m_previousTick.m_value = previousTick;
            input.m_change.m_currentTick = tick;
            input.m_anyChange = changed;
            input.m_sample.m_modulatedPhase = phase;
            input.m_sample.m_deltas.m_deltaPhase = phase - previousPhase;
            previousPhase = phase;
            packet = NonagonProcess::Process(state, input);
            const auto history = AHDPlaybackInput::Process(AHDPlaybackInput::Input<NonagonEnvelopeContext>{
                {context}, 0, {settingsEnvelope.m_attackIncrement, settingsEnvelope.m_holdLoops,
                    settingsEnvelope.m_decayIncrement, settingsEnvelope.m_releaseFactor}});
            return AHDHistoryPlayback::Process(*envelope, history).m_level;
        };

        const double forwardPhase = holdLoops == 0.25 ? 5.0 / 48.0 : 1.0 / 48.0;
        assert(playback(-1, 0, 0.0, true) == 0.0);
        assert(std::abs(playback(0, 0, forwardPhase, false) - 0.5) < 1e-12);
        playback(0, 1, 1.0 / 6.0, true);
        const double nextPhase = 1.0 / 6.0 + 1.0 / 48.0;
        const double nextLevel = playback(1, 1, nextPhase, false);
        const double atTurn = playback(1, 2, 2.0 / 6.0, true);
        assert(atTurn == (holdLoops == 0.25 ? 0.0 : 1.0));
        assert(playback(2, 1, 2.0 / 6.0 - 1.0 / 48.0, true) == atTurn);
        if (holdLoops == 0.25)
        {
            playback(1, 1, 1.0 / 6.0, false);
            assert(playback(1, 0, 1.0 / 6.0 - 1.0 / 48.0, true) == 0.0);
            assert(std::abs(playback(0, 0, forwardPhase, false) - 0.5) < 1e-12);
        }
        else
        {
            assert(std::abs(playback(1, 1, nextPhase, false) - nextLevel) < 1e-12);
        }
    }

    {
        auto sampled = input;
        auto& sampledSettings = sampled.m_settings;
        auto& sampledTime = sampled.m_change.m_time;
        sampledTime.m_period.fill(1);
        sampledSettings.m_arp.m_clock[0].m_value = 5;
        sampledSettings.m_arp.m_reset[0].m_present = false;
        sampledSettings.m_arp.m_settings[0].m_rhythm.m_size = 2;
        sampledSettings.m_arp.m_settings[0].m_rhythm.m_gate = 2u;
        auto sampledState = NonagonInit::Evaluate(sampledSettings);
        auto envelope = std::make_unique<AHDHistoryPlayback::State>();
        envelope->m_voice.m_core.m_holdFactor = 1.0;
        NonagonProcess::Output packet{};
        const NonagonEnvelopeContext context{packet.m_change, packet.m_controls};
        NonagonAHDGeneric<3> applicationEnvelope;
        NonagonAHDGeneric<3>::Input applicationInput;
        applicationInput.m_nonagon = &context;
        for (auto& channel : applicationInput.m_channels)
        {
            channel.m_attackIncrement = 4.0f;
            channel.m_decayIncrement = 4.0f;
        }

        double previousPhase = 0.0;
        auto playback = [&](int64_t previousTick, int64_t tick, double phase)
        {
            sampled.m_change.m_previousTick.m_value = previousTick;
            sampled.m_change.m_currentTick = tick;
            sampled.m_anyChange = previousTick != tick;
            sampled.m_sample.m_modulatedPhase = phase;
            sampled.m_sample.m_deltas.m_deltaPhase = phase - previousPhase;
            previousPhase = phase;
            packet = NonagonProcess::Process(sampledState, sampled);
            const auto& settings = applicationInput.m_channels[0];
            const auto history = AHDPlaybackInput::Process(AHDPlaybackInput::Input<NonagonEnvelopeContext>{
                {context}, 0, {settings.m_attackIncrement, settings.m_holdLoops,
                    settings.m_decayIncrement, settings.m_releaseFactor}});
            const double level = AHDHistoryPlayback::Process(*envelope, history).m_level;
            applicationEnvelope.Process(applicationInput);
            const auto& published = applicationEnvelope.Observation(0);
            const auto& events = packet.m_controls.m_ahd[0].m_events;
            assert(applicationEnvelope.RawOutput(0) == level);
            assert(published.m_triggered == ((events.m_trigger & 1u) != 0));
            assert(published.m_voiceCellCrossed == events.m_voiceCellCrossed);
            return level;
        };

        assert(playback(-1, 0, 0.0) == 0.0);
        for (int phase = 3; phase <= 126; phase += 3)
        {
            assert(playback(0, 0, phase / 128.0) == 0.0);
        }

        assert(playback(0, 1, 129.0 / 128.0) == 1.0 / 32.0);
        assert(playback(1, 1, 132.0 / 128.0) == 1.0 / 8.0);
        assert(playback(1, 1, 130.0 / 128.0) == 1.0 / 16.0);
        assert(playback(1, 0, 127.0 / 128.0) == 0.0);
        for (int phase = 124; phase >= 99; phase -= 3)
        {
            assert(playback(0, 0, phase / 128.0) == 0.0);
        }

        assert(playback(0, 0, 99.0 / 128.0) == 0.0);
    }

    input.m_anyChange = true;
    time.m_period[5] = 8;
    time.m_period[0] = 2;
    input.m_change.m_previousTick.m_value = 1;
    input.m_change.m_currentTick = 2;
    input.m_sample.m_modulatedPhase = 0.26;
    const auto rebased = NonagonProcess::Process(state, input);
    assert(rebased.m_change.m_present);
    assert(rebased.m_change.m_value.m_crossings[0].m_present);
    assert(rebased.m_change.m_value.m_crossings[0].m_value.m_phase == 0.25);
    assert(state.m_gateBounds[0].m_value.m_start == 0.25);
}

void VerifyAHDHistoryUsesOriginalPhaseStep()
{
    auto playback = std::make_unique<AHDHistoryPlayback::State>();
    playback->m_voice.m_core.m_holdFactor = 1.0;
    AHDMemory<double> original{};
    original.m_holdFactor = 1.0;
    AHDHistoryPlayback::Input input{};
    input.m_holdFactor = 0.5;
    input.m_transportRunning = true;
    input.m_settings = {4.0, 0.5, 4.0, 1.0};
    double phase = 0.0;
    for (size_t i = 0; i < 256; ++i)
    {
        const double delta = i == 0 ? 0.0 : (i < 125 || i >= 180 ? 0.009 : -0.007);
        phase += delta;
        input.m_phase = phase;
        input.m_deltas = {delta, 0.003};
        input.m_forwardCrossing = delta > 0.0 && i % 11 == 0;
        input.m_backwardCrossing = delta < 0.0 && i % 11 == 0;
        input.m_subsampleTrigger = delta / 2.0;
        input.m_edgePhase = phase - input.m_subsampleTrigger;
        input.m_trigger = i == 0;
        input.m_releaseRequested = i >= 251;
        input.m_settings.m_attackIncrement = i >= 9 ? 5.71 : 4.0;
        input.m_settings.m_holdLoops = i >= 37 ? 0.75 : 0.5;
        input.m_settings.m_decayIncrement = i >= 62 ? 2.9 : 4.0;
        const auto expected = AHDProcess::Process(original, AHDProcess::Input{
            delta, input.m_deltas.m_releaseDelta, input.m_holdFactor, input.m_settings.m_attackIncrement,
            input.m_settings.m_holdLoops, input.m_settings.m_decayIncrement, input.m_settings.m_releaseFactor,
            input.m_trigger, input.m_releaseRequested});
        const auto result = AHDHistoryPlayback::Process(*playback, input);
        const auto& core = playback->m_voice.m_core;
        assert(result.m_level == original.m_rawOutput);
        assert(result.m_idle == expected.m_idle);
        assert(result.m_releasing == expected.m_releasing);
        assert(core.m_stage == original.m_stage);
        assert(core.m_position == original.m_position);
        assert(core.m_idlePhase == original.m_idlePhase);
        assert(core.m_holdFactor == original.m_holdFactor);
        assert(core.m_startOutput == original.m_startOutput);
        assert(!playback->m_voice.m_recovery.m_present);
    }
}

void VerifyAHDHistory()
{
    auto state = std::make_unique<AHDHistoryPlayback::State>();
    state->m_voice.m_core.m_holdFactor = 1.0;
    AHDHistoryPlayback::Input input{};
    input.m_settings = {4.0, 0.0, 4.0, 1.0};
    input.m_holdFactor = 1.0;
    input.m_transportRunning = true;
    double previous = 0.0;

    auto sample = [&](double phase, double edge, bool forward, bool backward, bool trigger)
    {
        input.m_phase = phase;
        input.m_edgePhase = edge;
        input.m_deltas.m_deltaPhase = phase - previous;
        input.m_subsampleTrigger = phase - edge;
        input.m_forwardCrossing = forward;
        input.m_backwardCrossing = backward;
        input.m_trigger = forward && trigger;
        input.m_reverseTrigger = backward && trigger;
        previous = phase;
        return AHDHistoryPlayback::Process(*state, input).m_level;
    };

    assert(sample(0.0, 0.0, true, false, true) == 0.0);
    assert(sample(0.125, 0.0, false, false, false) == 0.5);
    assert(sample(0.25, 0.25, true, false, false) == 1.0);
    assert(sample(0.5, 0.5, true, false, false) == 0.0);
    assert(sample(0.75, 0.75, true, false, true) == 0.0);
    assert(state->m_history.m_count == 4);
    assert(sample(0.875, 0.0, false, false, false) == 0.5);

    // The replacement grid skips past the triggering boundary. Its reverse
    // requests can reuse the same older observation until they pass its phase.
    //
    assert(sample(0.60, 0.625, false, true, true) == 0.0);
    assert(state->m_history.m_count == 3);
    assert(sample(0.55, 0.5625, false, true, true) == 0.0);
    assert(state->m_history.m_count == 3);

    // Back up without a cell event, then receive the turn from the control.
    // Trim the abandoned observations before the next forward crossing.
    //
    sample(0.20, 0.0, false, false, false);
    assert(state->m_history.m_count == 3);
    input.m_turnaroundPhase = {true, 0.20};
    sample(0.30, 0.0, false, false, false);
    assert(state->m_history.m_count == 1);
    input.m_turnaroundPhase = {};
    sample(0.40, 0.40, true, false, false);
    assert(state->m_history.m_count == 2);
    assert(std::get<0>(state->m_history.m_data[1]) == 0.40);

    input.m_transportRunning = false;
    input.m_releaseRequested = true;
    sample(0.40, 0.0, false, false, false);
    assert(state->m_history.m_count == 0);

    input.m_transportRunning = true;
    input.m_releaseRequested = false;
    const size_t capacity = state->m_history.m_data.size();
    for (size_t i = 0; i <= capacity; ++i)
    {
        const double phase = static_cast<double>(i) + 1.0;
        sample(phase, phase, true, false, false);
    }

    assert(state->m_history.m_count == capacity && state->m_history.m_first == 1);
    sample(1.5, 2.0, false, true, false);
    assert(state->m_history.m_count == 1);
    assert(std::get<0>(state->m_history.m_data[1]) == 2.0);

    // A rate edit before reversing an idle retrigger leaves a small level at
    // the boundary. Follow the recorded idle stage through a reverse attack.
    //
    state = std::make_unique<AHDHistoryPlayback::State>();
    state->m_voice.m_core.m_holdFactor = 1.0;
    previous = 0.0;
    assert(sample(0.0, 0.0, true, false, true) == 0.0);
    assert(sample(0.5, 0.5, true, false, false) == 0.0);
    assert(sample(1.0, 1.0, true, false, true) == 0.0);
    assert(sample(1.125, 0.0, false, false, false) == 0.5);
    input.m_settings.m_attackIncrement = 2.0;
    assert(std::abs(sample(0.99, 1.0, false, true, true) - 0.23) < 1e-7);
    assert(state->m_voice.m_recovery.m_present && state->m_voice.m_recovery.m_value.m_toIdle);
    assert(sample(0.85, 0.0, false, false, false) == 0.0);
    assert(!state->m_voice.m_recovery.m_present);
    assert(std::abs(sample(0.45, 0.0, false, false, false) - 0.2) < 1e-7);

    // Skip hold after the retrigger and slow decay before rewinding. The
    // reverse crossing then reaches the recorded hold at a level below one.
    //
    state = std::make_unique<AHDHistoryPlayback::State>();
    state->m_voice.m_core.m_holdFactor = 1.0;
    input.m_settings = {4.0, 0.5, 4.0, 1.0};
    previous = 0.0;
    assert(sample(0.0, 0.0, true, false, true) == 0.0);
    assert(sample(0.5, 0.5, true, false, true) == 1.0);
    input.m_settings.m_holdLoops = 0.0;
    assert(sample(0.625, 0.0, false, false, false) == 0.5);
    input.m_settings.m_decayIncrement = 2.0;
    assert(sample(0.484375, 0.5, false, true, true) == 0.78125);
    assert(state->m_voice.m_recovery.m_present && !state->m_voice.m_recovery.m_value.m_toIdle);
    assert(sample(0.375, 0.0, false, false, false) == 1.0);
    assert(std::abs(sample(0.35, 0.0, false, false, false) - 0.9) < 1e-7);

    // An intervening mute release keeps recorded history. Once the release
    // request drops, a reverse trigger can resume the recorded decay.
    //
    state = std::make_unique<AHDHistoryPlayback::State>();
    state->m_voice.m_core.m_holdFactor = 1.0;
    input.m_settings = {4.0, 0.0, 4.0, 1.0};
    previous = 0.0;
    assert(sample(0.0, 0.0, true, false, true) == 0.0);
    assert(sample(0.3125, 0.3125, true, false, false) == 0.75);
    input.m_releaseRequested = true;
    input.m_deltas.m_releaseDelta = 0.03125;
    assert(sample(0.4, 0.0, false, false, false) == 0.625);
    assert(state->m_history.m_count == 2);
    input.m_releaseRequested = false;
    assert(sample(0.296875, 0.3125, false, true, true) == 0.6875);
}

void VerifyAHDMatchedRewind()
{
    constexpr int x_cell = 256;
    constexpr int x_samples = 4096;
    constexpr double x_delta = 1.0 / x_samples;
    constexpr double x_width = x_delta * x_cell;
    std::array<double, x_samples + 1> levels{};
    auto state = std::make_unique<AHDHistoryPlayback::State>();
    state->m_voice.m_core.m_holdFactor = 1.0;
    AHDHistoryPlayback::Input input{};
    input.m_settings = {8.0, 2.0, 16.0, 1.0};
    input.m_holdFactor = x_width;
    input.m_transportRunning = true;
    const auto triggered = [](int tick) { return tick == 0 || tick == 1 || tick == 4 || tick == 8; };
    for (int i = 0; i <= x_samples; ++i)
    {
        input.m_deltas.m_deltaPhase = i == 0 ? 0 : x_delta;
        input.m_phase = i * x_delta;
        input.m_edgePhase = input.m_phase;
        input.m_forwardCrossing = i % x_cell == 0;
        input.m_trigger = input.m_forwardCrossing && triggered(i / x_cell);
        levels[i] = AHDHistoryPlayback::Process(*state, input).m_level;
    }

    input.m_forwardCrossing = false;
    input.m_trigger = false;
    input.m_deltas.m_deltaPhase = -x_delta;
    for (int i = x_samples - 1; i >= 0; --i)
    {
        input.m_phase = i * x_delta;
        input.m_edgePhase = (i + 1) * x_delta;
        input.m_subsampleTrigger = -x_delta;
        input.m_backwardCrossing = (i + 1) % x_cell == 0;
        input.m_reverseTrigger = input.m_backwardCrossing && triggered((i + 1) / x_cell);
        const auto level = AHDHistoryPlayback::Process(*state, input).m_level;
        assert(level == levels[i]);
    }
}

void VerifyHarmonicRank()
{
    using Section = std::tuple<std::array<uint8_t, 3>, std::array<uint8_t, 3>>;
    using Entry = std::tuple<Section, size_t>;

    struct Sheaf
    {
        std::array<Entry, 64> m_entries;
    };

    struct Input
    {
        Sheaf m_sheaf;
        unsigned char m_lens;
        unsigned char m_slice;
        size_t m_rank;
    };

    Input input{};
    input.m_slice = 42;
    for (size_t i = 0; i < input.m_sheaf.m_entries.size(); ++i)
    {
        auto& entry = input.m_sheaf.m_entries[i];
        std::get<1>(entry) = (63 - i) % 5;
        std::get<1>(std::get<0>(entry))[0] = static_cast<uint8_t>(i);
    }

    for (const auto lens : std::array<unsigned char, 4>{0, 11, 32, 63})
    {
        input.m_lens = lens;
        std::array<size_t, 64> order{};
        size_t count = 0;
        for (size_t i = 0; i < order.size(); ++i)
        {
            if ((i & lens) == (input.m_slice & lens))
            {
                order[count++] = i;
            }
        }

        std::stable_sort(order.begin(), order.begin() + static_cast<ptrdiff_t>(count),
            [&](size_t left, size_t right)
            {
                return std::get<1>(input.m_sheaf.m_entries[left]) < std::get<1>(input.m_sheaf.m_entries[right]);
            });
        for (size_t rank = 0; rank <= count; ++rank)
        {
            input.m_rank = rank;
            const auto found = HarmonicRank::Evaluate(input);
            const auto expected = order[std::min(rank, count - 1)];
            assert(found.m_selectedSection.m_total[0] == expected);
            assert(found.m_value == std::get<1>(input.m_sheaf.m_entries[expected]));
        }
    }
}

void VerifyMatrixSection()
{
    struct Operation
    {
        std::array<unsigned, 6> m_inputs;
        unsigned char m_rhs;
        size_t m_target;
    };

    struct Config
    {
        std::array<Operation, 6> m_operations;
    };

    struct Input
    {
        Config m_config;
        unsigned char m_slice;
    };

    Input input{};
    auto& operations = input.m_config.m_operations;
    for (auto& op : operations)
    {
        op.m_inputs.fill(1);
    }

    operations[0].m_inputs[0] = 2;
    operations[0].m_rhs = 0x2;
    operations[1].m_inputs[1] = 0;
    operations[1].m_rhs = 0x2;
    operations[2].m_inputs[2] = 2;
    operations[2].m_rhs = 0x1;
    operations[2].m_target = 2;

    input.m_slice = 1;
    const auto high = MatrixSection::Evaluate(input);
    assert((high.m_high == std::array<uint8_t, 3>{2, 0, 1}));
    assert((high.m_total == std::array<uint8_t, 3>{2, 0, 1}));
    input.m_slice = 6;
    const auto low = MatrixSection::Evaluate(input);
    assert((low.m_high == std::array<uint8_t, 3>{0, 0, 0}));
    assert(low.m_total == high.m_total);
}

void VerifyBitArithmetic()
{
    struct Input
    {
        unsigned char m_slice;
        unsigned char m_lens;
        size_t m_slot;
        size_t m_shift;
        unsigned long long m_wide;
    };

    const auto narrow = BitArithmetic::Evaluate(Input{0x2a, 0x0f, 2, 2, 5});
    assert(narrow.m_mask == 0x3e && narrow.m_sliceIndex == 0x3e && narrow.m_selected);
    assert(narrow.m_available.m_present && narrow.m_available.m_value == 0x3e);
    assert(narrow.m_shifted == 20 && narrow.m_tested);
    assert(narrow.m_shiftedRight == 1 && narrow.m_wrapped == 23);
    const auto bit63 = BitArithmetic::Evaluate(Input{0x2a, 0x0f, 0, 63, (1ULL << 63) | 1});
    assert(bit63.m_mask == 0x3a && !bit63.m_selected);
    assert(bit63.m_converted == 63);
    assert(bit63.m_shifted == (1ULL << 63) && bit63.m_tested);
    assert(bit63.m_shiftedRight == 1);
    const auto bit64 = BitArithmetic::Evaluate(Input{0x2a, 0x0f, 0, 64, ~0ULL});
    assert(bit64.m_mask == 0x3a && bit64.m_shifted == 0 && !bit64.m_tested);
    assert(!bit64.m_available.m_present);
    assert(bit64.m_converted == 0);
    assert(bit64.m_shiftedRight == 0);
}

template<typename Value, typename Bits>
Value FromBits(Bits bits)
{
    static_assert(sizeof(Value) == sizeof(Bits));
    Value value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

template<typename Bits, typename Value>
Bits ToBits(Value value)
{
    static_assert(sizeof(Value) == sizeof(Bits));
    Bits bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// Read compact memory followed by exposed observations, process once, and
// compare the retained values with the original Lean model.
//
template<typename Processor, size_t Count, size_t Outputs>
bool RunFlat()
{
    static_assert(sizeof(typename Processor::State) == (Count - Outputs) * sizeof(double));
    std::array<double, Count> values;
    for (double& value : values)
    {
        uint64_t bits;
        if (!(std::cin >> bits))
        {
            return false;
        }

        value = FromBits<double>(bits);
    }

    uint64_t x;
    if (!(std::cin >> x))
    {
        return false;
    }

    Processor processor{};
    std::memcpy(&processor.m_state, values.data(), sizeof(processor.m_state));
    if constexpr (Outputs != 0)
    {
        static_assert(sizeof(processor.m_output) == Outputs * sizeof(double));
        std::memcpy(&processor.m_output, values.data() + Count - Outputs, sizeof(processor.m_output));
    }

    typename Processor::Input input{FromBits<double>(x)};
    processor.Process(input);
    std::memcpy(values.data(), &processor.m_state, sizeof(processor.m_state));
    if constexpr (Outputs != 0)
    {
        std::memcpy(values.data() + Count - Outputs, &processor.m_output, sizeof(processor.m_output));
    }

    for (size_t i = 0; i < Count; ++i)
    {
        std::cout << (i == 0 ? "" : " ") << ToBits<uint64_t>(values[i]);
    }

    std::cout << '\n';
    return true;
}

bool RunFlatKind(const std::string& kind, bool& known)
{
    known = true;
    if (kind == "zoh")
    {
        return RunFlat<OnePoleZOHLowPass, 2, 0>();
    }

    if (kind == "tpt")
    {
        return RunFlat<OnePoleTPTLowPass, 3, 1>();
    }

    if (kind == "tptHigh")
    {
        return RunFlat<OnePoleTPTHighPass, 3, 1>();
    }

    if (kind == "baseWidth")
    {
        return RunFlat<TPTBaseWidth, 5, 1>();
    }

    if (kind == "svfLowPass")
    {
        return RunFlat<TPTSVFLowPass, 7, 1>();
    }

    if (kind == "svfHighPass")
    {
        return RunFlat<TPTSVFHighPass, 7, 1>();
    }

    if (kind == "svfBandPass")
    {
        return RunFlat<TPTSVFBandPass, 7, 1>();
    }

    if (kind == "svfNotch")
    {
        return RunFlat<TPTSVFNotch, 7, 1>();
    }

    if (kind == "svfAllPass")
    {
        return RunFlat<TPTSVFAllPass, 7, 1>();
    }

    if (kind == "svf")
    {
        return RunFlat<TPTSVF, 11, 5>();
    }

    if (kind == "morph")
    {
        return RunFlat<MorphingTPTSVF, 10, 1>();
    }

    if (kind == "svf4High")
    {
        return RunFlat<TPTSVF4PoleHighPass, 13, 1>();
    }

    if (kind == "svf4Low")
    {
        return RunFlat<TPTSVF4PoleLowPass, 13, 1>();
    }

    if (kind == "svf4Band")
    {
        return RunFlat<TPTSVF4PoleBandPass, 13, 1>();
    }

    if (kind == "ladder")
    {
        return RunFlat<TPTLadder, 10, 1>();
    }

    known = false;
    return true;
}

template<typename Processor, typename Number, typename Bits>
bool RunFMA()
{
    Bits a, c, b;
    if (!(std::cin >> a >> c >> b))
    {
        return false;
    }

    Processor processor{};
    processor.m_state = {FromBits<Number>(a), FromBits<Number>(c)};
    typename Processor::Input input{FromBits<Number>(b)};
    processor.Process(input);
    std::cout << ToBits<Bits>(processor.m_state.m_left) << ' '
              << ToBits<Bits>(processor.m_state.m_right) << ' '
              << ToBits<Bits>(processor.m_output.m_x) << '\n';
    return true;
}

template<typename Number, size_t Size>
auto PolyXFaderInput(size_t firstLane)
{
    typename PolyXFaderCore<Number, Size>::Input input{};
    input.m_size = 2;
    input.m_cycleRatio = {2.125, 3.375};
    input.m_minWaveMultLimit = 2;
    input.m_waveMultLimits = {3, 2};
    for (size_t lane = 0; lane < Size; ++lane)
    {
        const auto channel = static_cast<Number>(firstLane + lane);
        input.m_phaseShift[lane] = channel * 0.125;
        input.m_mult[lane] = 1.25 + channel * 0.75;
        input.m_attackFrac[lane] = 0.25 + channel * 0.125;
        input.m_shape[lane] = 0.25 + channel * 0.25;
        input.m_slope[lane] = 0.125 + 0.25 * channel;
        input.m_center[lane] = 0.125 + 0.25 * channel;
        input.m_externalWeights[0][lane] = 1;
        input.m_externalWeights[1][lane] = 0.5;
        input.m_shFade[lane] = 0.25 * channel;
        input.m_amplitude[lane] = 0.875;
    }

    return input;
}

template<typename Number, size_t Size>
void CheckPolyXFaderChannels()
{
    using Core = PolyXFaderCore<Number, Size>;
    using Mono = PolyXFaderCore<Number, 1>;
    auto input = PolyXFaderInput<Number, Size>(0);
    typename Core::State state{};
    state.m_holdAlpha = 0.125;
    std::array<typename Mono::Input, Size> referenceInput;
    std::array<typename Mono::State, Size> referenceState{};
    for (size_t lane = 0; lane < Size; ++lane)
    {
        referenceInput[lane] = PolyXFaderInput<Number, 1>(lane);
        referenceState[lane].m_holdAlpha = state.m_holdAlpha;
    }

    for (size_t step = 0; step < 128; ++step)
    {
        input.m_masterPhase = 67108864.0 + 0.03125 * step;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            input.m_trig[lane] = (step + lane) % 11 == 0 ? 1 : 0;
        }

        Core::Process(state, input);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            auto& monoInput = referenceInput[lane];
            auto& monoState = referenceState[lane];
            monoInput.m_masterPhase = input.m_masterPhase;
            monoInput.m_trig[0] = input.m_trig[lane];
            Mono::Process(monoState, monoInput);
            assert(std::abs(state.m_output[lane] - monoState.m_output[0]) < 2e-6);
            assert(std::abs(state.m_rawOutput[lane] - monoState.m_rawOutput[0]) < 2e-6);
            assert(std::abs(state.m_heldOutput[lane] - monoState.m_heldOutput[0]) < 2e-6);
        }
    }
}

void CheckPolyXFaderShapes()
{
    constexpr size_t x_samples = 16384;
    for (size_t i = 0; i <= x_samples; ++i)
    {
        const auto ramp = static_cast<float>(i) / x_samples;
        const double raised = (1 - std::cos(M_PI * ramp)) * 0.5;
        const double t = 8 * (2 * raised - 1);
        const double square = t * t;
        const double hard = (1 + std::clamp(t * (27 + square) / (27 + 9 * square), -1.0, 1.0)) * 0.5;
        assert(std::abs(PolyXFaderMorph::Evaluate({0.5f}, ramp) - raised) < 3e-6);
        assert(std::abs(PolyXFaderMorph::Evaluate({1.0f}, ramp) - hard) < 3e-5);
        const auto phases = MultiChannelNumber<float, 3>(ramp, 1 - ramp, 0.5f * ramp);
        assert(Math4096::Cos2piUnit(phases) == Math4096::Cos2pi(phases));
        assert(Math4096::Sin2piUnit(phases) == Math4096::Sin2pi(phases));
        assert(std::abs(0.5f * (1 - Math4096::CosPiUnit(phases)[0]) - raised) < 3e-6);
        assert(std::abs(0.5f * (1 + Math4096::SatNegCosPiUnit(phases)[0]) - hard) < 3e-5);
    }
}

void VerifyTableUpdate()
{
    struct SampleTable
    {
        std::array<double, 4> m_rows;
        double m_offset;
    };

    struct TableState
    {
        SampleTable m_table;
        double m_previousFirst;
    };

    TableState state{{{1.0, 2.0, 3.0, 4.0}, 0.25}, 0.0};
    const auto unchanged = TableUpdate::Process(state, {false, true, false, 5, 1});
    assert(unchanged.m_beforeWrite == 2.75 && unchanged.m_saved == 2.75 && unchanged.m_current == 2.75);
    assert(state.m_previousFirst == 0.0);

    const auto offset = TableUpdate::Process(state, {true, false, false, 5, 1});
    assert(offset.m_beforeWrite == 2.75 && offset.m_saved == 2.75 && offset.m_current == 3.75);
    assert((state.m_table.m_rows == std::array<double, 4>{1.0, 2.0, 3.0, 4.0}));
    assert(state.m_previousFirst == 1.0);

    const auto rebuilt = TableUpdate::Process(state, {true, true, false, 5, 1});
    assert(rebuilt.m_beforeWrite == 3.75 && rebuilt.m_saved == 3.75 && rebuilt.m_current == 8.75);
    assert((state.m_table.m_rows == std::array<double, 4>{5.0, 6.0, 7.0, 8.0}));
    assert(state.m_previousFirst == 1.0);

    const auto rotated = TableUpdate::Process(state, {true, true, true, 5, 1});
    assert(rotated.m_beforeWrite == 8.75 && rotated.m_saved == 8.75 && rotated.m_current == 15.75);
    assert((state.m_table.m_rows == std::array<double, 4>{11.0, 12.0, 13.0, 10.0}));
    assert(state.m_previousFirst == 5.0);

    for (bool useView : {false, true})
    {
        SampleTable table{{1.0, 2.0, 3.0, 4.0}, 0.25};
        RotateSavedTable::Process(table, {useView});
        const double offset = useView ? 0.25 : 0.0;
        assert((table.m_rows == std::array<double, 4>{2.0 + offset, 3.0 + offset, 4.0 + offset, 1.0 + offset}));
        assert(table.m_offset == 0.25);
    }
}

int main()
{
    using Copy = PackedCopy<float, 3>;
    using PackedFloat = Copy::Vector;
    const Copy::Input packedInput{{PackedFloat(1.0f, 2.0f, 3.0f), PackedFloat(-4.0f, 5.0f, 6.0f)}};
    Copy::State packedState{};
    Copy::Process(packedState, packedInput);
    assert(packedState.m_samples == packedInput.m_samples);

    CheckPolyXFaderShapes();
    CheckPolyXFaderChannels<float, 3>();
    CheckPolyXFaderChannels<float, 4>();
    CheckPolyXFaderChannels<double, 3>();

    struct RecordState
    {
        double m_left;
        double m_right;
        std::array<double, 2> m_values;
    };

    RecordState record{1, 2, {3, 4}};
    const auto swapped = RecordUpdate::Process(record, {true, false, 1});
    assert(swapped == 2);
    assert(record.m_left == 2 && record.m_right == 1 && record.m_values[1] == 2);
    const auto incremented = RecordUpdate::Process(record, {false, false, 0});
    assert(incremented == 4);
    assert(record.m_left == 2 && record.m_right == 2 && record.m_values[0] == 2);
    record = {5, 6, {7, 8}};
    const auto restored = RecordUpdate::Process(record, {true, true, 0});
    assert(restored == 11);
    assert(record.m_left == 5 && record.m_right == 6 && record.m_values[0] == 7);
    VerifyTableUpdate();
    VerifyBorrowedEffectReturns();
    VerifyFiniteTables();
    VerifyOptions();
    VerifyClockArithmetic();
    VerifyClockCrossings();
    VerifyRationalAndSelector();
    VerifyNonagonProcess();
    VerifyNonagonRankedPitches();
    VerifyNonagonMelodyWindow();
    VerifyNonagonSampleControls();
    VerifyEnumTable();
    VerifyAHDHistoryUsesOriginalPhaseStep();
    VerifyAHDHistory();
    VerifyAHDMatchedRewind();
    VerifyHarmonicRank();
    VerifyMatrixSection();
    VerifyBitArithmetic();

    IndexedStateFold fold{};
    IndexedStateFold::Input indexedInput{};
    fold.m_state = {1, 2};
    indexedInput.m_values.back() = 7;
    fold.Process(indexedInput);
    assert(fold.m_state.m_left == 2);
    assert(fold.m_state.m_right == 8);
    assert(fold.m_output.m_x == 385);

    BoundedEdit edit{};
    BoundedEdit::Input editInput{256, 2, true};
    edit.Process(editInput);
    assert(edit.m_state.m_values[255] == 2);
    assert(edit.m_state.m_values[256] == 0);
    editInput = {257, 3, true};
    edit.Process(editInput);
    assert(edit.m_state.m_values[255] == 5);
    assert(edit.m_state.m_values[256] == 3);
    editInput.m_enabled = false;
    edit.Process(editInput);
    assert(edit.m_state.m_values[255] == 5);
    assert(edit.m_state.m_values[256] == 3);

    BoundedExit exit{};
    BoundedExit::Input exitInput{257, 2, true};
    exit.Process(exitInput);
    assert(exit.m_state.m_x == 8);

    CompactResetProbe resetProbe{};
    resetProbe.m_state = {0.25, 3.75};
    resetProbe.m_output.m_x = -7;
    resetProbe.Reset();
    assert(resetProbe.m_state.m_G == 0.25);
    assert(resetProbe.m_state.m_s == 0);
    assert(resetProbe.m_output.m_x == 3.75);

    std::string kind;
    while (std::cin >> kind)
    {
        bool known;
        if (!RunFlatKind(kind, known))
        {
            return 1;
        }

        if (known)
        {
            continue;
        }

        if (kind == "fma" || kind == "fma32")
        {
            const bool success = kind == "fma" ? RunFMA<FMAProcessor, double, uint64_t>()
                : RunFMA<FMAProcessor32, float, uint32_t>();
            if (!success)
            {
                return 1;
            }
        }
        else if (kind == "swap")
        {
            uint64_t left, right, x;
            unsigned reset;
            if (!(std::cin >> left >> right >> x >> reset))
            {
                return 1;
            }

            SwapProcessor processor{{FromBits<double>(left), FromBits<double>(right)}, {0.0, 0.0}};
            SwapProcessor::Input input{FromBits<double>(x), reset != 0};
            processor.Process(input);
            std::cout << ToBits<uint64_t>(processor.m_state.m_left) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_right) << ' '
                      << ToBits<uint64_t>(processor.m_output.m_oldLeft) << ' '
                      << ToBits<uint64_t>(processor.m_output.m_sum) << '\n';
        }
        else if (kind == "gain")
        {
            uint32_t gain, x;
            if (!(std::cin >> gain >> x))
            {
                return 1;
            }

            GainProcessor processor{{FromBits<float>(gain)}, {0.0f, false}};
            GainProcessor::Input input{FromBits<float>(x)};
            processor.Process(input);
            std::cout << ToBits<uint32_t>(processor.m_state.m_gain) << ' '
                      << ToBits<uint32_t>(processor.m_output.m_y) << ' '
                      << static_cast<unsigned>(processor.m_output.m_same) << '\n';
        }
        else if (kind == "coupled")
        {
            uint64_t first, second, x;
            if (!(std::cin >> first >> second >> x))
            {
                return 1;
            }

            CoupledProcessor processor{};
            processor.m_state.m_model.m_A = {{{0.75, -0.125}, {0.25, 0.5}}};
            processor.m_state.m_model.m_B = {0.5, -0.25};
            processor.m_state.m_model.m_C = {0.75, -0.5};
            processor.m_state.m_model.m_D = 0.125;
            processor.m_state.m_q = {FromBits<double>(first), FromBits<double>(second)};
            CoupledProcessor::Input input{FromBits<double>(x)};
            processor.Process(input);
            std::cout << ToBits<uint64_t>(processor.m_state.m_model.m_A[0][0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_A[0][1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_A[1][0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_A[1][1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_B[0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_B[1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_C[0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_C[1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_D) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_q[0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_q[1]) << ' '
                      << ToBits<uint64_t>(processor.m_output.m_y) << '\n';
        }
        else
        {
            std::cerr << "Unknown processor: " << kind << '\n';
            return 1;
        }
    }
}
