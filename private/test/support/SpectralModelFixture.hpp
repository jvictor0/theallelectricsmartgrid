#pragma once

#include "PartialMachine.hpp"
#include "TestPartialAnalysis.hpp"
#include "TestPartialSynthesis1.hpp"
#include "TestPartialSynthesis4.hpp"
#include "TestPartialTracking.hpp"
#include <cassert>
#include <memory>

struct SpectralModelFixture
{
    using Processor = PartialMachine::ProcessorState;
    using Machine = decltype(Processor::m_core.m_stream.m_machine);
    using Model = decltype(Machine::m_model);
    using Atom = PartialMachine::Atom;
    using MonoDFT = decltype(Model::m_extraction.m_transform.m_analysis);
    using QuadDFT = decltype(Machine::m_transform.m_synthesis);
    using Window = typename MonoDFT::Table;
    using AnalysisFrame = TestPartialAnalysis::Input<PartialMachine::HannKernel, PartialMachine::BinLogs>;
    using Renderer = std::conditional_t<PartialMachine::x_oversample == 1,
        TestPartialSynthesis1<float, 4>, TestPartialSynthesis4<float, 4>>;
    using SynthesisFrame = Renderer::Input<PartialMachine::HannKernel, PartialMachine::BinLogs>;
    using TrackingInput = decltype(AnalysisFrame::m_controls);
    using SynthesisInput = decltype(SynthesisFrame::m_controls);
    static constexpr size_t x_tableSize = MonoDFT::x_tableSize;
    static constexpr size_t x_maxComponents = MonoDFT::x_maxComponents;
    static constexpr size_t x_maxAtoms = PartialMachine::x_numAtoms;
    inline static const auto& x_binLogs = PartialMachine::x_binLogs;

    struct TrackingSettings
    {
        float m_gainThreshold = 0.001f;
        size_t m_numAtoms = 64;
        PartialMachine::Parameter m_slewUpAlpha{1.0f};
        PartialMachine::Parameter m_slewDownAlpha{1.0f};
        PartialMachine::Parameter m_omegaPortamentoAlpha{1.0f};
        PartialMachine::Parameter m_omegaDensity{1.0f / 1200.0f};
        FrequencyDependentParameter::Input m_parameterInput;
    };

    struct Input
    {
        TrackingSettings m_spectralModelInput;
        PartialMachine::SynthesisContext::Input m_synthesisContextInput;
    };

    static TrackingInput GetTrackingInput(const TrackingSettings& input)
    {
        assert(input.m_numAtoms <= x_maxAtoms);
        return {{input.m_gainThreshold}, {input.m_numAtoms,
            PartialMachine::LaneValues(input.m_parameterInput.m_linearFreqs), PartialMachine::LaneValues(input.m_slewUpAlpha),
            PartialMachine::LaneValues(input.m_slewDownAlpha), PartialMachine::LaneValues(input.m_omegaPortamentoAlpha), PartialMachine::LaneValues(input.m_omegaDensity)}};
    }

    static SynthesisInput GetSynthesisInput(const Input& input)
    {
        const auto c = PartialMachine::SynthesisContext::Controls(input.m_synthesisContextInput);
        return {{c.m_base, c.m_width, c.m_volume, c.m_bassCutoff, c.m_azimuthFactor, c.m_feedback,
                c.m_unison, c.m_pitchDepth, c.m_pitch, c.m_azimuthOffset},
            PartialMachine::LaneValues(input.m_spectralModelInput.m_parameterInput.m_linearFreqs)};
    }

    std::unique_ptr<PartialMachine> m_owner = std::make_unique<PartialMachine>();
    Machine& m_machine = m_owner->Stream().m_machine;
    Model& m_model = m_machine.m_model;
    MonoDFT& m_analysis = m_model.m_extraction.m_transform.m_analysis;
    QuadDFT& m_synthesis = m_machine.m_transform.m_synthesis;

    void AnalyzeSpectrum(const TrackingInput& controls)
    {
        TestPartialAnalysis::Process(m_model, AnalysisFrame{{PartialMachine::x_kernel}, {x_binLogs}, controls});
    }

    void Analyze(const Window& window, const TrackingInput& controls)
    {
        m_analysis.Transform(window, m_model.m_extraction.m_transform.m_workspace);
        AnalyzeSpectrum(controls);
    }

    void Render(const SynthesisInput& controls)
    {
        Renderer::Process(m_machine,
            SynthesisFrame{{PartialMachine::x_kernel}, {x_binLogs}, controls});
    }
};
