#pragma once

#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SquiggleBoyShapeBase.hpp"
#include "TPTSVFFilter.hpp"
#include "VoiceShapeSVF.hpp"
#include "VoiceShapeSVFSnapshot.hpp"
#include "VoiceShapeSVFTuning.hpp"

// Saturated 2-pole SVF low-pass into the sample rate reducer, then a 2-pole
// SVF high-pass, so the high-pass also removes bass the reducer generates. One
// sample per call for every channel.
//
template <size_t Size>
struct SVF2PoleShapeGeneric : SquiggleBoyShapeBase
{
    using Vector = MultiChannelNumber<float, Size>;
    using Core = VoiceShapeSVF<float, Size>;
    using Capture = VoiceShapeSVFSnapshot<float, Size>;
    using Tuning = VoiceShapeSVFTuning<float, Size>;
    using LowPass = TPTSVFLowPassGeneric<float, Size>;
    using HighPass = TPTSVFHighPassGeneric<float, Size>;

    struct Snapshot : PowerResponseSnapshot<Size>
    {
        using Base = PowerResponseSnapshot<Size>;
        using typename Base::Frequency;
        using typename Base::ResponseVector;
        typename TPTSVFLowPassFilterGeneric<float, Size>::Snapshot m_lp;
        typename TPTSVFHighPassFilterGeneric<float, Size>::Snapshot m_hp;
        Vector m_srrRate = Vector::Splat(1);

        struct PreparedResponse
        {
            typename decltype(m_lp)::PreparedResponse m_lp;
            typename decltype(m_hp)::PreparedResponse m_hp;
        };

        void PrepareResponse(PreparedResponse& response) const
        {
            m_lp.PrepareResponse(response.m_lp);
            m_hp.PrepareResponse(response.m_hp);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency, const PreparedResponse& response) const
        {
            return m_lp.MagnitudeSquaredResponses(frequency, response.m_lp)
                * m_hp.MagnitudeSquaredResponses(frequency, response.m_hp);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency) const override
        {
            return m_lp.MagnitudeSquaredResponses(frequency) * m_hp.MagnitudeSquaredResponses(frequency);
        }
    };

    using UIState = TransferFunctionGeneric<Snapshot>;

    Snapshot MakeSnapshot() const
    {
        const auto captured = Capture::Process(m_state);
        Snapshot snapshot;
        snapshot.m_lp = AdaptSVFCoefficients<typename LowPass::Snapshot>(captured.m_lowPass);
        snapshot.m_hp = AdaptSVFCoefficients<typename HighPass::Snapshot>(captured.m_highPass);
        snapshot.m_srrRate = captured.m_reducer.m_rate;
        return snapshot;
    }

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

    typename Core::State m_state{};
    TPTSVFControlsGeneric<float, Size> m_lowPassControls;
    TPTSVFControlsGeneric<float, Size> m_highPassControls;

    // The base frequency is in cycles per sample.
    //
    struct Input
    {
        Vector m_baseFreq;
        PhaseUtils::ExpParamGeneric<float, Size> m_lpCutoffFactor;
        PhaseUtils::ExpParamGeneric<float, Size> m_hpCutoffFactor;
        PhaseUtils::ZeroedExpParamGeneric<float, Size> m_lpResonance;
        PhaseUtils::ZeroedExpParamGeneric<float, Size> m_hpResonance;
        PhaseUtils::ExpParamGeneric<float, Size> m_saturationGain;
        PhaseUtils::ExpParamGeneric<float, Size> m_sampleRateReducerFreq;

        Input()
            : m_baseFreq(Vector::Splat(PhaseUtils::VOctToNatural(0.0, SampleTimer::x_samplePeriod)))
            , m_lpCutoffFactor(0.25f, 1024.0f)
            , m_hpCutoffFactor(0.25f, 256.0f)
            , m_saturationGain(0.25f, 5.0f)
            , m_sampleRateReducerFreq(1.0f, 2048.0f)
        {
            m_lpResonance.SetBaseByCenter(0.125);
            m_hpResonance.SetBaseByCenter(0.125);
        }
    };

    SVF2PoleShapeGeneric()
    {
        const auto cutoff = Vector::Splat(0.1f);
        const auto q = Vector::Splat(0.5f);
        Tuning::Process(m_state, typename Tuning::Input{
            {cutoff, q}, {cutoff, q}, Vector::Splat(1), Vector::Splat(0.25f)});
    }

    Vector Process(const Input& input, const Vector& x)
    {
        const auto hpCutoff = input.m_hpCutoffFactor.m_expParam;
        const auto high = m_highPassControls.ClampCutoff(HighPassFreq(input.m_baseFreq, hpCutoff));
        const auto low = m_lowPassControls.ClampCutoff(
            LowPassFreq(input.m_baseFreq, hpCutoff, input.m_lpCutoffFactor.m_expParam));
        const auto highQ = m_highPassControls.m_resonance.Update(input.m_hpResonance.m_expParam);
        const auto lowQ = m_lowPassControls.m_resonance.Update(input.m_lpResonance.m_expParam);
        const auto rate = SampleRateReducerFreq(input.m_baseFreq, input.m_sampleRateReducerFreq.m_expParam);
        return Core::Process(m_state, typename Core::Input{
            {{low, lowQ}, {high, highQ}, rate, input.m_saturationGain.m_expParam}, x});
    }

    void SetEncoderParams(
        SmartGridOneEncoders& encoders,
        Input& input,
        size_t track,
        const Vector& baseFreq)
    {
        using Param = SmartGridOneEncoders::Param;

        input.m_baseFreq = baseFreq;
        input.m_lpCutoffFactor.Update(encoders.GetValue<Size>(Param::LPCutoff, track));
        input.m_hpCutoffFactor.Update(encoders.GetValue<Size>(Param::HPCutoff, track));
        input.m_lpResonance.Update(encoders.GetValue<Size>(Param::LPResonance, track));
        input.m_hpResonance.Update(encoders.GetValue<Size>(Param::HPResonance, track));
        input.m_saturationGain.Update(encoders.GetValue<Size>(Param::FilterDrive, track));
        input.m_sampleRateReducerFreq.Update(encoders.GetValue<Size>(Param::SampleRateReduction, track));
    }
};

using TrioSVF2PoleShape = SVF2PoleShapeGeneric<3>;
