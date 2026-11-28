#include "doctest.h"

#include "AHD.hpp"
#include "../support/nonagon/MultiPhasorGate.hpp"

#include <array>

namespace
{

void SetGlobalPhase(TheoryOfTimeBase& time, double phase)
{
    time.m_sample.m_modulatedPhaseIncrement = phase - time.m_sample.m_modulatedPhase;
    time.m_sample.m_unmodulatedPhase = phase;
    time.m_sample.m_modulatedPhase = phase;
}

struct IntegratedEnvelopeRig
{
    double m_position = 0.0;
    AHD m_envelope;
    AHD::Input m_input;
    AHDControl<1> m_control;

    IntegratedEnvelopeRig()
    {
        m_input.m_amplitude = 1.0f;
        m_input.m_amplitudePolarity = true;
        m_input.m_attackIncrement = 64.0f / 16.0f;
        m_input.m_holdLoops = 0.25;
        m_input.m_decayIncrement = 64.0f / 32.0f;
        m_control.m_releaseDelta = 1.0 / 64.0;
        Trigger();
    }

    void Trigger()
    {
        m_control.m_trig.Set(0, true);
        m_input.Set(m_control);
        m_envelope.Process(m_input);
        m_control.m_trig.Set(0, false);
    }

    float Process(double samples)
    {
        m_input.m_deltaPhase = (samples - m_position) / 64.0;
        m_position = samples;
        return m_envelope.Process(m_input);
    }
};

MultiPhasorGateInternal::Input GateInput(
    TheoryOfTimeBase& time,
    bool trig,
    int64_t voiceCycleRatio)
{
    MultiPhasorGateInternal::Input input;
    input.m_theoryOfTime = &time;
    input.m_numTrigs = 1;
    input.m_trigs[0] = trig;
    input.m_newTrigCanStart[0] = true;
    input.m_trioCycleRatio[0] = voiceCycleRatio;
    return input;
}

}

DOCTEST_TEST_CASE("AHD uses the hold width captured at a trigger")
{
    AHD envelope;
    AHD::Input input;
    input.m_attackIncrement = 4.0f;
    input.m_decayIncrement = 4.0f;
    input.m_holdLoops = 1.0;
    input.m_amplitude = 1.0f;

    AHDControl<1> control;
    control.m_trig.Set(0, true);
    control.m_holdFactor = 0.125;
    input.Set(control);
    DOCTEST_CHECK(envelope.Process(input) == 0.0f);
    control.m_trig.Set(0, false);
    control.m_holdFactor = 0.25;
    control.m_deltaPhase = 0.5;
    input.Set(control);
    DOCTEST_CHECK(envelope.Process(input) == 0.5f);

    control.m_trig.Set(0, true);
    input.Set(control);
    DOCTEST_CHECK(envelope.Process(input) == 0.5f);
    control.m_trig.Set(0, false);
    control.m_deltaPhase = 0.375;
    input.Set(control);
    DOCTEST_CHECK(envelope.Process(input) == 1.0f);
    control.m_deltaPhase = 0.0625;
    input.Set(control);
    DOCTEST_CHECK(envelope.Process(input) == 0.75f);
}

DOCTEST_TEST_CASE("MultiPhasorGate captures gate bounds and publishes the voice cell width")
{
    TheoryOfTimeBase time;
    SetGlobalPhase(time, 10.0);
    MultiPhasorGateInternal gate;

    MultiPhasorGateInternal::Input input = GateInput(time, true, 4);
    gate.Process(input);
    DOCTEST_REQUIRE(gate.m_gate[0]);
    DOCTEST_CHECK(gate.m_ahdControl[0].m_holdFactor == 0.25);

    input.m_trigs[0] = false;
    input.m_trioCycleRatio[0] = 8;
    SetGlobalPhase(time, 10.0625);
    gate.Process(input);
    DOCTEST_CHECK(gate.m_gate[0]);
    DOCTEST_CHECK(gate.m_ahdControl[0].m_holdFactor == 0.25);

    SetGlobalPhase(time, 10.125);
    gate.Process(input);
    DOCTEST_CHECK_FALSE(gate.m_gate[0]);
    DOCTEST_CHECK_FALSE(gate.m_ahdControl[0].m_release[0]);

    input.m_trigs[0] = true;
    gate.Process(input);
    DOCTEST_CHECK(gate.m_ahdControl[0].m_holdFactor == 0.125);

    input.m_trigs[0] = false;
    input.m_newTrigCanStart[0] = false;
    SetGlobalPhase(time, 10.1875);
    gate.Process(input);
    DOCTEST_CHECK(gate.m_ahdControl[0].m_release[0]);
    DOCTEST_CHECK_FALSE(gate.m_set[0]);
}

