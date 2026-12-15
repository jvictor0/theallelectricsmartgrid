#include "doctest.h"
#include "MultibandSaturator.hpp"
#include "LinkwitzRileySplitter4BandGeneric.hpp"
#include "SampleTimer.hpp"
#include "QuadMasterChain.hpp"
#include <memory>
#include <algorithm>
#include <cmath>
#include <complex>

namespace
{
template<size_t Channels>
void CheckGeneratedMastering(bool mono)
{
    using Saturator = MultibandSaturator<4, Channels>;
    using Vector = typename Saturator::Vector;
    // The scalar splitter uses the lookup-table tangent. Allow the rounding
    // difference accumulated by the two warps through the filter histories.
    //
    constexpr double x_referenceTolerance = 4e-6;
    Saturator saturator;
    typename Saturator::Input controls;
    LinkwitzRileySplitter4BandGeneric<float, 1> reference[Channels]{};
    for (size_t sample = 0; sample < 4096; ++sample)
    {
        controls.m_bassFreq.m_expParam = sample < 2048 ? 0.002f : 0.004f;
        controls.m_crossoverFreqFactor[0].m_expParam = 5;
        controls.m_crossoverFreqFactor[1].m_expParam = 5;
        controls.m_gain[0].m_expParam = 3;
        controls.m_gain[1].m_expParam = 0;
        controls.m_gain[2].m_expParam = 0.5f;
        controls.m_gain[3].m_expParam = sample % 256 == 0 ? 0 : 2;
        controls.m_masterGain.m_expParam = sample % 513 == 0 ? 0 : 1.4f;
        Vector input;
        float raw[4][Channels];
        float mean = 0;
        for (size_t lane = 0; lane < Channels; ++lane)
        {
            input[lane] = std::sin(0.031f * sample + lane) + 0.3f * std::sin(0.73f * sample);
            using Reference = LinkwitzRileySplitter4BandGeneric<float, 1>;
            typename Reference::LogicalSpec spec{};
            spec.m_tree.m_low.m_value = controls.m_bassFreq.m_expParam;
            spec.m_tree.m_value = spec.m_tree.m_low.m_value * controls.m_crossoverFreqFactor[0].m_expParam;
            spec.m_tree.m_high.m_value = spec.m_tree.m_value * controls.m_crossoverFreqFactor[1].m_expParam;
            reference[lane].ComputeCoefficients(spec);
            typename Reference::Input x{input[lane]};
            reference[lane].Process(x);
            for (size_t band = 0; band < 4; ++band)
            {
                raw[band][lane] = reference[lane].m_output.m_bands[band][0];
            }

            mean += raw[0][lane];
        }

        mean /= Channels;
        auto output = saturator.Process(controls, input, mono);
        for (size_t lane = 0; lane < Channels; ++lane)
        {
            float sum = 0;
            float sub = 0;
            for (size_t band = 0; band < 4; ++band)
            {
                const float before = (mono && band == 0 ? mean : raw[band][lane]) * controls.m_gain[band].m_expParam;
                const auto after = TanhSaturatorGeneric<float, 1, false>::Tanh(MultiChannelFloat<1>::Splat(before))[0];
                DOCTEST_CHECK(saturator.m_core.m_output.m_bands[band].m_before[lane] == doctest::Approx(before).epsilon(x_referenceTolerance).scale(1));
                DOCTEST_CHECK(saturator.m_core.m_output.m_bands[band].m_after[lane] == doctest::Approx(after).epsilon(x_referenceTolerance).scale(1));
                if (mono && band == 0)
                {
                    sub = after;
                }
                else
                {
                    sum += after;
                }
            }

            const auto before = (sum + sub) * controls.m_masterGain.m_expParam;
            const auto expected = TanhSaturatorGeneric<float, 1, false>::Tanh(MultiChannelFloat<1>::Splat(before))[0];
            DOCTEST_CHECK(output[lane] == doctest::Approx(expected).epsilon(x_referenceTolerance).scale(1));
            DOCTEST_CHECK(saturator.m_sub == doctest::Approx(sub).epsilon(x_referenceTolerance).scale(1));
        }

        for (const auto& meter : saturator.m_meter)
        {
            DOCTEST_CHECK(meter.m_frameSamples == (sample + 1) % SampleTimer::x_oversample);
        }

        DOCTEST_CHECK(saturator.m_masterMeter.m_frameSamples == (sample + 1) % SampleTimer::x_oversample);
    }
}
}

