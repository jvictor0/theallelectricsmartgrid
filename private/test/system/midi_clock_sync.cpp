#include "doctest.h"

#include "../support/GlobalEnv.hpp"
#include "../support/SystemFixture.hpp"
#include "../support/SynthRig.hpp"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <limits>
#include <tuple>
#include <vector>

#include "MidiToMessageIn.hpp"

namespace
{
    static constexpr int x_midiClocksPerMasterLoop = 24;

    enum class ClockStatus : unsigned
    {
        Stopped,
        Armed,
        Running
    };

    auto& ClockState(TheNonagonSquiggleBoyInternal& system)
    {
        return system.m_nonagon.m_nonagon.m_dsp->m_processor.m_core.m_externalClock.m_processor;
    }

    ClockStatus ClockMode(TheNonagonSquiggleBoyInternal& system)
    {
        return static_cast<ClockStatus>(ClockState(system).m_mode);
    }

    void ResetClock(TheNonagonSquiggleBoyInternal& system)
    {
        ClockState(system) = {0, 0, SampleTimer::HzToCycPerSamp(1.0), 0};
    }

    SmartGrid::MessageIn RealtimeMessage(SmartGrid::MessageIn::Mode mode)
    {
        return SmartGrid::MessageIn(0, SmartGrid::MidiToMessageIn::x_realtimeRouteId, mode, 0, 0);
    }

    AudioInputBuffer EmptyAudioInput()
    {
        AudioInputBuffer audioInput;
        audioInput.m_numInputs = 0;
        return audioInput;
    }

    double CircularDistance(double a, double b)
    {
        double delta = std::abs(a - b);
        return std::min(delta, 1.0 - delta);
    }

    void AdvanceSample(synthrig::SynthRig& rig, SmartGrid::MessageIn::Mode realtimeMode)
    {
        if (SampleTimer::IncrementSample())
        {
            rig.Quad().ProcessFrame();
            rig.Internal().ProcessFrame();
            rig.IoThread().Acknowledge();
        }

        if (realtimeMode != SmartGrid::MessageIn::Mode::NoMessage)
        {
            rig.Internal().Apply(RealtimeMessage(realtimeMode));
        }

        AudioInputBuffer audioInput = EmptyAudioInput();
        rig.Quad().ProcessSample();
        rig.Internal().ProcessSample(audioInput);
    }

    void AdvanceSample(synthrig::SynthRig& rig)
    {
        AdvanceSample(rig, SmartGrid::MessageIn::Mode::NoMessage);
    }

    struct ClockTickObservation
    {
        double m_phaseError;
        double m_freqOut;
        double m_selectedPhase;
        double m_expectedSelectedPhase;
    };

    ClockTickObservation AdvanceClockTick(synthrig::SynthRig& rig)
    {
        if (SampleTimer::IncrementSample())
        {
            rig.Quad().ProcessFrame();
            rig.Internal().ProcessFrame();
            rig.IoThread().Acknowledge();
        }

        TheNonagonSquiggleBoyInternal& system = rig.Internal();
        double phase = system.m_nonagon.m_nonagon.m_theoryOfTime.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Unmodulated);
        int loopIndex = system.ExternalClockLoopIndex();
        double multiplier = system.m_nonagon.m_nonagon.m_theoryOfTime.GetCycleRatio(loopIndex);
        double selectedPhase = phase * multiplier;
        selectedPhase = selectedPhase - std::floor(selectedPhase);
        double expectedSelectedPhase = static_cast<double>(ClockState(system).m_ticksOffset) /
            static_cast<double>(x_midiClocksPerMasterLoop);

