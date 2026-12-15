#include "doctest.h"

#include <iterator>

#include "../support/SynthRig.hpp"

DOCTEST_TEST_CASE("Quad random LFOs use the same timing presets as voices")
{
    synthrig::SynthRig rig;
    auto& synth = rig.Internal().m_squiggleBoy;
    constexpr double x_waitingSeconds[] = { 12.0, 24.0 };

    DOCTEST_REQUIRE(std::size(synth.m_gangedRandomLFOInput) == 10);
    for (size_t random = 0; random < 10; ++random)
    {
        const auto& input = synth.m_gangedRandomLFOInput[random];
        DOCTEST_CHECK(input.m_waiting.m_muSeconds == x_waitingSeconds[random % 2]);
        DOCTEST_CHECK(input.m_targetInternalSigma == doctest::Approx(random % 2 == 0 ? 0.1f : 0.3f));
        for (auto& track : synth.m_tracks)
        {
            DOCTEST_CHECK(std::size(track.m_gangedRandomLFO) == 10);
        }
    }

    for (auto& input : synth.m_gangedRandomLFOInput)
    {
        input.m_waiting.m_sigmaSeconds = 0.0;
        input.m_waiting.m_internalSigmaHz = 0.0;
        input.m_moving.m_sigmaSeconds = 0.0;
        input.m_moving.m_internalSigmaHz = 0.0;
    }

    rig.RunSamples(1);
    rig.Internal().PopulateUIState();
    auto& uiState = rig.UIState().m_squiggleBoyUIState;

    for (size_t slot = 0; slot < std::size(uiState.m_quadGangedRandomLFOUIState); ++slot)
    {
        DOCTEST_CAPTURE(slot);
        GangedRandomLFOSnapshot<4> quad;
        GangedRandomLFOSnapshot<3> voice;
        DOCTEST_REQUIRE(uiState.m_quadGangedRandomLFOUIState[slot].ReadSnapshot(quad));
        DOCTEST_REQUIRE(uiState.m_gangedRandomLFOUIState[slot][0].ReadSnapshot(voice));

        const double waitingIncrement = 1.0 / (static_cast<double>(SampleTimer::x_sampleRate) * x_waitingSeconds[slot % 2]);
        const double movingIncrement = 2.0 / (static_cast<double>(SampleTimer::x_sampleRate) * x_waitingSeconds[slot % 2]);
        DOCTEST_CHECK(voice.m_voices[0].m_waitingIncrement == doctest::Approx(waitingIncrement).epsilon(1e-10));
        DOCTEST_CHECK(voice.m_voices[0].m_movingIncrement == doctest::Approx(movingIncrement).epsilon(1e-10));
        for (const auto& lane : quad.m_voices)
        {
            DOCTEST_CHECK(lane.m_waitingIncrement == doctest::Approx(waitingIncrement).epsilon(1e-10));
            DOCTEST_CHECK(lane.m_movingIncrement == doctest::Approx(movingIncrement).epsilon(1e-10));
        }
    }
}

DOCTEST_TEST_CASE("Modulation noise draws only on host samples for every source lane")
{
    synthrig::SynthRig rig;
    auto& synth = rig.Internal().m_squiggleBoy;
    SquiggleBoyWithEncoderBank::Input input;
    using namespace SmartGridOneModulators;
    auto& manager = synth.m_encoders.GetModulatorManager();
    std::array<float, 14> expectedValues{};
    for (size_t sample = 0; sample < SampleTimer::x_oversample * 4; ++sample)
    {
        SampleTimer::IncrementSample();
        auto expectedGenerator = RGen::s_gen;
        if (SampleTimer::IsHostFrame())
        {
            std::uniform_real_distribution<float> uniform(0.0f, 1.0f);
            for (auto& value : expectedValues)
            {
                value = uniform(expectedGenerator);
            }
        }

        synth.SetVoiceModulators(input, SampleTimer::IsHostFrame());
        synth.SetGlobalModulators(SampleTimer::IsHostFrame());
        synth.SetQuadModulators(SampleTimer::IsHostFrame());
        DOCTEST_CHECK(RGen::s_gen == expectedGenerator);
        for (size_t voice = 0; voice < 9; ++voice)
        {
            DOCTEST_CHECK(manager.GetSource(GetSource(VoiceModulator::Noise, voice / 3)).m_value[voice % 3]
                == expectedValues[voice]);
        }

        DOCTEST_CHECK(manager.GetSource(GetSource(GlobalModulator::Noise)).m_value[0] == expectedValues[9]);
        for (size_t lane = 0; lane < 4; ++lane)
        {
            DOCTEST_CHECK(manager.GetSource(GetSource(QuadModulator::Noise)).m_value[lane] == expectedValues[10 + lane]);
        }
    }
}

