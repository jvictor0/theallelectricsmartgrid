#include "doctest.h"

#include "DeepVocoder.hpp"
#include "DeepVocoderOwnedTracking.hpp"

#include <memory>

namespace
{

void AddAtom(DeepVocoder& vocoder, float frequency, float magnitude)
{
    auto& tracker = vocoder.TrackerModel();
    tracker.m_atoms.m_entries[tracker.m_count++] =
        {frequency, std::log2(frequency), magnitude, 0.0f, {}, frequency, magnitude, DeepVocoder::x_noAtom};
}

void Track(DeepVocoder& vocoder, const DeepVocoder::Input& input,
    std::initializer_list<std::tuple<float, float, float>> peaks)
{
    auto& tracker = vocoder.TrackerModel();
    tracker.m_extraction.m_count = peaks.size();
    std::copy(peaks.begin(), peaks.end(), tracker.m_extraction.m_peaks.m_entries.begin());
    DeepVocoderOwnedTracking::Process(vocoder.m_state.m_processor.m_stream.m_vocoder, DeepVocoder::FrameHop::Input{
        DeepVocoder::ReadVoiceControls(input), input.Tracking()});
}

}

DOCTEST_TEST_CASE("DeepVocoder follows a partial within its one-semitone matching radius")
{
    for (float cents : {-90.0f, 90.0f})
    {
        auto vocoder = std::make_unique<DeepVocoder>();
        DeepVocoder::Input input;
        float frequency = 440.0f / 48000.0f;
        float nextFrequency = frequency * std::exp2f(cents / 1200.0f);
        AddAtom(*vocoder, frequency, 0.25f);
        std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[0]) = 0;

        Track(*vocoder, input, {{nextFrequency, 0.25f, 0.0f}});

        DOCTEST_REQUIRE(vocoder->TrackerModel().m_count == 1);
        DOCTEST_CHECK(std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[0]) == 0);
        const auto& atom = vocoder->TrackerModel().m_atoms.m_entries[0];
        DOCTEST_CHECK(DeepVocoder::AtomFrequency(atom) == doctest::Approx(nextFrequency));
        DOCTEST_CHECK(DeepVocoder::AtomMagnitude(atom) == doctest::Approx(0.25f));
    }
}

DOCTEST_TEST_CASE("DeepVocoder starts a new partial beyond its one-semitone matching radius")
{
    for (float cents : {-110.0f, 110.0f})
    {
        auto vocoder = std::make_unique<DeepVocoder>();
        DeepVocoder::Input input;
        float frequency = 440.0f / 48000.0f;
        float nextFrequency = frequency * std::exp2f(cents / 1200.0f);
        AddAtom(*vocoder, frequency, 0.25f);
        std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[0]) = 0;

        Track(*vocoder, input, {{nextFrequency, 0.25f, 0.0f}});

        DOCTEST_REQUIRE(vocoder->TrackerModel().m_count == 2);
        DOCTEST_REQUIRE(std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[0]) == 0);
        DOCTEST_CHECK(DeepVocoder::AtomFrequency(vocoder->TrackerModel().m_atoms.m_entries[0]) == doctest::Approx(frequency));
        DOCTEST_CHECK(DeepVocoder::AtomFrequency(vocoder->TrackerModel().m_atoms.m_entries[1]) == doctest::Approx(nextFrequency));
    }
}