        system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiClock));

        AudioInputBuffer audioInput = EmptyAudioInput();
        rig.Quad().ProcessSample();
        rig.Internal().ProcessSample(audioInput);

        return ClockTickObservation{
            CircularDistance(selectedPhase, expectedSelectedPhase),
            ClockState(system).m_freqOut,
            selectedPhase,
            expectedSelectedPhase
        };
    }

    struct DeterministicRng
    {
        uint32_t m_state;

        explicit DeterministicRng(uint32_t seed)
            : m_state(seed)
        {
        }

        uint32_t Next()
        {
            m_state = m_state * 1664525u + 1013904223u;
            return m_state;
        }

        int Int(int lo, int hi)
        {
            uint32_t span = static_cast<uint32_t>(hi - lo + 1);
            return lo + static_cast<int>(Next() % span);
        }
    };

    void AdvanceSamples(synthrig::SynthRig& rig, int samples)
    {
        for (int i = 0; i < samples; ++i)
        {
            AdvanceSample(rig);
        }
    }

    void SetExternalClockLoopSwitch(TheNonagonSquiggleBoyInternal& system, int switchVal)
    {
        using Param = SmartGridOneEncoders::Param;

        float value = static_cast<float>(switchVal) /
            static_cast<float>(TheoryOfTimeBase::x_numLoops - 1);
        SmartGrid::BankedEncoderCell* cell =
            system.m_squiggleBoy.m_encoders.m_encoderBankBank.GetEncoder(system.m_squiggleBoy.m_encoders.EncoderIndex(Param::ExternalClockLoop, 0));

        DOCTEST_REQUIRE(cell != nullptr);
        cell->SetValue(value, true);
        for (size_t i = 0; i < QuadFloat::x_numChannels; ++i)
        {
            cell->m_output[i] = value;
            cell->m_outputPrev[i] = value;
        }
    }

    void ConfigureTheoryTopology(TheNonagonSquiggleBoyInternal& system, DeterministicRng& rng)
    {
        for (int loop = 0; loop < TheoryOfTimeBase::x_globalLoop; ++loop)
        {
            int parentIndex = rng.Int(loop + 1, TheoryOfTimeBase::x_globalLoop);
            int parentMult = rng.Int(1, 5);

            system.m_nonagon.m_state.m_theoryOfTimeInput.m_input[loop].m_parentIndex = parentIndex;
            system.m_nonagon.m_state.m_theoryOfTimeInput.m_input[loop].m_parentMult = parentMult;
        }

        system.m_nonagon.m_state.m_theoryOfTimeInput.m_input[TheoryOfTimeBase::x_globalLoop].m_parentIndex =
            TheoryOfTimeBase::x_numLoops;
        system.m_nonagon.m_state.m_theoryOfTimeInput.m_input[TheoryOfTimeBase::x_globalLoop].m_parentMult = 1;
    }

    void SettleTheoryTopology(synthrig::SynthRig& rig)
    {
        TheNonagonSquiggleBoyInternal& system = rig.Internal();

        system.SetExternalClock(false);
        system.m_running = true;
        AdvanceSamples(rig, 4096 * static_cast<int>(SampleTimer::x_oversample));
        system.m_running = false;
        AdvanceSamples(rig, 64 * static_cast<int>(SampleTimer::x_oversample));
    }

    void ConfigureExternalClockTrial(synthrig::SynthRig& rig, DeterministicRng& rng, int loopIndex)
    {
        TheNonagonSquiggleBoyInternal& system = rig.Internal();
        int switchVal = TheoryOfTimeBase::x_numLoops - loopIndex - 1;

        SetExternalClockLoopSwitch(system, switchVal);
        ConfigureTheoryTopology(system, rng);
        SettleTheoryTopology(rig);

        system.SetExternalClock(true);
        system.m_running = false;
        system.m_clockTick = false;
        ResetClock(system);

        DOCTEST_CHECK(system.ExternalClockLoopIndex() == loopIndex);
    }

    void CheckExternalClockStartTrial(int trial, int startOffset, int clockInterval, int loopIndex, DeterministicRng& rng, double phaseErrorBound)
    {
        synthrig::SynthRig rig;
        TheNonagonSquiggleBoyInternal& system = rig.Internal();

        ConfigureExternalClockTrial(rig, rng, loopIndex);

        for (int i = 0; i < 8; ++i)
        {
            AdvanceSamples(rig, clockInterval - 1);
            ClockTickObservation observation = AdvanceClockTick(rig);
            DOCTEST_CHECK(observation.m_freqOut > 0.0);
        }

        AdvanceSamples(rig, startOffset);
        AdvanceSample(rig, SmartGrid::MessageIn::Mode::MidiStart);
        AdvanceSamples(rig, clockInterval - startOffset - 1);

        ClockTickObservation armedObservation = AdvanceClockTick(rig);
        DOCTEST_CHECK(ClockMode(system) == ClockStatus::Running);
        DOCTEST_CHECK(armedObservation.m_freqOut > 0.0);

        for (int i = 1; i <= x_midiClocksPerMasterLoop * 2; ++i)
        {
            AdvanceSamples(rig, clockInterval - 1);
            ClockTickObservation observation = AdvanceClockTick(rig);

            DOCTEST_CAPTURE(trial);
            DOCTEST_CAPTURE(i);
            DOCTEST_CAPTURE(clockInterval);
            DOCTEST_CAPTURE(startOffset);
            DOCTEST_CAPTURE(loopIndex);
            DOCTEST_CAPTURE(observation.m_selectedPhase);
            DOCTEST_CAPTURE(observation.m_expectedSelectedPhase);
            DOCTEST_CAPTURE(ClockState(system).m_ticksOffset);
            DOCTEST_CHECK(observation.m_freqOut > 0.0);
            DOCTEST_CHECK(observation.m_phaseError < phaseErrorBound);
        }
    }

    void CheckExternalClockJitterStartTrial(int trial, int startOffset, int clockInterval, int loopIndex, DeterministicRng& rng)
    {
        synthrig::SynthRig rig;
        TheNonagonSquiggleBoyInternal& system = rig.Internal();

        ConfigureExternalClockTrial(rig, rng, loopIndex);

        for (int i = 0; i < 8; ++i)
        {
            int jitteredInterval = clockInterval + rng.Int(-clockInterval / 20, clockInterval / 20);
            AdvanceSamples(rig, jitteredInterval - 1);
            ClockTickObservation observation = AdvanceClockTick(rig);
            DOCTEST_CHECK(observation.m_freqOut > 0.0);
        }

        AdvanceSamples(rig, startOffset);
        AdvanceSample(rig, SmartGrid::MessageIn::Mode::MidiStart);
        AdvanceSamples(rig, clockInterval - startOffset - 1);

        ClockTickObservation armedObservation = AdvanceClockTick(rig);
        DOCTEST_CHECK(ClockMode(system) == ClockStatus::Running);
        DOCTEST_CHECK(armedObservation.m_freqOut > 0.0);

        for (int i = 1; i <= x_midiClocksPerMasterLoop * 2; ++i)
        {
            int jitteredInterval = clockInterval + rng.Int(-clockInterval / 20, clockInterval / 20);
            AdvanceSamples(rig, jitteredInterval - 1);
            ClockTickObservation observation = AdvanceClockTick(rig);

            DOCTEST_CAPTURE(trial);
            DOCTEST_CAPTURE(i);
            DOCTEST_CAPTURE(jitteredInterval);
            DOCTEST_CAPTURE(clockInterval);
            DOCTEST_CAPTURE(startOffset);
            DOCTEST_CAPTURE(loopIndex);
            DOCTEST_CAPTURE(observation.m_selectedPhase);
            DOCTEST_CAPTURE(observation.m_expectedSelectedPhase);
            DOCTEST_CAPTURE(ClockState(system).m_ticksOffset);
            DOCTEST_CHECK(observation.m_freqOut > 0.0);
            DOCTEST_CHECK(observation.m_phaseError < 0.02);
        }
    }
}

