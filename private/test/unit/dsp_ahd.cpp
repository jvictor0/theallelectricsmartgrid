// WP-6: AHD envelope unit tests.
//
// Tests cover:
//   - Shape: monotone attack to peak, hold, monotone decay to ~0
//   - Attack/decay time scaling (faster attack = fewer samples to peak)
//   - Re-trigger mid-decay (returns to attack, no NaN, bounded)
//   - Continuity under TheoryOfTime multiplier change (key discontinuity check)
//   - NaN-clean under normal and edge-case parameters
//
// NOTE: DOCTEST_CONFIG_NO_SHORT_MACRO_NAMES is defined for this target.
// Use DOCTEST_-prefixed macros.

#include "doctest.h"

#include <array>
#include <cmath>
#include <memory>
#include <vector>

#include "../support/GlobalEnv.hpp"
#include "../support/TimeRig.hpp"
#include "../support/NanScan.hpp"
#include "../support/Continuity.hpp"

#include "AHD.hpp"
#include "NonagonAHD.hpp"
#include "SmartGridOneEncoders.hpp"

namespace
{
void StartHeld(AHD& envelope, const AHD::Input& input)
{
    AHD::Input trigger = input;
    trigger.m_attackIncrement = 4.0f;
    trigger.m_holdLoops = 1.0;
    trigger.m_trig = true;
    envelope.Process(trigger);
    trigger.m_deltaPhase = 0.25;
    envelope.Process(trigger);
    DOCTEST_REQUIRE(envelope.m_rawOutput == 1.0);
}

template<size_t Size>
void CheckFixedProfile(typename NonagonAHDGeneric<Size>::Profile profile,
    typename AHDGeneric<Size>::InputSetter reference)
{
    using Envelope = NonagonAHDGeneric<Size>;
    Envelope envelope(profile);
    const auto& mapping = envelope.m_state->m_processor.m_mapping;
    const auto& range = mapping.m_ranges;
    const auto lane = [](const auto& value, size_t index)
    {
        if constexpr (Size == 1)
        {
            return value;
        }
        else
        {
            return value[index];
        }
    };
    for (size_t i = 0; i < Size; ++i)
    {
        DOCTEST_CHECK(lane(range.m_attackMin, i) == reference.m_attack.m_factor);
        DOCTEST_CHECK(lane(range.m_attackLogRatio, i) == reference.m_attack.m_log2Base[i]);
        DOCTEST_CHECK(lane(range.m_decayMin, i) == reference.m_decay.m_factor);
        DOCTEST_CHECK(lane(range.m_decayLogRatio, i) == reference.m_decay.m_log2Base[i]);
        DOCTEST_CHECK(lane(range.m_holdLogBase, i) == reference.m_hold.m_log2Base);
        DOCTEST_CHECK(lane(range.m_holdDenominator, i) == reference.m_hold.m_base - 1);
        DOCTEST_CHECK(lane(mapping.m_attack.m_previous, i) == 0.0f);
        DOCTEST_CHECK(lane(mapping.m_decay.m_previous, i) == 0.0f);
        DOCTEST_CHECK(lane(mapping.m_hold.m_previous, i) == 0.0f);
        DOCTEST_CHECK(lane(mapping.m_attack.m_mapped, i) == reference.m_attack.m_expParam[i]);
        DOCTEST_CHECK(lane(mapping.m_decay.m_mapped, i) == reference.m_decay.m_expParam[i]);
        DOCTEST_CHECK(lane(mapping.m_hold.m_mapped, i) == reference.m_hold.m_expParam[i]);
    }

    using Param = SmartGridOneEncoders::Param;
    using Vector = typename Envelope::Vector;
    SmartGridOneContext context;
    auto encoders = std::make_unique<SmartGridOneEncoders>(&context);
    typename Envelope::LiveInput signal{};
    const bool excitation = profile == Envelope::Profile::Excitation;
    const std::array ids = excitation
        ? std::array{Param::PMAHDAttack, Param::PMAHDHold, Param::PMAHDDecay}
        : std::array{Param::ModAHDAttack, Param::ModAHDHold, Param::ModAHDDecay};
    for (const float knob : {0.0f, 1.0f, 1.0f, 0.0f})
    {
        const QuadFloat packed(knob, 1.0f - knob, knob, 1.0f - knob);
        const Vector expectedKnobs(packed.m_values);
        for (const Param id : ids)
        {
            encoders->m_encoderBankBank.m_valueCaches[0][SmartGridOneEncoders::EncoderIndex(id, 0)] = packed;
        }

        if (excitation)
        {
            envelope.template Process<Envelope::Role::Excitation>(*encoders, 0, signal, nullptr);
        }
        else
        {
            envelope.template Process<Envelope::Role::Modulation>(*encoders, 0, signal, nullptr);
        }

        const auto attack = reference.m_attack.Update(Vector::Splat(1.0f) - expectedKnobs);
        const auto decay = reference.m_decay.Update(Vector::Splat(1.0f) - expectedKnobs);
        const auto hold = reference.m_hold.Update(expectedKnobs);
        const auto& installed = envelope.m_state->m_processor.m_spec;
        for (size_t i = 0; i < Size; ++i)
        {
            DOCTEST_CHECK(lane(installed.m_attackIncrement, i) == attack[i]);
            DOCTEST_CHECK(lane(installed.m_decayIncrement, i) == decay[i]);
            DOCTEST_CHECK(lane(installed.m_holdLoops, i) == hold[i]);
        }
    }
}
}

