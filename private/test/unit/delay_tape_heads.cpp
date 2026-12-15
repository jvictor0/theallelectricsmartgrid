#include "doctest.h"
#include "../support/GlobalEnv.hpp"
#include "../support/SynthRig.hpp"
#include "../support/TimeRig.hpp"
#include "../support/LiveDelayRig.hpp"
#include <algorithm>
#include <array>
#include <cmath>
#include <iterator>
#include <limits>
#include <memory>

DOCTEST_TEST_CASE("Delay heads: audio and display share a position at every speed and loop")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    auto& clock = rig.m_clock;
    clock.SetRunning(false);
    clock.SetRunning(true);
    clock.AdvanceSample();
    for (auto& loop : clock.Get()->m_sample.m_loops)
    {
        std::get<6>(loop) = true;
    }

    const double speeds[] =
    {
        -4, -3, -2, -1.5, -4.0 / 3.0, -1, -0.5, -0.25,
        0.25, 0.5, 1, 4.0 / 3.0, 1.5, 2, 3, 4
    };
    for (int loop = 0; loop < TheoryOfTimeBase::x_numLoops; ++loop)
    {
        rig.SetSwitch(SmartGridOneEncoders::Param::DelayTime, 0, static_cast<int>(TheoryOfTimeBase::x_globalLoop) - loop);
        for (double phase : {-2.375, 0.0, 3.375, 128.125})
        {
            for (size_t setting = 0; setting < std::size(speeds); ++setting)
            {
                const double speed = speeds[setting];
                DOCTEST_CAPTURE(loop);
                DOCTEST_CAPTURE(phase);
                DOCTEST_CAPTURE(speed);
                clock.Get()->m_phaseClock.m_phase = phase;
                rig.SetSwitch(SmartGridOneEncoders::Param::DelayReadSpeed, 0, static_cast<int>(setting));
                rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
                const double period = 1.0 / static_cast<double>(clock.Get()->GetCycleRatio(loop));
                const double read = rig.m_delay->HeadOutput().m_readPhase[0];
                DOCTEST_CHECK(read >= phase - period);
                DOCTEST_CHECK(read < phase);
                DOCTEST_CHECK(rig.m_delay->HeadOutput().m_relativeReadPosition[0] == static_cast<float>(read - std::floor(read)));
                double wrapped = (read - (phase * speed - period * 0.75)) / period;
                DOCTEST_CHECK(wrapped == doctest::Approx(std::round(wrapped)));
                clock.Get()->m_globalPeriodSamples *= 2.0;
                rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
                DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[0] == read);
                PhaseClockStep::Process(clock.Get()->m_phaseClock, {-700.25, 0.0, true, true});
                rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
                DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[0] == read);
            }
        }
    }
}

DOCTEST_TEST_CASE("Delay heads: packed positions retain the scalar wrap at long phases and seams")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    auto& clock = rig.m_clock;
    clock.SetRunning(false);
    const int speedSettings[] = {11, 0, 7, 13};
    const double speeds[] = {4.0 / 3.0, -4.0, -0.25, 2.0};
    const int loops[] = {0, 1, 2, TheoryOfTimeBase::x_globalLoop};
    const int64_t ratios[] = {3, 5, 7, 1};
    rig.Knob(SmartGridOneEncoders::Param::DelayTimeFactor) = QuadFloat(0.625f, 0.125f, 0.0f, 0.75f);
    for (int lane = 0; lane < 4; ++lane)
    {
        std::get<2>(clock.Get()->m_sample.m_loops[loops[lane]]) = ratios[lane];
        std::get<6>(clock.Get()->m_sample.m_loops[loops[lane]]) = true;
        rig.SetSwitch(SmartGridOneEncoders::Param::DelayTime, lane, TheoryOfTimeBase::x_globalLoop - loops[lane]);
        rig.SetSwitch(SmartGridOneEncoders::Param::DelayReadSpeed, lane, speedSettings[lane]);
    }

    const double phases[] =
    {
        -1150096798.1511078,
        std::nextafter(0.75, 0.0),
        0.75,
        std::nextafter(0.75, 1.0),
        1150096798.1511078
    };
    for (double write : phases)
    {
        clock.Get()->m_phaseClock.m_phase = write;
        rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
        for (int lane = 0; lane < 4; ++lane)
        {
            DOCTEST_CAPTURE(lane);
            DOCTEST_CAPTURE(write);
            const double period = 1.0 / static_cast<double>(ratios[lane]);
            const double fraction = rig.Knob(SmartGridOneEncoders::Param::DelayTimeFactor)[lane] == 0.0f ? 1.0 : rig.Knob(SmartGridOneEncoders::Param::DelayTimeFactor)[lane];
            const double projected = write * speeds[lane] - period * fraction;
            const double expected = PhaseUtils::WrapMod(write - period, write, projected);
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[lane] == expected);
        }
    }
}