DOCTEST_TEST_CASE("Dual VCO morph generators own their six-second timing and wavetable visibility")
{
    synthrig::SynthRig rig;
    rig.RunSamples(1);
    auto& synth = rig.Internal().m_squiggleBoy;
    auto& vco = synth.m_tracks[0].m_source.m_dualWaveShapingVCO;
    const auto morphInput = GangedRandomLFOInput::Standard(6.0, 0.1f);
    vco.SetMorphSeed(0, 12345);
    vco.SetMorphSeed(1, 67890);
    TrioGangedRandomLFO first(12345);
    TrioGangedRandomLFO second(67890);
    TrioDualWaveShapingVCO::Input input;
    input.m_baseFreq = TrioFloat::Splat(0.001f);
    for (size_t sample = 0; sample < 64; ++sample)
    {
        for (auto& random : synth.m_tracks[0].m_gangedRandomLFO)
        {
            random.m_output = TrioFloat::Splat(sample % 2);
        }

        vco.Process(input);
        const auto firstOutput = first.Process(morphInput);
        const auto secondOutput = second.Process(morphInput);
        for (size_t lane = 0; lane < 3; ++lane)
        {
            DOCTEST_CHECK(vco.MorphValue(0, lane) == firstOutput[lane]);
            DOCTEST_CHECK(vco.MorphValue(1, lane) == secondOutput[lane]);
        }
    }

    for (size_t oscillator = 0; oscillator < 2; ++oscillator)
    {
        synth.m_waveTableGenerator[oscillator].GenerateCompletely();
        synth.m_waveTableGenerator[oscillator].m_leftVisible[0] = true;
        synth.m_waveTableGenerator[oscillator].m_rightVisible[0] = true;
        vco.VisitMorph(oscillator, [oscillator](auto& morph)
        {
            morph.m_playback.m_output = TrioFloat::Splat(static_cast<float>(oscillator));
        });
        synth.m_tracks[0].m_gangedRandomLFO[2 + oscillator].m_output = TrioFloat::Splat(1.0f - oscillator);
    }

    synth.ProcessWaveTableGenerators();
    DOCTEST_CHECK(synth.m_waveTableGenerator[0].m_leftVisible[0]);
    DOCTEST_CHECK_FALSE(synth.m_waveTableGenerator[0].m_rightVisible[0]);
    DOCTEST_CHECK_FALSE(synth.m_waveTableGenerator[1].m_leftVisible[0]);
    DOCTEST_CHECK(synth.m_waveTableGenerator[1].m_rightVisible[0]);
}

