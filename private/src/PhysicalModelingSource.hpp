#pragma once

#include "MachinePadConfig.hpp"
#include "SampleTop.hpp"

#include "GeneratedFilterUI.hpp"
#include "MorphingTPTSVFGeneric.hpp"
#include "NonagonAHD.hpp"
#include "PhysicalModelingInitialize.hpp"
#include "PhysicalModelingProcess.hpp"
#include "PhysicalModelingSnapshot.hpp"
#include "MultiChannelNumber.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "TPTSVFLowPassGeneric.hpp"
#include "TunedDecayComb.hpp"
#include <cassert>

// Physical modeling source machine.
//
// Signal chain:
//   White Noise -> 2-pole SVF (with morph)
//   -> AHD envelope (inverted, exponential) -> Sample Rate Reducer
//   -> Fixed Butterworth low-pass and excitation gain
//   -> Tuned decay comb with phase-compensated two-pole low-pass damping
//
// One sample per call for every channel. Process takes the amplitude
// envelope from the caller; ProcessWithAHD runs the source's own AHD.
//
template <size_t Size>
struct PhysicalModelingSourceGeneric : MachinePadConfig
{
    using Vector = MultiChannelNumber<float, Size>;
    using Core = PhysicalModelingProcess<float, Size>;
    using Comb = TunedDecayCombGeneric<Size>;
    using SVF = MorphingTPTSVFGeneric<float, Size>;
    using LowPass = TPTSVFLowPassGeneric<float, Size>;

    // Calibrated to -6 dBFS RMS at the comb input with CUT and RATE fully
    // open, RES and MRPH at zero, and unity envelope gain.
    //
    static constexpr float x_excitationGain = 3.79f;

    struct Snapshot : PowerResponseSnapshot<Size>
    {
        using Base = PowerResponseSnapshot<Size>;
        using typename Base::Frequency;
        using typename Base::ResponseVector;
        GeneratedResponseSnapshot<SVF, &SVF::MagnitudeSquared> m_mainSVF;
        GeneratedResponseSnapshot<LowPass, &LowPass::MagnitudeSquared> m_excitationLowPass;
        typename Comb::Snapshot m_combFilter;
        Vector m_srrRate = Vector::Splat(1);
        Vector m_excitationGain = Vector::Splat(x_excitationGain);

        struct PreparedResponse
        {
            typename decltype(m_mainSVF)::PreparedResponse m_mainSVF;
            typename decltype(m_excitationLowPass)::PreparedResponse m_excitationLowPass;
        };

        void PrepareResponse(PreparedResponse& response) const
        {
            m_mainSVF.PrepareResponse(response.m_mainSVF);
            m_excitationLowPass.PrepareResponse(response.m_excitationLowPass);
        }

        ResponseVector PreSrrPower(const Frequency& frequency, const PreparedResponse& response) const
        {
            return m_mainSVF.MagnitudeSquaredResponses(frequency, response.m_mainSVF);
        }

        ResponseVector PostSrrPower(const Frequency& frequency, const PreparedResponse& response) const
        {
            return m_excitationLowPass.MagnitudeSquaredResponses(frequency, response.m_excitationLowPass)
                * m_combFilter.MagnitudeSquaredResponses(frequency)
                * (m_excitationGain * m_excitationGain);
        }

        ResponseVector PreSrrPower(const Frequency& frequency) const
        {
            return m_mainSVF.MagnitudeSquaredResponses(frequency);
        }

        ResponseVector PostSrrPower(const Frequency& frequency) const
        {
            return m_excitationLowPass.MagnitudeSquaredResponses(frequency)
                * m_combFilter.MagnitudeSquaredResponses(frequency)
                * (m_excitationGain * m_excitationGain);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency) const override
        {
            return PreSrrPower(frequency) * PostSrrPower(frequency);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency, const PreparedResponse& response) const
        {
            return PreSrrPower(frequency, response) * PostSrrPower(frequency, response);
        }
    };

    using UIState = TransferFunctionGeneric<Snapshot>;

