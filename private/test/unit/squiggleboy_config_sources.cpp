#include "doctest.h"

#include "../support/SynthRig.hpp"

DOCTEST_TEST_CASE("SquiggleBoy config navigates and dispatches only the selected row")
{
    using Grid = SquiggleBoyConfigGrid;
    using Position = SourceMixer::MonitorPosition;

    synthrig::SynthRig rig;
    auto& grid = rig.Internal().m_configGrid;
    auto& synth = rig.Internal().m_squiggleBoy;
    DOCTEST_CHECK(grid.GetRow() == Grid::Row::SourceMachine);
    DOCTEST_CHECK(grid.Get(0, 0)->GetColor() == SmartGrid::Color::Off);
    DOCTEST_CHECK(grid.Get(4, 0) == nullptr);

    grid.Get(6, 7)->OnPress(127);
    DOCTEST_CHECK(grid.GetRow() == Grid::Row::FilterMachine);
    grid.Get(7, 7)->OnPress(127);
    const size_t trio = static_cast<size_t>(grid.ActiveTrio());
    for (size_t voice = 0; voice < TheNonagonInternal::x_voicesPerTrio; ++voice)
    {
        const auto& config = synth.m_voiceConfig[trio * TheNonagonInternal::x_voicesPerTrio + voice];
        DOCTEST_CHECK(config.m_filterMachine == VoiceMachine::FilterMachine::SVF2Pole);
        DOCTEST_CHECK(config.m_sourceMachine == VoiceMachine::SourceMachine::DualWaveShapingVCO);
    }

    grid.Get(5, 7)->OnPress(127);
    DOCTEST_CHECK(synth.m_voiceConfig[trio * TheNonagonInternal::x_voicesPerTrio].m_filterMachine
        == VoiceMachine::FilterMachine::NaiveReuppingLadder);
    grid.Get(6, 7)->OnPress(127);
    DOCTEST_CHECK(grid.GetRow() == Grid::Row::InputConfig);
    rig.RunSamples(1);
    for (size_t input = 0; input < SourceMixer::x_numSources; ++input)
    {
        DOCTEST_CHECK(synth.m_sourceMixerState.m_sources[input].m_monitorPosition == Position::Muted);
        DOCTEST_CHECK_FALSE(synth.m_mixerState.m_externals[input].m_monitor);
    }

    grid.Get(1, 2)->OnPress(127);
    DOCTEST_CHECK(synth.m_sourceMixerState.m_sources[1].m_monitorPosition == Position::FrontRight);
    DOCTEST_CHECK(grid.Get(1, 2)->GetColor() == SourceMixer::GetColor(1));
    DOCTEST_CHECK(grid.Get(1, 0)->GetColor() == SourceMixer::GetColor(1).Dim());
    rig.RunSamples(1);
    DOCTEST_CHECK(synth.m_mixerState.m_externals[1].m_monitor);
    DOCTEST_CHECK(synth.m_mixerState.m_externals[1].m_x[0] == 1);
    DOCTEST_CHECK(synth.m_mixerState.m_externals[1].m_y[0] == 1);

    grid.Get(1, 2)->OnPress(127);
    DOCTEST_CHECK(synth.m_sourceMixerState.m_sources[1].m_monitorPosition == Position::Muted);
    for (int position = 0; position < 5; ++position)
    {
        DOCTEST_CHECK(grid.Get(1, position)->GetColor() == SourceMixer::GetColor(1).Dim());
    }

    rig.RunSamples(1);
    DOCTEST_CHECK_FALSE(synth.m_mixerState.m_externals[1].m_monitor);
    DOCTEST_CHECK_FALSE(synth.m_mixerState.m_externals[0].m_monitor);

    grid.Get(6, 7)->OnPress(127);
    DOCTEST_CHECK(grid.GetRow() == Grid::Row::DeepVocoderConfig);
    DOCTEST_CHECK(grid.Get(1, 1)->GetColor() == SmartGrid::Color::Off);
    grid.Get(1, 0)->OnPress(127);
    DOCTEST_CHECK(synth.m_sourceMixerState.m_deepVocoderSend[1]);
    DOCTEST_CHECK(synth.m_sourceMixerState.m_sources[1].m_monitorPosition == Position::Muted);
    grid.Get(6, 6)->OnPress(127);
    DOCTEST_CHECK(grid.GetRow() == Grid::Row::InputConfig);
}

