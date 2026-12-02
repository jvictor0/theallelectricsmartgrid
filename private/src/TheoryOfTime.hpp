#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <limits>
#include <memory>

#include "Phasor2Tick.hpp"
#include "TheoryOfTimeBase.hpp"
#include "PolyXFader.hpp"
#include "ScopeWriter.hpp"
#include "PhaseUtils.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "MessageOut.hpp"
#include "SampleTimer.hpp"
#include "TheoryOfTimeBaseUIState.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeHistory.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeModulationOffset.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimeModulatorControls.hpp"
#include "../../formal/PhaseTime/generated/TheoryOfTimePrepare.hpp"

struct TheoryOfTime : public TheoryOfTimeBase
{
    // Four master cycles at 2^18 cells/cycle use 32 MiB including the shared
    // fixed fallback/replacement traversals.
    //
    using Inverter = decltype(TheoryOfTimeHistory::State::m_modulated);
    static constexpr double x_phaseResolution = static_cast<double>(Inverter::x_fixedResolution);
    static_assert(Inverter::x_payloadBytes == (32 << 20));

    // The unwarped scope needs one period, at most one master cycle. MIDI
    // clock corrections can move backwards, so it also retains branch data.
    // Two cycles with fixed cell storage occupy 16 MiB.
    //
    using UnmodulatedInverter = decltype(TheoryOfTimeHistory::State::m_unmodulated);

    Phasor2Tick m_phasor2Tick;
    SmartGrid::MessageOutBuffer* m_messageOutBuffer;
    PolyXFaderInternal m_phaseModLFO;
    ScopeWriterHolder m_scopeWriter;
    std::unique_ptr<TheoryOfTimeHistory::State> m_history;

    struct Input : public TheoryOfTimeBase::Input
    {
        Input()
            : m_freq(1.0 / 4)
            , m_lfoMult(1, PolyXFaderInternal::x_maxMappedMult)
        {
            m_phaseModLFOInput.m_size = x_numLoops;
            m_phaseModLFOInput.m_phaseShift = -0.75;

            m_modIndex.SetBaseByCenter(1.0 / 16);

            double paramFilterFreq = SampleTimer::HzToCycPerSamp(0.8);
            m_lfoSkewFilter.SetAlphaFromNatFreq(paramFilterFreq);
            m_lfoMultFilter.SetAlphaFromNatFreq(paramFilterFreq);
            m_lfoShapeFilter.SetAlphaFromNatFreq(paramFilterFreq);
            m_lfoCenterFilter.SetAlphaFromNatFreq(paramFilterFreq);
            m_lfoSlopeFilter.SetAlphaFromNatFreq(paramFilterFreq);
            m_lfoIndexFilter.SetAlphaFromNatFreq(paramFilterFreq);
        }

        // Double state: 0.8 Hz one-poles at the engine rate stall short of
        // their targets in float.
        //
        OPLowPassFilterDouble m_lfoSkewFilter;
        OPLowPassFilterDouble m_lfoMultFilter;
        OPLowPassFilterDouble m_lfoShapeFilter;
        OPLowPassFilterDouble m_lfoCenterFilter;
        OPLowPassFilterDouble m_lfoSlopeFilter;
        OPLowPassFilterDouble m_lfoIndexFilter;

        double m_freq;
        PolyXFaderInternal::Input m_phaseModLFOInput = PolyXFaderInternal::MakeInput();
        PhaseUtils::ZeroedExpParam m_modIndex;
        PhaseUtils::ExpParam m_lfoMult;
    };

    using UIState = TheoryOfTimeBaseUIState;

    void PopulateUIState(UIState* uiState)
    {
        TheoryOfTimeBase::PopulateUIState(*uiState);
        // This scope reconstructs musical phase from a continuous coordinate and the recorded displacement.
        //
        m_scopeWriter.SetPeriodicAtVoice(0,
            {m_unmodulatedPhaseClock.m_transportOrigin, m_phaseModLFO.ComputeLogicalPeriods(*this)[0]});
    }