DOCTEST_TEST_CASE("Quad random LFOs publish all eight sources and each group displays its pair")
{
    synthrig::SynthRig rig;
    auto& synth = rig.Internal().m_squiggleBoy;
    auto& uiState = rig.UIState().m_squiggleBoyUIState;
    DOCTEST_REQUIRE(std::size(synth.m_quadGangedRandomLFO) == 8);
    DOCTEST_REQUIRE(std::size(uiState.m_quadGangedRandomLFOUIState) == 8);

    synth.m_encoders.SelectBank(SmartGridOneEncoders::Bank::QuadLFOs);
    for (size_t slot = 0; slot < 8; ++slot)
    {
        auto& lfo = synth.m_quadGangedRandomLFO[slot];
        // Initialize the sample rate before installing the deterministic test round.
        //
        lfo.Process(SampleTimer::x_samplePeriod, synth.m_gangedRandomLFOInput[slot]);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            lfo.m_source[channel] = 0.1f * static_cast<float>(slot + 1);
            lfo.m_target[channel] = lfo.m_source[channel] + 0.2f;
            lfo.m_round.m_waitingIncrement[channel] = INFINITY;
            lfo.m_movingIncrement[channel] = 0.01 * static_cast<double>(channel + 1);
            lfo.m_shape[channel] = 0.0f;
        }

        lfo.ResetRound();
    }

    rig.RunSamples(2);
    rig.Internal().PopulateUIState();
    for (size_t slot = 0; slot < 8; ++slot)
    {
        DOCTEST_CAPTURE(slot);
        const auto& sourceValue = synth.m_encoders.GetModulatorManager().GetSource(
            SmartGridOneModulators::GetSource(SmartGridOneModulators::GetQuadRandom(slot)));
        if (slot >= 6)
        {
            DOCTEST_CHECK(uiState.m_encoderBankUIState.GetModulationGlyph(0, 0, slot - 4) ==
                SmartGridOne::ModulationGlyphs::SmoothRandom);
            DOCTEST_CHECK(uiState.m_encoderBankUIState.GetModulationGlyphColor(0, 0, slot - 4) ==
                GetModulatorColor(SmartGridOneModulators::GetQuadRandom(slot)));
        }


        GangedRandomLFOSnapshot<4> snapshot;
        DOCTEST_REQUIRE(uiState.m_quadGangedRandomLFOUIState[slot].ReadSnapshot(snapshot));
        DOCTEST_CHECK(snapshot.m_sampleRate == static_cast<double>(SampleTimer::x_sampleRate));
        DOCTEST_CHECK(snapshot.m_roundElapsedSamples == 1.0);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            DOCTEST_CAPTURE(channel);
            const float source = 0.1f * static_cast<float>(slot + 1);
            const float step = 0.2f * std::min(1.0f, 0.32f * static_cast<float>(channel + 1)) / 32.0f;
            DOCTEST_CHECK(sourceValue.m_value[channel] == doctest::Approx(source));
            DOCTEST_CHECK(snapshot.m_voices[channel].m_output == doctest::Approx(source + step));
        }
    }
}

DOCTEST_TEST_CASE("Trio and quad PolyXFaders read their own encoder banks and lane offsets")
{
    synthrig::SynthRig rig;
    rig.RunSamples(1);
    auto& synth = rig.Internal().m_squiggleBoy;
    auto& encoders = synth.m_encoders;
    auto& slot = encoders.m_encoderBankBank.m_valueCaches[SampleTimer::GetHostFramePosition()];
    using Param = SmartGridOneEncoders::Param;
    constexpr size_t x_trio = 1;
    const QuadFloat trioKnobs(0.125f, 0.25f, 0.375f, 0.5f);
    const QuadFloat quadKnobs(0.5f, 0.625f, 0.75f, 0.875f);
    slot[encoders.EncoderIndex(Param::LFO1Amplitude, x_trio)] = trioKnobs;
    slot[encoders.EncoderIndex(Param::QuadLFO1Amplitude, 0)] = quadKnobs;
    slot[encoders.EncoderIndex(Param::LFO1PhaseShift, x_trio)] = QuadFloat::Splat(1);
    slot[encoders.EncoderIndex(Param::QuadLFO1PhaseShift, 0)] = QuadFloat::Splat(1);

    const auto clock = PolyXFaderInternal::MakeClockInput(*synth.m_theoryOfTime, PhaseDomain::Modulated);
    auto& trio = synth.m_tracks[x_trio].m_squiggleLFO[0];
    auto& quad = synth.m_quadSquiggleLFO[0];
    trio.Process<false>(encoders, SquiggleLFOGeneric<3>::LiveInput{}, clock, x_trio);
    quad.Process<false>(encoders, SquiggleLFOGeneric<4>::LiveInput{}, clock, 0);

    for (size_t lane = 0; lane < 3; ++lane)
    {
        DOCTEST_CHECK(trio.Amplitude()[lane] == trioKnobs[lane]);
        DOCTEST_CHECK(trio.m_state.m_processor.m_spec.m_phaseShift[lane] == static_cast<float>(lane) / 3);
    }

    for (size_t lane = 0; lane < 4; ++lane)
    {
        DOCTEST_CHECK(quad.Amplitude()[lane] == quadKnobs[lane]);
        DOCTEST_CHECK(quad.m_state.m_processor.m_spec.m_phaseShift[lane] == static_cast<float>(lane) / 4);
    }
}