DOCTEST_TEST_CASE("AHD default knob timing scales with global tempo")
{
    for (double tempoScale : {1.0, 2.0, 0.5})
    {
        TheoryOfTimeBase time;
        MultiPhasorGateInternal gate;
        auto gateInput = GateInput(time, true, 4);
        AHD::Input input;
        AHD::InputSetter setter;
        setter.Set(1.0f, 0.0f, 1.0f, 1.0f, true, input);
        input.m_holdLoops = 0.25;
        time.m_globalPeriodSamples = SampleTimer::SecondsToSamples(4.0) / tempoScale;
        gate.Process(gateInput);
        input.Set(gate.m_ahdControl[0], 0);
        AHD envelope;
        DOCTEST_CHECK(envelope.Process(input) == 0.0f);
        gateInput.m_trigs[0] = false;

        const double attackSeconds = 2.5;
        const double holdSeconds = 0.25;
        const double decaySeconds = 10.0;
        const double x_positions[] = {
            attackSeconds * 0.5,
            attackSeconds + holdSeconds * 0.5,
            attackSeconds + holdSeconds + decaySeconds * 0.5,
            attackSeconds + holdSeconds + decaySeconds + 0.01,
        };
        const float x_outputs[] = {0.5f, 1.0f, 0.5f, 0.0f};
        for (size_t stage = 0; stage < 4; ++stage)
        {
            const double elapsedSamples = SampleTimer::SecondsToSamples(x_positions[stage]) / tempoScale;
            SetGlobalPhase(time, elapsedSamples / time.m_globalPeriodSamples);
            gate.Process(gateInput);
            input.Set(gate.m_ahdControl[0], 0);
            DOCTEST_CHECK(envelope.Process(input) == doctest::Approx(x_outputs[stage]));
        }

        DOCTEST_CHECK(envelope.m_state == AHD::State::Idle);
    }
}

DOCTEST_TEST_CASE("MultiPhasorGate applies the same threshold in reverse")
{
    TheoryOfTimeBase time;
    SetGlobalPhase(time, 3.0);
    MultiPhasorGateInternal gate;
    MultiPhasorGateInternal::Input input = GateInput(time, true, 4);
    gate.Process(input);
    DOCTEST_REQUIRE(gate.m_gate[0]);

    input.m_trigs[0] = false;
    SetGlobalPhase(time, 2.875);
    gate.Process(input);
    DOCTEST_CHECK_FALSE(gate.m_gate[0]);
}

DOCTEST_TEST_CASE("AHD live hold edits do not reposition a running decay")
{
    IntegratedEnvelopeRig rig;
    DOCTEST_REQUIRE(rig.Process(40.0) == 0.75f);
    rig.m_input.m_holdLoops = 0.5;
    DOCTEST_CHECK(rig.Process(40.0) == 0.75f);
    rig.m_input.m_holdLoops = 0.0;
    DOCTEST_CHECK(rig.Process(40.0) == 0.75f);
    DOCTEST_CHECK(rig.Process(44.0) == 0.625f);
}

DOCTEST_TEST_CASE("AHD integrates live attack changes without jumping")
{
    IntegratedEnvelopeRig rig;
    DOCTEST_REQUIRE(rig.Process(4.0) == doctest::Approx(0.25f));

    rig.m_input.m_attackIncrement = 64.0f / 8.0f;
    DOCTEST_CHECK(rig.Process(4.0) == doctest::Approx(0.25f));
    DOCTEST_CHECK(rig.Process(6.0) == doctest::Approx(0.5f));
    DOCTEST_CHECK(rig.Process(5.0) == doctest::Approx(0.375f));

    rig.m_input.m_attackIncrement = 64.0f / 32.0f;
    DOCTEST_CHECK(rig.Process(5.0) == doctest::Approx(0.375f));
    DOCTEST_CHECK(rig.Process(9.0) == doctest::Approx(0.5f));
    DOCTEST_CHECK(rig.Process(5.0) == doctest::Approx(0.375f));
}