DOCTEST_TEST_CASE("AHD: fixed profiles preserve the binary32 endpoints and cache seeds")
{
    CheckFixedProfile<1>(NonagonAHDGeneric<1>::Profile::Voice, {});
    CheckFixedProfile<3>(NonagonAHDGeneric<3>::Profile::Voice, {});
    CheckFixedProfile<1>(NonagonAHDGeneric<1>::Profile::Excitation, {0.0001f, 2.5f, 0.0005f, 2.5f});
    CheckFixedProfile<3>(NonagonAHDGeneric<3>::Profile::Excitation, {0.0001f, 2.5f, 0.0005f, 2.5f});
}

namespace
{
template<size_t Size>
void CheckReturnFromIdleHistory()
{
    using Envelope = NonagonAHDGeneric<Size>;
    Envelope envelope(Envelope::Profile::Voice);
    SmartGridOneContext context;
    auto encoders = std::make_unique<SmartGridOneEncoders>(&context);
    typename Envelope::LiveInput signal{};
    const auto step = [&]()
    {
        envelope.template Process<Envelope::Role::Modulation>(*encoders, 0, signal, nullptr);
    };

    signal.m_channels[0].m_trig = true;
    signal.m_channels[0].m_deltaPhase = 0.001;
    step();
    signal.m_channels[0].m_trig = false;
    DOCTEST_REQUIRE(envelope.Observation(0).m_stage != 0);
    signal.m_nonagon = &NonagonEnvelopeContext::Empty();
    step();
    DOCTEST_REQUIRE(envelope.Observation(0).m_stage == 0);
    const auto& standalone = envelope.Voice(0).m_standalone;
    DOCTEST_REQUIRE(standalone.m_stage != 0);
    const auto position = standalone.m_position;
    signal.m_nonagon = nullptr;
    step();
    DOCTEST_CHECK(envelope.Observation(0).m_stage == 0);
    DOCTEST_CHECK(standalone.m_position == position);
}
}

DOCTEST_TEST_CASE("AHD: returning from idle history keeps standalone memory parked until a trigger")
{
    CheckReturnFromIdleHistory<1>();
    CheckReturnFromIdleHistory<3>();
}

