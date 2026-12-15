#pragma once

#include "GeneratedNaiveReuppingLadder.hpp"
#include "LadderShapeInit.hpp"
#include "LadderShapeModule.hpp"
#include "LadderShapePrepared.hpp"
#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SquiggleBoyShapeBase.hpp"
#include "TPTSVFFilter.hpp"
#include "VoiceShapeLadderSnapshot.hpp"

// Reupping ladder low-pass into the sample rate reducer, then a 4-pole SVF
// high-pass, so the high-pass also removes bass the reducer generates. One
// sample per call for every channel.
//
template <size_t Size>
struct NaiveReuppingLadderShapeGeneric : SquiggleBoyShapeBase
{
    using Vector = MultiChannelNumber<float, Size>;
    using LowPass = GeneratedNaiveReuppingLadderGeneric<float, Size>;
    using HighPass = TPTSVF4PoleHighPassGeneric<float, Size>;
    using Capture = VoiceShapeLadderSnapshot<float, Size>;
    using Module = LadderShapeModule<float, Size>;
    using Initialize = LadderShapeInit<float, Size>;
    using Prepared = LadderShapePrepared<float, Size>;

    // Preserve the old half-power knob tuning approximately at low frequencies
    // while exposing the traditional stage corner over the same 12-octave span.
    //
    static constexpr float x_lpCutoffScale = 1.0f / LowPass::x_halfPowerRatio;

    struct Snapshot : PowerResponseSnapshot<Size>
    {
        using Base = PowerResponseSnapshot<Size>;
        using typename Base::Frequency;
        using typename Base::ResponseVector;
        typename LowPass::Snapshot m_lp;
        GeneratedResponseSnapshot<HighPass, &HighPass::MagnitudeSquared> m_hp;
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
        return MakeSnapshot(m_state);
    }

    template<class State>
    static Snapshot MakeSnapshot(const State& state)
    {
        const auto captured = Capture::Process(state.m_processor.m_core);
        Snapshot snapshot;
        snapshot.m_lp.m_controls = {captured.m_lowPass.m_cutoff, captured.m_lowPass.m_resonance,
            captured.m_lowPass.m_gain};
        using Response = typename HighPass::Snapshot;
        snapshot.m_hp = Response{
            AdaptSVFCoefficients<decltype(Response{}.m_stage1)>(captured.m_highPass.m_stage1),
            AdaptSVFCoefficients<decltype(Response{}.m_stage2)>(captured.m_highPass.m_stage2)};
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

    typename Module::State m_state{};

    NaiveReuppingLadderShapeGeneric()
    {
        Initialize::Process(m_state, typename Initialize::Input{
            {Vector::Splat(0.1f), Vector(), Vector::Splat(0.5f)},
            {Vector::Splat(0.1f), Vector::Splat(0.5f)}, Vector::Splat(1)});
    }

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
            , m_lpCutoffFactor(0.25f * x_lpCutoffScale, 1024.0f * x_lpCutoffScale)
            , m_hpCutoffFactor(0.25f, 256.0f)
            , m_saturationGain(0.25f, 5.0f)
            , m_sampleRateReducerFreq(1.0f, 2048.0f)
        {
            m_lpResonance.SetBaseByCenter(0.125);
            m_hpResonance.SetBaseByCenter(0.125);
        }
    };

    Vector Process(const Input& input, const Vector& x)
    {
        return ProcessPrepared(m_state, input, x);
    }

    template<class State>
    static Vector ProcessPrepared(State& state, const Input& input, const Vector& x)
    {
        return Prepared::Process(state, typename Prepared::Input{x,
            {{input.m_baseFreq, Vector::Splat(x_lpTrackingPivot), Vector::Splat(x_maxCutoff)},
                {input.m_lpCutoffFactor.m_expParam, input.m_hpCutoffFactor.m_expParam,
                    input.m_lpResonance.m_expParam, input.m_hpResonance.m_expParam,
                    input.m_saturationGain.m_expParam, input.m_sampleRateReducerFreq.m_expParam}}});
    }

    Vector Process(const SmartGridOneEncoders& encoders, size_t track,
        const Vector& baseFreq, const Vector& sample)
    {
        assert(track < SmartGridOneLayout::x_numTrios);
        assert(Vector::IfLess(Vector(), baseFreq, Vector::Splat(1), Vector()) == Vector::Splat(1));
        const typename Module::template Input<SmartGridOneEncoders::ContinuousView<Vector>> input{
            encoders.BorrowContinuousView<Vector>(),
            {sample, baseFreq, Vector::Splat(x_lpTrackingPivot), Vector::Splat(x_maxCutoff), track}};
        return Module::Process(m_state, input);
    }
};

using TrioNaiveReuppingLadderShape = NaiveReuppingLadderShapeGeneric<3>;
