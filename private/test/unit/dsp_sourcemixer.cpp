#include "doctest.h"

#include "../support/GlobalEnv.hpp"

#include "AudioInputBuffer.hpp"
#include "SourceMixer.hpp"
#include "../support/SVFReference.hpp"
#include <cmath>

DOCTEST_TEST_CASE("SourceMixer reads one physical jack per source and clears missing inputs")
{
    GlobalEnv::ResetPerTest();
    SourceMixer::Input input;
    AudioInputBuffer audioInput;
    audioInput.m_numInputs = 5;
    for (size_t i = 0; i < audioInput.m_numInputs; ++i)
    {
        audioInput.m_input[i] = static_cast<float>(i + 1);
    }

    static_assert(SourceMixer::x_numPhysicalInputChannels == 4);
    input.SetInputs(audioInput);
    for (size_t i = 0; i < SourceMixer::x_numSources; ++i)
    {
        DOCTEST_CHECK(input.m_sources[i].m_input == doctest::Approx(i + 1));
    }

    audioInput.m_numInputs = 2;
    input.SetInputs(audioInput);
    DOCTEST_CHECK(input.m_sources[1].m_input == 2);
    DOCTEST_CHECK(input.m_sources[2].m_input == 0);
    DOCTEST_CHECK(input.m_sources[3].m_input == 0);
}

DOCTEST_TEST_CASE("SourceMixer UIState exposes static DSP-owned source colors")
{
    GlobalEnv::ResetPerTest();

    SourceMixer mixer;
    SourceMixer::UIState uiState;

    mixer.SetupUIState(&uiState);

    DOCTEST_CHECK(SourceMixer::GetColor(2) == SmartGrid::Color::Ocean);
    DOCTEST_CHECK(uiState.Color(2) == SourceMixer::GetColor(2));
    DOCTEST_CHECK(SmartGrid::Color::From32Bit(SourceMixer::GetColor(2).To32Bit()) == SourceMixer::GetColor(2));
}

DOCTEST_TEST_CASE("SourceMixer mono filter matches the reference through cutoff changes")
{
    GlobalEnv::ResetPerTest();
    SourceMixer::Source source;
    SourceMixer::Source::Input input;
    TPTSVFLowPassFilterGeneric<float, 1> lp;
    TPTSVFHighPassFilterGeneric<float, 1> hp;
    input.m_gain.m_expParam = 1.5f;
    for (size_t i = 0; i < 2048; ++i)
    {
        input.m_hpCutoff.m_expParam = i < 1024 ? 0.001f : 0.004f;
        input.m_lpFactor.m_expParam = i < 512 ? 40.0f : 12.0f;
        input.m_input = std::sin(0.013f * static_cast<float>(i));
        source.Process(input);

        const float hpCutoff = input.m_hpCutoff.m_expParam;
        const float lpFactor = input.m_lpFactor.m_expParam;
        hp.SetCutoffAndResonance(hpCutoff, 0.0f);
        lp.SetCutoffAndResonance(hpCutoff * lpFactor, 0.0f);
        lp.Process(input.m_input * 1.5f);
        hp.Process(lp.GetLowPass());
        const float expected = hp.GetHighPass();
        DOCTEST_CHECK(source.m_output[0] == doctest::Approx(expected).epsilon(0.0001).scale(1.0));
    }
}

DOCTEST_TEST_CASE("SourceMixer generated snapshots match audio and retain each source cutoff")
{
    GlobalEnv::ResetPerTest();
    SourceMixer mixer;
    SourceMixer::Input input;
    std::complex<double> measured[4]{};
    for (size_t source = 0; source < 4; ++source)
    {
        auto& params = input.m_sources[source];
        params.m_gain.m_expParam = 1;
        params.m_hpCutoff.m_expParam = 0.003f * (source + 1);
        params.m_lpFactor.m_expParam = 2 + source;
    }

    for (size_t sample = 0; sample < 8000; ++sample)
    {
        for (size_t source = 0; source < 4; ++source)
        {
            const auto tone = std::polar(1.0, 2 * M_PI * 0.007 * (source + 1) * sample);
            input.m_sources[source].m_input = static_cast<float>(tone.real());
        }

        mixer.Process(input);
        if (sample >= 4000)
        {
            for (size_t source = 0; source < 4; ++source)
            {
                const auto tone = std::polar(1.0, 2 * M_PI * 0.007 * (source + 1) * sample);
                const auto output = mixer.m_sources[source].m_output;
                measured[source] += static_cast<double>(output[0]) / tone / 2000.0;
            }
        }
    }

    const auto snapshot = mixer.MakeSnapshot();
    for (size_t source = 0; source < 4; ++source)
    {
        const double frequency = 0.007 * (source + 1);
        const auto& params = input.m_sources[source];
        const double hp = params.m_hpCutoff.m_expParam[0];
        const double lp = hp * params.m_lpFactor.m_expParam[0];
        const auto expected = TestSVF::Transfer(std::tan(M_PI * hp), 2, frequency).m_high
            * TestSVF::Transfer(std::tan(M_PI * lp), 2, frequency).m_low;
        const double power = snapshot.MagnitudeSquaredResponse(ResponseFrequency::CyclesPerSample(frequency), source);
        DOCTEST_CHECK(power == doctest::Approx(std::norm(expected)).epsilon(0.00002));
        DOCTEST_CHECK(std::norm(measured[source]) == doctest::Approx(power).epsilon(0.00002));
    }
}