DOCTEST_TEST_CASE("AHD: consumes simultaneous events once and accepts the next trigger")
{
    AHD envelope;
    AHD::Input input;
    input.m_attackIncrement = 1.0f;
    input.m_decayIncrement = 1.0f;
    input.m_trig = true;
    input.m_release = true;
    input.m_deltaPhase = 0.25;

    DOCTEST_CHECK(envelope.Process(input) == 0.0f);
    DOCTEST_CHECK_FALSE(input.m_trig);
    DOCTEST_CHECK_FALSE(input.m_release);
    DOCTEST_CHECK(envelope.m_triggered);
    DOCTEST_CHECK(envelope.m_state == AHD::State::Running);

    DOCTEST_CHECK(envelope.Process(input) == doctest::Approx(0.25f));
    DOCTEST_CHECK(envelope.Process(input) == doctest::Approx(0.5f));
    DOCTEST_CHECK(envelope.m_startOutput == 0.0f);
    DOCTEST_CHECK_FALSE(envelope.m_triggered);
    DOCTEST_CHECK(envelope.m_state == AHD::State::Running);

    input.m_trig = true;
    DOCTEST_CHECK(envelope.Process(input) == doctest::Approx(0.5f));
    DOCTEST_CHECK(envelope.m_startOutput == doctest::Approx(0.5f));
    DOCTEST_CHECK_FALSE(input.m_trig);
    DOCTEST_CHECK(envelope.m_triggered);
}

DOCTEST_TEST_CASE("AHD: consumes release even while idle")
{
    AHD envelope;
    AHD::Input input;
    input.m_releaseDelta = 1.0 / 8.0;
    input.m_release = true;
    DOCTEST_CHECK(envelope.Process(input) == 0.0f);
    DOCTEST_CHECK_FALSE(input.m_release);
    DOCTEST_CHECK(envelope.m_state == AHD::State::Idle);

    StartHeld(envelope, input);
    input.m_decayIncrement = 1.0f;
    input.m_release = true;
    DOCTEST_CHECK(envelope.Process(input) == doctest::Approx(0.875f));
    DOCTEST_CHECK_FALSE(input.m_release);
    DOCTEST_CHECK(envelope.m_state == AHD::State::Release);
    DOCTEST_CHECK(envelope.Process(input) == doctest::Approx(0.75f));
}

DOCTEST_TEST_CASE("AHD: fractional release calls preserve duration at different tempos")
{
    for (double tempoScale : {0.5, 1.0, 2.0})
    {
        DOCTEST_CAPTURE(tempoScale);
        AHD base;
        AHD oversampled;
        AHD::Input input;
        input.m_releaseDelta = tempoScale / 8.0;
        input.m_release = true;
        input.m_decayIncrement = 1.0f;
        AHD::Input oversampledInput = input;
        oversampledInput.m_releaseFactor = 0.25f;
        StartHeld(base, input);
        StartHeld(oversampled, oversampledInput);
        size_t samples = static_cast<size_t>(8.0 / tempoScale);

        for (size_t sample = 0; sample < samples; ++sample)
        {
            base.Process(input);
            for (size_t subSample = 0; subSample < 4; ++subSample)
            {
                oversampled.Process(oversampledInput);
            }

            DOCTEST_CHECK(base.m_rawOutput == doctest::Approx(1.0 - (sample + 1) * tempoScale / 8.0));
            DOCTEST_CHECK(oversampled.m_rawOutput == doctest::Approx(base.m_rawOutput));
            DOCTEST_CHECK(oversampled.m_state == base.m_state);
            DOCTEST_CHECK_FALSE(input.m_release);
            DOCTEST_CHECK_FALSE(oversampledInput.m_release);
        }

        DOCTEST_CHECK(base.m_state == AHD::State::Idle);
        DOCTEST_CHECK(oversampled.m_state == AHD::State::Idle);
        DOCTEST_CHECK(base.m_changed);
        DOCTEST_CHECK(oversampled.m_changed);
    }
}

