#pragma once

#include <memory>
#include <optional>

#include "TheoryOfTimeBase.hpp"
#include "PolyXFader.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "MessageOut.hpp"
#include "SampleTimer.hpp"
#include "TheoryOfTimeBaseUIState.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeInitCore.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeScopeAxis.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeScopeDisplacement.hpp"

struct TheoryOfTimeStorage
{
    using State = TheoryOfTimeStep::State;

    std::unique_ptr<State> m_ownedRuntime;
    State* m_runtime;

    TheoryOfTimeStorage()
        : m_ownedRuntime(new State)
        , m_runtime(m_ownedRuntime.get())
    {
    }

    explicit TheoryOfTimeStorage(State& runtime)
        : m_runtime(&runtime)
    {
    }
};

struct TheoryOfTime : public TheoryOfTimeStorage, public TheoryOfTimeBase
{
    using Histories = decltype(State::m_histories);
    using Inverter = decltype(Histories::m_modulated);
    using UnmodulatedInverter = decltype(Histories::m_unmodulated);
    static constexpr double x_phaseResolution = static_cast<double>(Inverter::x_fixedResolution);
    static_assert(Inverter::x_payloadBytes == (32 << 20));
    static_assert(UnmodulatedInverter::x_payloadBytes == (16 << 20));

    SmartGrid::MessageOutBuffer* m_messageOutBuffer = nullptr;
    ScopeWriterHolder m_scopeWriter;

    struct Depth
    {
        float m_expParam = 0;

        void Update(float value)
        {
            m_expParam = PhaseUtils::ZeroedExpParam::Compute(225.0f, value);
        }
    };

    struct Multiplier
    {
        float m_expParam = 1;
    };

    struct Waveform
    {
        float m_attackFrac = 0;
        float m_shape = 0;
        float m_center = 0;
        float m_slope = 0;
    };

    using Frame = TheoryOfTimeStep::Input;
    using Targets = decltype(Frame::m_controls.m_targets);
    using Configuration = TheoryOfTimeInitCore::Input;

    struct Input : public RequestedSettings
    {
        double m_freq = 1.0 / 4;
        bool m_running = false;
        bool m_restart = false;
        std::optional<double> m_seedPhase;
        std::optional<Targets> m_targets;
        Waveform m_phaseModLFOInput;
        Depth m_modIndex;
        Multiplier m_lfoMult;
    };

    using UIState = TheoryOfTimeBaseUIState;

    static const Configuration& GetConfiguration()
    {
        static const Configuration x_configuration{
            static_cast<double>(SampleTimer::x_sampleRate),
            PolyXFaderInternal::x_maxWaveCycles,
            OPLowPassFilterDouble::AlphaFromNatFreq(SampleTimer::HzToCycPerSamp(0.8))[0],
            OPLowPassFilterGeneric<float, 1>::AlphaFromNatFreq(
                static_cast<float>(SampleTimer::HzToCycPerSamp(500.0)))[0]};
        return x_configuration;
    }

    TheoryOfTime() : TheoryOfTimeBase(m_runtime->m_core.m_base)
    {
        TheoryOfTimeInitCore::Process(m_runtime->m_core, GetConfiguration());
    }

    explicit TheoryOfTime(State& runtime)
        : TheoryOfTimeStorage(runtime)
        , TheoryOfTimeBase(runtime.m_core.m_base)
    {
        TheoryOfTimeInitCore::Process(runtime.m_core, GetConfiguration());
    }

    void PopulateUIState(UIState* uiState)
    {
        TheoryOfTimeBase::PopulateUIState(*uiState);
        const auto axis = TheoryOfTimeScopeAxis::Evaluate(m_runtime->m_core);
        m_scopeWriter.SetPeriodicAtVoice(0, {axis.m_origin, axis.m_period});
    }

    void SetupMonoScopeWriter(ScopeWriterInput<1>* scopeWriter)
    {
        m_scopeWriter = ScopeWriterHolder(scopeWriter, static_cast<size_t>(SmartGridOne::MonoScopes::TheoryOfTime));
        scopeWriter->SetTimeWarp(m_scopeWriter.m_scopeIx, &UnmodulatedInverse());
    }

    void SetupMessageOutBuffer(SmartGrid::MessageOutBuffer* messageOutBuffer)
    {
        m_messageOutBuffer = messageOutBuffer;
    }

    const Inverter& ModulatedInverse() const
    {
        return m_runtime->m_histories.m_modulated;
    }

    const UnmodulatedInverter& UnmodulatedInverse() const
    {
        return m_runtime->m_histories.m_unmodulated;
    }

    void Process(Input& input)
    {
        SetRequestedSettings(input);

        Frame frame{};
        frame.m_controls.m_useTargets = input.m_targets.has_value();
        if (input.m_targets)
        {
            frame.m_controls.m_targets = *input.m_targets;
        }
        else
        {
            const auto& waveform = input.m_phaseModLFOInput;
            frame.m_controls.m_mapped = {waveform.m_attackFrac, input.m_lfoMult.m_expParam,
                waveform.m_shape, waveform.m_center, waveform.m_slope, input.m_modIndex.m_expParam};
        }

        frame.m_running = input.m_running;
        frame.m_restart = input.m_restart;
        frame.m_frequency = input.m_freq;
        frame.m_seedPhase = {input.m_seedPhase.has_value(), input.m_seedPhase.value_or(0.0)};
        frame.m_engineSample = static_cast<double>(SampleTimer::GetSample());
        const auto events = TheoryOfTimeStep::Process(*m_runtime, frame);
        input.m_restart = false;
        input.m_seedPhase.reset();
        Publish(events);
    }

    template<class Events>
    void Publish(const Events& events)
    {
        if (m_messageOutBuffer)
        {
            if (events.m_start)
            {
                m_messageOutBuffer->Push(SmartGrid::MessageOut::Start());
            }
            else if (events.m_stop)
            {
                m_messageOutBuffer->Push(SmartGrid::MessageOut::Stop());
            }

            if (events.m_clock)
            {
                m_messageOutBuffer->Push(SmartGrid::MessageOut::Clock());
            }
        }

        if (m_scopeWriter.IsWriteSample())
        {
            m_scopeWriter.Write(MultiChannelNumber<float, 1>(
                TheoryOfTimeScopeDisplacement::Evaluate(CurrentSample())));
        }
    }
};
