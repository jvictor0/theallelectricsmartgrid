#include "doctest.h"
#include "support/SynthRig.hpp"

static constexpr size_t x_settleFrames = (SmartGrid::TickDistributor::x_maxSamplesToDistribute * SampleTimer::x_oversample
    + SampleTimer::x_samplesPerProcessFrame - 1) / SampleTimer::x_samplesPerProcessFrame + 1;

DOCTEST_TEST_CASE("Tuning: adjacent Nyquist suboctaves bracket middle C and tempo retains eight octaves")
{
    SquiggleBoyWithEncoderBank::Input input;
    DOCTEST_CHECK(SampleTimer::CycPerSampToHz(input.m_masterTune.m_expParam)
        == doctest::Approx(261.6256));
    double lowTune = SampleTimer::CycPerSampToHz(input.m_masterTune.Update(0.0f));
    double highTune = SampleTimer::CycPerSampToHz(input.m_masterTune.Update(1.0f));
    DOCTEST_CHECK(lowTune == doctest::Approx(187.5));
    DOCTEST_CHECK(highTune == doctest::Approx(375.0));
    DOCTEST_CHECK(highTune / lowTune == doctest::Approx(2.0));
    DOCTEST_CHECK(SampleTimer::CycPerSampToHz(input.m_masterTune.Update(0.5f))
        == doctest::Approx(std::sqrt(lowTune * highTune)));

    synthrig::SynthRig rig;
    rig.StopSequencer();
    auto& system = rig.Internal();
    system.m_squiggleBoy.m_encoders.SelectBank(SmartGridOneEncoders::Bank::TheoryOfTime);
    const auto tempoHz = [&](float knob)
    {
        rig.SetEncoder(0, 0, knob);
        rig.RunFrames(x_settleFrames);
        return SampleTimer::CycPerSampToHz(system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq);
    };
    double lowTempo = tempoHz(0.0f);
    double highTempo = tempoHz(1.0f);
    DOCTEST_CHECK(lowTempo == doctest::Approx(0.011444091796875));
    DOCTEST_CHECK(highTempo == doctest::Approx(2.9296875));
    DOCTEST_CHECK(highTempo < 4.0);
    DOCTEST_CHECK(std::log2(highTempo / lowTempo) == doctest::Approx(8.0));
    DOCTEST_CHECK(std::log2(Tuning::x_nyquistHz / highTune) == doctest::Approx(6.0));
    DOCTEST_CHECK(std::log2(Tuning::x_nyquistHz / highTempo) == doctest::Approx(13.0));
}

DOCTEST_TEST_CASE("SynthRig: master tuning moves held notes in every trio and publishes sounding pitches")
{
    synthrig::SynthRig rig;
    auto& system = rig.Internal();
    auto& synth = system.m_squiggleBoy;
    rig.StopSequencer();
    rig.RunFrames(2);
    synth.m_encoders.SelectBank(SmartGridOneEncoders::Bank::TheoryOfTime);
    for (size_t voice = 0; voice < SquiggleBoy::x_numVoices; ++voice)
    {
        system.m_nonagon.m_nonagon.m_output.m_voltPerOct[voice] = static_cast<float>(voice) / 8.0f;
        system.m_nonagon.m_nonagon.SetVoiceTrigger(voice, true);
    }

    system.SetSquiggleBoyInputs();
    for (size_t voice = 0; voice < SquiggleBoy::x_numVoices; ++voice)
    {
        system.m_nonagon.m_nonagon.SetVoiceTrigger(voice, false);
    }

    struct Setting
    {
        float m_knob;
        double m_hz;
    };

    for (const auto& setting : {Setting{0.0f, 187.5}, Setting{1.0f, 375.0},
        Setting{Tuning::x_defaultMasterTune, Tuning::x_middleCHz}})
    {
        rig.SetEncoder(0, 1, setting.m_knob);
        rig.RunFrames(x_settleFrames);
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(system.m_squiggleBoyState.m_masterTune.m_expParam)
            == doctest::Approx(setting.m_hz).epsilon(0.0001));
        DOCTEST_CHECK(system.m_uiState.m_masterTuneHz.load()
            == doctest::Approx(setting.m_hz).epsilon(0.0001));
        for (size_t voice = 0; voice < SquiggleBoy::x_numVoices; ++voice)
        {
            double expected = setting.m_hz * std::exp2(static_cast<double>(voice) / 8.0);
            const auto& track = synth.m_trackState[voice / 3];
            DOCTEST_CHECK_FALSE(track.m_nonagon->Triggered(voice));
            DOCTEST_CHECK(SampleTimer::CycPerSampToHz(track.m_ampInput.m_vcoTargetFreq[voice % 3])
                == doctest::Approx(expected).epsilon(0.0001));
            DOCTEST_CHECK(SampleTimer::CycPerSampToHz(track.m_subInput.m_baseFreq[voice % 3])
                == doctest::Approx(expected).epsilon(0.0001));
            DOCTEST_CHECK(system.m_uiState.m_voiceFrequencyHz[voice].load()
                == doctest::Approx(expected).epsilon(0.0001));
        }
    }

    system.m_nonagon.m_state.m_theoryOfTimeInput.m_freq = SampleTimer::HzToCycPerSamp(0.625);
    system.PopulateUIState();
    DOCTEST_CHECK(system.m_uiState.m_tempoHz.load() == doctest::Approx(0.625));
}

