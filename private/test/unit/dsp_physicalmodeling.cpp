#include "doctest.h"
#include "PhysicalModelingSource.hpp"
#include "TPTSVFFilter.hpp"
#include "../support/SVFReference.hpp"
#include "../support/EffectEncoderFixture.hpp"
#include <cmath>
#include <memory>

namespace
{

struct PhysicalEnvelopeRig
{
    static constexpr size_t x_frameSamples = 8;
    double m_previousSample = 0.0;
    double m_baseSample;
    std::unique_ptr<PhysicalModelingSource> m_source;
    PhysicalModelingSource::Input m_input;

    PhysicalEnvelopeRig(float attackSeconds, float decaySeconds)
        : m_baseSample(0.0)
        , m_source(std::make_unique<PhysicalModelingSource>(42))
    {
        PhysicalModelingSource::Envelope::InputSetter controls(0.0001f, 2.5f, 0.0005f, 2.5f);
        controls.Set(
            std::log(attackSeconds / 0.0001f) / std::log(2.5f / 0.0001f),
            0.0f,
            std::log(decaySeconds / 0.0005f) / std::log(2.5f / 0.0005f),
            1.0f,
            false,
            m_input.m_ahdInput);
        SetClock(0.0);
    }

    auto& Envelope()
    {
        return m_source->ExcitationVoice(0).m_observation;
    }

    const auto& EnvelopeMemory()
    {
        return m_source->ExcitationVoice(0).m_standalone;
    }

    AHD::Input& EnvelopeInput()
    {
        return m_input.m_ahdInput.m_channels[0];
    }

    void SetClock(double baseSample)
    {
        m_baseSample = baseSample;
    }

    // Eight samples, at clock positions base through base + 7.
    //
    void ProcessFrame()
    {
        for (size_t i = 0; i < x_frameSamples; ++i)
        {
            const double sample = m_baseSample + static_cast<double>(i);
            EnvelopeInput().m_deltaPhase = (sample - m_previousSample) / (4.0 * 48000.0);
            EnvelopeInput().m_releaseDelta = 1.0 / (4.0 * 48000.0);
            m_previousSample = sample;
            m_source->ProcessWithAHD(m_input);
        }
    }

    void Trigger()
    {
        AHDControl<1> control;
        control.m_trig.Set(0, true);
        m_input.m_ahdInput.Set(control);
    }
};

}

DOCTEST_TEST_CASE("PhysicalModeling: consumes events once and accepts consecutive triggers")
{
    PhysicalEnvelopeRig rig(0.01f, 0.01f);
    rig.Trigger();
    rig.EnvelopeInput().m_release = true;
    rig.ProcessFrame();
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(7.0f / 480.0f).epsilon(0.00001));
    DOCTEST_CHECK(rig.EnvelopeMemory().m_startOutput == doctest::Approx(0.0f));
    DOCTEST_CHECK_FALSE(rig.EnvelopeInput().m_trig);
    DOCTEST_CHECK_FALSE(rig.EnvelopeInput().m_release);
    DOCTEST_CHECK(rig.Envelope().m_stage == static_cast<size_t>(AHD::State::Running));

    rig.SetClock(8.0);
    rig.Trigger();
    rig.ProcessFrame();
    DOCTEST_CHECK(rig.EnvelopeMemory().m_startOutput == doctest::Approx(7.0f / 480.0f).epsilon(0.00001));
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(14.0f / 480.0f).epsilon(0.00001));
    DOCTEST_CHECK_FALSE(rig.EnvelopeInput().m_trig);
}