DOCTEST_TEST_CASE("Mastering modules preserve the seeded gains and each binary32 knob endpoint on both buses")
{
    SmartGridOneContext context;
    auto encoders = std::make_unique<SmartGridOneEncoders>(&context);
    DualMasteringChain master;
    DualMasteringChain::Input reference;
    using Param = SmartGridOneEncoders::Param;
    constexpr std::array ids{Param::LowEq, Param::LowMidEq, Param::HighMidEq, Param::HighEq,
        Param::LowBandCutoff, Param::MidBandCutoff, Param::HighBandCutoff, Param::MasterGain};
    for (unsigned int mask : {0u, 0x55u, 0xaau, 0xf0u, 0xffu, 0xffu, 0u})
    {
        std::array<float, ids.size()> knobs{};
        for (size_t i = 0; i < ids.size(); ++i)
        {
            knobs[i] = static_cast<float>((mask >> i) & 1u);
            encoders->m_encoderBankBank.m_valueCaches[0][SmartGridOneEncoders::EncoderIndex(ids[i], 0)] =
                QuadFloat::Splat(knobs[i]);
        }

        for (size_t band = 0; band < 4; ++band)
        {
            reference.SetGain(band, knobs[band]);
        }

        reference.SetBassFreq(knobs[4]);
        reference.SetCrossoverFreq(0, knobs[5]);
        reference.SetCrossoverFreq(1, knobs[6]);
        reference.SetMasterGain(knobs[7]);
        master.Process(*encoders, QuadFloat::Splat(0.0f), StereoFloat::Splat(0.0f));

        const auto check = [](const auto& c, const auto& expected)
        {
            DOCTEST_CHECK(c.m_low.m_mapped == expected.m_gain[0].m_expParam[0]);
            DOCTEST_CHECK(c.m_lowMid.m_mapped == expected.m_gain[1].m_expParam[0]);
            DOCTEST_CHECK(c.m_highMid.m_mapped == expected.m_gain[2].m_expParam[0]);
            DOCTEST_CHECK(c.m_high.m_mapped == expected.m_gain[3].m_expParam[0]);
            DOCTEST_CHECK(c.m_bass.m_mapped == expected.m_bassFreq.m_expParam[0]);
            DOCTEST_CHECK(c.m_midFactor.m_mapped == expected.m_crossoverFreqFactor[0].m_expParam[0]);
            DOCTEST_CHECK(c.m_highFactor.m_mapped == expected.m_crossoverFreqFactor[1].m_expParam[0]);
            DOCTEST_CHECK(c.m_gain.m_mapped == expected.m_masterGain.m_expParam[0]);
        };
        check(master.m_state.m_processor.m_quad.m_processor.m_curves, reference.m_quadMasteringChainInput.m_saturatorInput);
        check(master.m_state.m_processor.m_stereo.m_processor.m_curves, reference.m_stereoMasteringChainInput.m_saturatorInput);
    }
}

DOCTEST_TEST_CASE("MultibandSaturator: generated LR audio, packed cutoffs, meter taps and mono routing")
{
    CheckGeneratedMastering<2>(false);
    CheckGeneratedMastering<2>(true);
    CheckGeneratedMastering<4>(false);
    CheckGeneratedMastering<4>(true);
}

DOCTEST_TEST_CASE("MultibandSaturator: packed cutoff tuning matches the tangent across the clamped range")
{
    using Saturator = MultibandSaturator<4, 4>;
    Saturator saturator;
    Saturator reference;
    Saturator::Input controls;
    Saturator::Input clamped;
    controls.m_bassFreq.m_expParam = 0.0f;
    controls.m_crossoverFreqFactor[0].m_expParam = 0.0f;
    controls.m_crossoverFreqFactor[1].m_expParam = 0.0f;
    clamped.m_bassFreq.m_expParam = 0.0001f;
    clamped.m_crossoverFreqFactor[0].m_expParam = 1.0f;
    clamped.m_crossoverFreqFactor[1].m_expParam = 1.0f;
    const QuadFloat sample(0.1f, -0.2f, 0.3f, -0.4f);

    DOCTEST_CHECK(saturator.Process(controls, sample, true) == reference.Process(clamped, sample, true));
    const auto initial = saturator.MakeSnapshot();
    DOCTEST_CHECK(initial.m_splitter.m_tree.m_low.m_value.m_a2[0] > 0.0f);

    controls.m_bassFreq.m_expParam = 0.00001f;
    controls.m_crossoverFreqFactor[0].m_expParam = 0.5f;
    controls.m_crossoverFreqFactor[1].m_expParam = 0.5f;
    DOCTEST_CHECK(saturator.Process(controls, sample, true) == reference.Process(clamped, sample, true));

    controls.m_crossoverFreqFactor[0].m_expParam = 1.0f;
    controls.m_crossoverFreqFactor[1].m_expParam = 1.0f;
    for (size_t i = 0; i <= 4096; ++i)
    {
        const float cutoff = 0.5f * i / 4096;
        controls.m_bassFreq.m_expParam = cutoff;
        saturator.SetCoefficients(controls);
        const auto snapshot = saturator.MakeSnapshot();
        const auto expected = std::tan(M_PI * std::clamp(cutoff, 0.0001f, 0.499f));
        const auto& section = snapshot.m_splitter.m_tree.m_value;
        const auto& installed = saturator.m_core.m_state.m_splitter.m_tree.m_first;
        DOCTEST_CHECK(section.m_a1[0] == installed.m_a1[0]);
        DOCTEST_CHECK(section.m_a3[0] == installed.m_a3[0]);
        DOCTEST_CHECK(section.m_a2[0] / section.m_a1[0] == doctest::Approx(expected).epsilon(1e-6).scale(0));
    }
}