DOCTEST_TEST_CASE("AHD integrates live decay changes without jumping")
{
    IntegratedEnvelopeRig rig;
    DOCTEST_REQUIRE(rig.Process(40.0) == doctest::Approx(0.75f));

    rig.m_input.m_attackIncrement = 64.0f / 8.0f;
    rig.m_input.m_holdLoops = 0.5;
    rig.m_input.m_decayIncrement = 64.0f / 16.0f;
    DOCTEST_CHECK(rig.Process(40.0) == doctest::Approx(0.75f));
    DOCTEST_CHECK(rig.Process(42.0) == doctest::Approx(0.625f));
    DOCTEST_CHECK(rig.Process(40.0) == doctest::Approx(0.75f));

    rig.m_input.m_decayIncrement = 64.0f / 64.0f;
    DOCTEST_CHECK(rig.Process(40.0) == doctest::Approx(0.75f));
    DOCTEST_CHECK(rig.Process(48.0) == doctest::Approx(0.625f));
    DOCTEST_CHECK(rig.Process(40.0) == doctest::Approx(0.75f));
}

DOCTEST_TEST_CASE("AHD live hold changes preserve fractional progress and captured cell width")
{
    IntegratedEnvelopeRig rig;
    DOCTEST_REQUIRE(rig.Process(24.0) == 1.0f);
    rig.m_control.m_holdFactor = 2.0;
    rig.m_input.Set(rig.m_control);
    rig.m_input.m_holdLoops = 0.5;
    rig.m_input.m_attackIncrement = 1.0f;
    DOCTEST_CHECK(rig.Process(24.0) == 1.0f);
    DOCTEST_CHECK(rig.Process(39.0) == 1.0f);
    DOCTEST_CHECK(rig.Process(41.0) == doctest::Approx(31.0f / 32.0f));
    DOCTEST_CHECK(rig.Process(24.0) == 1.0f);

    rig.m_input.m_holdLoops = 0.125;
    DOCTEST_CHECK(rig.Process(24.0) == 1.0f);
    DOCTEST_CHECK(rig.Process(27.0) == 1.0f);
    DOCTEST_CHECK(rig.Process(29.0) == doctest::Approx(31.0f / 32.0f));
}

DOCTEST_TEST_CASE("AHD skips a zero hold in either direction without losing elapsed time")
{
    IntegratedEnvelopeRig rig;
    DOCTEST_REQUIRE(rig.Process(24.0) == 1.0f);
    rig.m_input.m_holdLoops = 0.0;
    DOCTEST_CHECK(rig.Process(24.0) == 1.0f);
    DOCTEST_CHECK(rig.Process(25.0) == doctest::Approx(31.0f / 32.0f));
    DOCTEST_CHECK(rig.Process(23.0) == doctest::Approx(15.0f / 16.0f));
    DOCTEST_CHECK(rig.Process(25.0) == doctest::Approx(31.0f / 32.0f));
}

DOCTEST_TEST_CASE("AHD retraces all stages through signed travel")
{
    for (double holdLoops : {0.0, 0.25})
    {
        IntegratedEnvelopeRig rig;
        rig.m_input.m_holdLoops = holdLoops;
        const double x_positions[] = {
            0.0, 8.0, 16.0, 24.0, 32.0, 40.0,
            32.0, 24.0, 16.0, 8.0, 0.0,
            8.0, 0.0, 40.0, 0.0,
        };
        for (double position : x_positions)
        {
            double samples = position;
            double holdEnd = 16.0 + holdLoops * 64.0;
            double expected = samples < 16.0 ? samples / 16.0
                : samples < holdEnd ? 1.0 : 1.0 - (samples - holdEnd) / 32.0;
            DOCTEST_INFO("position = ", position, ", hold = ", holdLoops);
            DOCTEST_CHECK(rig.Process(position) == doctest::Approx(expected));
            DOCTEST_CHECK(rig.m_envelope.m_state == AHD::State::Running);
            DOCTEST_CHECK_FALSE(rig.m_envelope.m_changed);
        }

        DOCTEST_CHECK(rig.Process(65.0) == 0.0f);
        DOCTEST_CHECK(rig.m_envelope.m_state == AHD::State::Idle);
        DOCTEST_CHECK(rig.m_envelope.m_changed);
        DOCTEST_CHECK(rig.Process(8.0) == doctest::Approx(0.5f));
        DOCTEST_CHECK(rig.m_envelope.m_state == AHD::State::Running);
        DOCTEST_CHECK(rig.m_envelope.m_changed);
        DOCTEST_CHECK_FALSE(rig.m_envelope.m_triggered);
    }
}