    // Read the previous unmodulated phase of this transport run.
    //
    void ProcessPhaseModLFO(Input& input)
    {
        struct ModulatorInput
        {
            const std::array<TimeLoop, x_numLoops>& m_loops;
            float m_attack;
            double m_phase;
            bool m_wasRunning;
            bool m_running;
            bool m_restart;
        };

        auto clock = PolyXFaderInternal::MakeClockInput(*this, PhaseDomain::Unmodulated);
        const auto controls = TheoryOfTimeModulatorControls::Evaluate(ModulatorInput{
            m_sample.m_loops, input.m_phaseModLFOInput.m_attackFrac[0], clock.m_masterPhase,
            m_sample.m_running, input.m_running, input.m_restart});
        for (size_t i = 0; i < x_numLoops; ++i)
        {
            input.m_phaseModLFOInput.m_externalWeights[i] = controls.m_weights[i];
        }

        PolyXFaderInternal::Input lfoInput = input.m_phaseModLFOInput;
        lfoInput.m_attackFrac = controls.m_attack;
        lfoInput.m_mult = input.m_lfoMult.m_expParam;
        clock.m_masterPhase = controls.m_phase;
        m_phaseModLFO.Process(lfoInput, clock);

        struct Modulation
        {
            float m_depth;
            float m_value;
            bool m_restart;
        };

        input.m_phaseOffset = TheoryOfTimeModulationOffset::Evaluate(Modulation{
            input.m_modIndex.m_expParam[0], m_phaseModLFO.m_rawOutput[0], input.m_restart});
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

    // Default-initialize the aggregate so the inverter constructors initialize its cells once.
    //
    TheoryOfTime()
        : m_messageOutBuffer(nullptr)
        , m_history(new TheoryOfTimeHistory::State)
    {
    }

    const Inverter& ModulatedInverse() const
    {
        return m_history->m_modulated;
    }

    const UnmodulatedInverter& UnmodulatedInverse() const
    {
        return m_history->m_unmodulated;
    }

    void Process(Input& input)
    {
        struct PrepareInput
        {
            double m_phase;
            double m_frequency;
            bool m_running;
            bool m_restart;
        };

        const auto prepared = TheoryOfTimePrepare::Evaluate(PrepareInput{
            input.m_unmodulatedPhase, input.m_freq, input.m_running, input.m_restart});
        if (input.m_restart)
        {
            m_phaseModLFO = PolyXFaderInternal{};
        }

        input.m_unmodulatedPhase = prepared.m_phase;
        m_globalPeriodSamples = prepared.m_periodSamples;
        bool wasRunning = m_sample.m_running;

        ProcessPhaseModLFO(input);
        TheoryOfTimeBase::Process(input);
        input.m_restart = false;
        TheoryOfTimeHistory::Process(*m_history, {m_phaseClock.m_phase, m_unmodulatedPhaseClock.m_phase,
            static_cast<double>(SampleTimer::GetSample())});

        if (m_sample.m_started)
        {
            m_phasor2Tick.UpdateDivisions(input.m_freq);
            m_phasor2Tick.m_lastPhase = 0.0;
            if (m_messageOutBuffer)
            {
                m_messageOutBuffer->Push(SmartGrid::MessageOut::Start());
            }
        }
        else if (wasRunning && !input.m_running && m_messageOutBuffer)
        {
            m_messageOutBuffer->Push(SmartGrid::MessageOut::Stop());
        }

        if (input.m_running)
        {
            if (m_phasor2Tick.Process(GetPhase(x_globalLoop, PhaseDomain::Unmodulated)) && m_messageOutBuffer)
            {
                m_messageOutBuffer->Push(SmartGrid::MessageOut::Clock());
            }
        }

        if (m_scopeWriter.IsWriteSample())
        {
            // Store the bounded displacement, not a wrapped phase. The UI
            // adds its unwarped coordinate before wrapping the drawn value.
            //
            m_scopeWriter.Write(MultiChannelNumber<float, 1>(
                m_sample.m_modulatedPhase - m_sample.m_unmodulatedPhase));
        }
    }
};
