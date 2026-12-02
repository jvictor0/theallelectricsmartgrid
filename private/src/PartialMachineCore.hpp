#pragma once

#include "FourierStorage.hpp"
#include "PartialMachineRender32.hpp"
#include "RandomSeed.hpp"
#include "SampleTimer.hpp"
#include "SpectralBinLogs32.hpp"
#include "SpectralModel32.hpp"
#include "SpectralTrackerCore.hpp"

#include <cstdint>

struct PartialMachineCore : SpectralTrackerCore<SpectralModel32::State>
{
    using QuadDFT = DiscreteFourierTransformGeneric<float, 4, 12>;
    static constexpr size_t x_engineFrameSize = QuadDFT::x_tableSize * SampleTimer::x_oversample;
    using SynthesisTransform = FourierStorage<float, 4, QuadDFT::x_tableSize, x_engineFrameSize>;
    using GeneratedModel = SpectralModel32::State;
    using TrackingInput = SpectralModel32::Input;
    using Renderer = PartialMachineRender32<float, 4>;
    using SynthesisInput = Renderer::Input;
    using Controls = decltype(SynthesisInput::m_controls);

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
        SynthesisTransform::InverseView m_transform;
        uint64_t& m_residualSeed;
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

    StateView Borrow(QuadDFT& spectrum)
    {
        return {BorrowModel(), {{spectrum}, m_synthesisFrame, m_synthesisWorkspace}, m_residualSeed};
    }

    void Analyze(const MonoDFT::Table& window, const TrackingInput& input)
    {
        m_analysis.Transform(window, m_workspace);
        auto view = BorrowModel();
        SpectralModel32::Process(view, input);
    }

    void Render(QuadDFT& spectrum, const SynthesisInput& synthesis)
    {
        auto view = Borrow(spectrum);
        Renderer::Process(view, synthesis);
    }

    QuadDFT m_synthesis;
    SynthesisTransform::Output m_synthesisFrame;
    SynthesisTransform::Workspace m_synthesisWorkspace;
    decltype(GeneratedModel::m_residual) m_residual{};
    uint64_t m_residualSeed = NextRandomSeed();
};
