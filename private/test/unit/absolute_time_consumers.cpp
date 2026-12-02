#include "doctest.h"
#include "../../../formal/PhaseTime/generated/Phasor2TickStep.hpp"
#include "TheoryOfTime.hpp"
#include "PolyXFader.hpp"
#include "PhasorPlayHead.hpp"
#include "RecordingBuffer.hpp"
#include "ExternalClockSync.hpp"
#include "../support/GlobalEnv.hpp"
#include <cmath>
#include <memory>

DOCTEST_TEST_CASE("AbsoluteTime: sample playback applies speed before wrapping")
{
    TheoryOfTime time;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    PhasorPlayHead head;
    PhasorPlayHead::Input input;
    input.m_theoryOfTime = &time;
    input.m_loopIndex = TheoryOfTimeBase::x_globalLoop;
    input.m_speed = 0.5f;

    clock.m_unmodulatedPhase = 1.5;
    time.TheoryOfTimeBase::Process(clock);
    DOCTEST_CHECK(head.Process(input) == doctest::Approx(0.75));
    input.m_speed = -0.5f;
    DOCTEST_CHECK(head.Process(input) == doctest::Approx(0.25));
    input.m_speed = 0.25f;
    DOCTEST_CHECK(head.Process(input) == doctest::Approx(0.375));
    input.m_speed = 0.0f;
    input.m_start = 0.2f;
    DOCTEST_CHECK(head.Process(input) == doctest::Approx(0.2));
    input.m_speed = 0.5f;
    input.m_length = 0.4f;
    DOCTEST_CHECK(head.Process(input) == doctest::Approx(0.5));

    const float speeds[] = {-4, -3, -2, -1.5f, -4.0f / 3, -1, -0.5f, -0.25f,
        0, 0.25f, 0.5f, 1, 4.0f / 3, 1.5f, 2, 3, 4};
    const double phases[] = {-0.5, 0.5, 1.5, 2.5, 1048576.375};
    for (double phase : phases)
    {
        clock.m_unmodulatedPhase = phase;
        time.TheoryOfTimeBase::Process(clock);
        for (float speed : speeds)
        {
            input.m_speed = speed;
            double travel = phase * speed;
            double expected = input.m_start + input.m_length * (travel - std::floor(travel));
            expected -= std::floor(expected);
            DOCTEST_CHECK(head.Process(input) == doctest::Approx(expected));
        }
    }
}

DOCTEST_TEST_CASE("AbsoluteTime: PolyXFader partial lobes remain loop periodic")
{
    TheoryOfTimeBase time;
    time.m_globalPeriodSamples = 48000.0;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    auto lfo = PolyXFaderInternal::MakeInput();
    lfo.m_mult = 2.5f;
    lfo.m_phaseShift = -0.75f;
    lfo.m_attackFrac = 0.5f;
    lfo.m_shape = 0.0f;
    time.Process(clock);
    clock.m_unmodulatedPhase = 0.9;
    time.Process(clock);
    float first = PolyXFaderInternal::ComputePhase(lfo, time, PhaseDomain::Unmodulated, 5);
    DOCTEST_CHECK(first == doctest::Approx(0.5));
    clock.m_unmodulatedPhase = 1048576.9;
    time.Process(clock);
    DOCTEST_CHECK(PolyXFaderInternal::ComputePhase(lfo, time, PhaseDomain::Unmodulated, 5) == doctest::Approx(first));
}

DOCTEST_TEST_CASE("AbsoluteTime: recording spans use only unmodulated global phase")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    clock.m_unmodulatedPhase = 4.9;
    clock.m_phaseOffset = 2.0;
    time.TheoryOfTimeBase::Process(clock);
    RecordingBuffer recording;
    recording.m_theoryOfTime.store(&time);
    recording.StartRecording();
    recording.Process(0.5f);
    clock.m_unmodulatedPhase = 5.1;
    clock.m_phaseOffset = -2.0;
    time.TheoryOfTimeBase::Process(clock);
    recording.StopRecording();
    DOCTEST_CHECK(recording.m_state == RecordingBuffer::State::Done);
    DOCTEST_CHECK(recording.m_loopPositionRecordingStart.load() == doctest::Approx(4.9));
    DOCTEST_CHECK(recording.m_loopPositionRecordingStop.load() == doctest::Approx(5.1));
    DOCTEST_CHECK(recording.m_recordingRepeats.load() == 8);
}

