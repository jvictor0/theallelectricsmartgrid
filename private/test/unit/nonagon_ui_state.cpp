#include "doctest.h"

#include "TheNonagon.hpp"
#include "../support/GlobalEnv.hpp"

#include <array>
#include <memory>

namespace
{
struct NonagonSnapshotRig
{
    std::unique_ptr<SmartGridOneContext> m_context;
    TheNonagonInternal::UIState m_ui;
    std::unique_ptr<TheNonagonSmartGrid> m_grid;

    NonagonSnapshotRig()
    {
        GlobalEnv::ResetPerTest();
        m_context = std::make_unique<SmartGridOneContext>();
        m_grid = std::make_unique<TheNonagonSmartGrid>(true, m_context.get(), m_ui);
        auto& input = m_grid->m_state;
        auto& nonagon = m_grid->m_nonagon;
        input.m_running = true;
        input.m_theoryOfTimeInput.m_running = true;
        input.m_lameJuisInput.m_accumulatorInput[0].m_interval = LogicMatrixSettings::Interval::Octave;
        for (size_t lane = 0; lane < LogicMatrixSettings::x_numLanes; ++lane)
        {
            auto& laneInput = input.m_lameJuisInput.m_laneInput[lane];
            laneInput.m_chooserInput.m_strategy = HarmonicSheaf::SectionChoiceStrategy::Percentile;
            for (bool& coMute : laneInput.m_coMuteInput.m_coMutes)
            {
                coMute = true;
            }
        }

        for (size_t voice = 0; voice < TheNonagonInternal::x_numVoices; ++voice)
        {
            input.m_arpInput.m_zoneHeight[voice] = 1.0f;
            input.m_arpInput.m_zoneOverlap[voice] = 1.0f;
            input.m_arpInput.m_offset[voice] = static_cast<float>(voice) / 16.0f;
            input.m_arpInput.m_interval[voice] = 0.125f;
            input.m_arpInput.m_pageInterval[voice] = 0.125f;
        }

        std::fill_n(input.m_trigLogic.m_trigOnSubTrigger, 3, true);
        const auto& settings = input.m_theoryOfTimeInput;
        nonagon.m_theoryOfTime.TheoryOfTimeBase::Process({settings, 0.0, 0.0, settings.m_running, settings.m_restart});
        nonagon.ProcessAcceptedTime(input);
        Publish();
    }

    void Publish()
    {
        m_grid->PopulateUIState();
    }
};
}

DOCTEST_TEST_CASE("SequencerUI: Nonagon publication reproduces all nine raw harmonic selections")
{
    NonagonSnapshotRig rig;
    rig.m_ui.Snapshot();
    constexpr std::array<float, 9> x_pitches = {0, 1, 2, 2, 2, 2, 3, 3, 3};
    for (size_t voice = 0; voice < x_pitches.size(); ++voice)
    {
        DOCTEST_CAPTURE(voice);
        auto point = rig.m_ui.GetVoicePoint(0, voice);
        DOCTEST_CHECK(point.m_globalTickPosition == 0);
        DOCTEST_CHECK(point.m_timeSlice.m_bits == 63);
        DOCTEST_CHECK(point.m_choiceValue == doctest::Approx(static_cast<float>(voice) / 16.0f));
        DOCTEST_CHECK(point.m_pitch.m_value == doctest::Approx(x_pitches[voice]));
        const auto& engine = rig.m_grid->m_nonagon;
        DOCTEST_CHECK(point.m_pitch.m_value == doctest::Approx(engine.m_output.m_voltPerOct[voice]));
        DOCTEST_CHECK(point.m_pitch.m_section == TheNonagonInternal::DisplaySection(
            engine.Sequence().m_core.m_heldNote[voice].m_pitch.m_selectedSection));
    }
}

