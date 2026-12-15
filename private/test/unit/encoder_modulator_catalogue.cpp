#include "doctest.h"
#include "../support/GlobalEnv.hpp"
#include "SmartGridOneEncoders.hpp"
#include "NonagonNote.hpp"
#include "../support/SynthRig.hpp"
#include "../support/HostFrames.hpp"

namespace
{
using Encoders = SmartGridOneEncoders;
using Glyph = SmartGridOne::ModulationGlyphs;
struct ExpectedSkin
{
    Glyph m_glyph;
    SmartGrid::Color m_color;
};

const ExpectedSkin x_voice[] =
{
    {Glyph::SmoothRandom, {194, 37, 127}}, {Glyph::SmoothRandom, {118, 199, 14}},
    {Glyph::SmoothRandom, {194, 37, 127}}, {Glyph::SmoothRandom, {118, 199, 14}},
    {Glyph::ADSR, {255, 198, 40}}, {Glyph::ADSR, {141, 95, 255}},
    {Glyph::LFO, {255, 18, 210}}, {Glyph::LFO, {85, 106, 0}},
    {Glyph::Sheaf, {25, 248, 186}}, {Glyph::Sheaf, {56, 61, 249}},
    {Glyph::Sheaf, {0, 253, 28}}, {Glyph::Spread, {143, 143, 143}},
    {Glyph::SubSine, {183, 0, 0}}, {Glyph::AudioOutput, {252, 196, 255}}, {Glyph::Noise, {253, 253, 253}}
};
const ExpectedSkin x_quad[] =
{
    {Glyph::SmoothRandom, {194, 37, 127}}, {Glyph::SmoothRandom, {118, 199, 14}},
    {Glyph::SmoothRandom, {194, 37, 127}}, {Glyph::SmoothRandom, {118, 199, 14}},
    {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}},
    {Glyph::LFO, {255, 18, 210}}, {Glyph::LFO, {85, 106, 0}},
    {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}},
    {Glyph::Spread, {143, 143, 143}}, {Glyph::None, {0, 0, 0}},
    {Glyph::None, {0, 0, 0}}, {Glyph::Noise, {253, 253, 253}}
};
const ExpectedSkin x_global[] =
{
    {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}},
    {Glyph::SmoothRandom, {194, 37, 127}}, {Glyph::SmoothRandom, {118, 199, 14}},
    {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}},
    {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}},
    {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}}, {Glyph::None, {0, 0, 0}},
    {Glyph::None, {0, 0, 0}}, {Glyph::Noise, {253, 253, 253}}
};
}

