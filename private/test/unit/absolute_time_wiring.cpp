#include "doctest.h"
#include "TheNonagon.hpp"
#include "PhysicalModelingSource.hpp"
#include "../support/LiveDelayRig.hpp"
#include "../support/GlobalEnv.hpp"
#include "../support/EffectEncoderFixture.hpp"
#include <memory>

namespace
{

TheoryOfTimeBase::Input FlatClock(double phase)
{
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    clock.m_unmodulatedPhase = phase;
    for (size_t i = 0; i < TheoryOfTimeBase::x_globalLoop; ++i)
    {
        clock.m_input[i].m_parentIndex = TheoryOfTimeBase::x_globalLoop;
        clock.m_input[i].m_parentMult = 1;
    }

    return clock;
}

void Step(TheoryOfTimeBase& time, const TheoryOfTimeBase::Input& clock)
{
    time.Process(clock);
}

}

DOCTEST_TEST_CASE("AbsoluteTime: Nonagon publishes global deltas and the selected voice cell width")
{
    GlobalEnv::ResetPerTest();
    auto nonagon = std::make_unique<TheNonagonInternal>();
    TheNonagonInternal::Input input;
    auto clock = FlatClock(0.0);
    clock.m_input[0].m_parentMult = 7;
    clock.m_input[4].m_parentMult = 3;
    input.m_running = true;
    input.m_arpInput.m_clockSelect[0] = 4;
    std::fill_n(input.m_lameJuisInput.m_laneInput[0].m_coMuteInput.m_coMutes,
        TheNonagonInternal::x_numTimeBits, true);
    input.m_trigLogic.m_trigOnSubTrigger[0] = true;
    nonagon->m_theoryOfTime.m_globalPeriodSamples = 18000.0;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);

    const auto& control = nonagon->m_envelopes.ControlForVoice(0);
    DOCTEST_REQUIRE(nonagon->m_envelopes.Triggered(0));
    DOCTEST_CHECK(control.m_events.m_holdFactor == 1.0 / 3.0);

    NonagonAHDGeneric<3> envelope;
    NonagonAHDGeneric<3>::Input envelopeInput;
    envelopeInput.m_nonagon = &nonagon->m_envelopes;
    for (auto& lane : envelopeInput.m_channels)
    {
        lane.m_attackIncrement = 1.0f;
        lane.m_decayIncrement = 1.0f;
    }

    auto source = std::make_unique<TrioPhysicalModelingSource>(42);
    auto knobs = std::make_unique<EffectEncoderFixture>();
    TrioPhysicalModelingSource::LiveInput pluck{};
    pluck.m_ahdInput.m_nonagon = &nonagon->m_envelopes;
    TrioFloat modulation[2];
    SampleTopGeneric<3> top;
    const auto processPluck = [&]
    {
        source->Process(knobs->m_encoders, pluck, 0, TrioFloat::Splat(0.001f), modulation, top);
    };
    processPluck();
    DOCTEST_CHECK(source->ExcitationVoice(0).m_observation.m_triggered);
    DOCTEST_CHECK(source->ExcitationVoice(0).m_observation.m_voiceCellCrossed);

    DOCTEST_CHECK(envelope.Process(envelopeInput)[0] == 0.0f);
    DOCTEST_CHECK(envelope.Observation(0).m_triggered);
    DOCTEST_CHECK(envelope.Observation(0).m_voiceCellCrossed);
    clock.m_unmodulatedPhase = 0.125;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK(control.m_deltas.m_deltaPhase == 0.125);
    DOCTEST_CHECK(control.m_deltas.m_releaseDelta == 1.0 / 18000.0);
    DOCTEST_CHECK(envelope.Process(envelopeInput)[0] == doctest::Approx(0.125));
    DOCTEST_CHECK_FALSE(envelope.Observation(0).m_triggered);
    DOCTEST_CHECK_FALSE(envelope.Observation(0).m_voiceCellCrossed);
    DOCTEST_CHECK(envelope.Playback(0).m_voice.m_core.m_holdFactor == 1.0 / 3.0);
    processPluck();
    DOCTEST_CHECK_FALSE(source->ExcitationVoice(0).m_observation.m_triggered);
    DOCTEST_CHECK(source->m_state->m_processor.m_excitation.m_core.m_historyVoices[0].m_voice.m_core.m_holdFactor
        == 1.0 / 3.0);
}