DOCTEST_TEST_CASE("MIDI clock sync transport messages update internal running state")
{
    GlobalEnv::ResetPerTest();
    TheNonagonSquiggleBoyInternal& system = SystemFixture::SharedSystem();

    system.SetExternalClock(false);
    system.m_running = false;
    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStart));
    DOCTEST_CHECK(system.m_running);

    system.m_running = false;
    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiContinue));
    DOCTEST_CHECK(system.m_running);

    system.m_running = true;
    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStop));
    DOCTEST_CHECK_FALSE(system.m_running);
}

DOCTEST_TEST_CASE("MIDI clock sync external transport arms until clock")
{
    synthrig::SynthRig rig;
    TheNonagonSquiggleBoyInternal& system = rig.Internal();

    system.SetExternalClock(true);
    system.m_running = false;
    system.m_clockTick = false;
    ResetClock(system);

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStart));

    DOCTEST_CHECK(system.m_running == false);
    DOCTEST_CHECK(ClockMode(system) == ClockStatus::Armed);

    AdvanceSample(rig);

    DOCTEST_CHECK(system.m_running == false);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_running == false);

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiClock));
    AdvanceSample(rig);

    DOCTEST_CHECK(ClockMode(system) == ClockStatus::Running);
    DOCTEST_CHECK(system.m_running == true);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_running == true);

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStop));

    DOCTEST_CHECK(system.m_running == true);
    DOCTEST_CHECK(ClockMode(system) == ClockStatus::Stopped);

    AdvanceSample(rig);

    DOCTEST_CHECK(system.m_running == false);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_running == false);
}

