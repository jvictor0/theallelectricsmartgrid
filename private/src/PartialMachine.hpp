#pragma once

#include "Filter.hpp"
#include "PartialMachineCore.hpp"
#include "PartialMachineClock32.hpp"
#include "PartialMachineClockHost32.hpp"
#include "PartialMachineCapture32.hpp"
#include "PartialMachineCaptureHost32.hpp"
#include "PartialMachineFrame32.hpp"
#include "PartialMachineFrameHost32.hpp"
#include "PartialMachineGeometry32.hpp"
#include "PartialMachinePan32.hpp"
#include "OLA.hpp"
#include "Oversample.hpp"
#include "PhaseUtils.hpp"
#include "QuadUtils.hpp"
#include "SampleTimer.hpp"
#include "ScopeWriter.hpp"
#include "SnapshotUIState.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "FrequencyDependentParameter.hpp"
#include "TransferFunction.hpp"

#include <algorithm>
#include <array>
#include <cmath>
#include <utility>

struct PartialMachine
{
    // Input is summed to mono and decimated to the host rate, where the ring,
    // analysis and synthesis spectra run. The spectra are interpolated to an
    // engine-rate frame of the same duration at the inverse transform.
    //
    static constexpr size_t x_bits = 12;
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    static constexpr size_t x_synthesisBits = x_bits + SampleTimer::x_oversampleBits;
    using AnalysisDFT = PartialMachineCore::MonoDFT;
    using AnalysisWindow = PartialMachineCore::Window;
    static constexpr size_t x_tableSize = PartialMachineCore::x_tableSize;
    static constexpr size_t x_H = PartialMachineCore::x_H;
    using SynthesisDFT = PartialMachineCore::QuadDFT;
    using SynthesisOLA = OLAGeneric<float, 4, x_synthesisBits>;
    static_assert(x_oversample == 1 || x_oversample == 4);
    static_assert(SynthesisOLA::x_frameSize == PartialMachineCore::x_engineFrameSize);
    using InputDecimator = DownsamplerGeneric<float, 1, 8, x_oversample>;
    using Parameter = FrequencyDependentParameter::Parameter;
    using AtomicParameter = FrequencyDependentParameter::AtomicParameter;
    using Index = FrequencyDependentParameter::Index;

    struct TrackingSettings
    {
        float m_gainThreshold = 0.001f;
        size_t m_numAtoms = 64;
        Parameter m_slewUpAlpha{1.0f};
        Parameter m_slewDownAlpha{1.0f};
        Parameter m_omegaPortamentoAlpha{1.0f};
        Parameter m_omegaDensity{1.0f / 1200.0f};
        FrequencyDependentParameter::Input m_parameterInput;
    };

    struct AtomSnapshot
    {
        float m_analysisOmega = 0.0f;
        float m_logAnalysisOmega = 0.0f;
        float m_analysisMagnitude = 0.0f;
        float m_analysisPhase = 0.0f;
        Index m_index;
        float m_synthesisOmega = 0.0f;
        float m_synthesisMagnitude = 0.0f;
        double m_synthesisPhase = 0.0;
    };

    struct SynthesisContext
    {
        struct Input
        {
            Parameter m_bwBaseFrequency;
            Parameter m_bwWidth;
            Parameter m_volume;
            Parameter m_bassCutoff;
            Parameter m_azimuthFactor;
            Parameter m_reductionFeedback;
            Parameter m_unison;
            Parameter m_pitchShiftDepth;
            Parameter m_pitchShift;
            double m_azimuthOffset;

            Input()
                : m_pitchShiftDepth(1.0f)
                , m_pitchShift(0.0f)
                , m_azimuthOffset(0.0f)
            {
            }
        };

        struct GeometryInput
        {
            PartialMachineCore::Controls m_controls;
            float m_frequency;
            struct
            {
                float m_fraction;
                size_t m_index;
            } m_lane;
        };

        struct PanInput
        {
            float m_angle;
            float m_radius;
        };

