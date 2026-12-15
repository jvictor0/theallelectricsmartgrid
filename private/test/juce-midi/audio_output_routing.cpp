#include "doctest.h"
#include "NonagonWrapper.hpp"
#include "support/GlobalEnv.hpp"
#include "support/TempDir.hpp"

DOCTEST_TEST_CASE("audio output routing duplicates stereo only when outputs 3 and 4 are active")
{
    bool stereo = true;
    DOCTEST_SUBCASE("stereo")
    {
    }

    DOCTEST_SUBCASE("quad")
    {
        stereo = false;
    }

    for (const auto& layout : {std::pair{0, 1}, {0, 2}, {4, 2}, {4, 3}, {0, 4}, {0, 5}, {0, 7}})
    {
        const int numInputs = layout.first;
        const int numOutputs = layout.second;
        DOCTEST_CAPTURE(stereo);
        DOCTEST_CAPTURE(numInputs);
        DOCTEST_CAPTURE(numOutputs);
        GlobalEnv::ResetPerTest();
        synthrig::TempDir directory;
        DOCTEST_REQUIRE(directory.Valid());
        auto app = std::make_unique<NonagonWrapper>();
        app->SetRecordingDirectory(directory.String().c_str());
        app->PrepareToPlay(512, 48000);

        // Pan two sources apart and seed distinct filter states so they ring
        // out differently without any audio input.
        //
        auto& synth = app->m_internal.m_squiggleBoy;
        synth.m_sourceMixerState.m_sources[0].m_monitorPosition = SourceMixer::MonitorPosition::FrontLeft;
        synth.m_sourceMixerState.m_sources[1].m_monitorPosition = SourceMixer::MonitorPosition::FrontRight;
        synth.m_sourceMixer.m_state.m_processor.m_sources[0].m_state.m_strip.m_lowPass.m_ic2[0] = 0.25f;
        synth.m_sourceMixer.m_state.m_processor.m_sources[1].m_state.m_strip.m_lowPass.m_ic2[0] = -0.5f;

        const int numChannels = std::max(numInputs, numOutputs);
        juce::AudioBuffer<float> buffer(numChannels, 3);
        for (int channel = 0; channel < numChannels; ++channel)
        {
            for (int sample = 0; sample < 3; ++sample)
            {
                buffer.setSample(channel, sample, 0.75f);
            }
        }

        const juce::AudioSourceChannelInfo block(&buffer, 1, 1);
        const NonagonWrapper::IOInfo io{numInputs, numOutputs, std::min(numOutputs, stereo ? 2 : 4), stereo};
        app->Process(block, io);
        const auto& output = app->m_internal.m_output;
        DOCTEST_REQUIRE(output.m_stereoOutput[0] != 0.0f);
        DOCTEST_REQUIRE(output.m_stereoOutput[1] != 0.0f);
        DOCTEST_REQUIRE(output.m_stereoOutput[0] != output.m_stereoOutput[1]);

        float expected[7] = {};
        if (stereo)
        {
            expected[0] = output.m_stereoOutput[0];
            expected[1] = output.m_stereoOutput[1];
            if (numOutputs >= 4)
            {
                expected[2] = output.m_stereoOutput[0];
                expected[3] = output.m_stereoOutput[1];
            }
        }
        else
        {
            for (int channel = 0; channel < std::min(numOutputs, 4); ++channel)
            {
                expected[channel] = output.m_output[channel];
            }

            if (numOutputs >= 7)
            {
                expected[5] = output.m_stereoOutput[0];
                expected[6] = output.m_stereoOutput[1];
            }
        }

        if (numOutputs > 4)
        {
            expected[4] = output.m_sub;
        }

        for (int channel = 0; channel < numChannels; ++channel)
        {
            DOCTEST_CHECK(buffer.getSample(channel, 0) == 0.75f);
            DOCTEST_CHECK(buffer.getSample(channel, 1) == expected[channel]);
            DOCTEST_CHECK(buffer.getSample(channel, 2) == 0.75f);
        }
    }
}