DOCTEST_TEST_CASE("PhysicalModeling: explicit release integrates the basic clock")
{
    PhysicalEnvelopeRig rig(0.01f, 0.01f);
    rig.Trigger();
    rig.EnvelopeInput().m_holdLoops = 1.0;
    rig.ProcessFrame();
    rig.SetClock(512.0);
    rig.ProcessFrame();
    DOCTEST_REQUIRE(rig.EnvelopeMemory().m_rawOutput == 1.0);
    rig.EnvelopeInput().m_release = true;

    AHD base;
    const auto& memory = rig.EnvelopeMemory();
    static_cast<AHDMemory<double>&>(base) = {memory.m_stage, memory.m_position, memory.m_startOutput,
        memory.m_rawOutput, memory.m_holdFactor, memory.m_idlePhase, memory.m_armed};
    base.m_state = static_cast<AHD::State>(rig.Envelope().m_stage);
    AHD::Input baseInput = rig.EnvelopeInput();
    baseInput.m_releaseFactor = 1.0f;
    const size_t expectedFrames = 480 / PhysicalEnvelopeRig::x_frameSamples;
    size_t releaseFrames = 0;
    for (; releaseFrames < expectedFrames + 2 && rig.Envelope().m_stage != static_cast<size_t>(AHD::State::Idle); ++releaseFrames)
    {
        rig.ProcessFrame();
        for (size_t sample = 0; sample < PhysicalEnvelopeRig::x_frameSamples; ++sample)
        {
            base.Process(baseInput);
        }

        DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(base.m_rawOutput).epsilon(0.00001).scale(1.0));
        DOCTEST_CHECK_FALSE(rig.EnvelopeInput().m_release);
    }

    DOCTEST_CHECK(releaseFrames >= expectedFrames);
    DOCTEST_CHECK(releaseFrames <= expectedFrames + 1);
    DOCTEST_CHECK(rig.Envelope().m_stage == static_cast<size_t>(AHD::State::Idle));
    DOCTEST_CHECK(base.m_state == AHD::State::Idle);
}

DOCTEST_TEST_CASE("PhysicalModeling: running decay uses phase sample units")
{
    PhysicalEnvelopeRig rig(0.0001f, 0.01f);
    rig.Trigger();
    rig.ProcessFrame();
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(1.0f - (7.0f - 4.8f) / 480.0f).epsilon(0.00001));
    rig.SetClock(56.0);
    rig.ProcessFrame();

    AHD base;
    AHD::Input input = rig.EnvelopeInput();
    input.m_trig = true;
    base.Process(input);
    input.m_deltaPhase = 63.0 / (4.0 * 48000.0);
    base.Process(input);
    DOCTEST_CHECK(base.m_rawOutput == doctest::Approx(1.0f - (63.0f - 4.8f) / 480.0f).epsilon(0.00001));
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(base.m_rawOutput).epsilon(0.00001));
}

DOCTEST_TEST_CASE("PhysicalModeling: minimum attack is 100 microseconds and decay is 500 microseconds")
{
    PhysicalEnvelopeRig rig(0.0001f, 0.0005f);
    rig.Trigger();
    rig.ProcessFrame();
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(1.0f - (7.0f - 4.8f) / 24.0f).epsilon(0.00001));
    rig.SetClock(8.0);
    rig.ProcessFrame();
    DOCTEST_CHECK(rig.Envelope().m_stage == static_cast<size_t>(AHD::State::Running));
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == doctest::Approx(1.0f - (15.0f - 4.8f) / 24.0f).epsilon(0.00001));
    rig.SetClock(24.0);
    rig.ProcessFrame();
    DOCTEST_CHECK(rig.Envelope().m_stage == static_cast<size_t>(AHD::State::Idle));
    DOCTEST_CHECK(rig.EnvelopeMemory().m_rawOutput == 0.0f);
}

DOCTEST_TEST_CASE("PhysicalModeling: full-open excitation reaches the dry comb input at -6 dBFS RMS")
{
    PhysicalModelingSource source(42);
    PhysicalModelingSource::Input input;
    input.m_mainSVFCutoff = 0.499f / SampleTimer::x_oversample;
    input.m_mainSVFMorph = 0.0f;
    input.m_envelope = 1.0f;
    source.SetCombParams(220.0f / SampleTimer::x_sampleRate, 0.5f, 0.5f, SampleTimer::x_sampleRate);

    double totalPower = 0.0;
    for (size_t i = 0; i < SampleTimer::x_sampleRate; ++i)
    {
        double sample = source.Process(input)[0];
        totalPower += sample * sample;
    }

    const double rmsDb = 10.0 * std::log10(totalPower / SampleTimer::x_sampleRate);
    DOCTEST_CHECK(std::abs(rmsDb + 6.0) < 0.1);
}