        static PartialMachineCore::Controls Controls(const Input& input)
        {
            return {LaneValues(input.m_bwBaseFrequency), LaneValues(input.m_bwWidth), LaneValues(input.m_volume),
                LaneValues(input.m_bassCutoff), LaneValues(input.m_azimuthFactor), LaneValues(input.m_reductionFeedback),
                LaneValues(input.m_unison), LaneValues(input.m_pitchShiftDepth), LaneValues(input.m_pitchShift),
                input.m_azimuthOffset};
        }

        static PartialMachineGeometry32::Output Geometry(float frequency, Index index, const Input& input)
        {
            return PartialMachineGeometry32::Evaluate(
                GeometryInput{Controls(input), frequency, {index.m_interp, static_cast<size_t>(index.m_index)}});
        }

        static float GetReduction(float frequency, Index index, const Input& input)
        {
            return Geometry(frequency, index, input).m_reduction;
        }

        static float GetReduction(const AtomSnapshot& atom, const Input& input)
        {
            return GetReduction(atom.m_synthesisOmega, atom.m_index, input);
        }

        static float GetPitchShiftFactor(Index index, const Input& input)
        {
            return Geometry(0.25f, index, input).m_pitchRatio;
        }

        static std::pair<float, float> GetPanCoordinates(float azimuth, float radius)
        {
            const auto pan = PartialMachinePan32::Evaluate(PanInput{azimuth, radius});
            return {pan.m_x, pan.m_y};
        }

        static QuadFloat Pan(float azimuth, float radius)
        {
            const auto quad = PartialMachinePan32::Evaluate(PanInput{azimuth, radius}).m_quad;
            return QuadFloat(quad.m_leftFront, quad.m_rightFront, quad.m_rightBack, quad.m_leftBack);
        }
    };

    struct Input
    {
        TrackingSettings m_spectralModelInput;
        SynthesisContext::Input m_synthesisContextInput;

        Input()
        {
        }
    };

    static std::array<float, 4> LaneValues(const Parameter& parameter)
    {
        return {parameter.m_parameters[0], parameter.m_parameters[1], parameter.m_parameters[2],
            parameter.m_parameters[3]};
    }

    static PartialMachineCore::TrackingInput TrackingInput(const TrackingSettings& input)
    {
        return {{input.m_gainThreshold}, {std::min(PartialMachineCore::x_maxAtoms, input.m_numAtoms),
            LaneValues(input.m_parameterInput.m_linearFreqs), LaneValues(input.m_slewUpAlpha),
            LaneValues(input.m_slewDownAlpha), LaneValues(input.m_omegaPortamentoAlpha), LaneValues(input.m_omegaDensity)}};
    }

    static PartialMachineCore::SynthesisInput SynthesisInput(const Input& input)
    {
        return {SynthesisContext::Controls(input.m_synthesisContextInput),
            LaneValues(input.m_spectralModelInput.m_parameterInput.m_linearFreqs)};
    }

    static AtomSnapshot ReadAtom(const PartialMachineCore::Atom& state)
    {
        const auto& [target, logFrequency, analysisMagnitude, analysisPhase, lane, frequency, magnitude, phase] = state;
        AtomSnapshot atom;
        atom.m_analysisOmega = target;
        atom.m_logAnalysisOmega = logFrequency;
        atom.m_analysisMagnitude = analysisMagnitude;
        atom.m_analysisPhase = analysisPhase;
        atom.m_index = Index(std::get<0>(lane), static_cast<int>(std::get<1>(lane)));
        atom.m_synthesisOmega = frequency;
        atom.m_synthesisMagnitude = magnitude;
        atom.m_synthesisPhase = phase;
        return atom;
    }

    struct InputSetter
    {
        static constexpr float x_hopSeconds = static_cast<float>(PartialMachine::x_H) / static_cast<float>(SampleTimer::x_hostSampleRate);
        static constexpr size_t x_numAtoms = PartialMachineCore::x_maxAtoms;