DOCTEST_TEST_CASE("AHD: release integrates the basic clock through Stop and live tempo changes")
{
    GlobalEnv::ResetPerTest();
    TimeRig clock;
    clock.SetGlobalPeriodSamples(128.0);
    clock.SetRunning(true);
    clock.AdvanceSamples(10);

    AHD envelope;
    AHD::Input input;
    input.m_attackIncrement = 128.0f;
    input.m_holdLoops = 4.0;
    input.m_decayIncrement = 6.0f;
    AHDControl<1> control;
    auto advance = [&]()
    {
        clock.AdvanceSample();
        control.m_deltaPhase = clock.Get()->GetModulatedGlobalPhaseIncrement();
        control.m_releaseDelta = clock.Get()->GetUnmodulatedGlobalPhaseIncrement();
        input.Set(control);
        return envelope.Process(input);
    };

    control.m_holdFactor = 0.25;
    control.m_trig.Set(0, true);
    DOCTEST_CHECK(advance() == 0.0f);
    control.m_trig.Set(0, false);
    DOCTEST_REQUIRE(advance() == 1.0f);

    control.m_release.Set(0, true);
    clock.GetInput().m_modIndex.Update(1.0f);
    DOCTEST_CHECK(advance() == doctest::Approx(0.953125f));
    DOCTEST_CHECK(envelope.m_state == AHD::State::Release);

    clock.SetRunning(false);
    DOCTEST_CHECK(advance() == doctest::Approx(0.90625f));
    DOCTEST_CHECK(clock.GlobalPhase() == 0.0);

    control.m_holdFactor = 0.125;
    clock.SetMultiplier(0, 7);
    clock.SetGlobalPeriodSamples(64.0);
    DOCTEST_CHECK(advance() == doctest::Approx(0.8125f));
    DOCTEST_CHECK(envelope.m_holdFactor == 0.25);

    for (size_t sample = 0; sample < 9; ++sample)
    {
        DOCTEST_CHECK(advance() == doctest::Approx(std::max(0.0, 0.8125 - (sample + 1) * 3.0 / 32.0)));
        DOCTEST_CHECK_FALSE(clock.IsRunning());
        DOCTEST_CHECK(clock.GlobalPhase() == 0.0);
    }

    DOCTEST_CHECK(envelope.m_state == AHD::State::Idle);
    DOCTEST_CHECK(envelope.m_changed);
}

DOCTEST_TEST_CASE("AHD: ten second explicit release retains precision at unit clock scaling")
{
    AHD envelope;
    AHD::Input input;
    input.m_releaseDelta = 1.0 / SampleTimer::SecondsToSamples(4.0);
    AHD::InputSetter setter;
    setter.Set(0.0f, 0.0f, 1.0f, 1.0f, true, input);
    StartHeld(envelope, input);
    const size_t x_expectedSamples = static_cast<size_t>(SampleTimer::SecondsToSamples(10.0));
    size_t samples = 0;
    float midpoint = 0.0f;
    while (envelope.m_state != AHD::State::Idle && samples < x_expectedSamples + 2)
    {
        // The gate retains its release request until the next trigger.
        //
        input.m_release = true;
        envelope.Process(input);
        ++samples;
        if (samples == x_expectedSamples / 2)
        {
            midpoint = envelope.m_output;
        }
    }

    DOCTEST_CHECK(std::abs(midpoint - 0.5f) < 1e-6f);
    DOCTEST_CHECK(std::abs(static_cast<double>(samples) - x_expectedSamples) <= 1.0);
    DOCTEST_CHECK(envelope.m_state == AHD::State::Idle);
    DOCTEST_CHECK(envelope.m_output == 0.0f);
    DOCTEST_CHECK(envelope.m_changed);
}