DOCTEST_TEST_CASE("encoder visualizers: published identity follows mode navigation nested depths and reset")
{
    GlobalEnv::ResetPerTest();
    SmartGridOneContext context;
    Encoders encoders(&context);
    EncoderBankUIState ui;
    using Type = SmartGrid::BankedEncoderCell::EncoderType;
    for (int mode = 0; mode < 5; ++mode)
    {
        DOCTEST_CAPTURE(mode);
        if (mode < 3)
        {
            encoders.SetTrack(mode);
            encoders.SelectBank(Encoders::Bank::Source);
        }
        else
        {
            encoders.SelectBank(mode == 3 ? Encoders::Bank::Delay : Encoders::Bank::Mastering);
        }

        auto& banks = encoders.m_encoderBankBank;
        auto& bank = banks.m_banks[banks.m_selectedBank];
        SmartGrid::BankedEncoderCell* base = nullptr;
        int baseX = 0;
        int baseY = 0;
        for (int x = 0; x < 4 && !base; ++x)
        {
            for (int y = 0; y < 4 && !base; ++y)
            {
                auto* candidate = bank.GetBase(x, y);
                if (candidate && candidate->m_connected)
                {
                    base = candidate;
                    baseX = x;
                    baseY = y;
                }
            }
        }

        DOCTEST_REQUIRE(base != nullptr);
        bank.HandlePress(baseX, baseY);
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK(ui.GetMode(3, 3) == static_cast<Encoders::BankMode>(mode));
        DOCTEST_CHECK(ui.GetEncoderType(3, 3) == Type::BaseParam);
        for (int index = 0; index < 15; ++index)
        {
            DOCTEST_CHECK(ui.GetEncoderType(index % 4, index / 4) == Type::ModulatorAmount);
            DOCTEST_CHECK(ui.GetIndex(index % 4, index / 4) == index);
        }

        const int source = mode == 4 ? 2 : 6;
        bank.HandlePress(source % 4, source / 4);
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK(ui.GetEncoderType(3, 3) == Type::ModulatorAmount);
        DOCTEST_CHECK(ui.GetIndex(3, 3) == source);
        context.m_sceneManager.m_shift = true;
        bank.HandlePress(3, 3);
        context.m_sceneManager.m_shift = false;
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK(ui.GetConnected(3, 3));
        DOCTEST_CHECK(ui.GetIndex(3, 3) == source);
        DOCTEST_CHECK(ui.GetEncoderType(0, 0) == Type::ModulatorAmount);
        DOCTEST_CHECK(ui.GetIndex(0, 0) == 0);

        bank.HandlePress(3, 3);
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK(ui.GetEncoderType(baseX, baseY) == Type::BaseParam);
        DOCTEST_CHECK(ui.GetIndex(baseX, baseY) == base->m_index);

        base->m_modulators.AddGesture(base, 0);
        auto* gesture = base->m_modulators.m_gestures[0].get();
        bank.SetVisible(baseX, baseY, gesture);
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK(ui.GetEncoderType(baseX, baseY) == Type::GestureParam);
        DOCTEST_CHECK(ui.GetIndex(baseX, baseY) == 0);
        bank.SetVisible(baseX, baseY, nullptr);
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK_FALSE(ui.GetConnected(baseX, baseY));
        DOCTEST_CHECK(ui.GetIndex(baseX, baseY) == -1);
        DOCTEST_CHECK(ui.GetEncoderType(baseX, baseY) == Type::BaseParam);
        bank.SetVisible(baseX, baseY, base);
    }
}

DOCTEST_TEST_CASE("encoder visualizers: Sheafy UI publishes held outputs including unison instead of pending choices")
{
    synthrig::SynthRig rig;
    rig.RunFrames(1);
    auto& nonagon = rig.Internal().m_nonagon;
    auto& engine = nonagon.m_nonagon;
    engine.Sequence().m_packet.m_change.m_present = true;
    engine.Sequence().m_packet.m_change.m_value.m_noteStarted = 0x1ffu;
    for (size_t trio = 0; trio < 3; ++trio)
    {
        nonagon.m_state.m_trigLogic.m_unisonMaster[trio] = trio == 0 ? 1 : -1;
        for (size_t voice = 0; voice < 3; ++voice)
        {
            auto& held = engine.Sequence().m_core.m_heldNote[trio * 3 + voice];
            auto& section = held.m_pitch.m_selectedSection;
            const size_t source = trio == 0 ? 1 : voice;
            for (size_t axis = 0; axis < 3; ++axis)
            {
                section.m_high[axis] = static_cast<uint8_t>((source + axis) % 4);
                section.m_total[axis] = 4;
            }

            const size_t index = trio * 3 + voice;
            const auto note = NonagonNote::EvaluateFields(held);
            engine.m_output.m_voltPerOct[index] = static_cast<float>(note.m_volts);
            for (size_t axis = 0; axis < 3; ++axis)
            {
                engine.m_output.m_extraTimbre[index][axis] = static_cast<float>(note.m_timbre[axis]);
            }

            engine.SetVoiceTrigger(index, true);
        }
    }

    engine.PublishOutputs();
    auto& ui = rig.UIState().m_nonagonUIState;
    const float expected[3][3] = {{0, 0.25f, 0.5f}, {0.25f, 0.5f, 0.75f}, {0.5f, 0.75f, 0}};
    for (int publication = 0; publication < 2; ++publication)
    {
        nonagon.PopulateUIState();
        for (size_t voice = 0; voice < 9; ++voice)
        {
            for (size_t axis = 0; axis < 3; ++axis)
            {
                DOCTEST_CHECK(ui.m_extraTimbre[voice][axis].load() == expected[voice < 3 ? 1 : voice % 3][axis]);
            }

            engine.SetVoiceTrigger(voice, false);
            std::get<0>(engine.Sequence().m_core.m_logic.m_snd.m_entries[voice]) = {};
        }

        engine.Sequence().m_packet.m_change.m_present = false;
        engine.PublishOutputs();
    }
}