        struct Input
        {
            QuadFloat m_parameterLinearFrequency;
            QuadFloat m_attack;
            QuadFloat m_decay;
            QuadFloat m_portamento;
            QuadFloat m_density;
            QuadFloat m_bwBaseFrequency;
            QuadFloat m_bwWidth;
            QuadFloat m_bassCutoff;
            QuadFloat m_azimuthFactor;
            QuadFloat m_reductionFeedback;
            QuadFloat m_unison;
            QuadFloat m_pitchShiftDepth;
            QuadFloat m_pitchShift;

            Input()
            {
            }
        };

        static float TimeToAlpha(float seconds)
        {
            return 1.0f - std::exp(-x_hopSeconds / seconds);
        }

        using AnchorExpParam = PhaseUtils::ExpParamGeneric<float, FrequencyDependentParameter::x_numParameters>;

        AnchorExpParam m_attack;
        AnchorExpParam m_decay;
        AnchorExpParam m_portamento;
        AnchorExpParam m_parameterLinearFrequency;
        AnchorExpParam m_density;
        AnchorExpParam m_bwBaseFrequency;
        AnchorExpParam m_bwWidth;
        AnchorExpParam m_bassCutoff;
        AnchorExpParam m_azimuthFactor;
        AnchorExpParam m_pitchShiftDepth;

        InputSetter()
            : m_attack(0.01, 2.0)
            , m_decay(0.01, 10.0)
            , m_portamento(0.01, 2.0)
            , m_parameterLinearFrequency(1.0f / 10.0f, 100.0f)
            , m_density(1.0f / 1200.0f, 1.0f)
            , m_bwBaseFrequency(1.0f / 2048.0f, 0.5f)
            , m_bwWidth(1.0f, 2048.0f)
            , m_bassCutoff(1.0f / 2048.0f, 0.5f)
            , m_azimuthFactor(1.0f / 32.0f, 1.0f)
            , m_pitchShiftDepth(1.0f, 2.0f)
        {
        }

        static void Store(const QuadFloat& value, FrequencyDependentParameter::Parameter& parameter)
        {
            for (int i = 0; i < FrequencyDependentParameter::x_numParameters; ++i)
            {
                parameter.m_parameters[i] = value[i];
            }
        }

        static void StoreAlpha(const QuadFloat& seconds, FrequencyDependentParameter::Parameter& parameter)
        {
            QuadFloat cyclesPerHop = QuadFloat::Splat(x_hopSeconds / (2.0f * static_cast<float>(M_PI))) / seconds;
            Store(QuadOPLowPassFilter::AlphaFromNatFreqApprox(cyclesPerHop), parameter);
        }

        void SetInput(const Input& knobInput, PartialMachine::Input& input)
        {
            input.m_spectralModelInput.m_numAtoms = x_numAtoms;

            Store(m_parameterLinearFrequency.Update(knobInput.m_parameterLinearFrequency), input.m_spectralModelInput.m_parameterInput.m_linearFreqs);
            StoreAlpha(m_attack.Update(knobInput.m_attack), input.m_spectralModelInput.m_slewUpAlpha);
            StoreAlpha(m_decay.Update(knobInput.m_decay), input.m_spectralModelInput.m_slewDownAlpha);
            StoreAlpha(m_portamento.Update(knobInput.m_portamento), input.m_spectralModelInput.m_omegaPortamentoAlpha);
            Store(m_density.Update(QuadFloat::Splat(1.0f) - knobInput.m_density), input.m_spectralModelInput.m_omegaDensity);
            Store(m_bwBaseFrequency.Update(knobInput.m_bwBaseFrequency), input.m_synthesisContextInput.m_bwBaseFrequency);
            Store(m_bwWidth.Update(knobInput.m_bwWidth), input.m_synthesisContextInput.m_bwWidth);
            Store(QuadFloat::Splat(1.0f), input.m_synthesisContextInput.m_volume);
            Store(m_bassCutoff.Update(knobInput.m_bassCutoff), input.m_synthesisContextInput.m_bassCutoff);
            Store(m_azimuthFactor.Update(knobInput.m_azimuthFactor), input.m_synthesisContextInput.m_azimuthFactor);
            Store(knobInput.m_reductionFeedback, input.m_synthesisContextInput.m_reductionFeedback);
            Store(knobInput.m_unison, input.m_synthesisContextInput.m_unison);
            Store(m_pitchShiftDepth.Update(knobInput.m_pitchShiftDepth), input.m_synthesisContextInput.m_pitchShiftDepth);
            Store(knobInput.m_pitchShift * 2.0f - 1.0f, input.m_synthesisContextInput.m_pitchShift);
        }
    };