DOCTEST_TEST_CASE("AbsoluteTime: physical-model hold uses the captured cell width")
{
    for (double cellWidth : {0.125, 0.5})
    {
        TheoryOfTimeBase time;
        auto clock = FlatClock(1.0);
        Step(time, clock);
        PhysicalModelingSource::Envelope::InputSetter setter(0.0001f, 2.5f, 0.0005f, 2.5f);
        PhysicalModelingSource::Input sourceInput;
        setter.Set(0.0f, 1.0f, 0.5f, 1.0f, false, sourceInput.m_ahdInput);
        auto& input = sourceInput.m_ahdInput.m_channels[0];

        DOCTEST_REQUIRE(input.m_holdLoops == doctest::Approx(16.0));
        AHDControl<1> control;
        control.m_trig.Set(0, true);
        control.m_holdFactor = cellWidth;
        input.Set(control);
        AHD envelope;
        envelope.Process(input);
        input.m_trig = false;
        const double attackPhase = 1.0 / input.m_attackIncrement;
        const double holdPhase = input.m_holdLoops * cellWidth;
        const double decayPhase = 1.0 / input.m_decayIncrement;
        input.m_deltaPhase = attackPhase + holdPhase - 0.0001;
        envelope.Process(input);
        DOCTEST_CHECK(envelope.m_rawOutput == doctest::Approx(1.0));
        input.m_deltaPhase = 0.0001 + 0.5 * decayPhase;
        envelope.Process(input);
        DOCTEST_CHECK(envelope.m_rawOutput == doctest::Approx(0.5).epsilon(0.01));
    }
}

DOCTEST_TEST_CASE("AbsoluteTime: Nonagon publishes the turnaround on the AHD control")
{
    GlobalEnv::ResetPerTest();
    auto nonagon = std::make_unique<TheNonagonInternal>();
    TheNonagonInternal::Input input;
    input.m_running = true;
    auto clock = FlatClock(0.75);
    const auto step = [&](double phase)
    {
        clock.m_unmodulatedPhase = phase;
        Step(nonagon->m_theoryOfTime, clock);
        nonagon->ProcessAcceptedTime(input);
    };

    const auto& control = nonagon->m_envelopes.ControlForVoice(0);
    step(0.75);
    step(0.25);
    DOCTEST_CHECK_FALSE(control.m_events.m_voiceCellCrossed);
    DOCTEST_CHECK_FALSE(control.m_turnaroundPhase.m_present);
    step(0.25);
    DOCTEST_CHECK_FALSE(nonagon->m_theoryOfTime.m_sample.m_anyChange);
    DOCTEST_REQUIRE(control.m_turnaroundPhase.m_present);
    DOCTEST_CHECK(control.m_turnaroundPhase.m_value == 0.25);
    step(0.50);
    DOCTEST_CHECK_FALSE(control.m_turnaroundPhase.m_present);

    step(-0.25);
    DOCTEST_REQUIRE(control.m_events.m_voiceCellCrossed);
    step(-0.125);
    DOCTEST_REQUIRE(nonagon->m_theoryOfTime.m_sample.m_turnaroundPhase.m_present);
    DOCTEST_CHECK_FALSE(control.m_turnaroundPhase.m_present);
}

