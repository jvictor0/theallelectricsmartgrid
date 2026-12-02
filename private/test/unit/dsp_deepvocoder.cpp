#include "doctest.h"

#include "DeepVocoder.hpp"
#include "DeepVocoderTracking32.hpp"

#include <memory>

namespace
{

void AddAtom(DeepVocoder& vocoder, float frequency, float magnitude)
{
    auto& tracker = vocoder.m_tracker;
    tracker.m_atoms.m_entries[tracker.m_count++] =
        {frequency, std::log2(frequency), magnitude, 0.0f, {}, frequency, magnitude, DeepVocoder::x_noAtom};
}

void Track(DeepVocoder& vocoder, const DeepVocoder::Input& input,
    std::initializer_list<std::tuple<float, float, float>> peaks)
{
    auto& tracker = vocoder.m_tracker;
    tracker.m_peakCount = peaks.size();
    std::copy(peaks.begin(), peaks.end(), tracker.m_peaks.m_entries.begin());
    DeepVocoder::AtomPositions previousToCurrent;
    DeepVocoder::TrackerView view{tracker.BorrowTracker(), previousToCurrent};
    const auto tracking = input.MakeSpectralInput().m_tracking;
    DeepVocoderTracking32::Process(view, {tracking.m_budget, tracking.m_attack, tracking.m_decay});
    vocoder.UpdateTrackedVoices(input, previousToCurrent);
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
        vocoder->m_voiceState[0].m_atomIndex = 0;

        Track(*vocoder, input, {{nextFrequency, 0.25f, 0.0f}});

        DOCTEST_REQUIRE(vocoder->m_tracker.m_count == 1);
        DOCTEST_CHECK(vocoder->m_voiceState[0].m_atomIndex == 0);
        const auto& atom = vocoder->m_tracker.m_atoms.m_entries[0];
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
        vocoder->m_voiceState[0].m_atomIndex = 0;

        Track(*vocoder, input, {{nextFrequency, 0.25f, 0.0f}});

        DOCTEST_REQUIRE(vocoder->m_tracker.m_count == 2);
        DOCTEST_REQUIRE(vocoder->m_voiceState[0].m_atomIndex == 0);
        DOCTEST_CHECK(DeepVocoder::AtomFrequency(vocoder->m_tracker.m_atoms.m_entries[0]) == doctest::Approx(frequency));
        DOCTEST_CHECK(DeepVocoder::AtomFrequency(vocoder->m_tracker.m_atoms.m_entries[1]) == doctest::Approx(nextFrequency));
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
    DOCTEST_REQUIRE(vocoder->m_voiceState[0].m_atomIndex == 1);
    DOCTEST_REQUIRE(vocoder->m_voiceState[1].m_atomIndex == 0);
    DOCTEST_REQUIRE(vocoder->m_voiceState[2].m_atomIndex == 1);
    vocoder->PopulateUIState(ui.get());
    DOCTEST_CHECK(ui->GetUsedOmega(0) == doctest::Approx(low));
    DOCTEST_CHECK(ui->GetUsedOmega(1) == doctest::Approx(high));
    DOCTEST_CHECK(ui->GetUsedOmega(2) == doctest::Approx(low));

    input.m_numAtoms = 1;
    Track(*vocoder, input, {{high, 0.5f, 0.0f}});
    DOCTEST_REQUIRE(vocoder->m_tracker.m_count == 1);
    vocoder->PopulateUIState(ui.get());
    DOCTEST_CHECK(ui->GetUsedOmega(0) == -1.0f);
    DOCTEST_CHECK(ui->GetUsedOmega(1) == doctest::Approx(high));
    DOCTEST_CHECK(ui->GetUsedOmega(2) == -1.0f);
}