    using Capture = SpectralCaptureStorage::Capture;
    using HannWindow = SpectralCaptureStorage::HannWindow;

    struct FrameView
    {
        const Capture& m_capture;
        HannWindow m_hann;
        PartialMachineCore::StateView m_machine;
        SynthesisOLA& m_ola;
    };

    using ClockQuery = std::conditional_t<x_oversample == 4, PartialMachineClock32, PartialMachineClockHost32>;
    using CaptureHost = std::conditional_t<x_oversample == 4, PartialMachineCapture32, PartialMachineCaptureHost32>;
    using FrameHop = std::conditional_t<x_oversample == 4,
        PartialMachineFrame32<float, 4>, PartialMachineFrameHost32<float, 4>>;

    QuadFloat Process(QuadFloat inputSample, Input& input)
    {
        const float summedInput = inputSample.Sum();
        m_scopeWriter.Write(MultiChannelNumber<float, 1>(summedInput));
        const float filtered = m_inputDecimator.Process(InputDecimator::Vector::Splat(summedInput))[0];
        if (CaptureHost::Process(m_capture, CaptureHost::Input{filtered}))
        {
            FrameView state{m_capture, {}, m_core.Borrow(m_core.m_synthesis), m_ola};
            FrameHop::Process(state, PartialMachineCore::HopInput{
                TrackingInput(input.m_spectralModelInput), SynthesisInput(input)});
        }

        return m_ola.Process();
    }

    bool NextProcessDoesAnalysis() const
    {
        return ClockQuery::Evaluate(m_capture.m_clock);
    }

    void SetupAudioScopeWriter(ScopeWriterInput<1>* scopeWriter)
    {
        m_scopeWriter = ScopeWriterHolder(scopeWriter, static_cast<size_t>(SmartGridOne::MonoScopes::PartialMachine));
    }

    struct Snapshot
    {
        size_t m_numAtoms;
        AtomSnapshot m_atoms[InputSetter::x_numAtoms];

        Snapshot()
            : m_numAtoms(0)
            , m_atoms{}
        {
        }
    };

    struct UIState : SnapshotUIState<Snapshot>, TransferFunction
    {
        struct QuadComponentTransferFunction : TransferFunction
        {
            UIState* m_owner;
            size_t m_speakerIx;

            QuadComponentTransferFunction()
                : m_owner(nullptr)
                , m_speakerIx(0)
            {
            }

            QuadComponentTransferFunction(UIState* owner, size_t speakerIx)
                : m_owner(owner)
                , m_speakerIx(speakerIx)
            {
            }

            std::complex<float> TransferFunctionValue(float frequency) const override
            {
                float reduction = m_owner->QuadComponentFrequencyResponse(frequency, m_speakerIx);
                return std::complex<float>(reduction, 0.0f);                
            }

            float FrequencyResponse(float frequency) const override
            {
                return m_owner->QuadComponentFrequencyResponse(frequency, m_speakerIx);
            }
        };

        FrequencyDependentParameter::UIState m_parameterUIState;
        AtomicParameter m_bwBaseFrequency;
        AtomicParameter m_bwWidth;
        AtomicParameter m_volume;
        AtomicParameter m_bassCutoff;
        AtomicParameter m_azimuthFactor;
        AtomicParameter m_pitchShiftDepth;
        AtomicParameter m_pitchShift;
        std::atomic<float> m_azimuthOffset;

