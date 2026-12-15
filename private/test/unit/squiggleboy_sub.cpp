#include "doctest.h"
#include "../support/SynthRig.hpp"
#include "../support/EffectEncoderFixture.hpp"
#include <cmath>

namespace
{
using Amp = SquiggleBoyTrackGeneric<1>::AmpSection;
using Encoders = SmartGridOneEncoders;

struct SubAmpRig
{
    Amp m_amp;
    Amp::Input m_input;
    double m_phase = 0;

    SubAmpRig()
    {
        m_input.m_mutingPhaseDelta = 1.0 / SampleTimer::SecondsToSamples(1.0);
        m_input.m_mutingGates[0] = true;
        m_amp.m_ahd.Voice(0).m_mutingLevel = 1.0;
        m_input.m_vcoTargetFreq = 50.0f / SampleTimer::x_sampleRate;
        m_input.m_gain.m_expParam = 1.0f;
        SetVolume(1.0f);
        m_input.m_ahdInput.m_channels[0].m_amplitudePolarity = false;
        m_input.m_ahdInput.m_channels[0].m_amplitude = 0.0f;
        m_amp.m_subOut = 0.0f;
        m_amp.m_subState.m_processor.m_core.m_amp.m_running[0] = true;
        m_amp.m_subState.m_processor.m_core.m_amp.m_target = 1.0f;
        m_amp.m_subState.m_processor.m_core.m_amp.m_gain = 1.0f;
    }

    void SetVolume(float knob)
    {
        m_input.m_preparedSub.m_volume = PhaseUtils::ZeroedExpParam::Compute(20.0f, knob);
    }

    void SetDrive(float knob)
    {
        m_input.m_preparedSub.m_drive = PhaseUtils::ExpParam::Evaluate(0.125f, 6.0f, SquiggleBoyTrackGeneric<1>::Vector::Splat(knob));
        m_input.m_preparedSub.m_driveKnob = knob;
    }

    void SetRise(float knob)
    {
        m_input.m_preparedSub.m_riseSeconds = PhaseUtils::ExpParam::Evaluate(0.001f, std::log2(1000.0f), SquiggleBoyTrackGeneric<1>::Vector::Splat(knob));
    }

    void SetFall(float knob)
    {
        m_input.m_preparedSub.m_fallSeconds = PhaseUtils::ExpParam::Evaluate(0.001f, std::log2(5000.0f), SquiggleBoyTrackGeneric<1>::Vector::Splat(knob));
    }

    void RunSamples(size_t samples)
    {
        for (size_t sample = 0; sample < samples; ++sample)
        {
            m_amp.Process(m_input, 1.0f, 0.25f);
        }
    }

    double RunSine(size_t samples)
    {
        double energy = 0;
        for (size_t sample = 0; sample < samples; ++sample)
        {
            m_phase += 100.0 / SampleTimer::x_sampleRate;
            m_phase -= std::floor(m_phase);
            m_amp.Process(m_input, 1.0f, static_cast<float>(std::sin(2 * M_PI * m_phase)));
            energy += m_amp.m_subOut * m_amp.m_subOut;
        }

        return std::sqrt(energy / samples);
    }
};
}

DOCTEST_TEST_CASE("Sub: a note trigger installs the pitch gain target and latches the sub gate")
{
    GlobalEnv::ResetPerTest();
    SubAmpRig rig;
    auto& amp = rig.m_amp.m_subState.m_processor.m_core.m_amp;
    auto& voice = rig.m_input.m_ahdInput.m_channels[0];
    rig.m_input.m_vcoTargetFreq = static_cast<float>(SampleTimer::HzToCycPerSamp(400.0));
    rig.m_input.m_subTrig[0] = false;
    voice.m_trig = true;
    rig.RunSamples(1);
    DOCTEST_CHECK(amp.m_target[0] == doctest::Approx(0.5f));
    DOCTEST_CHECK(amp.m_running[0] == 0.0f);
    DOCTEST_CHECK(amp.m_gain[0] == std::fma(amp.m_alpha[0], amp.m_target[0], 1.0f - amp.m_alpha[0]));

    rig.m_input.m_vcoTargetFreq = static_cast<float>(SampleTimer::HzToCycPerSamp(50.0));
    rig.m_input.m_subTrig[0] = true;
    voice.m_trig = false;
    rig.RunSamples(1);
    DOCTEST_CHECK(amp.m_target[0] == doctest::Approx(0.5f));
    DOCTEST_CHECK(amp.m_running[0] == 0.0f);

    voice.m_trig = true;
    rig.RunSamples(1);
    DOCTEST_CHECK(amp.m_target[0] == 1.0f);
    DOCTEST_CHECK(amp.m_running[0] == 1.0f);
}