DOCTEST_TEST_CASE("MIDI clock sync armed clock does not update tempo")
{
    synthrig::SynthRig rig;
    TheNonagonSquiggleBoyInternal& system = rig.Internal();

    system.SetExternalClock(true);
    system.m_running = false;
    system.m_clockTick = false;
    ResetClock(system);
    ClockState(system).m_freqOut = 0.000003;

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStart));

    for (int i = 0; i < 2; ++i)
    {
        AdvanceSample(rig);
    }

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiClock));
    AdvanceSample(rig);

    DOCTEST_CHECK(ClockMode(system) == ClockStatus::Running);
    DOCTEST_CHECK(ClockState(system).m_freqOut == doctest::Approx(0.000003));
    DOCTEST_CHECK(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq == doctest::Approx(0.000003));
}

DOCTEST_TEST_CASE("MIDI clock sync restarts at the origin while stopped voice gates are still active")
{
    synthrig::SynthRig rig;
    auto& system = rig.Internal();
    system.SetExternalClock(true);
    const auto increment = SampleTimer::HzToCycPerSamp(0.5);
    ClockState(system).m_freqOut = increment;
    auto& settings = system.m_nonagon.m_stateSaver;
    settings.Get("IndexArpClockSelect", 0)->Set(static_cast<int>(TheoryOfTimeBase::x_globalLoop));
    settings.Get("TrigOnSubTrigger", 0)->Set(true);
    settings.Get("Mute", 0)->Set(false);
    settings.Get("Mute", 1)->Set(true);
    settings.Get("IndexArpRhythm", 0, 0)->Set(true);
    settings.Get("IndexArpRhythm", 1, 0)->Set(true);
    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStart));
    AdvanceSample(rig);
    auto& nonagon = system.m_nonagon.m_nonagon;
    DOCTEST_REQUIRE(nonagon.Sequence().m_initialized);
    auto& time = nonagon.m_theoryOfTime;
    auto& amp = system.m_squiggleBoy.m_tracks[0].m_amp.m_ahd;
    auto& history = amp.Playback(0);
    nonagon.Sequence().m_packet.m_controls.m_gate = 3u;
    nonagon.Sequence().m_core.m_gateBounds[1] = {true, {0.0, 0.5}};
    time.m_sample.m_unmodulatedPhase = 0.4;
    time.m_sample.m_modulatedPhase = 0.4;
    time.m_sample.m_running = true;
    PhaseClockStep::Process(time.m_phaseClock, {0.4 - increment, 0.0, true, true});
    PhaseClockStep::Process(time.m_phaseClock, {0.4, increment, true, false});
    PhaseClockStep::Process(time.m_unmodulatedPhaseClock, {0.4 - increment, 0.0, true, true});
    PhaseClockStep::Process(time.m_unmodulatedPhaseClock, {0.4, increment, true, false});
    const double continuousPhase = time.m_phaseClock.m_phase;
    const double continuousUnmodulatedPhase = time.m_unmodulatedPhaseClock.m_phase;
    time.m_runtime->m_core.m_modulator.m_lfo.m_rawOutput = 0.75;
    time.m_runtime->m_core.m_modulator.m_memory.m_smooth.m_depth = 0.75;
    history.m_voice.m_core = {1, 0.1, 0.0, 0.1, 1.0, 0.0, false};
    history.m_history.m_count = 1;
    std::get<0>(history.m_history.m_data[0]) = 0.4;

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiClock));
    AdvanceSample(rig);
    DOCTEST_REQUIRE(ClockMode(system) == ClockStatus::Running);
    DOCTEST_CHECK(time.m_sample.m_started);
    DOCTEST_CHECK(time.m_sample.m_previousModulatedGlobalTickPosition == -1);
    DOCTEST_CHECK(time.m_sample.m_modulatedGlobalTickPosition == 0);
    DOCTEST_CHECK(time.m_sample.m_unmodulatedPhase == increment);
    DOCTEST_CHECK(time.m_sample.m_modulatedPhase == increment);
    DOCTEST_CHECK(time.m_sample.m_modulatedPhaseIncrement == doctest::Approx(increment).epsilon(1e-10));
    DOCTEST_CHECK(time.m_phaseClock.m_phase == continuousPhase);
    DOCTEST_CHECK(time.m_unmodulatedPhaseClock.m_phase == continuousUnmodulatedPhase);
    const auto& modulated = time.ModulatedInverse().m_writer.m_observations;
    const auto& unmodulated = time.UnmodulatedInverse().m_writer.m_observations;
    DOCTEST_REQUIRE(modulated.m_present);
    DOCTEST_REQUIRE(unmodulated.m_present);
    DOCTEST_CHECK(modulated.m_value.m_current.m_phase == continuousPhase);
    DOCTEST_CHECK(unmodulated.m_value.m_current.m_phase == continuousUnmodulatedPhase);
    DOCTEST_CHECK(modulated.m_value.m_current.m_time == static_cast<double>(SampleTimer::GetSample()));
    DOCTEST_CHECK(unmodulated.m_value.m_current.m_time == static_cast<double>(SampleTimer::GetSample()));
    DOCTEST_CHECK(time.m_phaseClock.m_increment == 0.0);
    DOCTEST_CHECK(time.m_unmodulatedPhaseClock.m_increment == 0.0);
    DOCTEST_CHECK(time.m_runtime->m_core.m_modulator.m_lfo.m_rawOutput == 0.0);
    DOCTEST_CHECK(ClockState(system).m_freqOut == doctest::Approx(increment));
    DOCTEST_CHECK(nonagon.Gate(0));
    DOCTEST_CHECK_FALSE(nonagon.Gate(1));
    system.m_nonagon.PopulateUIState();
    DOCTEST_CHECK(system.m_nonagon.m_uiState.m_preGate[1].load());
    DOCTEST_CHECK_FALSE(system.m_nonagon.m_uiState.m_gate[1].load());
    DOCTEST_REQUIRE(amp.Observation(0).m_triggered);
    DOCTEST_CHECK(amp.RawOutput(0) > 0.0);
    const auto attackPhase = history.m_voice.m_core.m_position / amp.m_state->m_processor.m_spec.m_attackIncrement[0];
    DOCTEST_CHECK(attackPhase == doctest::Approx(increment).epsilon(1e-10));
    DOCTEST_CHECK(history.m_history.m_count == 1);
    DOCTEST_CHECK(std::get<0>(history.m_history.m_data[0]) == 0.0);

    AdvanceSample(rig);
    DOCTEST_CHECK_FALSE(time.m_sample.m_started);
    DOCTEST_CHECK_FALSE(amp.Observation(0).m_triggered);

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiClock));
    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiStart));
    DOCTEST_CHECK(ClockMode(system) == ClockStatus::Armed);
    DOCTEST_CHECK_FALSE(system.m_clockTick);
    AdvanceSample(rig, SmartGrid::MessageIn::Mode::MidiClock);
    DOCTEST_CHECK(time.m_sample.m_started);
    DOCTEST_CHECK(time.m_sample.m_previousModulatedGlobalTickPosition == -1);
    DOCTEST_CHECK(amp.Observation(0).m_triggered);
}