DOCTEST_TEST_CASE("AbsoluteTime: delay setter follows continuous phase across tempo changes and stop")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    auto clock = FlatClock(100.0);
    Step(time, clock);
    time.m_globalPeriodSamples = 64.0;
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    rig.SetSwitch(SmartGridOneEncoders::Param::DelayReadSpeed, 1, 6);
    for (size_t sample = 0; sample < 16; ++sample)
    {
        SampleTimer::s_instance->m_sample = sample;
        rig.m_delay->Process({}, {}, rig.m_encoders, time);
        DOCTEST_CHECK(rig.m_delay->m_writeHead == doctest::Approx(static_cast<double>(sample) / 64.0));
        DOCTEST_CHECK(rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite >= 0.0f);
        DOCTEST_CHECK(rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite < 1.0f);
        double top = rig.m_delay->m_writeHead;
        for (size_t channel = 0; channel < 4; ++channel)
        {
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[channel] >= top - 1.0);
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[channel] < top);
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_relativeReadPosition[channel] >= 0.0f);
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_relativeReadPosition[channel] < 1.0f);
        }

        clock.m_unmodulatedPhase += 1.0 / 64.0;
        Step(time, clock);
    }

    time.m_globalPeriodSamples = 128.0;
    SampleTimer::s_instance->m_sample = 16;
    rig.m_delay->Process({}, {}, rig.m_encoders, time);
    DOCTEST_CHECK(rig.m_delay->m_writeHead == doctest::Approx(16.0 / 64.0));
    clock.m_unmodulatedPhase += 1.0 / 128.0;
    Step(time, clock);
    SampleTimer::s_instance->m_sample = 17;
    rig.m_delay->Process({}, {}, rig.m_encoders, time);
    DOCTEST_CHECK(rig.m_delay->m_writeHead == doctest::Approx(16.0 / 64.0 + 1.0 / 128.0));

    clock.m_running = false;
    Step(time, clock);
    SampleTimer::s_instance->m_sample = 18;
    rig.m_delay->Process({}, {}, rig.m_encoders, time);
    DOCTEST_CHECK(rig.m_delay->m_writeHead == doctest::Approx(16.0 / 64.0 + 2.0 / 128.0));
    Step(time, clock);
    SampleTimer::s_instance->m_sample = 19;
    rig.m_delay->Process({}, {}, rig.m_encoders, time);
    DOCTEST_CHECK(rig.m_delay->m_writeHead == doctest::Approx(16.0 / 64.0 + 3.0 / 128.0));
}