DOCTEST_TEST_CASE("Sub: envelope rise and fall have independent exponential time ranges")
{
    GlobalEnv::ResetPerTest();
    const float x_settings[][2] = {{0.0f, 1.0f}, {1.0f, 0.0f}, {0.5f, 0.5f}};
    for (const auto& setting : x_settings)
    {
        SubAmpRig rig;
        rig.SetRise(setting[0]);
        rig.SetFall(setting[1]);
        const double riseSeconds = 0.001 * std::pow(1000.0, setting[0]);
        const double fallSeconds = 0.001 * std::pow(5000.0, setting[1]);
        DOCTEST_CHECK(rig.m_input.m_preparedSub.m_riseSeconds == doctest::Approx(riseSeconds));
        DOCTEST_CHECK(rig.m_input.m_preparedSub.m_fallSeconds == doctest::Approx(fallSeconds));
        rig.RunSamples(static_cast<size_t>(std::lround(riseSeconds * SampleTimer::x_sampleRate)));
        DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope == doctest::Approx(1.0 - std::exp(-1.0)).epsilon(0.002));
        DOCTEST_CHECK(rig.m_amp.m_output == doctest::Approx(1.0f));
        double envelope = rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope;
        rig.m_amp.m_subState.m_processor.m_core.m_amp.m_running[0] = false;
        rig.RunSamples(static_cast<size_t>(std::lround(fallSeconds * SampleTimer::x_sampleRate)));
        DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope == doctest::Approx(envelope * std::exp(-1.0)).epsilon(0.002));
        DOCTEST_CHECK(rig.m_amp.m_output == doctest::Approx(1.0f));
    }
}

DOCTEST_TEST_CASE("Sub: changing slew times retains the envelope and its direction")
{
    GlobalEnv::ResetPerTest();
    SubAmpRig rig;
    rig.SetRise(1.0f);
    rig.SetFall(1.0f);
    const size_t partial = static_cast<size_t>(SampleTimer::SecondsToSamples(0.1));
    const size_t fastest = static_cast<size_t>(SampleTimer::SecondsToSamples(0.001));
    rig.RunSamples(partial);
    const double rising = rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope;
    rig.SetRise(0.0f);
    DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope == rising);
    rig.RunSamples(fastest);
    DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope ==
        doctest::Approx(1.0 - (1.0 - rising) * std::exp(-1.0)));
    rig.m_amp.m_subState.m_processor.m_core.m_amp.m_running[0] = false;
    rig.RunSamples(partial);
    const double falling = rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope;
    DOCTEST_CHECK(falling == doctest::Approx((1.0 - (1.0 - rising) * std::exp(-1.0)) * std::exp(-0.1 / 5.0)));
    rig.SetFall(0.0f);
    DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope == falling);
    rig.RunSamples(fastest);
    DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope == doctest::Approx(falling * std::exp(-1.0)));
}

DOCTEST_TEST_CASE("Sub: the envelope scales an independently shaped oscillator")
{
    GlobalEnv::ResetPerTest();
    SubAmpRig rig;
    SubAmpRig reference;
    rig.SetRise(1.0f);
    rig.SetDrive(1.0f);
    reference.SetDrive(1.0f);
    reference.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope = 1.0;
    for (float shape : {0.0f, 0.5f, 1.0f})
    {
        rig.m_input.m_preparedSub.m_shape = shape;
        reference.m_input.m_preparedSub.m_shape = shape;
        for (size_t sample = 0; sample < SampleTimer::x_sampleRate / 50; ++sample)
        {
            rig.RunSine(1);
            reference.RunSine(1);
            const float envelope = static_cast<float>(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope[0]);
            DOCTEST_CHECK(rig.m_amp.m_subOut[0] == reference.m_amp.m_subOut[0] * envelope);
        }
    }

    DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope[0] > 0.05);
    DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope[0] < 0.06);
}