DOCTEST_TEST_CASE("MIDI clock sync consumes tick for one sample")
{
    synthrig::SynthRig rig;
    TheNonagonSquiggleBoyInternal& system = rig.Internal();

    system.SetExternalClock(true);
    system.m_clockTick = false;
    ResetClock(system);

    AdvanceSample(rig);

    system.Apply(RealtimeMessage(SmartGrid::MessageIn::Mode::MidiClock));
    DOCTEST_CHECK(system.m_clockTick);

    AdvanceSample(rig);
    DOCTEST_CHECK_FALSE(system.m_clockTick);
    DOCTEST_CHECK(ClockState(system).m_samplesSinceLastClock == 0);

    AdvanceSample(rig);
    DOCTEST_CHECK_FALSE(system.m_clockTick);
    DOCTEST_CHECK(ClockState(system).m_samplesSinceLastClock == 1);
}

DOCTEST_TEST_CASE("MIDI clock sync external mode overrides tempo parameter")
{
    synthrig::SynthRig rig;
    auto& system = rig.Internal();

    system.m_running = false;
    system.m_clockTick = false;
    ResetClock(system);
    ClockState(system).m_freqOut = 0.002;

    system.SetExternalClock(false);
    AdvanceSample(rig);
    const float knob = system.m_squiggleBoy.m_encoders.GetValue<SmartGridOneEncoders::Param::Tempo>()[0];
    const double internalFrequency = SampleTimer::HzToCycPerSamp(Tuning::x_minTempoHz * std::exp2(8 * knob));
    DOCTEST_CHECK(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq == doctest::Approx(internalFrequency));

    system.SetExternalClock(true);
    AdvanceSample(rig);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq == doctest::Approx(0.002));

    ClockState(system).m_freqOut = 0.0;
    AdvanceSample(rig);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq == std::numeric_limits<double>::denorm_min());

    ClockState(system).m_freqOut = -0.001;
    AdvanceSample(rig);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq == std::numeric_limits<double>::denorm_min());
}