DOCTEST_TEST_CASE("AHD: release factor leaves phase-driven attack hold and decay unchanged")
{
    AHD::Input input;
    input.m_attackIncrement = 10.0f;
    input.m_holdLoops = 0.1;
    input.m_decayIncrement = 10.0f;
    AHD::Input oversampledInput = input;
    oversampledInput.m_releaseFactor = 0.25f;
    const double x_phases[] = {0.05, 0.15, 0.25};
    const float x_outputs[] = {0.5f, 1.0f, 0.5f};
    for (size_t stage = 0; stage < 3; ++stage)
    {
        AHD base;
        AHD oversampled;
        input.m_trig = true;
        oversampledInput.m_trig = true;
        base.Process(input);
        oversampled.Process(oversampledInput);
        input.m_deltaPhase = x_phases[stage];
        oversampledInput.m_deltaPhase = x_phases[stage];
        DOCTEST_CHECK(base.Process(input) == doctest::Approx(x_outputs[stage]));
        DOCTEST_CHECK(oversampled.Process(oversampledInput) == doctest::Approx(x_outputs[stage]));
    }
}

// ---------------------------------------------------------------------------
// Helper: set up a minimal AHD + TimeRig + AHDControl and run for N samples.
// Returns the per-sample output vector.
//
// attack, hold, decay: InputSetter parameters in [0,1].
//   attack=0.0 => fastest (shortest attack time).
// ---------------------------------------------------------------------------
//
namespace
{

struct AHDRig
{
    TimeRig         rig;
    AHD             ahd;
    AHD::Input      input;
    AHD::InputSetter setter;
    AHDControl<1> control;

    AHDRig()
    {
        rig.SetGlobalPeriodSamples(48000.0);
        rig.SetRunning(true);
        rig.AdvanceSamples(16);
    }

    void SetAHD(float attack, float hold, float decay)
    {
        setter.Set(attack, hold, decay, 1.0f, true, input);
    }

    void Trigger()
    {
        control.m_trig.Set(0, true);
    }

    float ProcessOneSample()
    {
        control.m_deltaPhase = rig.Get()->GetModulatedGlobalPhaseIncrement();
        control.m_releaseDelta = rig.Get()->GetUnmodulatedGlobalPhaseIncrement();
        input.Set(control);
        control.m_trig.Set(0, false);
        float out = ahd.Process(input);
        rig.AdvanceSample();
        return out;
    }

    std::vector<float> Run(size_t n)
    {
        std::vector<float> buf;
        buf.reserve(n);
        for (size_t i = 0; i < n; ++i)
        {
            buf.push_back(ProcessOneSample());
        }
        return buf;
    }
};

} // anonymous namespace

// ---------------------------------------------------------------------------
// Test 1: Shape — rises to peak ~1, holds, decays to ~0
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: shape — monotone rise, hold, monotone decay")
{
    GlobalEnv::ResetPerTest();

    // Select the fastest attack and decay with a zero-length hold.
    //
    AHDRig r;
    r.SetAHD(0.0f, 0.0f, 0.0f);
    r.Trigger();

    // Run past both boundaries at the rig's fixed phase rate.
    //
    const size_t totalSamples = 7000 * SampleTimer::x_oversample;
    std::vector<float> buf = r.Run(totalSamples);

    // NaN-clean
    //
    TestNan::AssertClean(buf.data(), buf.size());

    // Find peak
    //
    float peak = 0.0f;
    size_t peakIdx = 0;
    for (size_t i = 0; i < buf.size(); ++i)
    {
        if (buf[i] > peak) { peak = buf[i]; peakIdx = i; }
    }

    DOCTEST_CHECK(peak > 0.8f);    // must reach near-full amplitude

    // After peak, must decay — last sample should be near 0
    //
    DOCTEST_CHECK(buf.back() < 0.05f);

    // Bounded in [0, 1+eps]
    //
    for (size_t i = 0; i < buf.size(); ++i)
    {
        DOCTEST_CHECK(buf[i] >= -0.001f);
        DOCTEST_CHECK(buf[i] <= 1.001f);
    }

    // Attack phase: monotone within float noise tolerance.
    //
    {
        float prev = 0.0f;
        for (size_t i = 0; i < peakIdx; ++i)
        {
            DOCTEST_CHECK(buf[i] >= prev - 0.002f);
            if (buf[i] > prev) prev = buf[i];
        }
    }

    // Decay phase: monotone from peak down.
    //
    {
        float prev = peak;
        for (size_t i = peakIdx; i < buf.size(); ++i)
        {
            DOCTEST_CHECK(buf[i] <= prev + 0.002f);
            if (buf[i] < prev) prev = buf[i];
        }
    }
}