DOCTEST_TEST_CASE("Delay heads: transport and tempo changes keep the audio aligned with the display")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    auto& clock = rig.m_clock;
    clock.SetRunning(false);
    clock.SetGlobalPeriodSamples(65536.0 * SampleTimer::x_oversample);
    const int speedSettings[] = {5, 9, 10, 13};
    for (size_t channel = 0; channel < 4; ++channel)
    {
        rig.SetSwitch(SmartGridOneEncoders::Param::DelayReadSpeed, channel, speedSettings[channel]);
    }

    for (int stage = 0; stage < 5; ++stage)
    {
        clock.SetRunning(stage != 0 && stage != 3);
        if (stage == 2)
        {
            clock.SetGlobalPeriodSamples(49152.0 * SampleTimer::x_oversample);
        }

        const int samples = stage == 0 ? 8192 : 32;
        for (int sample = 0; sample < samples; ++sample)
        {
            clock.AdvanceSample();
            rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
            for (size_t channel = 0; channel < 4; ++channel)
            {
                DOCTEST_CAPTURE(stage);
                DOCTEST_CAPTURE(channel);
                const double audioPhase = rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite +
                    (rig.m_delay->HeadOutput().m_readPhase[channel] - rig.m_delay->m_writeHead);
                const double phaseDifference = audioPhase - rig.m_delay->HeadOutput().m_relativeReadPosition[channel];
                DOCTEST_CHECK(std::abs(phaseDifference - std::round(phaseDifference)) < 1e-6);
            }
        }

        DOCTEST_CHECK(std::isfinite(clock.Get()->m_phaseClock.m_offset));
    }
}

DOCTEST_TEST_CASE("Delay heads: FACT follows a mid-loop sweep and its endpoints agree")
{
    GlobalEnv::ResetPerTest();
    TheoryOfTime time;
    TheoryOfTimeBase::Input clock;
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);

    clock.m_running = true;
    clock.m_unmodulatedPhase = 0.25;
    time.TheoryOfTimeBase::Process(clock);
    rig.m_delay->Process({}, {}, rig.m_encoders, time);
    for (size_t channel = 0; channel < 4; ++channel)
    {
        DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[channel] == rig.m_delay->m_writeHead - 0.75);
    }

    for (size_t step = 0; step < 8; ++step)
    {
        float fraction = 0.25f + static_cast<float>(step) / 64.0f;
        rig.Knob(SmartGridOneEncoders::Param::DelayTimeFactor) = QuadFloat(0.0f, 1.0f, fraction, 0.75f - fraction);
        clock.m_unmodulatedPhase = 0.5 + static_cast<double>(step) / 64.0;
        time.TheoryOfTimeBase::Process(clock);
        DOCTEST_REQUIRE_FALSE(time.CrossedCycleBoundary(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Modulated));
        rig.m_delay->Process({}, {}, rig.m_encoders, time);
        DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[0] == rig.m_delay->m_writeHead - 1.0);
        DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[1] == rig.m_delay->HeadOutput().m_readPhase[0]);
        DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[2] == rig.m_delay->m_writeHead - fraction);
        DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[3] == rig.m_delay->m_writeHead - (0.75f - fraction));
    }
}