DOCTEST_TEST_CASE("DeepVocoder keeps voice associations through reordering and clears pruned atoms")
{
    auto vocoder = std::make_unique<DeepVocoder>();
    auto ui = std::make_unique<DeepVocoder::UIState>();
    DeepVocoder::Input input;
    input.m_enabled = true;
    constexpr float low = 440.0f / 48000.0f;
    constexpr float high = 880.0f / 48000.0f;
    AddAtom(*vocoder, low, 0.25f);
    AddAtom(*vocoder, high, 0.5f);
    const float pitches[] = {low, high, low};
    for (size_t voice = 0; voice < 3; ++voice)
    {
        auto& control = input.m_voiceInput[voice];
        control.m_pitchCenter = pitches[voice] / DeepVocoder::x_oversample;
        control.m_gainThreshold.m_expParam = 0.01f;
        control.m_slopeUp.m_expParam = 16.0f;
        control.m_slopeDown.m_expParam = 16.0f;
        control.m_pitchRatioPre.m_expParam = 1.0f;
        DOCTEST_REQUIRE(vocoder->TransformNote(voice, input).has_value());
    }

    Track(*vocoder, input, {{low, 0.25f, 0.0f}, {high, 0.5f, 0.0f}});
    DOCTEST_REQUIRE(std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[0]) == 1);
    DOCTEST_REQUIRE(std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[1]) == 0);
    DOCTEST_REQUIRE(std::get<1>(vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[2]) == 1);
    vocoder->PopulateUIState(ui.get());
    DOCTEST_CHECK(ui->GetUsedOmega(0) == doctest::Approx(low));
    DOCTEST_CHECK(ui->GetUsedOmega(1) == doctest::Approx(high));
    DOCTEST_CHECK(ui->GetUsedOmega(2) == doctest::Approx(low));

    input.m_numAtoms = 1;
    Track(*vocoder, input, {{high, 0.5f, 0.0f}});
    DOCTEST_REQUIRE(vocoder->TrackerModel().m_count == 1);
    vocoder->PopulateUIState(ui.get());
    DOCTEST_CHECK(ui->GetUsedOmega(0) == -1.0f);
    DOCTEST_CHECK(ui->GetUsedOmega(1) == doctest::Approx(high));
    DOCTEST_CHECK(ui->GetUsedOmega(2) == -1.0f);
}

DOCTEST_TEST_CASE("DeepVocoder maps both encoder endpoints through its production capture and pitch calls")
{
    SmartGridOneContext context;
    auto encoders = std::make_unique<SmartGridOneEncoders>(&context);
    auto vocoder = std::make_unique<DeepVocoder>();
    using Param = SmartGridOneEncoders::Param;
    using Scalar = MultiChannelNumber<float, 1>;
    const auto curve = [](float minimum, float logRatio, float knob)
    {
        return Scalar::Splat(knob * logRatio).Exp2()[0] * minimum;
    };

    for (const float knob : {1.0f, 0.0f, 0.0f, 1.0f})
    {
        for (const auto param : {Param::DeepVocoderSlewUp, Param::DeepVocoderSlewDown, Param::DVGainThresh1,
                Param::DVRatio1, Param::DVSlopeDown1, Param::DVSlopeUp1})
        {
            encoders->m_encoderBankBank.m_valueCaches[0][SmartGridOneEncoders::EncoderIndex(param, 0)] =
                QuadFloat(knob, 1.0f - knob, 1.0f - knob, 1.0f - knob);
        }

        vocoder->Process(0.0f, false, *encoders);
        vocoder->ProcessPitch(*encoders, 2, true, 1.0f, 1.0f, 1.0f);
        const auto& tracking = vocoder->m_state.m_processor.m_tracking;
        const float attackMinimum = static_cast<float>(SampleTimer::SecondsToHostSamples(0.1) / DeepVocoder::x_H);
        const float decayMinimum = static_cast<float>(SampleTimer::SecondsToHostSamples(0.5) / DeepVocoder::x_H);
        DOCTEST_CHECK(tracking.m_up.m_cache.m_mapped == curve(attackMinimum, 6.643856189774725f, knob));
        DOCTEST_CHECK(tracking.m_down.m_cache.m_mapped == curve(decayMinimum, 6.906890595608519f, knob));
        const auto& [controls, selected] = vocoder->m_state.m_processor.m_stream.m_vocoder.m_voices[2];
        DOCTEST_CHECK(selected == DeepVocoder::x_noAtom);
        DOCTEST_CHECK(std::get<0>(controls) == curve(0.001f, 7.643856189774725f, knob));
        DOCTEST_CHECK(std::get<1>(controls) == curve(0.0625f, 8.0f, 1.0f - knob));
        DOCTEST_CHECK(std::get<2>(controls) == curve(0.0625f, 8.0f, knob));
        DOCTEST_CHECK(std::get<3>(controls) == curve(0.0625f, 7.0f, knob));
    }
}