DOCTEST_TEST_CASE("Sub: volume scales folded audio without changing the envelope or main output")
{
    GlobalEnv::ResetPerTest();
    SubAmpRig rig;
    SubAmpRig reference;
    rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope = 1.0;
    reference.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope = 1.0;
    rig.SetDrive(1.0f);
    reference.SetDrive(1.0f);
    for (float shape : {0.0f, 0.5f, 1.0f})
    {
        rig.m_input.m_preparedSub.m_shape = shape;
        reference.m_input.m_preparedSub.m_shape = shape;
        for (float volume : {1.0f, 0.5f, 0.0f})
        {
            rig.SetVolume(volume);
            const double actual = rig.RunSine(4096);
            const double expected = reference.RunSine(4096) * rig.m_input.m_preparedSub.m_volume;
            DOCTEST_CHECK(actual == doctest::Approx(expected).epsilon(0.00001));
            DOCTEST_CHECK(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope == 1.0);
            DOCTEST_CHECK(rig.m_amp.m_output == 1.0f);
        }
    }

    DOCTEST_CHECK(rig.m_input.m_preparedSub.m_drive == 8.0f);
}

DOCTEST_TEST_CASE("Sub: modulation follows the envelope and shaper before every volume gain")
{
    GlobalEnv::ResetPerTest();
    SubAmpRig rig;
    SubAmpRig reference;
    auto writer = std::make_unique<ScopeWriterGeneric<1,
        3 * static_cast<size_t>(SmartGridOne::VoiceScopes::NumScopes)>>(1, 512);
    const size_t subScope = SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::Sub), 0);
    const size_t voiceScope = SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::PostAmp), 0);
    rig.m_amp.m_subScopeWriter = ScopeWriterHolderGeneric<1>(writer.get(), subScope);
    rig.m_amp.m_scopeWriter = ScopeWriterHolderGeneric<1>(writer.get(), voiceScope);
    rig.SetDrive(0.8f);
    reference.SetDrive(0.8f);
    for (float shape : {0.0f, 0.5f, 1.0f})
    {
        rig.m_input.m_preparedSub.m_shape = shape;
        reference.m_input.m_preparedSub.m_shape = shape;
        for (float volume : {0.0f, 0.5f, 1.0f})
        {
            rig.SetVolume(volume);
            rig.m_input.m_gain.m_expParam = PhaseUtils::ZeroedExpParam::Compute(20.0f, volume);
            rig.m_amp.m_subState.m_processor.m_core.m_amp.m_target = 0.25f;
            rig.m_amp.m_subState.m_processor.m_core.m_amp.m_gain = 0.25f;
            for (size_t sample = 0; sample < 64; ++sample)
            {
                rig.RunSamples(1);
                reference.RunSamples(1);
                DOCTEST_CHECK(writer->ReadSample(subScope, 0, writer->m_index) == rig.m_amp.m_subModOut[0]);
                DOCTEST_CHECK(writer->ReadSample(voiceScope, 0, writer->m_index) == rig.m_amp.m_voiceModOut[0]);
                DOCTEST_CHECK(rig.m_amp.m_voiceModOut[0] == doctest::Approx(0.25f));
                DOCTEST_CHECK(rig.m_amp.m_output == doctest::Approx(rig.m_amp.m_voiceModOut[0] * rig.m_input.m_gain.m_expParam[0]));
                writer->AdvanceIndex();
                DOCTEST_CHECK(rig.m_amp.m_subModOut == reference.m_amp.m_subOut);
                DOCTEST_CHECK(rig.m_amp.m_subModOut[0] == rig.m_amp.m_subState.m_processor.m_core.m_voice.m_wavefolder.m_dcBlocker.m_output[0]
                    * static_cast<float>(rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope[0]));
                DOCTEST_CHECK(rig.m_amp.m_subOut == doctest::Approx(rig.m_amp.m_subModOut[0]
                    * 0.25f * rig.m_input.m_preparedSub.m_volume[0] * rig.m_input.m_gain.m_expParam[0]));
            }

            DOCTEST_CHECK(std::abs(rig.m_amp.m_subModOut[0]) > 0.0001f);
        }
    }
}

