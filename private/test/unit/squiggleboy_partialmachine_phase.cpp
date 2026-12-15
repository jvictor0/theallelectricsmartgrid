#include "doctest.h"

#include "../support/GlobalEnv.hpp"
#include "../support/HostFrames.hpp"

#include "AudioInputBuffer.hpp"
#include "SceneManager.hpp"
#include "SquiggleBoy.hpp"
#include "TheoryOfTime.hpp"

#include <memory>

DOCTEST_TEST_CASE("SquiggleBoy effect returns reach unity and reverb covers the full gain curve")
{
    GlobalEnv::ResetPerTest();
    SmartGridOneContext context;
    StateSaver stateSaver(&context);
    TheoryOfTime theoryOfTime;
    auto synth = std::make_unique<SquiggleBoyWithEncoderBank>(&context, &stateSaver);
    SquiggleBoyWithEncoderBank::Input input;
    synth->m_theoryOfTime = &theoryOfTime;
    synth->Config(input);
    synth->m_encoders.Process();
    const size_t frameEnd = hostframes::SamplesToHostFrameEnd(0);
    for (size_t sample = 0; sample < frameEnd; ++sample)
    {
        SampleTimer::IncrementSample();
        synth->m_encoders.Process();
    }

    synth->PrepareMixAndTracks(input);

    for (size_t effect = 0; effect < 3; ++effect)
    {
        DOCTEST_CAPTURE(effect);
        DOCTEST_CHECK(synth->m_mixerState.m_returnGain[effect].m_expParam[0] == doctest::Approx(1.0f));
    }

    auto* reverbReturn = synth->m_encoders.m_encoderBankBank.GetEncoder(synth->m_encoders.EncoderIndex(SmartGridOneEncoders::Param::ReverbReturn, 0));
    for (float value : {0.5f, 0.0f})
    {
        reverbReturn->SetValue(value, true);
        reverbReturn->SetForceUpdateRecursive();
        const size_t samples = hostframes::SamplesToHostFrameEnd(SmartGrid::TickDistributor::x_maxSamplesToDistribute);
        for (size_t sample = 0; sample < samples; ++sample)
        {
            SampleTimer::IncrementSample();
            synth->m_encoders.Process();
            synth->PrepareMixAndTracks(input);
        }

        float expectedGain = value == 0.0f ? 0.0f : 0.1827439976f;
        DOCTEST_CHECK(std::abs(synth->m_mixerState.m_returnGain[1].m_expParam[0] - expectedGain) < 1e-6f);
    }
}

DOCTEST_TEST_CASE("SquiggleBoy partial machine azimuth offset follows pan phase")
{
    GlobalEnv::ResetPerTest();

    SmartGridOneContext context;
    StateSaver stateSaver(&context);
    TheoryOfTime theoryOfTime;
    auto squiggleBoy = std::make_unique<SquiggleBoyWithEncoderBank>(&context, &stateSaver);
    SquiggleBoyWithEncoderBank::Input input;
    AudioInputBuffer audioInput;

    squiggleBoy->m_theoryOfTime = &theoryOfTime;
    squiggleBoy->Config(input);

    for (size_t i = 0; i < 4096 * SampleTimer::x_oversample; ++i)
    {
        SampleTimer::IncrementSample();
        squiggleBoy->ProcessSample(input, static_cast<float>(SampleTimer::x_samplePeriod), audioInput);
    }

    float panPhase = static_cast<float>(squiggleBoy->PanPhase());

    DOCTEST_REQUIRE(panPhase > 0.001f);
    DOCTEST_CHECK(squiggleBoy->m_trackState[0].m_panInput.m_input == doctest::Approx(panPhase).epsilon(1e-6));
    const auto& spec = squiggleBoy->m_partialMachine.m_state.m_processor.m_spec;
    DOCTEST_CHECK(spec.m_synthesis.m_controls.m_azimuthOffset == doctest::Approx(panPhase).epsilon(1e-6));
}