DOCTEST_TEST_CASE("input trim keeps the latest knob value across reconnects and retries failed writes")
{
    auto midi = std::make_unique<MidiSender>();
    midi->Shutdown();
    static uint64_t target = 0;
    static uint8_t value = 0;
    static unsigned writes = 0;
    static bool writeSucceeds = true;
    writes = 0;
    writeSucceeds = true;
    midi->m_inputTrimWriter.store([](uint64_t device, uint8_t trim)
    {
        target = device;
        value = trim;
        ++writes;
        return writeSucceeds;
    });

    midi->QueueInputTrim(12, false);
    midi->QueueInputTrim(34, false);
    midi->HandleInputTrim();
    DOCTEST_CHECK(writes == 0);

    midi->SetInputTrimTarget(17);
    midi->HandleInputTrim();
    midi->HandleInputTrim();
    DOCTEST_CHECK(writes == 1);
    DOCTEST_CHECK(target == 17);
    DOCTEST_CHECK(value == 34);

    midi->SetInputTrimTarget(0);
    midi->QueueInputTrim(255, false);
    midi->HandleInputTrim();
    DOCTEST_CHECK(writes == 1);

    midi->SetInputTrimTarget(18);
    midi->HandleInputTrim();
    DOCTEST_CHECK(writes == 2);
    DOCTEST_CHECK(target == 18);
    DOCTEST_CHECK(value == 255);

    writeSucceeds = false;
    midi->SetInputTrimTarget(18);
    midi->HandleInputTrim();
    DOCTEST_CHECK(writes == 3);
    DOCTEST_CHECK(value == 255);

    writeSucceeds = true;
    midi->m_nextTrimAttempt = std::chrono::steady_clock::time_point::min();
    midi->HandleInputTrim();
    midi->HandleInputTrim();
    DOCTEST_CHECK(writes == 4);
}

DOCTEST_TEST_CASE("input trim sends the resolved knob on startup and resends it on JSON load")
{
    GlobalEnv::ResetPerTest();
    synthrig::TempDir directory;
    DOCTEST_REQUIRE(directory.Valid());
    auto app = std::make_unique<NonagonWrapper>();
    app->SetRecordingDirectory(directory.String().c_str());
    app->PrepareToPlay(256, 48000);
    auto& midi = app->m_midiSender;
    midi.Shutdown();
    static uint8_t value = 0;
    static unsigned writes = 0;
    writes = 0;
    midi.m_inputTrimWriter.store([](uint64_t, uint8_t trim)
    {
        value = trim;
        ++writes;
        return true;
    });
    midi.SetInputTrimTarget(17);

    juce::AudioBuffer<float> buffer(2, 256);
    buffer.clear();
    const juce::AudioSourceChannelInfo block(&buffer, 0, 256);
    const NonagonWrapper::IOInfo io{0, 2, 2, true};
    const auto process = [&]()
    {
        app->Process(block, io);
        midi.HandleInputTrim();
    };

    process();
    process();
    DOCTEST_CHECK(writes == 1);
    DOCTEST_CHECK(value == 0);

    JsonArena arena(JsonArena::kDefaultCapacity);
    app->m_internal.FromJSON(arena.Loads("{}"), true);
    process();
    DOCTEST_CHECK(writes == 2);
    DOCTEST_CHECK(value == 0);

    app->m_internal.FromJSON(arena.Loads(R"({"squiggleBoy":{"InputTrim":{"values":{"values":[1,1,1,1,1,1,1,1]}}}})"), true);
    process();
    using Encoders = SmartGridOneEncoders;
    auto* trim = app->m_internal.m_squiggleBoy.m_encoders.m_encoderBankBank.GetEncoder(
        Encoders::EncoderIndex(Encoders::Param::InputTrim, 0));
    DOCTEST_CHECK(writes == 3);
    DOCTEST_CHECK(value == juce::roundToInt(trim->GetNormalizedValue() * 255.0f));
    DOCTEST_CHECK(value > 0);
    DOCTEST_CHECK(value < 255);
}