DOCTEST_TEST_CASE("MultibandSaturator: sampled power matches small common-channel input")
{
    using Saturator = MultibandSaturator<4, 2>;
    Saturator::Input input;
    input.m_bassFreq.m_expParam = 0.002f;
    input.m_crossoverFreqFactor[0].m_expParam = 5;
    input.m_crossoverFreqFactor[1].m_expParam = 5;
    input.m_gain[0].m_expParam = 0.5f;
    input.m_gain[1].m_expParam = 2;
    input.m_gain[2].m_expParam = 0;
    input.m_gain[3].m_expParam = 3;
    input.m_masterGain.m_expParam = 1.2f;
    for (bool mono : {false, true})
    {
        for (double frequency : {1.0 / 2048, 17.0 / 2048, 71.0 / 2048, 713.0 / 2048})
        {
            Saturator filter;
            std::complex<double> measured{};
            for (size_t k = 0; k < 16384; ++k)
            {
                const double angle = 2 * M_PI * frequency * k;
                const float x = static_cast<float>(1e-5 * std::cos(angle));
                const float y = filter.Process(input, Saturator::Vector::Splat(x), mono)[0];
                if (8192 <= k)
                {
                    measured += static_cast<double>(y) * std::complex<double>(std::cos(angle), -std::sin(angle));
                }
            }

            measured *= 2.0 / (8192 * 1e-5);
            const auto snapshot = filter.MakeSnapshot();
            const auto power = snapshot.MagnitudeSquaredResponse(ResponseFrequency::CyclesPerSample(frequency), 0);
            DOCTEST_CHECK(power == doctest::Approx(std::norm(measured)).epsilon(0.002).scale(1));
        }
    }
}

DOCTEST_TEST_CASE("MultibandSaturator: prepared response guards an untuned crossover at the endpoints")
{
    using Core = MultibandSaturator4BandCoreGeneric<float, 1>;
    Core::Snapshot snapshot{};
    snapshot.m_bandGain.fill(Core::Vector::Splat(1));
    snapshot.m_masterGain = Core::Vector::Splat(1);
    const auto prepared = Core::PrepareResponse(snapshot);
    for (double cycles : {0.0, 0.25, 0.5})
    {
        const auto f = ResponseFrequency::CyclesPerSample(cycles).Broadcast<Core::Vector>();
        DOCTEST_CHECK(Core::MagnitudeSquaredPrepared(prepared, f)[0] == 0.0f);
    }
}

DOCTEST_TEST_CASE("MultibandSaturator: normalizes subnormal crossover weights at DC")
{
    using Core = MultibandSaturator4BandCoreGeneric<float, 4>;
    using Vector = Core::Vector;
    Core::Snapshot snapshot{};
    snapshot.m_bandGain.fill(Vector::Splat(1));
    snapshot.m_masterGain = Vector::Splat(1);
    auto& tree = snapshot.m_splitter.m_tree;
    const auto setSection = [](auto& section)
    {
        section.m_a1 = Vector::Splat(1);
        section.m_a3 = Vector(1e-20f, 0.0f, 1e-30f, 0.5f);
    };
    setSection(tree.m_value);
    setSection(tree.m_low.m_value);
    setSection(tree.m_high.m_value);
    const auto prepared = Core::PrepareResponse(snapshot);
    DOCTEST_REQUIRE(std::fpclassify(prepared.m_middle.m_low[0]) == FP_SUBNORMAL);
    const auto dc = ResponseFrequency::CyclesPerSample(0.0).Broadcast<Vector>();
    const Vector expected(1, 0, 0, 1);
    DOCTEST_CHECK(Core::MagnitudeSquaredPrepared(prepared, dc) == expected);
    DOCTEST_CHECK(Core::MagnitudeSquared(snapshot, dc) == expected);
}

DOCTEST_TEST_CASE("Meter: externally computed saturation preserves frame boundaries and reduction")
{
    MeterGeneric<float, 4> direct;
    MeterGeneric<float, 4> recorded;
    for (size_t k = 0; k < 1003; ++k)
    {
        QuadFloat before(0, 1e-15f, -0.1f * (k % 40), 0.03f * (k % 100));
        QuadFloat reduction;
        const auto after = direct.ProcessAndSaturate(before, &reduction);
        const auto externalReduction = recorded.RecordSaturated(before, after);
        DOCTEST_CHECK(reduction == externalReduction);
        DOCTEST_CHECK(direct.m_rms == recorded.m_rms);
        DOCTEST_CHECK(direct.m_peak == recorded.m_peak);
        DOCTEST_CHECK(direct.m_reduction == recorded.m_reduction);
        DOCTEST_CHECK(direct.m_frameSquares == recorded.m_frameSquares);
        DOCTEST_CHECK(direct.m_frameMagnitude == recorded.m_frameMagnitude);
        DOCTEST_CHECK(direct.m_frameReduction == recorded.m_frameReduction);
        DOCTEST_CHECK(direct.m_samplesSincePeak == recorded.m_samplesSincePeak);
        DOCTEST_CHECK(recorded.m_frameSamples == (k + 1) % SampleTimer::x_oversample);
    }
}