DOCTEST_TEST_CASE("Sub: page controls reach each trio independently and round trip in patches")
{
    synthrig::SynthRig rig;
    auto& synth = rig.Internal().m_squiggleBoy;
    const float x_settings[3][5] =
    {
        {0.25f, 1.0f, 0.0f, 1.0f, 0.15f},
        {0.5f, 0.5f, 0.5f, 0.5f, 0.55f},
        {0.75f, 0.0f, 1.0f, 0.0f, 0.95f}
    };

    for (size_t trio = 0; trio < Encoders::x_numTrios; ++trio)
    {
        rig.Internal().SetActiveTrio(static_cast<TheNonagonSmartGrid::Trio>(trio));
        synth.m_encoders.SelectBank(Encoders::Bank::Sub);
        for (int x = 0; x < 4; ++x)
        {
            rig.SetEncoder(x, 0, x_settings[trio][x]);
        }

        rig.SetEncoder(1, 1, x_settings[trio][4]);

        // Let the input bus's 20 ms latency elapse before selecting another trio.
        //
        rig.RunFrames(2);
    }

    rig.RunHostFrames(SmartGrid::TickDistributor::x_maxSamplesToDistribute);
    const std::string patch = rig.SavePatch();
    DOCTEST_REQUIRE_FALSE(patch.empty());
    for (bool reload : {false, true})
    {
        if (reload)
        {
            rig.ResetToDefaults();
            DOCTEST_REQUIRE(rig.LoadPatch(patch));
            rig.RunHostFrames(SmartGrid::TickDistributor::x_maxSamplesToDistribute);
            rig.RunFrames(2);
        }

        for (size_t voice = 0; voice < SquiggleBoy::x_numVoices; ++voice)
        {
            const auto& amp = synth.m_tracks[voice / Encoders::x_voicesPerTrio].m_amp;
            const auto& processor = amp.m_subState.m_processor;
            const auto& curves = processor.m_mapping;
            const size_t lane = voice % Encoders::x_voicesPerTrio;
            const float* setting = x_settings[voice / Encoders::x_voicesPerTrio];
            DOCTEST_CHECK(curves.m_volume.m_mapped[lane] ==
                doctest::Approx((std::pow(20.0f, setting[0]) - 1.0f) / 19.0f).epsilon(0.001));
            DOCTEST_CHECK(curves.m_drive.m_mapped[lane] ==
                doctest::Approx(0.125f * std::pow(64.0f, setting[1])).epsilon(0.001));
            DOCTEST_CHECK(processor.m_shape[lane] == doctest::Approx(setting[4]).epsilon(0.001));
            DOCTEST_CHECK(curves.m_rise.m_mapped[lane] ==
                doctest::Approx(0.001f * std::pow(1000.0f, setting[2])).epsilon(0.001));
            DOCTEST_CHECK(curves.m_fall.m_mapped[lane] ==
                doctest::Approx(0.001f * std::pow(5000.0f, setting[3])).epsilon(0.001));
        }
    }

    DOCTEST_CHECK_FALSE(rig.SawNaN());
}

DOCTEST_TEST_CASE("Sub: analyzer feed separates the shaped sub from main audio and retains its tail")
{
    GlobalEnv::ResetPerTest();
    auto writer = std::make_unique<ScopeWriterGeneric<1, 3 * static_cast<size_t>(SmartGridOne::VoiceScopes::NumScopes)>>(1, 4096);
    auto voice = std::make_unique<SquiggleBoyTrackGeneric<1>>();
    voice->SetupAudioScopeWriters(writer.get(), 0);
    SubAmpRig rig;
    rig.m_amp.m_scopeWriter = voice->m_amp.m_scopeWriter;
    rig.m_amp.m_subScopeWriter = voice->m_amp.m_subScopeWriter;
    rig.m_input.m_gain.m_expParam = 0.5f;
    rig.m_amp.m_subState.m_processor.m_core.m_voice.m_envelope = 1.0;
    const size_t mainScope = static_cast<size_t>(SmartGridOne::VoiceScopes::PostAmp);
    const size_t subScope = static_cast<size_t>(SmartGridOne::VoiceScopes::Sub);
    rig.RunSamples(1);
    DOCTEST_CHECK(writer->ReadSample(mainScope * 3, 0, 0) == doctest::Approx(1.0f));
    DOCTEST_CHECK(writer->ReadSample(subScope * 3, 0, 0) == doctest::Approx(rig.m_amp.m_subOut / 0.5f));
    DOCTEST_CHECK(writer->ReadSample(subScope * 3, 0, 0) > 0.0f);
    DOCTEST_CHECK(writer->ReadSample(subScope * 3, 0, 0) == rig.m_amp.m_subModOut[0]);
    DOCTEST_CHECK(writer->ReadSample(mainScope * 3, 0, 0) == rig.m_amp.m_voiceModOut[0]);
    rig.m_amp.m_subState.m_processor.m_core.m_amp.m_running[0] = false;
    rig.SetFall(0.0f);
    const size_t idleSample = 48 * SampleTimer::x_oversample;
    const size_t tailSample = static_cast<size_t>(SampleTimer::SecondsToSamples(0.5));
    for (size_t sample = 1; sample <= tailSample; ++sample)
    {
        writer->AdvanceIndex();
        rig.RunSamples(1);
        if (sample == idleSample)
        {
            DOCTEST_CHECK(rig.m_amp.m_ahd.Observation(0).m_stage == static_cast<size_t>(AHD::State::Idle));
            DOCTEST_CHECK(writer->ReadSample(subScope * 3, 0, sample) > 0.0f);
        }
    }

    DOCTEST_CHECK(std::abs(writer->ReadSample(subScope * 3, 0, tailSample)) < 0.00001f);
}