DOCTEST_TEST_CASE("modulator catalogue: every mode presents preserved sources and empty slots")
{
    const ExpectedSkin* expected[] = {x_voice, x_voice, x_voice, x_quad, x_global};
    for (size_t mode = 0; mode < 5; ++mode)
    {
        for (size_t index = 0; index < 15; ++index)
        {
            DOCTEST_CAPTURE(mode);
            DOCTEST_CAPTURE(index);
            auto skin = Encoders::GetModulatorSkin(index, static_cast<Encoders::BankMode>(mode));
            DOCTEST_CHECK(skin.m_glyph == expected[mode][index].m_glyph);
            DOCTEST_CHECK(skin.m_color == expected[mode][index].m_color);
        }
    }
}

DOCTEST_TEST_CASE("modulator catalogue: page groups share the fixed palette and short random names")
{
    using namespace SmartGridOneModulators;
    const SmartGrid::Color x_slotColors[] =
    {
        {255, 0, 71}, {0, 219, 255}, {194, 37, 127}, {118, 199, 14},
        {255, 198, 40}, {141, 95, 255}, {255, 18, 210}, {85, 106, 0},
        {25, 248, 186}, {56, 61, 249}, {0, 253, 28}, {143, 143, 143},
        {183, 0, 0}, {252, 196, 255}, {253, 253, 253}
    };

    for (size_t group = 0; group < x_numGroups; ++group)
    {
        DOCTEST_CAPTURE(group);
        const auto first = GetSkin(static_cast<Group>(group), 2);
        const auto second = GetSkin(static_cast<Group>(group), 3);
        DOCTEST_CHECK(std::string(first.m_shortName) == "RND1");
        DOCTEST_CHECK(std::string(second.m_shortName) == "RND2");
        for (size_t slot = 0; slot < x_numSlots; ++slot)
        {
            DOCTEST_CAPTURE(slot);
            const auto skin = GetSkin(static_cast<Group>(group), slot);
            if (x_groups[group][slot] == Source::NumSources)
            {
                DOCTEST_CHECK(skin.m_color == SmartGrid::Color::Off);
                DOCTEST_CHECK(skin.m_glyph == Glyph::None);
            }
            else
            {
                DOCTEST_CHECK(skin.m_color == x_slotColors[slot]);
                if (slot >= 8 && slot <= 10)
                {
                    DOCTEST_CHECK(skin.m_color == TheNonagonSmartGrid::EquationColor(slot - 8));
                }
            }
        }
    }
}

DOCTEST_TEST_CASE("modulator catalogue: mixer followers and audio use distinct role glyphs")
{
    using namespace SmartGridOneModulators;
    const size_t x_slots[] = {0, 1, 4, 5, 12, 13};
    const Glyph x_expected[] = {Glyph::VU, Glyph::AudioSend, Glyph::VU, Glyph::Wet, Glyph::VU, Glyph::AudioOutput};
    for (Group group : {Group::QuadDelay, Group::QuadReverb, Group::QuadPartialMachine})
    {
        for (size_t i = 0; i < 6; ++i)
        {
            DOCTEST_CAPTURE(group);
            DOCTEST_CAPTURE(i);
            DOCTEST_CHECK(GetSkin(group, x_slots[i]).m_glyph == x_expected[i]);
        }
    }

    DOCTEST_CHECK(GetSkin(Group::QuadLFO, 12).m_glyph == Glyph::VU);
    DOCTEST_CHECK(GetSkin(Group::QuadLFO, 13).m_glyph == Glyph::AudioOutput);
}

