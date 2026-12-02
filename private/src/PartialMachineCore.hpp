#pragma once

#include "FourierStorage.hpp"
#include "NormGen.hpp"
#include "PartialMachineHop32.hpp"
#include "PartialMachineRender32.hpp"
#include "SpectralBinLogs32.hpp"
#include "SpectralModel32.hpp"
#include "SpectralTrackerCore.hpp"

#include <algorithm>
#include <array>
#include <tuple>

struct PartialMachineCore : SpectralTrackerCore<SpectralModel32::State>
{
    using QuadDFT = DiscreteFourierTransformGeneric<float, 4, 12>;
    using QuadSpectrumView = FourierStorage<float, 4, QuadDFT::x_tableSize, QuadDFT::x_tableSize>::SpectrumView;
    using GeneratedModel = SpectralModel32::State;
    using TrackingInput = SpectralModel32::Input;
    using Renderer = PartialMachineRender32<float, 4>;
    using SynthesisInput = Renderer::Input;
    using Controls = decltype(SynthesisInput::m_controls);
    using PhaseFrame = std::array<float, MonoDFT::x_maxComponents - 1>;

    inline static const SpectralBinLogs32::State x_binLogs = []
    {
        SpectralBinLogs32::State logs;
        SpectralBinLogs32::Process(logs);
        return logs;
    }();

    struct ModelView : TrackerView
    {
        decltype(GeneratedModel::m_residual)& m_residual;
        const decltype(GeneratedModel::m_binLogFrequencies)& m_binLogFrequencies;
    };

    struct StateView
    {
        ModelView m_model;
        QuadSpectrumView m_output;
        const PhaseFrame& m_phases;
    };

    struct HopInput
    {
        const TrackingInput& m_model;
        const SynthesisInput& m_synthesis;
    };

    ModelView BorrowModel()
    {
        return {BorrowTracker(), m_residual, x_binLogs.m_values};
    }

    StateView Borrow(QuadDFT& spectrum, const PhaseFrame& phases)
    {
        return {BorrowModel(), {spectrum}, phases};
    }

    void Analyze(const MonoDFT::Table& window, const TrackingInput& input)
    {
        m_analysis.Transform(window, m_workspace);
        auto view = BorrowModel();
        SpectralModel32::Process(view, input);
    }

    void Process(const MonoDFT::Table& window, const TrackingInput& tracking, const SynthesisInput& synthesis)
    {
        m_analysis.Transform(window, m_workspace);
        std::generate(m_phases.begin(), m_phases.end(), [this] { return m_random.UniGen(); });
        auto view = Borrow(m_synthesis, m_phases);
        PartialMachineHop32<float, 4>::Process(view, HopInput{tracking, synthesis});
    }

    void Render(QuadDFT& spectrum, const PhaseFrame& phases, const SynthesisInput& synthesis)
    {
        auto view = Borrow(spectrum, phases);
        Renderer::Process(view, synthesis);
    }

    QuadDFT m_synthesis;
    decltype(GeneratedModel::m_residual) m_residual{};
    PhaseFrame m_phases;
    RGen m_random;
};