DOCTEST_TEST_CASE("SquiggleBoy Thru assigns one input per voice and saves assignments per trio")
{
    synthrig::SynthRig rig;
    auto& internal = rig.Internal();
    auto& grid = internal.m_configGrid;
    auto& synth = internal.m_squiggleBoy;
    const size_t trio = static_cast<size_t>(grid.ActiveTrio());
    grid.Get(7, 7)->OnPress(127);
    auto& thru = synth.m_tracks[trio].m_source.m_thru;
    DOCTEST_CHECK(grid.Get(2, 1)->GetColor() == SourceMixer::GetColor(1).Dim());
    DOCTEST_CHECK(grid.Get(3, 1)->GetColor() == SmartGrid::Color::Off);
    grid.Get(2, 1)->OnPress(127);
    grid.Get(2, 3)->OnPress(127);
    DOCTEST_CHECK(thru.m_inputs[2] == 3);
    DOCTEST_CHECK(grid.Get(2, 1)->GetColor() == SourceMixer::GetColor(1).Dim());
    DOCTEST_CHECK(grid.Get(2, 3)->GetColor() == SourceMixer::GetColor(3));
    grid.Get(2, 3)->OnPress(127);
    DOCTEST_CHECK(thru.m_inputs[2] == thru.x_unassigned);
    grid.Get(2, 2)->OnPress(127);
    grid.Get(6, 7)->OnPress(127);
    grid.Get(6, 7)->OnPress(127);
    grid.Get(0, 3)->OnPress(127);

    JsonArena arena(JsonArena::kDefaultCapacity);
    const JSON patch = internal.ToJSON(arena);
    grid.Navigate(SquiggleBoyConfigGrid::Direction::Up);
    grid.Navigate(SquiggleBoyConfigGrid::Direction::Up);
    grid.Get(2, 2)->OnPress(127);
    internal.FromJSON(patch, true);
    DOCTEST_CHECK(thru.m_inputs[2] == 2);
    DOCTEST_CHECK(synth.m_tracks[(trio + 1) % 3].m_source.m_thru.m_inputs[2] == thru.x_unassigned);
    DOCTEST_CHECK(synth.m_sourceMixerState.m_sources[0].m_monitorPosition == SourceMixer::MonitorPosition::RearLeft);
    synth.m_sourceMixer.m_sources[2].m_output[0] = 0.125f;
    DOCTEST_CHECK(thru.GetSample(&synth.m_sourceMixer, 2) == 0.125f);
    rig.ResetToDefaults();
    DOCTEST_CHECK(synth.m_sourceMixerState.m_sources[0].m_monitorPosition == SourceMixer::MonitorPosition::Muted);
}

DOCTEST_TEST_CASE("SquiggleBoy source gain uses the full knob travel from silence to unity")
{
    synthrig::SynthRig rig;
    auto& squiggleBoy = rig.Internal().m_squiggleBoy;
    squiggleBoy.m_encoders.SelectBank(SmartGridOneEncoders::Bank::Inputs);

    struct GainSetting
    {
        float m_knob;
        float m_gain;
    };

    static constexpr GainSetting x_settings[] =
    {
        {0.0f, 0.0f},
        {0.25f, 0.09739898f},
        {0.5f, 0.26120387f},
        {0.75f, 0.53668976f},
        {1.0f, 1.0f},
        {0.0f, 0.0f},
    };

    for (const GainSetting& setting : x_settings)
    {
        for (size_t source = 0; source < SourceMixer::x_numSources; ++source)
        {
            rig.SetEncoder(static_cast<int>(source), 3, setting.m_knob);
        }

        // Allow queued input delivery and encoder smoothing to settle.
        //
        rig.RunFrames(2);
        rig.RunHostFrames(SmartGrid::TickDistributor::x_maxSamplesToDistribute);
        for (size_t source = 0; source < SourceMixer::x_numSources; ++source)
        {
            DOCTEST_CAPTURE(source);
            DOCTEST_CAPTURE(setting.m_knob);
            float gain = squiggleBoy.m_sourceMixer.m_state.m_processor.m_sources[source].m_state.m_strip.m_gain.m_mapped;
            DOCTEST_CHECK(gain == doctest::Approx(setting.m_gain).epsilon(0.0001).scale(1.0));
        }
    }
}