DOCTEST_TEST_CASE("modulator catalogue: legacy global empty depths survive patch load and UI processing")
{
    for (size_t index : {6, 7, 11})
    {
        GlobalEnv::ResetPerTest();
        SmartGridOneContext context;
        Encoders encoders(&context);
        encoders.SelectBank(Encoders::Bank::Mastering);
        auto& bank = encoders.m_encoderBankBank.m_banks[static_cast<size_t>(Encoders::Bank::Mastering)];
        auto* cell = bank.GetBase(3, 0);
        DOCTEST_REQUIRE(cell != nullptr);
        cell->SetValue(0.2f, true);
        cell->FillModulators(&context);
        cell->m_modulators.m_modulators[index].get()->SetValue(1.0f, true);
        JsonArena arena(JsonArena::kDefaultCapacity);
        JSON saved = encoders.ToJSON(arena);
        encoders.RevertToDefault(true);
        encoders.FromJSON(saved);
        const size_t samples = hostframes::SamplesToHostFrameEnd(SmartGrid::TickDistributor::x_maxSamplesToDistribute);
        for (size_t sample = 0; sample < samples; ++sample)
        {
            SampleTimer::IncrementSample();
            encoders.Process();
        }

        DOCTEST_REQUIRE(cell->m_modulators.m_modulators[index].get() != nullptr);
        DOCTEST_CHECK(cell->m_modulators.m_modulators[index].get()->m_values[0] == 1.0f);
        bank.MakeSelection(3, 0, cell);
        auto* depth = cell->m_modulators.m_modulators[index].get();
        DOCTEST_CHECK(bank.GetVisible(index % 4, index / 4) == depth);
        DOCTEST_CHECK(depth->GetSharedEncoderState() == cell->GetSharedEncoderState());
        // Inject at the group boundary: these legacy slots have no source.
        //
        auto& sources = encoders.GetModulatorValues(SmartGridOneModulators::Group::Global);
        sources.m_value[index][0] = 0.8f;
        sources.m_hostValue[index][0] = 0.8f;
        cell->SetStateRecursive();
        cell->SetModulatorsAffecting();
        cell->Compute(false);
        const size_t frameSamples = hostframes::SamplesToHostFrameEnd(SmartGrid::TickDistributor::x_maxSamplesToDistribute);
        for (size_t sample = 0; sample < frameSamples; ++sample)
        {
            SampleTimer::IncrementSample();
            encoders.Process();
        }

        EncoderBankUIState ui;
        encoders.PopulateUIState(&ui);
        DOCTEST_CHECK(ui.GetConnected(index % 4, index / 4));
        DOCTEST_CHECK(ui.GetModulationGlyph(index % 4, index / 4, index) == Glyph::None);
        DOCTEST_CHECK(ui.GetModulationGlyphColor(index % 4, index / 4, index) == SmartGrid::Color(0, 0, 0));
        DOCTEST_CHECK(std::isfinite(cell->GetValue(0)));
        DOCTEST_CHECK(cell->GetValue(0) == doctest::Approx(0.8f));
        DOCTEST_CHECK(bank.GetVisible(index % 4, index / 4) == depth);
        auto skin = Encoders::GetModulatorSkin(index, Encoders::BankMode::Global);
        DOCTEST_CHECK(skin.m_color == SmartGrid::Color(0, 0, 0));
        DOCTEST_CHECK(skin.m_glyph == Glyph::None);
    }
}