DOCTEST_TEST_CASE("AbsoluteTime: PolyXFader evaluates accepted reparenting without interpolation travel")
{
    TheoryOfTimeBase time;
    time.m_globalPeriodSamples = 48000.0;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    for (size_t i = 0; i < 5; ++i)
    {
        clock.m_input[i].m_parentIndex = 5;
        clock.m_input[i].m_parentMult = 1;
    }

    clock.m_input[4].m_parentMult = 2;
    clock.m_input[3].m_parentIndex = 4;
    time.Process(clock);
    clock.m_unmodulatedPhase = 9.49;
    time.Process(clock);
    clock.m_input[3].m_parentIndex = 5;
    clock.m_input[3].m_parentMult = 3;
    clock.m_unmodulatedPhase = 9.51;
    time.Process(clock);
    DOCTEST_CHECK(time.GetCycleRatio(3) == 2);
    clock.m_unmodulatedPhase = 9.99;
    time.Process(clock);
    clock.m_unmodulatedPhase = 10.01;
    time.Process(clock);
    DOCTEST_REQUIRE(time.GetCycleRatio(3) == 3);

    PolyXFaderInternal lfo;
    auto input = PolyXFaderInternal::MakeInput();
    input.m_size = 6;
    input.m_center = 0.5f;
    input.m_mult = 2.5f;
    input.m_phaseShift = -0.75f;
    input.m_attackFrac = 0.5f;
    input.m_shape = 0.0f;
    lfo.Process(input, time, PhaseDomain::Modulated);
    DOCTEST_CHECK(lfo.m_dsp.m_values[3][0] == doctest::Approx(0.15));
}

DOCTEST_TEST_CASE("AbsoluteTime: MIDI ignores modulation while the scope captures warp displacement")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime plain;
    TheoryOfTime modulated;
    TheoryOfTime::Input plainInput;
    TheoryOfTime::Input modulatedInput;
    plainInput.m_running = modulatedInput.m_running = true;
    plainInput.m_seedPhase = modulatedInput.m_seedPhase = 7.0;
    plainInput.m_freq = modulatedInput.m_freq = 1.0 / 256.0;
    plainInput.m_modIndex.m_expParam = 0.0;
    modulatedInput.m_modIndex.m_expParam = 2.0;
    modulatedInput.m_phaseModLFOInput.m_attackFrac = 0.5f;
    SmartGrid::MessageOutBuffer plainMessages;
    SmartGrid::MessageOutBuffer modulatedMessages;
    plain.SetupMessageOutBuffer(&plainMessages);
    modulated.SetupMessageOutBuffer(&modulatedMessages);
    auto scope = std::make_unique<ScopeWriterGeneric<1, 1>>(1, 4096);
    modulated.SetupMonoScopeWriter(scope.get());
    double largestOffset = 0.0;
    int clocks = 0;
    for (size_t sample = 0; sample < 512; ++sample)
    {
        SampleTimer::s_instance->m_sample = sample;
        scope->Write(0, -1.0f);
        plain.Process(plainInput);
        modulated.Process(modulatedInput);
        DOCTEST_REQUIRE(plainMessages.m_numMessages == modulatedMessages.m_numMessages);
        for (size_t i = 0; i < plainMessages.m_numMessages; ++i)
        {
            DOCTEST_CHECK(plainMessages.m_messages[i].m_mode == modulatedMessages.m_messages[i].m_mode);
            clocks += plainMessages.m_messages[i].m_mode == SmartGrid::MessageOut::Mode::Clock;
        }

        plainMessages.Clear();
        modulatedMessages.Clear();
        double phase = modulated.GetPhase(5, PhaseDomain::Modulated);
        largestOffset = std::max(largestOffset, std::abs(phase - modulated.GetPhase(5, PhaseDomain::Unmodulated)));
        DOCTEST_CHECK(scope->ReadSample(0, 0, sample) + modulated.GetPhase(5, PhaseDomain::Unmodulated)
            == doctest::Approx(phase));
        scope->AdvanceIndex();
    }

    DOCTEST_CHECK(largestOffset > 0.001);
    DOCTEST_CHECK(clocks > 0);
    DOCTEST_CHECK(modulated.GetPhase(5, PhaseDomain::Unmodulated) == doctest::Approx(9.0));
}

DOCTEST_TEST_CASE("AbsoluteTime: external sync follows unmodulated phase at large coordinates")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    clock.m_unmodulatedPhase = 1048576.25;
    clock.m_phaseOffset = -3.7;
    time.TheoryOfTimeBase::Process(clock);
    ExternalClockSync sync;
    ExternalClockSync::Input input;
    input.m_theoryOfTime = &time;
    input.m_clockTick = true;
    input.m_ticksMultiplier = 4;
    sync.Start();
    sync.Process(input);
    sync.m_samplesSinceLastClock = 99;
    sync.Process(input);
    DOCTEST_CHECK(sync.m_freqOut == doctest::Approx(0.0025));
}