DOCTEST_TEST_CASE("MIDI clock sync stabilizes to constant tempo and phase over many cycles")
{
    synthrig::SynthRig rig;
    TheNonagonSquiggleBoyInternal& system = rig.Internal();

    static constexpr int x_samplesPerClockTick = 40;
    static constexpr int x_numMasterCycles = 128;
    static constexpr int x_numClockTicks = x_midiClocksPerMasterLoop * x_numMasterCycles;
    static constexpr double x_expectedFreq =
        1.0 / static_cast<double>(x_samplesPerClockTick * x_midiClocksPerMasterLoop);

    system.SetExternalClock(true);
    system.m_clockTick = false;
    ResetClock(system);

    AdvanceSample(rig, SmartGrid::MessageIn::Mode::MidiStart);

    std::vector<double> finalCycleFreqs;
    std::vector<double> finalCyclePhaseErrors;

    for (int tickIx = 0; tickIx < x_numClockTicks; ++tickIx)
    {
        for (int sampleIx = 1; sampleIx < x_samplesPerClockTick; ++sampleIx)
        {
            AdvanceSample(rig);
        }

        ClockTickObservation observation = AdvanceClockTick(rig);

        if (tickIx >= x_numClockTicks - x_midiClocksPerMasterLoop)
        {
            finalCyclePhaseErrors.push_back(observation.m_phaseError);
            finalCycleFreqs.push_back(observation.m_freqOut);
        }
    }

    auto minMaxFreq = std::minmax_element(finalCycleFreqs.begin(), finalCycleFreqs.end());
    double maxPhaseError = *std::max_element(finalCyclePhaseErrors.begin(), finalCyclePhaseErrors.end());

    DOCTEST_REQUIRE(finalCycleFreqs.size() == x_midiClocksPerMasterLoop);
    DOCTEST_REQUIRE(finalCyclePhaseErrors.size() == x_midiClocksPerMasterLoop);
    DOCTEST_CHECK(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq == doctest::Approx(x_expectedFreq).epsilon(0.001));
    DOCTEST_CHECK(ClockState(system).m_freqOut == doctest::Approx(x_expectedFreq).epsilon(0.001));
    DOCTEST_CHECK((*minMaxFreq.second - *minMaxFreq.first) < x_expectedFreq * 0.001);
    DOCTEST_CHECK(maxPhaseError < 0.001);
}

DOCTEST_TEST_CASE("MIDI clock sync randomized starts preserve phase at fixed external tempo")
{
    DeterministicRng rng(0x5eed1234u);

    for (int trial = 0; trial < 18; ++trial)
    {
        int clockInterval = rng.Int(160, 1440);
        int startOffset = rng.Int(1, clockInterval - 2);
        int loopIndex = trial % TheoryOfTimeBase::x_numLoops;

        CheckExternalClockStartTrial(trial, startOffset, clockInterval, loopIndex, rng, 0.001);
    }
}

DOCTEST_TEST_CASE("MIDI clock sync randomized starts stay bounded with five percent jitter")
{
    DeterministicRng rng(0x51a7e005u);

    for (int trial = 0; trial < 18; ++trial)
    {
        int clockInterval = rng.Int(160, 1440);
        int startOffset = rng.Int(1, clockInterval - 2);
        int loopIndex = (trial * 5 + 2) % TheoryOfTimeBase::x_numLoops;

        CheckExternalClockJitterStartTrial(trial, startOffset, clockInterval, loopIndex, rng);
    }
}