DOCTEST_TEST_CASE("SynthRig: master tuning precedes DV selection and the visualizer receives the external pitch")
{
    struct Setting
    {
        float m_knob;
        double m_tuneHz;
        double m_externalHz;
    };

    for (const auto& setting : {Setting{0.0f, 187.5, 190.0}, Setting{1.0f, 375.0, 370.0}})
    {
        DOCTEST_CAPTURE(setting.m_knob);
        synthrig::SynthRig rig;
        auto& system = rig.Internal();
        auto& synth = system.m_squiggleBoy;
        auto& nonagon = system.m_nonagon.m_nonagon;
        rig.StopSequencer();
        synth.m_encoders.SelectBank(SmartGridOneEncoders::Bank::TheoryOfTime);
        rig.SetEncoder(0, 1, setting.m_knob);
        rig.RunFrames(x_settleFrames);

        constexpr size_t x_voice = 6;
        auto& vocoder = synth.m_deepVocoder;
        vocoder.Process(0.0f, true);
        auto& [curves, pitchCenter, pitchPost] = vocoder.m_state.m_processor.m_voices[x_voice];
        auto& [threshold, pitchPre, slopeDown, slopeUp] = curves;
        std::get<1>(threshold) = 0.1f;
        std::get<1>(slopeUp) = 16.0f;
        std::get<1>(slopeDown) = 16.0f;
        std::get<1>(pitchPre) = 1.0f;
        for (float hz : {190.0f, 370.0f})
        {
            float frequency = static_cast<float>(SampleTimer::HzToCycPerHostSamp(hz));
            auto& tracker = vocoder.TrackerModel();
            tracker.m_atoms.m_entries[tracker.m_count++] =
                {frequency, std::log2(frequency), 0.25f, 0.0f, {}, frequency, 0.25f, DeepVocoder::x_noAtom};
        }

        system.m_nonagon.m_state.m_trioOctaveSwitchesInput.m_octave[2] = 1;
        nonagon.m_output.m_voltPerOct[x_voice] = 1.0f;
        nonagon.SetVoiceTrigger(x_voice, true);
        system.SetSquiggleBoyInputs();
        DOCTEST_REQUIRE(nonagon.m_envelopes.Triggered(x_voice));
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(pitchCenter)
            == doctest::Approx(setting.m_tuneHz).epsilon(0.0001));
        double expected = 2.0 * setting.m_externalHz;
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(vocoder.BaseFrequency(x_voice))
            == doctest::Approx(expected).epsilon(0.0001));

        nonagon.SetVoiceTrigger(x_voice, false);
        for (int sample = 0; sample < 4096; ++sample)
        {
            synth.PrepareMixAndTracks(system.m_squiggleBoyState);
        }

        system.PopulateUIState();
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(synth.m_trackState[2].m_ampInput.m_vcoTargetFreq[0])
            == doctest::Approx(expected).epsilon(0.0001));
        DOCTEST_CHECK(system.m_uiState.m_voiceFrequencyHz[x_voice].load()
            == doctest::Approx(expected).epsilon(0.0001));

        // Changing the tuning center leaves the held external pitch intact;
        // the next trigger selects a partial around the new center.
        //
        system.m_squiggleBoyState.m_masterTune.Update(1.0f - setting.m_knob);
        system.SetSquiggleBoyInputs();
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(vocoder.BaseFrequency(x_voice))
            == doctest::Approx(expected).epsilon(0.0001));
        nonagon.SetVoiceTrigger(x_voice, true);
        system.SetSquiggleBoyInputs();
        DOCTEST_REQUIRE(nonagon.m_envelopes.Triggered(x_voice));
        double nextExpected = 2.0 * (setting.m_knob == 0.0f ? 370.0 : 190.0);
        DOCTEST_CHECK(SampleTimer::CycPerSampToHz(vocoder.BaseFrequency(x_voice))
            == doctest::Approx(nextExpected).epsilon(0.0001));
    }
}

DOCTEST_TEST_CASE("SynthRig: master tuning survives patch save and load and resets to middle C")
{
    synthrig::SynthRig rig;
    auto& encoders = rig.Internal().m_squiggleBoy.m_encoders;
    encoders.SelectBank(SmartGridOneEncoders::Bank::TheoryOfTime);
    rig.RunFrames(2);
    rig.SetEncoder(0, 1, 0.75f);
    rig.RunFrames(x_settleFrames);
    std::string patch = rig.SavePatch();
    DOCTEST_REQUIRE(patch.find("\"MasterTune\"") != std::string::npos);
    rig.SetEncoder(0, 1, 0.0f);
    rig.RunFrames(x_settleFrames);
    DOCTEST_REQUIRE(rig.LoadPatch(patch));
    rig.RunFrames(x_settleFrames);
    DOCTEST_CHECK(encoders.GetValue<SmartGridOneEncoders::Param::MasterTune>()[0]
        == doctest::Approx(0.75f).epsilon(0.0001));
    rig.ResetToDefaults();
    rig.RunFrames(x_settleFrames);
    DOCTEST_CHECK(rig.Internal().m_uiState.m_masterTuneHz.load()
        == doctest::Approx(261.6256).epsilon(0.0001));
}