// ---------------------------------------------------------------------------
// Test 2: Attack time scaling — faster attack reaches peak in fewer samples
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: faster attack parameter reaches peak sooner")
{
    auto measurePeakSample = [](float attackParam) -> size_t
    {
        GlobalEnv::ResetPerTest();
        AHDRig r;
        r.SetAHD(attackParam, 0.0f, 0.0f);
        r.Trigger();

        float peak = 0.0f;
        size_t peakIdx = 0;
        for (size_t i = 0; i < 3000 * SampleTimer::x_oversample; ++i)
        {
            float v = r.ProcessOneSample();
            if (v > peak) { peak = v; peakIdx = i; }
        }
        return peakIdx;
    };

    size_t fastIdx = measurePeakSample(0.0f);   // attack=0 => fastest
    size_t slowIdx = measurePeakSample(0.7f);   // attack=0.7 => much slower

    DOCTEST_CHECK(fastIdx < slowIdx);
    // Fast should be at least 3x quicker than slow
    //
    DOCTEST_CHECK(fastIdx * 3 < slowIdx);
}

// ---------------------------------------------------------------------------
// Test 3: Decay time scaling — faster decay reaches zero in fewer samples
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: faster decay parameter returns to zero sooner")
{
    auto measureIdleSample = [](float decayParam) -> size_t
    {
        GlobalEnv::ResetPerTest();
        AHDRig r;
        r.SetAHD(0.0f, 0.0f, decayParam);
        r.Trigger();

        for (size_t i = 0; i < 50000; ++i)
        {
            float v = r.ProcessOneSample();
            if (v < 0.01f && i > 100) return i;
        }
        return 50000;
    };

    size_t fastDecay = measureIdleSample(0.0f);   // decay=0 => fastest
    size_t slowDecay = measureIdleSample(0.7f);   // decay=0.7 => slower

    DOCTEST_CHECK(fastDecay < slowDecay);
}

// ---------------------------------------------------------------------------
// Test 4: Re-trigger mid-decay — returns to attack phase, stays bounded, no NaN
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: re-trigger mid-decay restarts attack without NaN")
{
    GlobalEnv::ResetPerTest();
    AHDRig r;
    r.SetAHD(0.0f, 0.0f, 0.0f);

    std::vector<float> buf;

    // Initial trigger
    //
    r.Trigger();
    // Advance past the attack into decay
    //
    for (size_t i = 0; i < 60; ++i)
    {
        buf.push_back(r.ProcessOneSample());
    }

    // Re-trigger mid-decay
    //
    r.Trigger();
    for (size_t i = 0; i < 3000; ++i)
    {
        buf.push_back(r.ProcessOneSample());
    }

    TestNan::AssertClean(buf.data(), buf.size());

    for (float v : buf)
    {
        DOCTEST_CHECK(v >= -0.001f);
        DOCTEST_CHECK(v <= 1.001f);
    }

    // Envelope should have opened after re-trigger (not stuck at 0)
    //
    float maxAfterRetrig = 0.0f;
    for (size_t i = 100; i < buf.size(); ++i)
    {
        maxAfterRetrig = std::max(maxAfterRetrig, buf[i]);
    }
    DOCTEST_CHECK(maxAfterRetrig > 0.3f);
}