DOCTEST_TEST_CASE("AHD keeps a fractional decay endpoint")
{
    IntegratedEnvelopeRig rig;
    rig.m_input.m_holdLoops = 16.5 / 64.0;
    DOCTEST_CHECK(rig.Process(65.25) == 0.0f);
    DOCTEST_CHECK(rig.m_envelope.m_state == AHD::State::Idle);
    rig.m_input.m_decayIncrement = 64.0f / 16.0f;
    DOCTEST_CHECK(rig.Process(64.75) == 0.0f);
    DOCTEST_CHECK(rig.Process(64.5) == 0.0f);
    DOCTEST_CHECK(rig.Process(64.25) == 1.0f / 64.0f);
    DOCTEST_CHECK(rig.Process(65.0) == 0.0f);

    rig.m_input.m_release = true;
    DOCTEST_CHECK(rig.Process(0.0) == 0.0f);
    DOCTEST_CHECK(rig.m_envelope.m_state == AHD::State::Idle);
}

DOCTEST_TEST_CASE("AHD reverse trigger derives its decay endpoint from the forward start and its own rates")
{
    constexpr std::array<double, 10> x_positions = {
        0.0, 4.0, 8.0, 16.0, 24.0, 40.0, 47.75, 48.0, 56.0, 72.0
    };
    for (float attackIncrement : {4.0f, 8.0f})
    {
        IntegratedEnvelopeRig forward;
        forward.m_input.m_attackIncrement = attackIncrement;
        forward.m_control.m_holdFactor = 0.5;
        forward.Trigger();
        std::array<float, x_positions.size()> forwardOutput{};
        for (size_t i = 0; i < x_positions.size(); ++i)
        {
            forwardOutput[i] = forward.Process(x_positions[i]);
        }

        for (size_t first : {x_positions.size() - 1, size_t{5}})
        {
            IntegratedEnvelopeRig backward;
            backward.m_input.m_attackIncrement = attackIncrement;
            DOCTEST_REQUIRE(backward.Process(4.0) > 0.0f);
            AHDControl<1> control = forward.m_control;
            control.m_reverseTrig.Set(0, true);
            control.m_phaseSinceForwardStart = x_positions[first] / 64.0;
            backward.m_input.Set(control);
            for (size_t i = first + 1; i > 0; --i)
            {
                DOCTEST_CAPTURE(attackIncrement);
                DOCTEST_CAPTURE(first);
                DOCTEST_CAPTURE(i);
                DOCTEST_CHECK(backward.Process(x_positions[i - 1]) == doctest::Approx(forwardOutput[i - 1]));
                DOCTEST_CHECK_FALSE(backward.m_input.m_reverseTrig);
                DOCTEST_CHECK_FALSE(backward.m_envelope.m_triggered);
            }

            DOCTEST_CHECK(backward.Process(-0.25) == 0.0f);
            DOCTEST_CHECK(backward.m_envelope.m_state == AHD::State::Idle);
        }
    }
}

DOCTEST_TEST_CASE("AHD carries fractional time across stage boundaries in both directions")
{
    IntegratedEnvelopeRig rig;
    rig.m_input.m_attackIncrement = 8.0f;
    rig.m_input.m_holdLoops = 2.0 / 64.0;
    rig.m_input.m_decayIncrement = 8.0f;
    DOCTEST_CHECK(rig.Process(7.75) == doctest::Approx(7.75 / 8.0));
    DOCTEST_CHECK(rig.Process(10.25) == doctest::Approx(7.75 / 8.0));
    DOCTEST_CHECK(rig.Process(7.5) == doctest::Approx(7.5 / 8.0));
    DOCTEST_CHECK(rig.Process(12.0) == doctest::Approx(0.75f));
    DOCTEST_CHECK(rig.Process(4.0) == doctest::Approx(0.5f));
}

DOCTEST_TEST_CASE("AHD retrigger resets integration while preserving the current output")
{
    IntegratedEnvelopeRig rig;
    DOCTEST_REQUIRE(rig.Process(40.0) == doctest::Approx(0.75f));
    rig.Trigger();
    DOCTEST_CHECK(rig.m_envelope.m_rawOutput == doctest::Approx(0.75f));
    DOCTEST_CHECK(rig.m_envelope.m_startOutput == doctest::Approx(0.75f));
    DOCTEST_CHECK(rig.Process(42.0) == doctest::Approx(0.875f));
    DOCTEST_CHECK(rig.Process(40.0) == doctest::Approx(0.75f));
    DOCTEST_CHECK(rig.Process(38.0) == doctest::Approx(0.75f));

    rig.m_input.m_release = true;
    DOCTEST_CHECK(rig.Process(38.0) == doctest::Approx(0.71875f));
    rig.Trigger();
    DOCTEST_CHECK(rig.Process(38.0) == doctest::Approx(0.71875f));
    DOCTEST_CHECK(rig.Process(39.0) == doctest::Approx(0.78125f));
}