DOCTEST_TEST_CASE("AbsoluteTime: time warp scope keeps an unwarped period through tempo changes and reversal")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    ScopeWriterGeneric<1, static_cast<size_t>(SmartGridOne::MonoScopes::NumScopes)> writer(1, 8192);
    time.SetupMonoScopeWriter(&writer);
    TheoryOfTime::Input input;
    input.m_running = true;
    input.m_modIndex.m_expParam = 1.0;
    input.m_phaseModLFOInput.m_attackFrac = 0.5f;
    for (size_t i = 0; i < TheoryOfTimeBase::x_globalLoop; ++i)
    {
        input.m_input[i].m_parentIndex = TheoryOfTimeBase::x_globalLoop;
        input.m_input[i].m_parentMult = i == 0 ? 2 : 1;
    }

    std::vector<double> phases;
    bool reversed = false;
    for (size_t sample = 0; sample <= 5120; ++sample)
    {
        SampleTimer::s_instance->m_sample = sample;
        input.m_freq = sample < 2048 ? 1.0 / 4096.0 : 1.0 / 8192.0;
        time.Process(input);
        phases.push_back(time.m_sample.m_modulatedPhase);
        reversed |= time.m_phaseClock.m_increment < 0.0;
        writer.AdvanceIndex();
    }

    DOCTEST_REQUIRE(reversed);
    TheoryOfTime::UIState ui;
    time.PopulateUIState(&ui);
    writer.Publish();
    writer.AcceptSamples();
    size_t scope = static_cast<size_t>(SmartGridOne::MonoScopes::TheoryOfTime);
    ScopeReader reader(&writer, 0, scope, 256);
    DOCTEST_REQUIRE_FALSE(reader.m_empty);
    DOCTEST_CHECK(reader.m_periodic.m_period == 0.5);
    DOCTEST_CHECK(writer.GetAcceptedMarkers(scope, 0).m_startIndexIndex == 0);
    DOCTEST_CHECK(reader.m_timeWarp.m_source == &time.UnmodulatedInverse());
    for (size_t point = 0; point < 256; ++point)
    {
        double coordinate = reader.Coordinate(point);
        double sample = reader.RealIndex(coordinate);
        DOCTEST_REQUIRE(std::isfinite(sample));
        size_t index = static_cast<size_t>(sample);
        double expected = phases[index] + (sample - index) * (phases[index + 1] - phases[index]);
        double reconstructed = coordinate - reader.m_periodic.m_origin + reader.Get(point);
        DOCTEST_CHECK(reconstructed == doctest::Approx(expected).epsilon(1e-5));
    }

    double beforeStop = time.m_unmodulatedPhaseClock.m_phase;
    input.m_running = false;
    SampleTimer::s_instance->m_sample++;
    time.Process(input);
    double stopped = time.m_unmodulatedPhaseClock.m_phase;
    DOCTEST_CHECK(stopped > beforeStop);
    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_values[0] > 0.0f);
    input.m_running = true;
    SampleTimer::s_instance->m_sample++;
    time.Process(input);
    DOCTEST_CHECK(time.m_unmodulatedPhaseClock.m_phase == stopped);
    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_values[0] == 0.0f);
    SampleTimer::s_instance->m_sample++;
    time.Process(input);
    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_values[0] == doctest::Approx(4.0 * input.m_freq));

    input.m_restart = true;
    SampleTimer::s_instance->m_sample++;
    time.Process(input);
    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_values[0] == 0.0f);
    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_weights[0] > 0.0f);
    DOCTEST_CHECK(time.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Modulated)
        == time.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Unmodulated));
}

DOCTEST_TEST_CASE("WholeTick: a gate uses the width captured at its trigger")
{
    GlobalEnv::ResetPerTest();
    auto nonagon = std::make_unique<TheNonagonInternal>();
    TheNonagonInternal::Input input;
    auto clock = FlatClock(0.0);
    clock.m_input[0].m_parentMult = 7;
    clock.m_input[4].m_parentMult = 3;
    input.m_running = true;
    input.m_arpInput.m_clockSelect[0] = 4;
    input.m_trigLogic.m_trigOnSubTrigger[0] = true;
    for (size_t bit = 0; bit < TheNonagonInternal::x_numTimeBits; ++bit)
    {
        input.m_lameJuisInput.m_laneInput[0].m_coMuteInput.m_coMutes[bit] = bit != 0;
    }

    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_REQUIRE(nonagon->Gate(0));
    DOCTEST_CHECK(nonagon->m_envelopes.ControlForVoice(0).m_events.m_holdFactor == 1.0 / 21.0);
    clock.m_unmodulatedPhase = 0.49 / 21.0;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK(nonagon->Gate(0));

    clock.m_unmodulatedPhase = 0.51 / 21.0;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK_FALSE(nonagon->Gate(0));
}

