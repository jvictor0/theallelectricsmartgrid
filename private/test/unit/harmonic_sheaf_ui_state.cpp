#include "doctest.h"

#include "TheNonagonUIState.hpp"

#include <numeric>

DOCTEST_TEST_CASE("SequencerUI: the generated harmonic view keeps pitch, chooser, and timbre until refresh")
{
    using Strategy = HarmonicSheaf::SectionChoiceStrategy;
    TheNonagonUIState ui;
    ui.FinishPublication();
    for (size_t loop = 0; loop < 6; ++loop)
    {
        auto& rhythm = ui.m_theoryOfTimeUIState.m_rhythm[loop];
        rhythm.m_size.store(1);
        rhythm.m_gate[0].store(loop == 1);
    }

    using Harmonic = decltype(ui.m_generatedView.m_config.m_harmonic);
    Harmonic harmonic{};
    std::array<double, 64> volts{};
    auto& display = ui.m_lameJuisUIState.m_harmonicSheafState;
    for (size_t slice = 0; slice < volts.size(); ++slice)
    {
        HarmonicSheaf::Section section;
        section.m_high[0] = static_cast<uint8_t>(slice & 1u);
        section.m_high[1] = static_cast<uint8_t>((slice >> 1) & 1u);
        section.m_total[0] = 1;
        section.m_total[1] = 1;
        display.m_sectionState.m_sections[slice].store(section);
        volts[slice] = 0.5 * section.m_high[0] + 0.25 * section.m_high[1];
        constexpr size_t x_denominator = 1u << 20;
        const auto numerator = static_cast<size_t>(std::llround(x_denominator * std::exp2(volts[slice])));
        std::get<1>(harmonic.m_entries[slice]) = {{numerator, x_denominator}, 0, volts[slice]};
    }

    std::iota(harmonic.m_pitchOrder.begin(), harmonic.m_pitchOrder.end(), size_t{0});
    std::stable_sort(harmonic.m_pitchOrder.begin(), harmonic.m_pitchOrder.end(),
        [&](size_t a, size_t b)
        {
            return volts[a] < volts[b];
        });
    ui.PublishExactPitches(harmonic);
    for (size_t voice = 0; voice < 2; ++voice)
    {
        auto& chooser = display.m_voiceChooserState[voice];
        chooser.m_lens.store(HarmonicSheaf::Lens(0x3e));
        chooser.m_baseStrategy.store(Strategy::Lowest);
        chooser.m_strategy.store(Strategy::Closest);
        auto& arp = ui.m_indexArpUIState.m_arpUIState[voice];
        arp.m_min.store(0.4f);
        arp.m_max.store(0.4f);
    }

    ui.Snapshot();
    const auto first = ui.GetVoicePoint(0, 0).m_pitch;
    DOCTEST_REQUIRE(first.m_value == doctest::Approx(0.75f));
    DOCTEST_REQUIRE(first.m_section.Timbre(0) == doctest::Approx(1.0f));

    auto section = display.m_sectionState.m_sections[3].load();
    section.m_total[0] = 2;
    display.m_sectionState.m_sections[3].store(section);
    display.m_voiceChooserState[1].m_baseStrategy.store(Strategy::None);
    DOCTEST_CHECK(ui.Changed());
    DOCTEST_CHECK(ui.GetVoicePoint(0, 0).m_pitch.m_section.Timbre(0) == doctest::Approx(1.0f));
    DOCTEST_CHECK(ui.GetVoicePoint(0, 1).m_pitch.m_value == doctest::Approx(0.75f));

    ui.Snapshot();
    DOCTEST_CHECK_FALSE(ui.Changed());
    DOCTEST_CHECK(ui.GetVoicePoint(0, 0).m_pitch.m_section.Timbre(0) == doctest::Approx(0.5f));
    DOCTEST_CHECK(ui.GetVoicePoint(0, 1).m_pitch.m_value == doctest::Approx(0.25f));
}