DOCTEST_TEST_CASE("AbsoluteTime: MIDI tick boundaries floor negative phase")
{
    Phasor2TickStep::State ticks{1.0, 0.0};
    const auto crossed = [&](double phase)
    {
        return Phasor2TickStep::Process(ticks, {0.0, 0.0, phase, true, true, false}).m_clock;
    };
    DOCTEST_CHECK(crossed(-0.1));
    DOCTEST_CHECK_FALSE(crossed(-0.2));
    DOCTEST_CHECK(crossed(-1.1));
    DOCTEST_CHECK(crossed(0.1));
}

DOCTEST_TEST_CASE("AbsoluteTime: lattice arithmetic floors signed coordinates")
{
    DOCTEST_CHECK(PhaseUtils::FloorDiv(-1, 8) == -1);
    DOCTEST_CHECK(PhaseUtils::FloorMod(-1, 8) == 7);
    DOCTEST_CHECK(PhaseUtils::FloorDiv(-8, 8) == -1);
    DOCTEST_CHECK(PhaseUtils::FloorMod(-8, 8) == 0);
    DOCTEST_CHECK(PhaseUtils::FloorDiv(4294967299LL, 8) == 536870912LL);
    DOCTEST_CHECK(PhaseUtils::FloorMod(4294967299LL, 8) == 3);
    DOCTEST_CHECK(PhaseUtils::FloorDiv(std::numeric_limits<int64_t>::min(), 8) == std::numeric_limits<int64_t>::min() / 8);
    DOCTEST_CHECK(PhaseUtils::FloorMod(std::numeric_limits<int64_t>::min(), 8) == 0);
}

DOCTEST_TEST_CASE("AbsoluteTime: PolyXFader quarter-cycle channel offsets match a delayed unshifted channel")
{
    TheoryOfTimeBase time;
    time.m_globalPeriodSamples = 48000.0;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    clock.m_unmodulatedPhase = 1.0;
    time.Process(clock);

    auto unshifted = PolyXFaderInternal::MakeInput();
    unshifted.m_mult = 1.0f;
    unshifted.m_phaseShift = 0.0f;
    unshifted.m_attackFrac = 0.5f;
    unshifted.m_shape = 0.0f;

    auto quarter = unshifted;
    quarter.m_phaseShift = 0.25f;

    float quarterShifted = PolyXFaderInternal::ComputePhase(quarter, time, PhaseDomain::Unmodulated, TheoryOfTimeBase::x_globalLoop);
    float unshiftedNow = PolyXFaderInternal::ComputePhase(unshifted, time, PhaseDomain::Unmodulated, TheoryOfTimeBase::x_globalLoop);
    DOCTEST_CHECK(std::abs(unshiftedNow - quarterShifted) > 0.05f);

    for (size_t i = 0; i < 4; ++i)
    {
        PolyXFaderInternal::Input channel = unshifted;
        channel.m_phaseShift = static_cast<float>(i) / 4.0f;
        float value = PolyXFaderInternal::ComputePhase(channel, time, PhaseDomain::Unmodulated, TheoryOfTimeBase::x_globalLoop);
        DOCTEST_CHECK(value >= 0.0f);
        DOCTEST_CHECK(value <= 1.0f);
    }

    clock.m_unmodulatedPhase = 1.25;
    time.Process(clock);
    float delayedUnshifted = PolyXFaderInternal::ComputePhase(unshifted, time, PhaseDomain::Unmodulated, TheoryOfTimeBase::x_globalLoop);
    DOCTEST_CHECK(delayedUnshifted == doctest::Approx(quarterShifted));
}