DOCTEST_TEST_CASE("Delay heads: stopped transport retains every selected playback speed")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    auto& clock = rig.m_clock;
    clock.SetRunning(false);
    constexpr double x_period = 65536;
    clock.SetGlobalPeriodSamples(x_period * SampleTimer::x_oversample);
    const double speeds[] =
    {
        -4, -3, -2, -1.5, -4.0 / 3.0, -1, -0.5, -0.25,
        0.25, 0.5, 1, 4.0 / 3.0, 1.5, 2, 3, 4
    };
    for (int group = 0; group < 4; ++group)
    {
        for (size_t channel = 0; channel < 4; ++channel)
        {
            rig.SetSwitch(SmartGridOneEncoders::Param::DelayReadSpeed, channel, group * 4 + channel);
        }

        clock.AdvanceSample();
        rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
        const double startWrite = rig.m_delay->m_writeHead;
        const float startDisplayWrite = rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite;
        const auto startRead = rig.m_delay->HeadOutput().m_readPhase;
        const auto startDisplayRead = rig.m_delay->HeadOutput().m_relativeReadPosition;
        constexpr size_t x_hostSamples = 128;
        for (size_t sample = 0; sample < x_hostSamples * SampleTimer::x_oversample; ++sample)
        {
            clock.AdvanceSample();
            rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
        }

        DOCTEST_REQUIRE(clock.GlobalPhase() == 0.0);
        DOCTEST_CHECK(rig.m_delay->m_writeHead - startWrite == doctest::Approx(x_hostSamples / x_period));
        DOCTEST_CHECK(rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite - startDisplayWrite == doctest::Approx(x_hostSamples / x_period));
        for (size_t channel = 0; channel < 4; ++channel)
        {
            const double speed = speeds[group * 4 + channel];
            DOCTEST_CAPTURE(speed);
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_readPhase[channel] - startRead[channel] == doctest::Approx(speed * x_hostSamples / x_period));
            DOCTEST_CHECK(rig.m_delay->HeadOutput().m_relativeReadPosition[channel] - startDisplayRead[channel] ==
                doctest::Approx(speed * x_hostSamples / x_period).epsilon(1e-4));
        }
    }
}