DOCTEST_TEST_CASE("SequencerUI: short windows fill in one call and harmonic edits invalidate every voice")
{
    NonagonSnapshotRig rig;
    rig.m_ui.PreProcess(0);
    for (size_t voice = 0; voice < TheNonagonUIState::x_numVoices; ++voice)
    {
        auto& sequence = rig.m_ui.m_sequences[voice];
        DOCTEST_REQUIRE(sequence.m_points.size() == 1);
        rig.m_ui.Process(0, voice);
        DOCTEST_REQUIRE(sequence.m_points.size() == 96);
        DOCTEST_CHECK(sequence.StartPosition() == -32);
        DOCTEST_CHECK(sequence.EndPosition() == 64);
        DOCTEST_CHECK(sequence.GetPoint(-1).m_globalTickPosition == -1);
        DOCTEST_CHECK(sequence.GetPoint(63).m_globalTickPosition == 63);
    }

    DOCTEST_REQUIRE(rig.m_ui.GetVoicePoint(0, 8).m_pitch.m_value == doctest::Approx(3.0f));
    auto& input = rig.m_grid->m_state.m_lameJuisInput;
    input.m_accumulatorInput[0].m_interval = LogicMatrixSettings::Interval::Off;
    rig.m_grid->m_state.m_running = false;
    rig.m_grid->m_nonagon.ProcessAcceptedTime(rig.m_grid->m_state);
    rig.Publish();
    DOCTEST_CHECK(rig.m_ui.Changed());
    DOCTEST_CHECK(rig.m_ui.GetVoicePoint(0, 8).m_pitch.m_value == doctest::Approx(3.0f));
    rig.m_ui.PreProcess(0);
    DOCTEST_CHECK_FALSE(rig.m_ui.Changed());
    for (size_t voice = 0; voice < TheNonagonUIState::x_numVoices; ++voice)
    {
        DOCTEST_REQUIRE(rig.m_ui.m_sequences[voice].m_points.size() == 1);
        DOCTEST_CHECK(rig.m_ui.m_sequences[voice].GetPoint(0).m_pitch.m_value == doctest::Approx(0.0f));
    }
}

DOCTEST_TEST_CASE("SequencerUI: centered large windows fill in four bounded calls")
{
    for (int64_t position : {-1, 1700})
    {
        NonagonSnapshotRig rig;
        for (auto& period : rig.m_ui.m_theoryOfTimeUIState.m_periodTicks)
        {
            period.store(period.load() * 64);
        }

        rig.m_ui.PreProcess(position);
        DOCTEST_REQUIRE(rig.m_ui.m_theoryOfTimeUIState.GetGlobalPeriodTicks() == 2048);
        auto& sequence = rig.m_ui.m_sequences[0];
        rig.m_ui.Process(position, 0);
        DOCTEST_CHECK(sequence.StartPosition() == position - 128);
        DOCTEST_CHECK(sequence.EndPosition() == position + 129);
        for (size_t call = 1; call < 4; ++call)
        {
            rig.m_ui.Process(position, 0);
        }

        DOCTEST_REQUIRE(sequence.m_points.size() == 1024);
        DOCTEST_CHECK(sequence.StartPosition() == position - 512);
        DOCTEST_CHECK(sequence.EndPosition() == position + 512);
        for (int64_t tick = position - 512; tick < position + 512; ++tick)
        {
            DOCTEST_REQUIRE(sequence.GetPoint(tick).m_globalTickPosition == tick);
        }

        rig.m_ui.Process(position, 0);
        DOCTEST_CHECK(sequence.m_points.size() == 1024);
        DOCTEST_CHECK(rig.m_ui.m_sequences[1].m_points.size() == 1);
    }
}

DOCTEST_TEST_CASE("SequencerUI: desired ranges contain the signed current position at every cache scale")
{
    struct Example
    {
        int64_t m_position;
        int64_t m_period;
        int64_t m_start;
        int64_t m_end;
    };

    constexpr std::array<Example, 6> x_examples =
    {{
        {0, 32, -32, 64},
        {32, 32, 0, 96},
        {-1, 32, -64, 32},
        {100, 512, -256, 768},
        {-1, 1024, -1024, 0},
        {-1, 2048, -513, 511}
    }};

    for (const auto& example : x_examples)
    {
        DOCTEST_CAPTURE(example.m_position);
        DOCTEST_CAPTURE(example.m_period);
        auto range = TheNonagonUIState::Sequence::GetDesiredPositionRange(example.m_position, example.m_period);
        DOCTEST_CHECK(range.first == example.m_start);
        DOCTEST_CHECK(range.second == example.m_end);
        DOCTEST_CHECK(range.first <= example.m_position);
        DOCTEST_CHECK(example.m_position < range.second);
        DOCTEST_CHECK(range.second - range.first <= 1024);
    }
}