DOCTEST_TEST_CASE("WholeTick: a voice-cell crossing reaches AHD between contributing loop ticks")
{
    GlobalEnv::ResetPerTest();
    auto nonagon = std::make_unique<TheNonagonInternal>();
    TheNonagonInternal::Input input;
    auto clock = FlatClock(0.0);
    clock.m_input[0].m_parentMult = 7;
    clock.m_input[4].m_parentMult = 3;
    input.m_running = true;
    for (size_t trio = 0; trio < TheNonagonInternal::x_numTrios; ++trio)
    {
        input.m_trigLogic.m_trigOnPitchChanged[trio] = false;
        input.m_arpInput.m_clockSelect[trio] = trio == 0 ? 4 : -1;
        for (size_t bit = 0; bit < TheNonagonInternal::x_numTimeBits; ++bit)
        {
            input.m_lameJuisInput.m_laneInput[trio].m_coMuteInput.m_coMutes[bit] =
                trio != 0 || bit != 0;
        }
    }

    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    clock.m_unmodulatedPhase = 1.01 / 21.0;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK_FALSE(nonagon->m_theoryOfTime.AnyTick(0));
    DOCTEST_CHECK_FALSE(nonagon->m_theoryOfTime.AnyTick(4));
    for (size_t trio = 0; trio < TheNonagonInternal::x_numTrios; ++trio)
    {
        const auto& control = nonagon->Sequence().m_packet.m_controls.m_ahd[trio];
        DOCTEST_CHECK_FALSE(control.m_events.m_trigger);
        DOCTEST_CHECK(control.m_events.m_voiceCellCrossed == (trio == 0));
    }

    clock.m_unmodulatedPhase = 1.02 / 21.0;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK_FALSE(nonagon->m_envelopes.ControlForVoice(0).m_events.m_voiceCellCrossed);
    clock.m_unmodulatedPhase = 0.99 / 21.0;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK(nonagon->m_envelopes.ControlForVoice(0).m_events.m_voiceCellCrossed);
    DOCTEST_CHECK(nonagon->m_envelopes.ControlForVoice(0).m_deltas.m_deltaPhase < 0.0);
}

DOCTEST_TEST_CASE("WholeTick: Nonagon arp clocks tick even when gate values repeat")
{
    GlobalEnv::ResetPerTest();
    auto nonagon = std::make_unique<TheNonagonInternal>();
    TheNonagonInternal::Input input;
    auto clock = FlatClock(0.0);
    clock.m_rhythm[5].m_gate[1] = true;
    input.m_running = true;
    input.m_arpInput.m_clockSelect[0] = 5;
    input.m_trigLogic.m_trigOnSubTrigger[0] = true;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_REQUIRE(nonagon->m_envelopes.Triggered(0));
    clock.m_unmodulatedPhase = 0.5;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK_FALSE(nonagon->m_envelopes.Triggered(0));
    clock.m_unmodulatedPhase = 1.1;
    Step(nonagon->m_theoryOfTime, clock);
    nonagon->ProcessAcceptedTime(input);
    DOCTEST_CHECK(nonagon->m_theoryOfTime.GetLoop(5).m_gate);
    DOCTEST_CHECK(nonagon->m_envelopes.Triggered(0));
}

DOCTEST_TEST_CASE("WholeTick: Nonagon uses the slow rhythm until its own tick accepts the edit")
{
    GlobalEnv::ResetPerTest();
    auto nonagon = std::make_unique<TheNonagonInternal>();
    TheNonagonInternal::Input input;
    auto clock = FlatClock(0.0);
    clock.m_input[0].m_parentMult = 4;
    auto& slowRhythm = clock.m_rhythm[4];
    slowRhythm.m_size = 1;
    input.m_running = true;
    input.m_arpInput.m_clockSelect[0] = 0;
    input.m_arpInput.m_input[0].m_rhythmLength = 1;
    input.m_arpInput.m_input[0].m_rhythm[0] = true;
    input.m_trigLogic.m_trigOnSubTrigger[0] = true;
    input.m_trigLogic.m_trigOnPitchChanged[0] = false;
    for (auto& operation : input.m_lameJuisInput.m_operationInput)
    {
        std::fill_n(operation.m_elements, TheNonagonInternal::x_numTimeBits,
            LogicMatrixSettings::MatrixSwitch::Muted);
    }

    input.m_lameJuisInput.m_operationInput[0].m_elements[4] = LogicMatrixSettings::MatrixSwitch::Normal;
    input.m_lameJuisInput.m_accumulatorInput[0].m_interval = LogicMatrixSettings::Interval::Octave;
    input.m_lameJuisInput.m_laneInput[0].m_chooserInput.m_strategy = HarmonicSheaf::SectionChoiceStrategy::Lowest;

    auto sample = [&](double phase)
    {
        clock.m_unmodulatedPhase = phase;
        Step(nonagon->m_theoryOfTime, clock);
        nonagon->ProcessAcceptedTime(input);
        DOCTEST_CHECK(nonagon->m_envelopes.Triggered(0));
    };

    sample(0.0);
    DOCTEST_REQUIRE(nonagon->m_theoryOfTime.GetLoop(4).m_gate);
    DOCTEST_REQUIRE(nonagon->m_output.m_voltPerOct[0] == 1.0f);
    sample(0.25);
    slowRhythm.m_gate[0] = false;
    for (double phase : {0.5, 0.75})
    {
        sample(phase);
        DOCTEST_CHECK_FALSE(nonagon->m_theoryOfTime.CrossedCycleBoundary(4, PhaseDomain::Modulated));
        DOCTEST_CHECK(nonagon->m_theoryOfTime.GetLoop(4).m_gate);
        DOCTEST_CHECK(nonagon->m_output.m_voltPerOct[0] == 1.0f);
    }

    sample(1.0);
    DOCTEST_CHECK(nonagon->m_theoryOfTime.CrossedCycleBoundary(4, PhaseDomain::Modulated));
    DOCTEST_CHECK_FALSE(nonagon->m_theoryOfTime.GetLoop(4).m_gate);
    DOCTEST_CHECK(nonagon->m_output.m_voltPerOct[0] == 0.0f);
}