DOCTEST_TEST_CASE("Delay heads: stopped waveform history survives transport restart")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    auto& clock = rig.m_clock;
    clock.SetRunning(false);
    constexpr size_t x_period = 32768;
    clock.SetGlobalPeriodSamples(x_period * SampleTimer::x_oversample);
    auto& delay = rig.m_delay;
    QuadDelaySend::UIState ui;
    delay->SetupScopeWriter(&ui, clock.Get()->ModulatedInverse());
    const size_t samples = (2 * x_period + 3 * x_period / 8) * SampleTimer::x_oversample;
    for (size_t sample = 0; sample < samples; ++sample)
    {
        clock.AdvanceSample();
        const double phase = clock.Get()->m_phaseClock.m_phase;
        const double wrappedPhase = phase - std::floor(phase);
        const float audio = 0.25 <= wrappedPhase && wrappedPhase < 0.375 ? 0.5f : 0.0f;
        delay->Process(QuadFloat::Splat(audio), {}, rig.m_encoders, *clock.Get());
        ui.m_scopeWriter.AdvanceIndex();
        if (sample % 512 == 511)
        {
            ui.m_scopeWriter.Publish();
            ui.m_scopeWriter.AcceptSamples();
        }
    }

    DOCTEST_REQUIRE(clock.GlobalPhase() == 0.0);
    DOCTEST_CHECK(rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite == doctest::Approx(0.375));
    delay->PopulateUIState(&ui);
    ui.m_scopeWriter.AcceptSamples();
    constexpr size_t x_points = 1024;
    std::array<float, x_points> stopped{};
    ScopeReader stoppedReader(&ui.m_scopeWriter, 0, 0, x_points);
    DOCTEST_REQUIRE_FALSE(stoppedReader.m_empty);
    for (size_t point = 0; point < x_points; ++point)
    {
        stopped[point] = stoppedReader.Get(static_cast<double>(point));
    }

    for (size_t channel = 0; channel < 4; ++channel)
    {
        ScopeReader reader(&ui.m_scopeWriter, channel, 0, x_points);
        const auto& tape = delay->m_state.m_processor.m_core.m_audio.m_writer.m_tape;
        const float recorded = tape.m_delayLine[2 * x_period + 5 * x_period / 16][channel];
        DOCTEST_REQUIRE(recorded > 0.5f);
        DOCTEST_CHECK(reader.Get(5 * x_points / 16) == doctest::Approx(recorded));
        DOCTEST_CHECK(reader.Get(3 * x_points / 4) == doctest::Approx(0.0));
    }

    // Compare the stored waveform at the same tape coordinates after startup.
    //
    const double stoppedWrite = rig.m_delay->m_writeHead;
    clock.SetRunning(true);
    clock.AdvanceSample();
    rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
    delay->PopulateUIState(&ui);
    ui.m_scopeWriter.AcceptSamples();
    DOCTEST_CHECK(rig.m_delay->m_writeHead == stoppedWrite);
    DOCTEST_CHECK(ui.m_writeHeadPhase.load() == stoppedWrite);
    ScopeReader restarted(&ui.m_scopeWriter, 0, 0, x_points);
    DOCTEST_CHECK(restarted.m_transferXSample == stoppedReader.m_transferXSample);
    for (size_t point = 0; point < x_points; ++point)
    {
        DOCTEST_REQUIRE(restarted.Get(static_cast<double>(point)) == stopped[point]);
    }

    for (bool running : {true, false, true, false})
    {
        const float previousDisplay = rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite;
        const double previousWrite = rig.m_delay->m_writeHead;
        clock.SetRunning(running);
        clock.AdvanceSample();
        rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
        const double movement = rig.m_delay->m_writeHead - previousWrite;
        DOCTEST_CHECK(rig.m_delay->m_state.m_processor.m_spec.m_mapped.m_relativeWrite == doctest::Approx(previousDisplay + movement).epsilon(1e-6));
    }

    // Tempo edits while stopped change the tape phase increment.
    //
    const double previousWrite = rig.m_delay->m_writeHead;
    clock.SetGlobalPeriodSamples(2.0 * x_period * SampleTimer::x_oversample);
    for (size_t sample = 0; sample < 1024 * SampleTimer::x_oversample; ++sample)
    {
        clock.AdvanceSample();
        rig.m_delay->Process({}, {}, rig.m_encoders, *clock.Get());
    }

    DOCTEST_CHECK(rig.m_delay->m_writeHead - previousWrite == doctest::Approx(1024.0 / (2.0 * x_period)));
}