DOCTEST_TEST_CASE("PhysicalModeling: UI morph response follows LP BP HP quarter-circle weights")
{
    PhysicalModelingSource source(42);
    auto snapshot = source.MakeSnapshot();
    MorphingTPTSVFFilterGeneric<float, 1> filter;
    const double excitationG = std::tan(M_PI * 0.5 / SampleTimer::x_oversample);
    const float x_blends[] = {-0.2f, 0.0f, 0.25f, 0.499999f, 0.5f, 0.500001f, 0.75f, 1.0f, 1.2f};
    const float x_lp[] = {1.0f, 1.0f, 0.707106781f, 0.00000314159f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f};
    const float x_bp[] = {0.0f, 0.0f, 0.707106781f, 1.0f, 1.0f, 1.0f, 0.707106781f, 0.0f, 0.0f};
    const float x_hp[] = {0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.00000314159f, 0.707106781f, 1.0f, 1.0f};
    for (float freq : {0.001f, 0.03f, 0.1f, 0.3f})
    {
        for (size_t i = 0; i < sizeof(x_blends) / sizeof(x_blends[0]); ++i)
        {
            filter.SetCutoffResonanceAndMorph(std::atan(0.2f) / M_PI,
                std::log(2.0f) / std::log(11.0f), x_blends[i]);
            snapshot.m_mainSVF = filter.MakeSnapshot();
            const auto svf = TestSVF::Transfer(0.2, 1, freq);
            auto frequency = ResponseFrequency::CyclesPerSample(freq);
            auto expected = static_cast<double>(x_lp[i]) * svf.m_low +
                static_cast<double>(x_bp[i]) * svf.m_band +
                static_cast<double>(x_hp[i]) * svf.m_high;
            expected *= PhysicalModelingSource::x_excitationGain;
            expected *= TestSVF::Transfer(excitationG, std::sqrt(2.0), freq).m_low;
            expected *= snapshot.m_combFilter.ComplexResponse(frequency, 0);
            DOCTEST_CHECK(snapshot.MagnitudeSquaredResponse(frequency, 0)
                == doctest::Approx(std::norm(expected)).epsilon(0.00001));
        }
    }
}

DOCTEST_TEST_CASE("Physical Modeling: live resonance reaches both installed exciter Q endpoints")
{
    auto controls = std::make_unique<EffectEncoderFixture>();
    auto source = std::make_unique<TrioPhysicalModelingSource>(42);
    TrioPhysicalModelingSource::LiveInput input{};
    TrioFloat modulation[2]{};
    SampleTopGeneric<3> top{};
    for (const float knob : {0.0f, 1.0f, 0.0f})
    {
        controls->Knob(EffectEncoderFixture::Param::PMMainSVFResonance) = QuadFloat(knob, 1.0f - knob, knob, 0.0f);
        source->Process(controls->m_encoders, input, 0, TrioFloat::Splat(0.001f), modulation, top);
        const auto& q = source->m_state->m_processor.m_model.m_core.m_exciter.m_q.m_mapped;
        for (size_t lane = 0; lane < 3; ++lane)
        {
            const float expected = ((lane == 1) == (knob == 0.0f)) ? 5.5f : 0.5f;
            const float ulp = std::nextafter(expected, std::numeric_limits<float>::infinity()) - expected;
            DOCTEST_CHECK(std::abs(q[lane] - expected) <= 4.0f * ulp);
        }
    }
}

