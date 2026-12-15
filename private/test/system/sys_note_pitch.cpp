#include "doctest.h"
#include "support/SynthRig.hpp"

#include <cmath>

DOCTEST_TEST_CASE("SynthRig: bypassed vocoder hands the current note to the synth before an FFT hop")
{
    synthrig::SynthRig rig;
    auto& internal = rig.Internal();
    auto& nonagon = internal.m_nonagon.m_nonagon;
    auto& vocoder = internal.m_squiggleBoy.m_deepVocoder;
    constexpr size_t x_voice = 6;

    struct Note
    {
        float m_pitch;
        float m_expectedHz;
        int m_octave;
        size_t m_samplesAfter;
    };

    const Note notes[] =
    {
        {0.0f, 261.625565f, 0, DeepVocoder::x_H},
        {0.5f, 369.994423f, 0, 1},
        {1.0f, 523.251131f, 1, 0},
        {0.25f, 311.126984f, -1, 0}
    };
    for (const auto& note : notes)
    {
        DOCTEST_CAPTURE(note.m_pitch);
        internal.m_nonagon.m_state.m_trioOctaveSwitchesInput.m_octave[2] = note.m_octave;
        nonagon.m_output.m_voltPerOct[x_voice] = note.m_pitch;
        nonagon.SetVoiceTrigger(x_voice, true);

        internal.SetSquiggleBoyInputs();

        DOCTEST_CHECK(nonagon.m_envelopes.Triggered(x_voice));
        DOCTEST_CHECK(internal.m_squiggleBoy.m_deepVocoder.BaseFrequency(x_voice) * static_cast<float>(SampleTimer::x_sampleRate)
            == doctest::Approx(note.m_expectedHz));
        for (size_t sample = 0; sample < note.m_samplesAfter; ++sample)
        {
            vocoder.Process(0.0f, false);
        }
    }
}

DOCTEST_TEST_CASE("SynthRig: enabled vocoder selects partials with the current note and ratios before an FFT hop")
{
    synthrig::SynthRig rig;
    auto& internal = rig.Internal();
    auto& nonagon = internal.m_nonagon.m_nonagon;
    auto& vocoder = internal.m_squiggleBoy.m_deepVocoder;
    constexpr size_t x_voice = 6;
    using Param = SmartGridOneEncoders::Param;
    auto& encoders = internal.m_squiggleBoy.m_encoders;
    auto& cache = encoders.m_encoderBankBank.m_valueCaches[0];
    encoders.m_values = cache.data();
    const auto setKnob = [&](Param param, float normalized)
    {
        cache[SmartGridOneEncoders::EncoderIndex(param, 0)] = QuadFloat::Splat(normalized);
    };

    setKnob(Param::DVGainThresh3, std::log2(0.1f / 0.001f) / std::log2(0.2f / 0.001f));
    setKnob(Param::DVSlopeUp3, 0.0f);
    setKnob(Param::DVSlopeDown3, 1.0f);
    vocoder.Process(0.0f, true);
    for (float hz : {261.625565f, 523.251131f})
    {
        float frequency = static_cast<float>(SampleTimer::HzToCycPerHostSamp(hz));
        auto& tracker = vocoder.TrackerModel();
        tracker.m_atoms.m_entries[tracker.m_count++] =
            {frequency, std::log2(frequency), 0.15f, 0.0f, {}, frequency, 0.15f, DeepVocoder::x_noAtom};
    }

    struct Note
    {
        float m_pitch;
        float m_ratioPre;
        int m_octave;
        float m_expectedHz;
    };

    const Note notes[] =
    {
        {0.0f, 1.0f, 0, 261.625565f},
        {1.0f, 1.0f, 0, 523.251131f},
        {0.0f, 2.0f, 0, 523.251131f},
        {1.0f, 2.0f, 1, 1046.502262f}
    };
    for (const auto& note : notes)
    {
        DOCTEST_CAPTURE(note.m_pitch);
        DOCTEST_CAPTURE(note.m_ratioPre);
        DOCTEST_CAPTURE(note.m_octave);
        setKnob(Param::DVRatio3, std::log2(note.m_ratioPre * 16.0f) / 7.0f);
        internal.m_nonagon.m_state.m_trioOctaveSwitchesInput.m_octave[2] = note.m_octave;
        nonagon.m_output.m_voltPerOct[x_voice] = note.m_pitch;
        nonagon.SetVoiceTrigger(x_voice, true);

        internal.SetSquiggleBoyInputs();

        DOCTEST_CHECK(nonagon.m_envelopes.Triggered(x_voice));
        DOCTEST_CHECK(internal.m_squiggleBoy.m_deepVocoder.BaseFrequency(x_voice) * static_cast<float>(SampleTimer::x_sampleRate)
            == doctest::Approx(note.m_expectedHz));
    }

    setKnob(Param::DVGainThresh3, 1.0f);
    nonagon.SetVoiceTrigger(x_voice, true);
    internal.SetSquiggleBoyInputs();
    DOCTEST_CHECK_FALSE(nonagon.m_envelopes.Triggered(x_voice));
    DOCTEST_CHECK(internal.m_squiggleBoy.m_deepVocoder.BaseFrequency(x_voice) * static_cast<float>(SampleTimer::x_sampleRate)
        == doctest::Approx(1046.502262f));
}

DOCTEST_TEST_CASE("SynthRig: enabled vocoder without partials suppresses the note and preserves the synth target")
{
    synthrig::SynthRig rig;
    auto& internal = rig.Internal();
    auto& nonagon = internal.m_nonagon.m_nonagon;
    constexpr size_t x_voice = 6;
    internal.m_squiggleBoy.m_deepVocoder.Process(0.0f, true);
    internal.m_squiggleBoy.m_deepVocoder.BaseFrequency(x_voice) = static_cast<float>(SampleTimer::HzToCycPerSamp(440.0));
    nonagon.m_output.m_voltPerOct[x_voice] = 1.0f;
    nonagon.SetVoiceTrigger(x_voice, true);

    internal.SetSquiggleBoyInputs();

    DOCTEST_CHECK_FALSE(nonagon.m_envelopes.Triggered(x_voice));
    DOCTEST_CHECK(internal.m_squiggleBoy.m_deepVocoder.BaseFrequency(x_voice) * static_cast<float>(SampleTimer::x_sampleRate)
        == doctest::Approx(440.0f));
}