DOCTEST_TEST_CASE("modulator catalogue: DSP sources retain numeric destinations and amplitudes")
{
    synthrig::SynthRig rig;
    auto& synth = rig.Internal().m_squiggleBoy;
    SquiggleBoyWithEncoderBank::Input input;
    for (size_t voice = 0; voice < 9; ++voice)
    {
        auto& source = synth.m_tracks[voice / 3];
        const size_t lane = voice % 3;
        const float offset = 0.01f * static_cast<float>(voice);
        source.m_amp.m_modulationAHD.Voice(lane).m_standalone.m_rawOutput = 0.11f + offset;
        source.m_amp.m_ahd.Voice(lane).m_standalone.m_rawOutput = 0.22f + offset;
        source.m_amp.m_modulationAHD.Observation(lane).m_amplitude = 0.33f + offset;
        source.m_amp.m_ahd.Observation(lane).m_amplitude = 0.44f + offset;
        for (size_t lfo = 0; lfo < 2; ++lfo)
        {
            source.m_squiggleLFO[lfo].m_state.m_processor.m_core.m_rawOutput[lane] = 0.51f + 0.1f * lfo + offset;
            source.m_squiggleLFO[lfo].m_state.m_amplitude[lane] = 0.71f + 0.1f * lfo + offset;
        }

        for (size_t sheaf = 0; sheaf < 3; ++sheaf)
        {
            input.m_sheafyModulators[voice][sheaf] = 0.12f + 0.1f * sheaf + offset;
        }

        for (size_t random = 0; random < 4; ++random)
        {
            source.m_gangedRandomLFO[random].m_output[lane] = 0.13f + 0.1f * random + offset;
        }
    }

    synth.SetVoiceModulators(input, SampleTimer::IsHostFrame());
    synth.m_encoders.GetModulatorManager().Gather();
    for (size_t voice = 0; voice < 9; ++voice)
    {
        const auto& values = synth.m_encoders.GetModulatorValues(SmartGridOneModulators::GetGroup(Encoders::Param::Harmonics1, voice / 3));
        const size_t channel = voice % 3;
        const float offset = 0.01f * static_cast<float>(voice);
        DOCTEST_CHECK(values.m_value[4][channel] == doctest::Approx(0.11f + offset));
        DOCTEST_CHECK(values.m_value[5][channel] == doctest::Approx(0.22f + offset));
        DOCTEST_CHECK(values.m_amplitude[4][channel] == doctest::Approx(0.33f + offset));
        DOCTEST_CHECK(values.m_amplitude[5][channel] == doctest::Approx(0.44f + offset));
        for (size_t lfo = 0; lfo < 2; ++lfo)
        {
            DOCTEST_CHECK(values.m_value[6 + lfo][channel] == doctest::Approx(0.51f + 0.1f * lfo + offset));
            DOCTEST_CHECK(values.m_amplitude[6 + lfo][channel] == doctest::Approx(0.71f + 0.1f * lfo + offset));
        }

        for (size_t sheaf = 0; sheaf < 3; ++sheaf)
        {
            DOCTEST_CHECK(values.m_value[8 + sheaf][channel] == doctest::Approx(0.12f + 0.1f * sheaf + offset));
        }

        for (size_t random = 0; random < 4; ++random)
        {
            DOCTEST_CHECK(values.m_value[random][channel] == doctest::Approx(
                random < 2 ? 0.0f : 0.13f + 0.1f * (random - 2) + offset));
        }

        DOCTEST_CHECK(values.m_value[11][channel] == doctest::Approx(0.5f * channel));
    }

    for (size_t channel = 0; channel < 4; ++channel)
    {
        for (size_t lfo = 0; lfo < 2; ++lfo)
        {
            synth.m_quadSquiggleLFO[lfo].m_state.m_processor.m_core.m_rawOutput[channel] = 0.15f + 0.1f * channel + 0.2f * lfo;
            synth.m_quadSquiggleLFO[lfo].m_state.m_amplitude[channel] = 0.25f + 0.1f * channel + 0.2f * lfo;
        }
    }

    synth.SetQuadModulators(SampleTimer::IsHostFrame());
    synth.m_encoders.GetModulatorManager().Gather();
    const auto& quad = synth.m_encoders.GetModulatorValues(SmartGridOneModulators::Group::QuadDelay);
    for (size_t channel = 0; channel < 4; ++channel)
    {
        DOCTEST_CHECK(quad.m_value[4][channel] == 0.0f);
        DOCTEST_CHECK(quad.m_value[5][channel] == 0.5f);
        for (size_t lfo = 0; lfo < 2; ++lfo)
        {
            DOCTEST_CHECK(quad.m_value[6 + lfo][channel] == doctest::Approx(0.15f + 0.1f * channel + 0.2f * lfo));
            DOCTEST_CHECK(quad.m_amplitude[6 + lfo][channel] == doctest::Approx(0.25f + 0.1f * channel + 0.2f * lfo));
        }

        DOCTEST_CHECK(quad.m_value[11][channel] == doctest::Approx(static_cast<float>(channel) / 3));
    }

    synth.m_globalGangedRandomLFO[0].m_output[0] = 0.23f;
    synth.m_globalGangedRandomLFO[1].m_output[0] = 0.67f;
    synth.SetGlobalModulators(SampleTimer::IsHostFrame());
    synth.m_encoders.GetModulatorManager().Gather();
    const auto& global = synth.m_encoders.GetModulatorValues(SmartGridOneModulators::Group::Global);
    DOCTEST_CHECK(global.m_value[2][0] == doctest::Approx(0.23f));
    DOCTEST_CHECK(global.m_value[3][0] == doctest::Approx(0.67f));
}
