#pragma once

#include "ReverbModuleControls.hpp"
#include "ReverbModuleInit.hpp"
#include "ReverbModuleInstalled.hpp"
#include "SmartGridOneEncoders.hpp"

#include "Filter.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "SquiggleBoyQuadReverb.hpp"
#include "TPTBaseWidthFilter.hpp"

struct QuadReverb
{
    using Core = SquiggleBoyQuadReverb<float>;
    using LogicalSpec = Core::LogicalSpec;
    using DampingUIState = Core::DampingUIState;
    using Module = ReverbModuleControls<float, 4>;
    using Initialize = ReverbModuleInit<float, 4>;
    static constexpr size_t x_delayCapacity = Core::x_delayCapacity;

    static constexpr float x_delayScale = static_cast<float>(SampleTimer::x_sampleRate) / 192000.0f;
    static constexpr float x_maxDelaySamples = 245760.0f * x_delayScale;
    static constexpr float x_modulationSamples = 200.0f * x_delayScale;
    static constexpr float x_defaultSaturatorGain = 0.5f;
    static_assert(x_maxDelaySamples + x_modulationSamples < x_delayCapacity);

    QuadReverb()
    {
        Initialize::Process(m_state, Initialize::Input{SampleTimer::x_oversample == 1, NextRandomSeed()});
    }

    Module::State m_state{};

    QuadFloat Process(const SmartGridOneEncoders& encoders, const QuadFloat& sample)
    {
        const Module::Input<SmartGridOneEncoders::ContinuousView<QuadFloat>> input{encoders.BorrowContinuousView<QuadFloat>(), {sample}};
        const auto output = Module::Process(m_state, input);
#ifndef NDEBUG
        Core::CheckDelaySamples(m_state.m_processor.m_core.m_settings.m_delaySamples);
#endif
        return output;
    }

    QuadFloat Process(const QuadFloat& sample)
    {
        using Installed = ReverbModuleInstalled<float, 4>;
        return Installed::Process(m_state, Installed::Input{sample});
    }

    void ComputeCoefficients(const LogicalSpec& spec)
    {
        Core::CheckSpec(spec);
        Core::Tune::Process(m_state.m_processor.m_core, spec);
    }

    Core::DampingFilter::Snapshot MakeDampingSnapshot() const
    {
        const auto snapshot = QuadReverbDampingSnapshot<float, 4>::Process(m_state.m_processor.m_core);
        return {{snapshot.m_highPass.m_G}, {snapshot.m_lowPass.m_G}};
    }

    struct UIState
    {
        DampingUIState m_dampingFilter;
    };

    SampledSnapshotWriter<DampingUIState> m_responseSampler;

    void SetupResponseUIState(UIState* uiState)
    {
        m_responseSampler.Bind(&uiState->m_dampingFilter);
    }

    void PopulateUIStateSample()
    {
        m_responseSampler.PopulateUIStateSample([&]
        {
            return MakeDampingSnapshot();
        });
    }
};