DOCTEST_TEST_CASE("Delay scope: each lane aligns its accepted loop period to the transport")
{
    synthrig::SynthRig rig;
    rig.StopSequencer();
    rig.RunFrames(1);
    rig.StartSequencer();
    auto& internal = rig.Internal();
    auto& synth = internal.m_squiggleBoy;
    auto& time = *synth.m_theoryOfTime;
    DOCTEST_REQUIRE(time.m_sample.m_running);
    DOCTEST_REQUIRE(time.m_phaseClock.m_transportOrigin != 0.0);
    auto& writer = rig.UIState().m_squiggleBoyUIState.m_delayUIState.m_scopeWriter;
    auto& encoders = synth.m_encoders;
    auto* loopSwitch = encoders.m_encoderBankBank.GetEncoder(
        encoders.EncoderIndex(SmartGridOneEncoders::Param::DelayTime, 0));
    DOCTEST_REQUIRE(loopSwitch);
    constexpr size_t x_points = 128;
    const float loopCount = static_cast<float>(TheoryOfTimeBase::x_globalLoop);

    for (size_t crossing = 0; crossing < 4; ++crossing)
    {
        rig.RunFrames(1);
        for (size_t loop = 0; loop < TheoryOfTimeBase::x_numLoops; ++loop)
        {
            const bool global = loop == TheoryOfTimeBase::x_globalLoop;
            std::get<6>(time.m_sample.m_loops[loop]) = crossing == 3
                || (crossing == 1 && global) || (crossing == 2 && !global);
        }

        loopSwitch->m_output = QuadFloat(0.0f, 1.0f / loopCount, 2.0f / loopCount, 3.0f / loopCount);
        synth.m_delay.Process({}, {}, encoders, time);
        internal.PopulateUIState();
        writer.AcceptSamples();
        const double musicalPhase = time.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Modulated);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            size_t loop = TheoryOfTimeBase::x_globalLoop - (crossing == 3 ? channel : 0);
            const auto& axis = writer.GetAcceptedMarkers(0, channel).m_periodic;
            DOCTEST_CHECK(axis.m_origin == doctest::Approx(time.m_phaseClock.m_phase - musicalPhase));
            DOCTEST_CHECK(axis.m_period == doctest::Approx(1.0 / time.GetCycleRatio(loop)));
            const ScopeReader reader(&writer, channel, 0, x_points);
            DOCTEST_REQUIRE_FALSE(reader.m_empty);
            const double cycles = musicalPhase / axis.m_period;
            DOCTEST_CHECK(reader.m_transferXSample / x_points == doctest::Approx(cycles - std::floor(cycles)));
        }
    }

    DOCTEST_CHECK(writer.GetAcceptedMarkers(0, 3).m_periodic.m_period < 1.0);
}

DOCTEST_TEST_CASE("Delay heads: sparse audio under the visualized heads reaches grain playback")
{
    GlobalEnv::ResetPerTest();
    LiveDelayRig rig(0.75 * LiveDelayRig::x_hostPeriod);
    auto& clock = rig.m_clock;
    constexpr size_t x_period = 65536;
    auto& delay = rig.m_delay;
    auto& inverter = clock.Get()->m_runtime->m_histories.m_modulated;
    QuadDelaySend::UIState ui;
    delay->SetupScopeWriter(&ui, inverter);

    clock.Get()->m_phaseClock.m_phase = 3.375;
    const int speeds[] = {10, 9, 13, 5};
    for (size_t lane = 0; lane < 4; ++lane)
    {
        rig.SetSwitch(LiveDelayRig::Param::DelayReadSpeed, lane, speeds[lane]);
    }

    delay->Process({}, {}, rig.m_encoders, *clock.Get());
    delay->PopulateUIState(&ui);
    const double writePhase = ui.m_writeHeadPhase.load();
    QuadDouble displayedHeads;
    for (size_t channel = 0; channel < 4; ++channel)
    {
        displayedHeads[channel] = ui.m_readHeadPhase[channel].load();
        DOCTEST_CHECK(displayedHeads[channel] == delay->HeadOutput().m_readPhase[channel]);
    }

    // Record one sparse tone burst per channel up to the position shown by its
    // read head. The display composes the same inverse with a magnitude scope.
    //
    for (size_t sample = 0; sample < x_period; ++sample)
    {
        const double position = writePhase - 1.0 + static_cast<double>(sample) / x_period;
        QuadFloat audio;
        for (size_t channel = 0; channel < 4; ++channel)
        {
            const double offset = (position - displayedHeads[channel]) * x_period;
            audio[channel] = -2560 <= offset && offset < 64
                ? 0.2f * std::cos(2.0 * M_PI * 18.0 * offset / 4096.0)
                : 0.0f;
        }

        for (size_t subSample = 0; subSample < SampleTimer::x_oversample; ++subSample)
        {
            SampleTimer::IncrementSample();
            clock.Get()->m_phaseClock.m_phase = position;
            inverter.Write(position, static_cast<double>(SampleTimer::GetSample()));
            delay->Process(audio, {}, rig.m_encoders, *clock.Get());
            ui.m_scopeWriter.AdvanceIndex();
        }

        if (SampleTimer::GetSample() % SampleTimer::x_samplesPerProcessFrame == 0)
        {
            delay->PopulateUIState(&ui);
            ui.m_scopeWriter.AcceptSamples();
        }
    }

    delay->PopulateUIState(&ui);
    ui.m_scopeWriter.AcceptSamples();
    for (size_t channel = 0; channel < 4; ++channel)
    {
        ScopeReader reader(&ui.m_scopeWriter, channel, 0, 1024);
        DOCTEST_REQUIRE_FALSE(reader.m_empty);
        DOCTEST_REQUIRE(reader.ReadCoordinate(displayedHeads[channel]) > 0.1f);
    }

    std::array<double, 4> energy{};
    for (size_t sample = 0; sample < 8192 * SampleTimer::x_oversample; ++sample)
    {
        SampleTimer::IncrementSample();
        clock.Get()->m_phaseClock.m_phase = writePhase;
        QuadFloat output = delay->Process({}, {}, rig.m_encoders, *clock.Get());
        ui.m_scopeWriter.AdvanceIndex();
        for (size_t channel = 0; channel < 4; ++channel)
        {
            energy[channel] += output[channel] * output[channel];
        }
    }

    for (size_t channel = 0; channel < 4; ++channel)
    {
        DOCTEST_CAPTURE(channel);
        DOCTEST_CHECK(energy[channel] > 1.0);
    }
}