DOCTEST_TEST_CASE("SequencerUI: touching half-open cache windows reseed before trimming")
{
    for (int64_t position : {-96, 96})
    {
        NonagonSnapshotRig rig;
        rig.m_ui.PreProcess(0);
        rig.m_ui.Process(0, 0);
        rig.m_ui.Process(0, 0);
        auto& sequence = rig.m_ui.m_sequences[0];
        DOCTEST_REQUIRE(sequence.StartPosition() == -32);
        DOCTEST_REQUIRE(sequence.EndPosition() == 64);
        rig.m_ui.PreProcess(position);
        DOCTEST_REQUIRE_FALSE(sequence.m_points.empty());
        DOCTEST_REQUIRE(sequence.HasPoint(position));
        rig.m_ui.Process(position, 0);
        DOCTEST_CHECK(sequence.HasPoint(position));
    }
}

DOCTEST_TEST_CASE("SequencerUI: a disabled arp clock uses its reset choice despite a leading rest")
{
    NonagonSnapshotRig rig;
    auto& input = rig.m_grid->m_state.m_arpInput;
    input.m_clockSelect[0] = -1;
    input.m_input[0].m_rhythm[0] = false;
    input.m_offset[0] = 0.125f;
    input.m_interval[0] = 0.25f;
    rig.m_grid->m_nonagon.ProcessAcceptedTime(rig.m_grid->m_state);
    rig.Publish();
    rig.m_ui.Snapshot();
    DOCTEST_CHECK(rig.m_ui.GetVoicePoint(0, 0).m_choiceValue == doctest::Approx(0.125f));
}

DOCTEST_TEST_CASE("SequencerUI: live arp and pitch agree with the preview across a reset in both directions")
{
    NonagonSnapshotRig rig;
    auto& state = rig.m_grid->m_state;
    auto& input = state.m_arpInput;
    auto& nonagon = rig.m_grid->m_nonagon;
    auto& time = nonagon.m_theoryOfTime;
    input.m_clockSelect[0] = 0;
    input.m_resetSelect[0] = 4;
    input.m_input[0].m_rhythmLength = 5;
    for (size_t slot = 0; slot < NonagonArpSettings::x_rhythmLength; ++slot)
    {
        input.m_input[0].m_rhythm[slot] = slot == 3;
    }

    input.m_offset[0] = 0.0f;
    input.m_interval[0] = 0.25f;
    input.m_pageInterval[0] = 0.125f;
    const auto& accepted = nonagon.Sequence();
    const struct
    {
        const decltype(accepted.m_change.m_time)& m_time;
        const decltype(accepted.m_settings.m_arp)& m_arp;
        const decltype(nonagon.Sequence().m_core.m_logic.m_snd)& m_harmonic;
    } config{accepted.m_change.m_time, accepted.m_settings.m_arp, nonagon.Sequence().m_core.m_logic.m_snd};
    constexpr std::array<int64_t, 13> x_cycles = {13, 14, 15, 16, 17, 18, 19, 18, 17, 16, 15, 14, 13};
    for (int64_t cycle : x_cycles)
    {
        DOCTEST_CAPTURE(cycle);
        const double phase = (static_cast<double>(cycle) + 0.25) / static_cast<double>(time.GetCycleRatio(0));
        const auto& settings = state.m_theoryOfTimeInput;
        time.TheoryOfTimeBase::Process({settings, phase, 0.0, settings.m_running, settings.m_restart});
        DOCTEST_REQUIRE(time.AnyTick(0));
        nonagon.ProcessAcceptedTime(state);
        rig.Publish();
        rig.m_ui.Snapshot();
        const auto tick = time.GetGlobalTickPosition(PhaseDomain::Modulated);
        const auto point = rig.m_ui.GetVoicePoint(tick, 0);
        const auto native = NonagonVoicePoint::EvaluateFields(config, size_t{0}, tick);
        DOCTEST_CHECK(point.m_loopCyclePosition == cycle % 16);
        DOCTEST_CHECK(point.m_choiceValue == doctest::Approx(native.m_choice));
        DOCTEST_CHECK(point.m_pitch.m_value == doctest::Approx(
            static_cast<double>(native.m_pitch.m_value.m_octave) + native.m_pitch.m_value.m_fractionOctaves));
        DOCTEST_CHECK(point.m_pitch.m_section == TheNonagonInternal::DisplaySection(native.m_pitch.m_selectedSection));
    }
}