DOCTEST_TEST_CASE("WholeTick: restored scene clock settings remain requests until the loop ticks")
{
    TheoryOfTimeBase time;
    auto clock = FlatClock(0.0);
    auto& multiplier = clock.m_input[0].m_parentMult;
    auto& rhythmSize = clock.m_rhythm[4].m_size;
    State multState("TheoryOfTimeMult_0", sizeof(multiplier), reinterpret_cast<char*>(&multiplier), 2, nullptr);
    State sizeState("TheoryOfTimeRhythmSize_4", sizeof(rhythmSize), reinterpret_cast<char*>(&rhythmSize), 2, nullptr);
    multState.RestoreRange(1, 5);
    sizeState.RestoreRange(1, static_cast<int>(TheoryOfTimeRhythm::x_maxSize));
    JsonArena arena(4096);
    auto scenes = [&](int first, int second)
    {
        JSON array = arena.Array();
        for (const int value : {first, second})
        {
            char bytes[sizeof(value)];
            std::memcpy(bytes, &value, sizeof(value));
            for (const char byte : bytes)
            {
                array.Append(arena.Integer(byte));
            }
        }

        return array;
    };

    Step(time, clock);
    multState.SetFromJSON(scenes(4, 0));
    sizeState.SetFromJSON(scenes(5, -1));
    DOCTEST_REQUIRE(multiplier == 4);
    DOCTEST_REQUIRE(rhythmSize == 5);

    clock.m_unmodulatedPhase = 0.5;
    Step(time, clock);
    DOCTEST_CHECK(time.GetCycleRatio(0) == 1);
    DOCTEST_CHECK(time.GetLoop(4).m_rhythm.m_size == 2);

    clock.m_unmodulatedPhase = 1.0;
    Step(time, clock);
    DOCTEST_CHECK(time.GetCycleRatio(0) == 4);
    DOCTEST_CHECK(time.GetLoop(4).m_rhythm.m_size == 5);

    multState.LoadValFromScene(1);
    sizeState.LoadValFromScene(1);
    DOCTEST_CHECK(multiplier == 1);
    DOCTEST_CHECK(rhythmSize == 2);

    clock.m_unmodulatedPhase = 1.5;
    Step(time, clock);
    DOCTEST_CHECK(time.GetCycleRatio(0) == 4);
    DOCTEST_CHECK(time.GetLoop(4).m_rhythm.m_size == 5);

    clock.m_unmodulatedPhase = 2.0;
    Step(time, clock);
    DOCTEST_CHECK(time.GetCycleRatio(0) == 1);
    DOCTEST_CHECK(time.GetLoop(4).m_rhythm.m_size == 2);
}