DOCTEST_TEST_CASE("Sub: scope starts on each lane's fractional oscillator wrap")
{
    synthrig::SynthRig rig;
    rig.RunSamples(1);
    auto& synth = rig.Internal().m_squiggleBoy;
    auto& track = synth.m_tracks[0];
    auto& input = synth.m_trackState[0];
    const size_t subScope = SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::Sub), 0);
    for (size_t decimation : {1, 4})
    {
        auto writer = std::make_unique<ScopeWriterGeneric<3, 3 * static_cast<size_t>(SmartGridOne::VoiceScopes::NumScopes)>>(decimation, 4096);
        track.SetupAudioScopeWriters(writer.get(), 0);
        writer->m_index = 100;
        track.m_amp.m_subState.m_processor.m_core.m_oscillator.m_phase = TrioFloat(63.0f / 64, 61.0f / 64, 55.0f / 64);
        input.m_subInput.m_baseFreq = TrioFloat(1.0f / 16, 1.0f / 8, 1.0f / 4);
        // Capture beyond the fractional start before publishing to the reader.
        //
        for (size_t sample = 0; sample < 8; ++sample)
        {
            const auto clock = PolyXFaderGeneric<3>::MakeClockInput(*synth.m_theoryOfTime, PhaseDomain::Modulated);
            track.Processs(input, clock, synth.m_encoders, 0);
            for (size_t lane = 0; lane < 3; ++lane)
            {
                const bool expectedTop = sample == (lane == 2 ? 1 : 0);
                DOCTEST_CHECK(track.m_amp.m_subTop.m_triggered[lane] == expectedTop);
            }

            writer->AdvanceIndex();
        }

        writer->Publish();
        writer->AcceptSamples();
        constexpr double x_wrapSamples[] = {-0.5, -0.25, 0.125};
        for (size_t lane = 0; lane < 3; ++lane)
        {
            const auto& markers = writer->GetMarkers(subScope, lane);
            DOCTEST_CHECK(markers.m_startIndexIndex == 1);
            ScopeReader reader(writer.get(), lane, subScope, 1024);
            DOCTEST_CHECK(reader.m_startIndex == doctest::Approx(100 + x_wrapSamples[lane] / decimation));
        }
    }
}

DOCTEST_TEST_CASE("Mono track modules read lane zero from the live encoder cache")
{
    auto controls = std::make_unique<EffectEncoderFixture>();
    using Track = SquiggleBoyTrackGeneric<1>;
    using Param = EffectEncoderFixture::Param;
    auto track = std::make_unique<Track>();
    const QuadFloat knobs(0.375f, 0.625f, 0.875f, 1.0f);
    controls->Knob(Param::PanRadius) = knobs;
    controls->Knob(Param::LFO1Mult) = knobs;
    controls->Knob(Param::SubTanhGain) = knobs;
    track->m_pan.Process(controls->m_encoders, {}, 0);
    DOCTEST_CHECK(track->m_pan.m_state.m_radius.m_previous[0] == knobs[0]);
    DOCTEST_CHECK(track->m_pan.m_state.m_processor.m_spec.m_radius[0] ==
        doctest::Approx(5.0f * (std::exp2(4.0f * knobs[0]) - 1.0f) / 15.0f));

    TheoryOfTimeBase time;
    const auto clock = PolyXFaderInternal::MakeClockInput(time, PhaseDomain::Modulated);
    SquiggleLFOGeneric<1>::LiveInput lfo{};
    track->m_squiggleLFO[0].Process<false>(controls->m_encoders, lfo, clock, 0);
    DOCTEST_CHECK(track->m_squiggleLFO[0].m_state.m_mapping.m_previous[0] == knobs[0]);

    Amp::LiveInput amp{};
    track->m_amp.Process(amp, Track::Vector{}, Track::Vector::Splat(0.001f), controls->m_encoders, 0);
    DOCTEST_CHECK(track->m_amp.m_subState.m_processor.m_mapping.m_drive.m_previous[0] == knobs[0]);
}