namespace
{
template<size_t Size>
void CheckLiveExcitation()
{
    using Source = PhysicalModelingSourceGeneric<Size>;
    using Vector = typename Source::Vector;
    using Envelope = typename Source::Envelope;
    using Role = typename Envelope::Role;
    using Param = EffectEncoderFixture::Param;
    auto controls = std::make_unique<EffectEncoderFixture>();
    auto source = std::make_unique<Source>(42);
    Envelope envelope(Envelope::Profile::Excitation);
    auto model = std::make_unique<Source>(42);
    typename Source::LiveInput live{};
    typename Source::Input prepared;
    const Vector frequency = Vector::Splat(0.01f);
    const Vector zero = Vector::Splat(0.0f);
    controls->Knob(Param::PMAHDAttack) = QuadFloat(0.125f, 0.25f, 0.5f, 0.0f);
    controls->Knob(Param::PMAmplitude) = QuadFloat(1.0f, 0.75f, 0.5f, 0.0f);
    for (Param knob : {Param::PMMainSVFCutoff, Param::PMMainSVFResonance,
            Param::PMCombFeedback, Param::PMCombDampenCutoff})
    {
        controls->Knob(knob) = QuadFloat::Splat(0.0f);
    }

    model->SetCombParams(frequency, zero, zero, SampleTimer::x_sampleRate);
    prepared.m_mainSVFCutoff = Vector::Splat(0.001f / SampleTimer::x_oversample);
    controls->Knob(Param::PMSampleRateReduction) = QuadFloat::Splat(1.0f);
    prepared.m_sampleRateReducerFreq = Vector::Splat(11.965820351587078f).Exp2() * Vector::Splat(0.001f)
        / Vector::Splat(SampleTimer::x_oversample);
    const auto resonance = TunedDecayCombResonance<float, Size>::Process(model->m_state->m_processor.m_model.m_core.m_comb);
    std::array<double, Size> phase{};
    bool heardOutput = false;
    bool crossed = false;
    for (size_t sample = 0; sample < 192; ++sample)
    {
        const QuadFloat morph = (sample < 96) ? QuadFloat(0.0f, 0.5f, 1.0f, 0.0f)
                                               : QuadFloat(1.0f, 0.0f, 0.5f, 0.0f);
        controls->Knob(Param::PMMainSVFMorph) = morph;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            prepared.m_mainSVFMorph[lane] = morph[lane];
            auto& event = live.m_ahdInput.m_channels[lane];
            event.m_deltaPhase = 1.0 / (4.0 * SampleTimer::x_sampleRate);
            event.m_releaseDelta = event.m_deltaPhase;
            event.m_trig = sample == 3 + lane || sample == 100 + lane;
            event.m_release = sample == 60 + lane;
            event.m_voiceCellCrossed = event.m_trig;
        }

        auto referenceInput = live.m_ahdInput;
        prepared.m_envelope = envelope.template Process<Role::Excitation>(controls->m_encoders, 0, referenceInput, nullptr);
        Vector expectedModulation[2];
        const Vector expectedAudio = model->Process(prepared, expectedModulation);
        Vector modulation[2];
        SampleTopGeneric<Size> top;
        const Vector audio = source->Process(controls->m_encoders, live, 0, frequency, modulation, top);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            heardOutput |= audio[lane] != 0.0f;
            phase[lane] += resonance[lane];
            const bool wrapped = phase[lane] >= 1.0;
            DOCTEST_CHECK(static_cast<bool>(top.m_triggered[lane]) == wrapped);
            if (wrapped)
            {
                phase[lane] -= std::floor(phase[lane]);
                crossed = true;
                DOCTEST_CHECK(top.m_offset[lane] == doctest::Approx(-phase[lane] / resonance[lane]));
            }

            DOCTEST_CHECK(audio[lane] == expectedAudio[lane]);
            DOCTEST_CHECK(modulation[0][lane] == expectedModulation[0][lane]);
            DOCTEST_CHECK(modulation[1][lane] == prepared.m_envelope[lane]);
            DOCTEST_CHECK(source->ExcitationVoice(lane).m_observation.m_triggered == envelope.Observation(lane).m_triggered);
            DOCTEST_CHECK_FALSE(live.m_ahdInput.m_channels[lane].m_trig);
            DOCTEST_CHECK_FALSE(live.m_ahdInput.m_channels[lane].m_release);
        }
    }
    DOCTEST_CHECK(heardOutput);
    DOCTEST_CHECK(crossed);
}
}

DOCTEST_TEST_CASE("Physical Modeling live module renders the current excitation and morph in mono and trio")
{
    CheckLiveExcitation<1>();
    CheckLiveExcitation<3>();
}