DOCTEST_TEST_CASE("AbsoluteTime: PolyXFader sample-and-hold captures on delay-loop cycle boundary")
{
    TheoryOfTimeBase time;
    time.m_globalPeriodSamples = 48000.0;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    size_t delayLoop = TheoryOfTimeBase::x_globalLoop;

    PolyXFaderInternal lfo;
    auto input = PolyXFaderInternal::MakeInput();
    input.m_size = 6;
    input.m_center = 0.0f;
    input.m_mult = 1.0f;
    input.m_attackFrac = 0.5f;
    input.m_shape = 0.0f;
    input.m_shFade = 1.0f;
    input.m_amplitude = 1.0f;

    clock.m_unmodulatedPhase = 0.1;
    time.Process(clock);
    input.m_trig[0] = time.CrossedCycleBoundary(delayLoop, PhaseDomain::Modulated);
    DOCTEST_REQUIRE(input.m_trig[0]);
    lfo.Process(input, time, PhaseDomain::Modulated);
    float captured = lfo.m_dsp.m_heldValue[0];

    clock.m_unmodulatedPhase = 0.4;
    time.Process(clock);
    input.m_trig[0] = time.CrossedCycleBoundary(delayLoop, PhaseDomain::Modulated);
    DOCTEST_CHECK_FALSE(input.m_trig[0]);
    lfo.Process(input, time, PhaseDomain::Modulated);
    DOCTEST_CHECK(lfo.m_dsp.m_heldValue[0] == doctest::Approx(captured));

    clock.m_unmodulatedPhase = 1.3;
    time.Process(clock);
    input.m_trig[0] = time.CrossedCycleBoundary(delayLoop, PhaseDomain::Modulated);
    DOCTEST_REQUIRE(input.m_trig[0]);
    lfo.Process(input, time, PhaseDomain::Modulated);
    DOCTEST_CHECK(std::abs(lfo.m_dsp.m_heldValue[0] - captured) > 1e-4f);
}

DOCTEST_TEST_CASE("AbsoluteTime: PolyXFader free-runs while stopped and snaps to musical phase on start")
{
    TheoryOfTimeBase time;
    time.m_globalPeriodSamples = 32;
    TheoryOfTimeBase::Input clock;
    clock.m_running = true;
    for (auto& loop : clock.m_input)
    {
        loop.m_parentMult = 1;
    }

    PolyXFaderInternal modulated;
    PolyXFaderInternal unmodulated;
    auto input = PolyXFaderInternal::MakeInput();
    input.m_size = TheoryOfTimeBase::x_numLoops;
    input.m_center = 1.0f;
    input.m_mult = 1.0f;
    input.m_attackFrac = 0.5f;
    input.m_phaseShift = -0.75f;

    auto check = [&](float expectedModulated, float expectedUnmodulated)
    {
        modulated.Process(input, time, PhaseDomain::Modulated);
        unmodulated.Process(input, time, PhaseDomain::Unmodulated);
        DOCTEST_CHECK(modulated.m_dsp.m_values[TheoryOfTimeBase::x_globalLoop][0] == expectedModulated);
        DOCTEST_CHECK(unmodulated.m_dsp.m_values[TheoryOfTimeBase::x_globalLoop][0] == expectedUnmodulated);
        DOCTEST_CHECK(PolyXFaderInternal::ComputePhase(input, time, PhaseDomain::Modulated,
            TheoryOfTimeBase::x_globalLoop)[0] == expectedModulated);
    };

    clock.m_unmodulatedPhase = 0.0625;
    clock.m_phaseOffset = -0.03125;
    time.Process(clock);
    check(0.0625f, 0.125f);
    clock.m_unmodulatedPhase = 0.125;
    clock.m_phaseOffset = 0.0625;
    time.Process(clock);
    check(0.375f, 0.25f);
    clock.m_running = false;
    time.Process(clock);
    check(0.4375f, 0.3125f);
    DOCTEST_CHECK(time.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Modulated) == 0.0);
    time.Process(clock);
    check(0.5f, 0.375f);
    const double stoppedDelayPhase = time.m_phaseClock.m_phase;

    clock.m_running = true;
    clock.m_unmodulatedPhase = 0.0625;
    time.Process(clock);
    check(0.25f, 0.125f);
    DOCTEST_CHECK(time.m_phaseClock.m_phase == stoppedDelayPhase);
    DOCTEST_CHECK(PolyXFaderInternal::MakeClockInput(time, PhaseDomain::Modulated).m_phaseTravel == 1.0 / 32.0);
    clock.m_unmodulatedPhase = 0.125;
    time.Process(clock);
    check(0.375f, 0.25f);

    const double runningDelayPhase = time.m_phaseClock.m_phase;
    clock.m_restart = true;
    clock.m_unmodulatedPhase = 0.03125;
    clock.m_phaseOffset = -0.0625;
    time.Process(clock);
    check(0.0625f, 0.0625f);
    DOCTEST_CHECK(time.GetPhaseClock(PhaseDomain::Modulated).GetTransportPhase() == -0.03125);
    DOCTEST_CHECK(time.m_phaseClock.m_phase == runningDelayPhase);
}