    Snapshot MakeSnapshot() const
    {
        const auto captured = PhysicalModelingSnapshot<float, Size>::Process(m_state);
        Snapshot snapshot;
        using Morph = typename SVF::Snapshot;
        const auto& exciter = captured.m_exciter;
        snapshot.m_mainSVF = Morph{AdaptSVFCoefficients<decltype(Morph{}.m_svf)>(exciter.m_svf),
            exciter.m_low, exciter.m_band, exciter.m_high};
        snapshot.m_excitationLowPass = AdaptSVFCoefficients<typename LowPass::Snapshot>(captured.m_outputFilter);
        snapshot.m_combFilter = Comb::AdaptSnapshot(captured.m_comb);
        snapshot.m_srrRate = captured.m_reducer.m_rate;
        snapshot.m_excitationGain = captured.m_excitationGain;
        return snapshot;
    }

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot();
        });
    }

    using Envelope = NonagonAHDGeneric<Size>;

    typename Core::State m_state{};
    MultiChannelNumber<double, Size> m_resonancePhase;

    // Amplitude envelope for ProcessWithAHD
    //
    Envelope m_ahd;
    ScopeWriterHolderGeneric<Size> m_envelopeScopeWriter;

    // Encoder mappings. Cutoff and sample rate reduction are in cycles per
    // host sample; the AHD allows 100 us minimum attack and 500 us minimum
    // decay.
    //
    PhaseUtils::ExpParamGeneric<float, Size> m_mainSVFCutoffParam;
    PhaseUtils::ZeroedExpParamGeneric<float, Size> m_mainSVFResonanceParam;
    PhaseUtils::ExpParamGeneric<float, Size> m_sampleRateReducerFreqParam;
    typename Envelope::InputSetter m_ahdInputSetter;

    // Frequencies are in cycles per sample at the processing rate. The
    // envelope is the AHD output in [0, 1].
    //
    struct Input
    {
        Vector m_mainSVFCutoff;
        Vector m_mainSVFResonance;
        Vector m_mainSVFMorph;
        Vector m_sampleRateReducerFreq;
        Vector m_envelope;

        // Inverted like the amp section; drives m_envelope in ProcessWithAHD.
        //
        typename Envelope::Input m_ahdInput;

        Input()
            : m_mainSVFCutoff(Vector::Splat(0.001))
            , m_mainSVFResonance(Vector::Splat(0))
            , m_mainSVFMorph(Vector::Splat(0.5))
            , m_sampleRateReducerFreq(Vector::Splat(1))
            , m_envelope(Vector::Splat(0))
        {
            for (size_t i = 0; i < Size; ++i)
            {
                m_ahdInput.m_channels[i].m_amplitudePolarity = false;
            }
        }
    };

    explicit PhysicalModelingSourceGeneric(uint32_t seed)
        : m_mainSVFCutoffParam(0.001f, 0.499f)
        // Headroom lets the reducer reach the full-rate bypass.
        //
        , m_sampleRateReducerFreqParam(0.001f, 4.0001f)
        , m_ahdInputSetter(0.0001f, 2.5f, 0.0005f, 2.5f)
    {
        m_mainSVFResonanceParam.SetBaseByCenter(0.125);
        using Initialize = PhysicalModelingInitialize<float, Size>;
        const typename Initialize::Input input{static_cast<size_t>(seed),
            Vector::Splat(0.5f / SampleTimer::x_oversample), Vector::Splat(x_excitationGain)};
        Initialize::Process(m_state, input);
    }

    void SetScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_envelopeScopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::PhysicalModelingEnvelope), track));
    }

    void SetCombParams(const Vector& normalizedFrequency, const Vector& decayKnob, const Vector& dampKnob, double sampleRate)
    {
        Comb::SetParams(m_state.m_comb,
            normalizedFrequency.template Convert<double>(),
            decayKnob.template Convert<double>(),
            dampKnob.template Convert<double>(),
            sampleRate);
    }

    Vector Process(const Input& input)
    {
        Vector modOut[2];
        return Process(input, modOut);
    }

    Vector Process(const Input& input, Vector (&modOut)[2])
    {
        assert(Vector::IfLess(Vector(), input.m_sampleRateReducerFreq, Vector::Splat(1), Vector()) == Vector::Splat(1));
        const typename Core::Input controls{input.m_mainSVFCutoff, input.m_mainSVFResonance,
            input.m_mainSVFMorph, input.m_envelope, input.m_sampleRateReducerFreq};
        const auto output = Core::Process(m_state, controls);
        modOut[0] = output.m_noiseModulation;
        modOut[1] = output.m_envelopeModulation;
        return output.m_sample;
    }

    SampleTopGeneric<Size> AdvanceTop()
    {
        return SampleTopGeneric<Size>::Advance(m_resonancePhase, Comb::GetTargetResonanceFrequency(m_state.m_comb));
    }

    // Runs the AHD into the envelope, then the source.
    //
    Vector ProcessWithAHD(Input& input)
    {
        Vector modOut[2];
        return ProcessWithAHD(input, modOut);
    }

    Vector ProcessWithAHD(Input& input, Vector (&modOut)[2])
    {
        input.m_envelope = m_ahd.Process(input.m_ahdInput);
        m_envelopeScopeWriter.Write(input.m_envelope);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const auto& envelope = m_ahd.m_channels[lane];
            if (envelope.m_triggered)
            {
                m_envelopeScopeWriter.RecordStartAtVoice(lane, 0.0);
            }

            if (envelope.m_voiceCellCrossed && envelope.m_state == AHD::State::Idle
                && m_envelopeScopeWriter.IsStartedAtVoice(lane))
            {
                m_envelopeScopeWriter.RecordEndAtVoice(lane);
            }
        }

        return Process(input, modOut);
    }

    void PopulateUIState(UIState* uiState, size_t channel) const
    {
        uiState->m_history.Push(MakeSnapshot());
    }

    void PopulateUIState(UIState* uiState) const
    {
        static_assert(Size == 1, "multi-channel sources must name the channel to publish");
        PopulateUIState(uiState, 0);
    }

    void SetEncoderParams(
        SmartGridOneEncoders& encoders,
        Input& input,
        size_t track,
        const Vector& baseFreq)
    {
        using Param = SmartGridOneEncoders::Param;

        // Row 0: Main SVF params + sample rate reduction
        //
        input.m_mainSVFCutoff = m_mainSVFCutoffParam.Update(encoders.GetValue<Size>(Param::PMMainSVFCutoff, track)) / SampleTimer::x_oversample;
        input.m_mainSVFResonance = m_mainSVFResonanceParam.Update(encoders.GetValue<Size>(Param::PMMainSVFResonance, track));
        input.m_mainSVFMorph = encoders.GetValue<Size>(Param::PMMainSVFMorph, track);
        input.m_sampleRateReducerFreq = m_sampleRateReducerFreqParam.Update(
            encoders.GetValue<Size>(Param::PMSampleRateReduction, track)) / SampleTimer::x_oversample;

        // Row 1: AHD envelope params (inverted like amp section)
        //
        m_ahdInputSetter.Set(
            encoders.GetValue<Size>(Param::PMAHDAttack, track),
            encoders.GetValue<Size>(Param::PMAHDHold, track),
            encoders.GetValue<Size>(Param::PMAHDDecay, track),
            encoders.GetValue<Size>(Param::PMAmplitude, track),
            false,
            input.m_ahdInput);

        // Row 2: Comb filter params. The feedback knob is mapped in the comb
        // filter to signed damping time; the comb computes exact coefficients
        // from these when its next crossfade starts.
        //
        SetCombParams(
            baseFreq,
            encoders.GetValue<Size>(Param::PMCombFeedback, track),
            encoders.GetValue<Size>(Param::PMCombDampenCutoff, track),
            static_cast<double>(SampleTimer::x_sampleRate));
    }
};

using PhysicalModelingSource = PhysicalModelingSourceGeneric<1>;
using TrioPhysicalModelingSource = PhysicalModelingSourceGeneric<3>;
