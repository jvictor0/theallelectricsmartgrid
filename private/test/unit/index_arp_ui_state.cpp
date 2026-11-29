#include "doctest.h"

#include "TheNonagonUIState.hpp"

namespace
{
struct ArpPreviewRig
{
    TheNonagonUIState m_ui;

    ArpPreviewRig()
    {
        m_ui.m_theoryOfTimeUIState.m_periodTicks[0].store(1);
        m_ui.m_indexArpUIState.m_clockSelect[0].store(0);
        m_ui.m_indexArpUIState.m_resetSelect[0].store(-1);
        m_ui.FinishPublication();
    }

    void SetRhythm(int length, unsigned bits)
    {
        auto& voice = m_ui.m_indexArpUIState.m_arpUIState[0];
        voice.m_rhythmLength.store(length);
        for (size_t slot = 0; slot < NonagonArpSettings::x_rhythmLength; ++slot)
        {
            voice.m_rhythm[slot].store((bits & (1u << slot)) != 0);
        }
    }
};
}

DOCTEST_TEST_CASE("SequencerUI: enabled arp slots share signed and wide coordinate mapping")
{
    ArpPreviewRig rig;
    rig.SetRhythm(4, 0b1010);
    auto& voice = rig.m_ui.m_indexArpUIState.m_arpUIState[0];
    voice.m_offset.store(0.0625f);
    voice.m_interval.store(0.125f);
    voice.m_pageInterval.store(0.25f);
    voice.m_min.store(-1.0f);
    voice.m_max.store(1.0f);
    rig.m_ui.Snapshot();
    const std::array<int64_t, 6> x_positions{1, 3, 5, 7, -1, 4294967297LL};
    const std::array<int64_t, 6> x_motives{0, 0, 1, 1, -1, 1073741824LL};
    const std::array<float, 6> x_choices{-0.875f, -0.625f, -0.375f, -0.125f, 0.875f, -0.875f};
    for (size_t index = 0; index < x_positions.size(); ++index)
    {
        const auto point = rig.m_ui.GetVoicePoint(x_positions[index], 0);
        DOCTEST_CHECK(point.m_motive.second == x_motives[index]);
        DOCTEST_CHECK(point.m_choiceValue == doctest::Approx(x_choices[index]));
    }

    voice.m_offset.store(0.25f);
    DOCTEST_CHECK(rig.m_ui.Changed());
    DOCTEST_CHECK(rig.m_ui.GetVoicePoint(5, 0).m_choiceValue == doctest::Approx(-0.375f));
    rig.m_ui.Snapshot();
    DOCTEST_CHECK_FALSE(rig.m_ui.Changed());
    DOCTEST_CHECK(rig.m_ui.GetVoicePoint(5, 0).m_choiceValue == doctest::Approx(0.0f));
}

DOCTEST_TEST_CASE("SequencerUI: forward arp rests hold across signed motive boundaries")
{
    ArpPreviewRig rig;
    rig.SetRhythm(5, 0b10010);
    auto& voice = rig.m_ui.m_indexArpUIState.m_arpUIState[0];
    voice.m_interval.store(0.25f);
    voice.m_pageInterval.store(0.125f);
    voice.m_max.store(1.0f);
    rig.m_ui.Snapshot();
    constexpr std::array<float, 12> x_choices =
    {0.0f, 0.0f, 0.875f, 0.875f, 0.875f, 0.125f, 0.125f, 0.0f, 0.0f, 0.0f, 0.25f, 0.25f};
    for (size_t index = 0; index < x_choices.size(); ++index)
    {
        const auto tick = static_cast<int64_t>(index) - 6;
        DOCTEST_CAPTURE(tick);
        DOCTEST_CHECK(rig.m_ui.GetVoicePoint(tick, 0).m_choiceValue == doctest::Approx(x_choices[index]));
    }

    rig.SetRhythm(2, 0b00);
    voice.m_offset.store(0.25f);
    rig.m_ui.Snapshot();
    for (int64_t tick : {-3, 0, 5})
    {
        DOCTEST_CHECK(rig.m_ui.GetVoicePoint(tick, 0).m_choiceValue == doctest::Approx(0.25f));
    }
}