// ---------------------------------------------------------------------------
// Test 5: Continuity under TheoryOfTime multiplier change
//
// The requested multiplier does not take effect until its topology boundary.
// Keep the envelope alive through that boundary and require its captured timing
// to remain unchanged after ordinary control refreshes publish the new values.
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: accepted multiplier change does not rescale a running envelope")
{
    GlobalEnv::ResetPerTest();

    AHDRig r;
    r.rig.SetGlobalPeriodSamples(1024.0);
    r.SetAHD(1.0f, 0.0f, 1.0f);
    r.input.m_attackIncrement = 0.25f;
    r.control.m_holdFactor = 0.5;
    r.Trigger();
    const double origin = r.rig.GlobalPhase();
    r.Run(64);
    r.rig.SetMultiplier(4, 4);
    r.control.m_holdFactor = 0.25;

    bool accepted = false;
    for (size_t i = 0; i < 2048; ++i)
    {
        r.ProcessOneSample();
        if (r.rig.Get()->GetCycleRatio(4) == 4)
        {
            accepted = true;
            break;
        }
    }

    DOCTEST_REQUIRE(accepted);
    DOCTEST_CHECK(r.ahd.m_holdFactor == 0.5);
    const double phase = r.rig.GlobalPhase();
    DOCTEST_CHECK(r.ProcessOneSample() == doctest::Approx((phase - origin) * 0.25));
}

// ---------------------------------------------------------------------------
// Test 6: Continuity under tempo change mid-envelope
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: continuity under tempo change")
{
    GlobalEnv::ResetPerTest();

    //
    // The supplied delta reflects the live transport tempo change.
    //
    AHDRig r;
    r.SetAHD(0.0f, 0.0f, 0.3f);
    r.Trigger();

    const size_t preSamples = 200;
    const size_t postSamples = 500;

    std::vector<float> buf;
    buf.reserve(preSamples + postSamples);

    for (size_t i = 0; i < preSamples; ++i)
    {
        buf.push_back(r.ProcessOneSample());
    }

    // Halve the global period to double the live transport tempo.
    //
    r.rig.SetGlobalPeriodSamples(24000.0);

    for (size_t i = 0; i < postSamples; ++i)
    {
        buf.push_back(r.ProcessOneSample());
    }

    TestNan::AssertClean(buf.data(), buf.size());

    float preMaxDelta = TestContinuity::MaxAbsDelta(buf.data(), preSamples);
    float threshold = std::max(0.1f, preMaxDelta * 3.0f);
    size_t transStart = (preSamples > 5) ? preSamples - 5 : 0;
    size_t transEnd   = std::min(preSamples + 20, buf.size());
    const float* transPtr = buf.data() + transStart;
    size_t transLen = transEnd - transStart;

    float transMaxDelta = TestContinuity::MaxAbsDelta(transPtr, transLen);
    size_t discont = TestContinuity::DiscontinuityCount(transPtr, transLen, 0.1f);
    DOCTEST_CHECK(discont == 0);
    DOCTEST_CHECK(transMaxDelta <= threshold);
}

// ---------------------------------------------------------------------------
// Test 7: NaN-clean under extreme/edge-case parameters
// ---------------------------------------------------------------------------
//
DOCTEST_TEST_CASE("AHD: NaN-clean with extreme parameter values")
{
    struct Params { float a, h, d; };
    Params cases[] = {
        {0.0f, 0.0f, 0.0f},   // all fastest
        {1.0f, 1.0f, 1.0f},   // all slowest (will barely move)
        {0.0f, 1.0f, 0.0f},   // fast attack, long hold, fast decay
        {1.0f, 0.0f, 1.0f},   // slow attack, no hold, slow decay
    };

    for (auto& p : cases)
    {
        GlobalEnv::ResetPerTest();
        AHDRig r;
        r.SetAHD(p.a, p.h, p.d);
        r.Trigger();
        std::vector<float> buf = r.Run(1000);
        TestNan::AssertClean(buf.data(), buf.size());
    }
}