        QuadComponentTransferFunction m_quadComponentTransferFunction[4];

        UIState()
        {
            for (size_t i = 0; i < 4; ++i)
            {
                m_quadComponentTransferFunction[i] = QuadComponentTransferFunction(this, i);
                m_pitchShiftDepth.m_parameters[i].store(1.0f);
            }
        }

        Input ToInput() const
        {
            Input result;
            result.m_spectralModelInput.m_parameterInput = m_parameterUIState.ToInput();
            result.m_synthesisContextInput.m_bwBaseFrequency = m_bwBaseFrequency.ToParameter();
            result.m_synthesisContextInput.m_bwWidth = m_bwWidth.ToParameter();
            result.m_synthesisContextInput.m_volume = m_volume.ToParameter();
            result.m_synthesisContextInput.m_bassCutoff = m_bassCutoff.ToParameter();
            result.m_synthesisContextInput.m_azimuthFactor = m_azimuthFactor.ToParameter();
            result.m_synthesisContextInput.m_pitchShiftDepth = m_pitchShiftDepth.ToParameter();
            result.m_synthesisContextInput.m_pitchShift = m_pitchShift.ToParameter();
            result.m_synthesisContextInput.m_azimuthOffset = m_azimuthOffset.load();
            return result;
        }

        void FromInput(const Input& input)
        {
            m_parameterUIState.FromInput(input.m_spectralModelInput.m_parameterInput);
            m_bwBaseFrequency.FromParameter(input.m_synthesisContextInput.m_bwBaseFrequency);
            m_bwWidth.FromParameter(input.m_synthesisContextInput.m_bwWidth);
            m_volume.FromParameter(input.m_synthesisContextInput.m_volume);
            m_bassCutoff.FromParameter(input.m_synthesisContextInput.m_bassCutoff);
            m_azimuthFactor.FromParameter(input.m_synthesisContextInput.m_azimuthFactor);
            m_pitchShiftDepth.FromParameter(input.m_synthesisContextInput.m_pitchShiftDepth);
            m_pitchShift.FromParameter(input.m_synthesisContextInput.m_pitchShift);
            m_azimuthOffset.store(input.m_synthesisContextInput.m_azimuthOffset);
        }
        
        float FrequencyResponse(float frequency) const override
        {
            Input dspInput = ToInput();
            Index index = FrequencyDependentParameter::GetIndexForFrequency(frequency, dspInput.m_spectralModelInput.m_parameterInput);
            return SynthesisContext::GetReduction(frequency, index, dspInput.m_synthesisContextInput);
        }

        float QuadComponentFrequencyResponse(float frequency, size_t speakerIx) const
        {
            Input dspInput = ToInput();
            Index index = FrequencyDependentParameter::GetIndexForFrequency(frequency, dspInput.m_spectralModelInput.m_parameterInput);
            const auto geometry = SynthesisContext::Geometry(frequency, index, dspInput.m_synthesisContextInput);
            QuadFloat distribution = SynthesisContext::Pan(geometry.m_azimuth, geometry.m_radius);
            return geometry.m_reduction * distribution[speakerIx];
        }

        std::complex<float> TransferFunctionValue(float frequency) const override
        {
            return std::complex<float>(FrequencyResponse(frequency), 0.0f);
        }
    };

    void PopulateUIState(UIState& uiState, Input& input)
    {
        uiState.FromInput(input);

        Snapshot& snapshot = uiState.BeginSnapshot();
        snapshot.m_numAtoms = m_core.m_count;
        for (size_t i = 0; i < snapshot.m_numAtoms; ++i)
        {
            snapshot.m_atoms[i] = ReadAtom(m_core.m_atoms.m_entries[i]);
        }

        uiState.CommitSnapshot();
    }        

    Capture m_capture;
    InputDecimator m_inputDecimator;
    PartialMachineCore m_core;
    SynthesisOLA m_ola;
    ScopeWriterHolder m_scopeWriter;
};
