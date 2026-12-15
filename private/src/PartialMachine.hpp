#pragma once

#include "PartialMachineModule4.hpp"
#include "PartialMachineModule1.hpp"
#include "PartialMachineInit4.hpp"
#include "PartialMachineInit1.hpp"
#include "SmartGridOneEncoders.hpp"

#include "Filter.hpp"
#include "SpectralHannTables.hpp"
#include "SpectralBinLogs32.hpp"
#include "RandomSeed.hpp"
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
    using Module = std::conditional_t<x_oversample == 4, PartialMachineModule4<float, 4>,
        PartialMachineModule1<float, 4>>;
    using ProcessorState = decltype(Module::State::m_processor);
    using Model = decltype(ProcessorState::m_core.m_stream.m_machine.m_model);
    using Atom = typename decltype(Model::m_atoms.m_entries)::value_type;
    using SynthesisControls = decltype(ProcessorState::m_spec.m_synthesis.m_controls);
    static constexpr size_t x_tableSize = std::tuple_size_v<decltype(ProcessorState::m_core.m_stream.m_capture.m_history)>;
    static constexpr size_t x_H = x_tableSize / 4;
    static constexpr size_t x_numAtoms = std::tuple_size_v<decltype(Model::m_matcher.m_atoms)>;
    static constexpr float x_alphaScale = (static_cast<float>(x_H) / SampleTimer::x_hostSampleRate)
        / (2.0f * static_cast<float>(M_PI));
    static_assert(x_oversample == 1 || x_oversample == 4);
    using Parameter = FrequencyDependentParameter::Parameter;
    using AtomicParameter = FrequencyDependentParameter::AtomicParameter;
    using Index = FrequencyDependentParameter::Index;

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
            SynthesisControls m_controls;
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

        static SynthesisControls Controls(const Input& input)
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

    struct DisplayControls
    {
        FrequencyDependentParameter::Input m_parameterInput;
        SynthesisContext::Input m_synthesis;
    };

    static std::array<float, 4> LaneValues(const Parameter& parameter)
    {
        return {parameter.m_parameters[0], parameter.m_parameters[1], parameter.m_parameters[2],
            parameter.m_parameters[3]};
    }

    static AtomSnapshot ReadAtom(const Atom& state)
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

    using Init = std::conditional_t<x_oversample == 4, PartialMachineInit4<float, 4>, PartialMachineInit1<float, 4>>;
    using Reader = SmartGridOneEncoders::ContinuousView<QuadFloat>;
    using HannWindow = SpectralHannTables::HannWindow;
    using HannKernel = SpectralHannTables::HannView;
    using BinLogs = SpectralBinLogs32::State;
    using Frame = Module::Input<Reader, HannWindow, HannKernel, BinLogs>;

    inline static const BinLogs x_binLogs = []
    {
        BinLogs logs;
        SpectralBinLogs32::Process(logs);
        return logs;
    }();

    inline static constexpr HannWindow x_window{};
    inline static constexpr HannKernel x_kernel{};

    PartialMachine()
    {
        Init::Process(m_state, Init::Input{NextRandomSeed()});
    }

    QuadFloat Process(QuadFloat inputSample, double azimuth, const SmartGridOneEncoders& encoders)
    {
        const Frame input{encoders.BorrowContinuousView<QuadFloat>(),
            {{inputSample, {x_window}, {x_kernel}, {x_binLogs}},
                {QuadFloat::Splat(x_alphaScale), 0.001f, azimuth}}};
        return Publish(Module::Process(m_state, input));
    }

    template<typename Output>
    QuadFloat Publish(const Output& output)
    {
        m_scopeWriter.Write(MultiChannelNumber<float, 1>(output.m_mono));
        return output.m_sample;
    }

    const auto& Stream() const
    {
        return m_state.m_processor.m_core.m_stream;
    }

    auto& Stream()
    {
        return m_state.m_processor.m_core.m_stream;
    }

    void SetupAudioScopeWriter(ScopeWriterInput<1>* scopeWriter)
    {
        m_scopeWriter = ScopeWriterHolder(scopeWriter, static_cast<size_t>(SmartGridOne::MonoScopes::PartialMachine));
    }

    struct Snapshot
    {
        size_t m_numAtoms;
        AtomSnapshot m_atoms[x_numAtoms];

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

        DisplayControls ReadControls() const
        {
            DisplayControls result;
            result.m_parameterInput = m_parameterUIState.ToInput();
            result.m_synthesis.m_bwBaseFrequency = m_bwBaseFrequency.ToParameter();
            result.m_synthesis.m_bwWidth = m_bwWidth.ToParameter();
            result.m_synthesis.m_volume = m_volume.ToParameter();
            result.m_synthesis.m_bassCutoff = m_bassCutoff.ToParameter();
            result.m_synthesis.m_azimuthFactor = m_azimuthFactor.ToParameter();
            result.m_synthesis.m_pitchShiftDepth = m_pitchShiftDepth.ToParameter();
            result.m_synthesis.m_pitchShift = m_pitchShift.ToParameter();
            result.m_synthesis.m_azimuthOffset = m_azimuthOffset.load();
            return result;
        }

        float FrequencyResponse(float frequency) const override
        {
            auto controls = ReadControls();
            Index index = FrequencyDependentParameter::GetIndexForFrequency(frequency, controls.m_parameterInput);
            return SynthesisContext::GetReduction(frequency, index, controls.m_synthesis);
        }

        float QuadComponentFrequencyResponse(float frequency, size_t speakerIx) const
        {
            auto controls = ReadControls();
            Index index = FrequencyDependentParameter::GetIndexForFrequency(frequency, controls.m_parameterInput);
            const auto geometry = SynthesisContext::Geometry(frequency, index, controls.m_synthesis);
            QuadFloat distribution = SynthesisContext::Pan(geometry.m_azimuth, geometry.m_radius);
            return geometry.m_reduction * distribution[speakerIx];
        }

        std::complex<float> TransferFunctionValue(float frequency) const override
        {
            return std::complex<float>(FrequencyResponse(frequency), 0.0f);
        }
    };

    void PopulateUIState(UIState& uiState, double azimuth)
    {
        const auto& spec = m_state.m_processor.m_spec;
        const auto& controls = spec.m_synthesis.m_controls;
        const auto parameter = [](const auto& source)
        {
            Parameter result;
            std::copy(source.begin(), source.end(), result.m_parameters.begin());
            return result;
        };
        uiState.m_parameterUIState.m_linearFreqs.FromParameter(parameter(spec.m_model.m_tracking.m_linearFrequency));
        uiState.m_bwBaseFrequency.FromParameter(parameter(controls.m_base));
        uiState.m_bwWidth.FromParameter(parameter(controls.m_width));
        uiState.m_volume.FromParameter(parameter(controls.m_volume));
        uiState.m_bassCutoff.FromParameter(parameter(controls.m_bassCutoff));
        uiState.m_azimuthFactor.FromParameter(parameter(controls.m_azimuthFactor));
        uiState.m_pitchShiftDepth.FromParameter(parameter(controls.m_pitchDepth));
        uiState.m_pitchShift.FromParameter(parameter(controls.m_pitch));
        uiState.m_azimuthOffset.store(azimuth);

        const auto& model = Stream().m_machine.m_model;
        Snapshot& snapshot = uiState.BeginSnapshot();
        snapshot.m_numAtoms = model.m_count;
        for (size_t i = 0; i < snapshot.m_numAtoms; ++i)
        {
            snapshot.m_atoms[i] = ReadAtom(model.m_atoms.m_entries[i]);
        }

        uiState.CommitSnapshot();
    }

    Module::State m_state;
    ScopeWriterHolder m_scopeWriter;
};
