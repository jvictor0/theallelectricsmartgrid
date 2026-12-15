#pragma once

#include "PhysicalModelingModule.hpp"
#include "PhysicalModelingModuleInit.hpp"
#include "PhysicalModelingPrepared.hpp"
#include "PhysicalModelingMonoModule.hpp"
#include "PhysicalModelingMonoInit.hpp"
#include "PhysicalModelingPreparedSource.hpp"
#include "PhysicalModelingPreparedSourceMono.hpp"

#include "MachinePadConfig.hpp"
#include "SampleTop.hpp"

#include "GeneratedFilterUI.hpp"
#include "MorphingTPTSVFGeneric.hpp"
#include "NonagonAHD.hpp"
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
    static_assert(Size == 1 || Size == 3);
    using Module = std::conditional_t<Size == 1, PhysicalModelingMonoModule<float, Size>, PhysicalModelingModule<float, Size>>;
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
        const auto captured = PhysicalModelingSnapshot<float, Size>::Process(m_state->m_processor.m_model.m_core);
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

    std::unique_ptr<typename Module::State> m_state = std::make_unique<typename Module::State>();
    ScopeWriterHolderGeneric<Size> m_envelopeScopeWriter;


    // Frequencies are in cycles per sample at the processing rate. The
    // envelope is the AHD output in [0, 1].
    //
    struct LiveInput
    {
        typename Envelope::LiveInput m_ahdInput;
    };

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

        template<typename Controls>
        Controls FilterControls() const
        {
            assert(Vector::IfLess(Vector(), m_sampleRateReducerFreq, Vector::Splat(1), Vector()) == Vector::Splat(1));
            return {m_mainSVFCutoff, m_mainSVFResonance, m_mainSVFMorph, m_sampleRateReducerFreq};
        }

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
    {
        using Initialize = std::conditional_t<Size == 1, PhysicalModelingMonoInit<float, Size>, PhysicalModelingModuleInit<float, Size>>;
        const typename Initialize::Input input{static_cast<size_t>(seed),
            Vector::Splat(0.5f / SampleTimer::x_oversample), Vector::Splat(x_excitationGain)};
        Initialize::Process(*m_state, input);
    }

    void SetScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_envelopeScopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::PhysicalModelingEnvelope), track));
    }

    void SetCombParams(const Vector& normalizedFrequency, const Vector& decayKnob, const Vector& dampKnob, double sampleRate)
    {
        Comb::SetParams(m_state->m_processor.m_model.m_core.m_comb,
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
        using Prepared = PhysicalModelingPrepared<float, Size>;
        using Frame = typename Prepared::Input;
        const Frame controls{input.template FilterControls<decltype(Frame::m_controls)>(), input.m_envelope};
        const auto output = Prepared::Process(m_state->m_processor.m_model, controls);
        modOut[0] = output.m_noiseModulation;
        modOut[1] = output.m_envelopeModulation;
        return output.m_sample;
    }

    const auto& ExcitationVoice(size_t lane) const
    {
        const auto& core = m_state->m_processor.m_excitation.m_core;
        if constexpr (Size == 3)
        {
            return core.m_localVoices[lane];
        }
        else
        {
            return core;
        }
    }

    template<typename Frame, typename PreparedModule>
    auto RunPreparedSource(Input& input)
    {
        using Signal = decltype(Frame::m_signal);
        return Envelope::template WithPreparedSignal<Signal>(input.m_ahdInput, nullptr, [&](const Signal& signal)
        {
            const Frame frame{input.template FilterControls<decltype(Frame::m_controls)>(), signal};
            return PreparedModule::Process(*m_state, frame);
        });
    }

    Vector ProcessWithAHD(Input& input, Vector (&modOut)[2], SampleTopGeneric<Size>& top)
    {
        using History = NonagonEnvelopeContext;
        using Standalone = AHDProcess::Input;
        const auto result = [&]
        {
            if constexpr (Size == 3)
            {
                using Prepared = PhysicalModelingPreparedSource<float, Size>;
                using Frame = typename Prepared::template Input<History, Standalone, History, Standalone, History, Standalone>;
                return RunPreparedSource<Frame, Prepared>(input);
            }
            else
            {
                using Prepared = PhysicalModelingPreparedSourceMono<float, Size>;
                using Frame = typename Prepared::template Input<History, Standalone>;
                return RunPreparedSource<Frame, Prepared>(input);
            }
        }();
        input.m_envelope = result.m_audio.m_envelopeModulation;
        return Publish(input.m_ahdInput, result, modOut, top);
    }

    Vector ProcessWithAHD(Input& input)
    {
        Vector modOut[2];
        SampleTopGeneric<Size> top;
        return ProcessWithAHD(input, modOut, top);
    }

    void WriteEnvelopeScope(const Vector& envelopeSample)
    {
        m_envelopeScopeWriter.Write(envelopeSample);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const auto& envelope = ExcitationVoice(lane).m_observation;
            if (envelope.m_triggered)
            {
                m_envelopeScopeWriter.RecordStartAtVoice(lane, 0.0);
            }

            if (envelope.m_endAfterCrossing && m_envelopeScopeWriter.IsStartedAtVoice(lane))
            {
                m_envelopeScopeWriter.RecordEndAtVoice(lane);
            }
        }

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

    template<typename Channels, typename Output>
    Vector Publish(Channels& input, const Output& result, Vector (&modOut)[2], SampleTopGeneric<Size>& top)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            Envelope::ConsumeEvents(lane, input);
        }

        WriteEnvelopeScope(result.m_audio.m_envelopeModulation);
        modOut[0] = result.m_audio.m_noiseModulation;
        modOut[1] = result.m_audio.m_envelopeModulation;
        top = {MultiChannelBool<Size>::FromComparison(result.m_top.m_crossed.Load() != 0.0), result.m_top.m_offset};
        return result.m_audio.m_sample;
    }

    Vector Process(const SmartGridOneEncoders& encoders, LiveInput& input, size_t track,
        const Vector& baseFreq, Vector (&modOut)[2], SampleTopGeneric<Size>& top)
    {
        assert(track < SmartGridOneEncoders::x_numTrios);
        using Events = std::conditional_t<Size == 3, decltype(input.m_ahdInput.m_channels), AHDProcess::Input>;
        using Frame = typename Module::template Input<SmartGridOneEncoders::ContinuousView<Vector>, NonagonEnvelopeContext, Events>;
        using Signal = decltype(Frame::m_live.m_signal);
        const auto result = Envelope::template WithLiveSignal<Signal>(input.m_ahdInput, nullptr, [&](const Signal& signal)
        {
            const Frame frame{encoders.BorrowContinuousView<Vector>(), {track, Vector::Splat(SampleTimer::x_oversample),
                baseFreq, static_cast<double>(SampleTimer::x_sampleRate), signal}};
            return Module::Process(*m_state, frame);
        });
        return Publish(input.m_ahdInput, result, modOut, top);
    }
};

using PhysicalModelingSource = PhysicalModelingSourceGeneric<1>;
using TrioPhysicalModelingSource = PhysicalModelingSourceGeneric<3>;