DOCTEST_TEST_CASE("Quad Delay module launches grains from the clock's modulated inverse")
{
    synthrig::SynthRig rig;
    auto& synth = rig.Internal().m_squiggleBoy;
    auto& delay = synth.m_delay;
    auto& time = *synth.m_theoryOfTime;
    auto& inverter = time.m_runtime->m_histories.m_modulated;
    auto& encoders = synth.m_encoders;
    using Param = SmartGridOneEncoders::Param;
    auto& cache = encoders.m_encoderBankBank.m_valueCaches[0];
    encoders.m_values = cache.data();
    cache[encoders.EncoderIndex(Param::DelayTimeFactor, 0)] = QuadFloat::Splat(0.25f);
    cache[encoders.EncoderIndex(Param::DelayPhaseModulation, 0)] = QuadFloat::Splat(0.5f);
    auto* speed = encoders.m_encoderBankBank.GetEncoder(encoders.EncoderIndex(Param::DelayReadSpeed, 0));
    auto* loop = encoders.m_encoderBankBank.GetEncoder(encoders.EncoderIndex(Param::DelayTime, 0));
    DOCTEST_REQUIRE(speed);
    DOCTEST_REQUIRE(loop);
    speed->m_output = QuadFloat::Splat(10.0f / 15.0f);
    loop->m_output = QuadFloat::Splat(0.0f);
    constexpr double x_hostPeriod = 8192.0;
    for (size_t i = 0; i < 12288 * SampleTimer::x_oversample; ++i)
    {
        SampleTimer::IncrementSample();
        const double engine = static_cast<double>(SampleTimer::GetSample());
        const double host = engine / SampleTimer::x_oversample;
        time.m_phaseClock.m_phase = host / x_hostPeriod;
        inverter.Write(time.m_phaseClock.m_phase, engine);
        const float audio = static_cast<float>(0.2 * std::sin(2.0 * M_PI * 18.0 * host / 4096.0));
        delay.Process(QuadFloat::Splat(audio), {}, encoders, time);
    }

    double energy = 0.0;
    for (size_t i = 0; i < 8192 * SampleTimer::x_oversample; ++i)
    {
        SampleTimer::IncrementSample();
        const auto sample = delay.Process({}, {}, encoders, time);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_REQUIRE(std::isfinite(sample[lane]));
            energy += sample[lane] * sample[lane];
        }
    }

    DOCTEST_CHECK(delay.HeadOutput().m_readPhase[0] ==
        doctest::Approx(time.m_phaseClock.m_phase - 0.25));
    DOCTEST_CHECK(energy > 1.0);
}