DOCTEST_TEST_CASE("Quad PolyXFaders use the accepted delay loop and publish on the following sample")
{
    synthrig::SynthRig rig;
    rig.RunSamples(1);
    auto& internal = rig.Internal();
    auto& synth = internal.m_squiggleBoy;
    auto& encoders = synth.m_encoders;
    auto& manager = encoders.GetModulatorManager();
    auto& clock = synth.m_theoryOfTime->m_sample;
    auto& heads = synth.m_delay.m_state.m_processor.m_core.m_heads;
    constexpr size_t x_global = TheoryOfTimeBase::x_globalLoop;
    constexpr size_t x_requested = x_global - 1;
    constexpr float x_loopPosition = static_cast<float>(x_global - x_requested) / x_global;
    heads.m_loopSelector.fill(x_global);
    auto* timeSwitch = encoders.m_encoderBankBank.GetEncoder(
        encoders.EncoderIndex(SmartGridOneEncoders::Param::DelayTime, 0));
    DOCTEST_REQUIRE(timeSwitch);
    const auto source1 = SmartGridOneModulators::GetSource(QuadModulator::LFO1);
    const auto source2 = SmartGridOneModulators::GetSource(QuadModulator::LFO2);
    synth.m_quadSquiggleLFO[0].m_state.m_processor.m_core.m_rawOutput = QuadFloat::Splat(0.77f);
    synth.m_quadSquiggleLFO[1].m_state.m_processor.m_core.m_rawOutput = QuadFloat::Splat(0.81f);

    struct Step
    {
        bool m_globalTick;
        bool m_requestedTick;
        size_t m_selected;
        bool m_triggered;
    };

    const Step steps[] = {
        {false, true, x_global, false},
        {true, true, x_requested, true},
        {true, false, x_requested, false},
        {false, true, x_requested, true}
    };

    for (const auto& step : steps)
    {
        SampleTimer::IncrementSample();
        const auto previous1 = synth.m_quadSquiggleLFO[0].Raw()[0];
        const auto previous2 = synth.m_quadSquiggleLFO[1].Raw()[0];
        synth.PrepareEncoders(internal.m_squiggleBoyState, SampleTimer::GetHostFramePosition());
        DOCTEST_CHECK(manager.GetSource(source1).m_value[0] == previous1);
        DOCTEST_CHECK(manager.GetSource(source2).m_value[0] == previous2);
        timeSwitch->m_output = QuadFloat(x_loopPosition, 0.0f, 0.0f, 0.0f);
        for (auto& loop : clock.m_loops)
        {
            std::get<6>(loop) = false;
        }

        std::get<6>(clock.m_loops[x_global]) = step.m_globalTick;
        std::get<6>(clock.m_loops[x_requested]) = step.m_requestedTick;
        synth.ProcessPreparedSample(internal.m_squiggleBoyState, AudioInputBuffer{});

        DOCTEST_CHECK(heads.m_loopSelector[0] == step.m_selected);
        DOCTEST_CHECK(heads.m_loopSelector[1] == x_global);
        for (const auto& lfo : synth.m_quadSquiggleLFOInput)
        {
            DOCTEST_CHECK(static_cast<bool>(lfo.m_polyXFaderInput.m_trig[0]) == step.m_triggered);
            DOCTEST_CHECK(static_cast<bool>(lfo.m_polyXFaderInput.m_trig[1]) == step.m_globalTick);
        }

        DOCTEST_CHECK(manager.GetSource(source1).m_value[0] == previous1);
        DOCTEST_CHECK(manager.GetSource(source2).m_value[0] == previous2);
    }

    DOCTEST_CHECK(synth.m_quadSquiggleLFO[0].Raw()[0] != 0.77f);
    DOCTEST_CHECK(synth.m_quadSquiggleLFO[1].Raw()[0] != 0.81f);
}
