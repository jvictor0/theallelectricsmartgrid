#pragma once
#include "plugin.hpp"
#include <cstddef>
#include <cstdint>
#include <cmath>
#include "Trig.hpp"
#include "AHD.hpp"
#include "TheoryOfTimeBase.hpp"

struct MultiPhasorGateInternal
{
    static constexpr size_t x_maxPoly = 16;
    static constexpr size_t x_channelsPerControl = 3;
    static constexpr size_t x_numControls = (x_maxPoly + x_channelsPerControl - 1) / x_channelsPerControl;

    struct Input
    {
        bool m_trigs[x_maxPoly];
        TheoryOfTimeBase* m_theoryOfTime;
        size_t m_numTrigs;
        int64_t m_trioCycleRatio[x_numControls];
        bool m_trioCellCrossed[x_numControls];
        bool m_newTrigCanStart[x_maxPoly];
        bool m_mute[x_maxPoly];

        Input()
            : m_theoryOfTime(nullptr)
            , m_numTrigs(0)
            , m_trioCycleRatio{}
            , m_trioCellCrossed{}
        {
            for (auto& ratio : m_trioCycleRatio)
            {
                ratio = 1;
            }

            for (size_t i = 0; i < x_maxPoly; ++i)
            {
                m_newTrigCanStart[i] = false;
                m_trigs[i] = false;
                m_mute[i] = false;
            }
        }
    };
    
    MultiPhasorGateInternal()
    {
        for (size_t i = 0; i < x_maxPoly; ++i)
        {
            m_gate[i] = false;
            m_set[i] = false;
            m_preGate[i] = false;
        }
    }

    void Reset(double releaseDelta)
    {
        m_anyGate = false;
        for (auto& control : m_ahdControl)
        {
            control = {};
            control.m_releaseDelta = releaseDelta;
        }

        for (size_t i = 0; i < x_maxPoly; ++i)
        {
            m_gate[i] = false;
            m_preGate[i] = false;
            m_set[i] = false;
            m_ahdControl[i / x_channelsPerControl].m_release.Set(i % x_channelsPerControl, true);
        }
    }
    
    struct PhasorBounds
    {
        double m_startGlobalPhase = 0.0;
        int64_t m_voiceCycleRatio = 1;

        void Set(double globalPhase, int64_t voiceCycleRatio)
        {
            m_startGlobalPhase = globalPhase;
            m_voiceCycleRatio = voiceCycleRatio;
        }

        double Process(double globalPhase)
        {
            return std::abs(globalPhase - m_startGlobalPhase)
                * static_cast<double>(m_voiceCycleRatio);
        }

    };

    bool m_anyGate = false;
    bool m_gate[x_maxPoly];
    bool m_preGate[x_maxPoly];
    bool m_set[x_maxPoly];
    PhasorBounds m_bounds[x_maxPoly];
    AHDControl<x_channelsPerControl> m_ahdControl[x_numControls];

    void Process(Input& input)
    {
        double globalPhase = input.m_theoryOfTime->GetPhase(
            TheoryOfTimeBase::x_globalLoop,
            PhaseDomain::Modulated);
        const double deltaPhase = input.m_theoryOfTime->GetModulatedGlobalPhaseIncrement();
        const double releaseDelta = input.m_theoryOfTime->GetUnmodulatedGlobalPhaseIncrement();
        const size_t numGroups = (input.m_numTrigs + x_channelsPerControl - 1) / x_channelsPerControl;
        for (size_t group = 0; group < numGroups; ++group)
        {
            auto& control = m_ahdControl[group];
            control.m_deltaPhase = deltaPhase;
            control.m_releaseDelta = releaseDelta;
            control.m_voiceCellCrossed = input.m_trioCellCrossed[group];
        }

        m_anyGate = false;
        for (size_t i = 0; i < input.m_numTrigs; ++i)
        {
            const size_t group = i / x_channelsPerControl;
            const size_t channel = i % x_channelsPerControl;
            auto& control = m_ahdControl[group];
            const bool arm = input.m_trigs[i] && input.m_newTrigCanStart[i];
            const bool trigger = arm && !input.m_mute[i];
            control.m_trig.Set(channel, trigger);
            if (trigger)
            {
                control.m_release.Set(channel, false);
            }

            if (arm)
            {
                if (trigger)
                {
                    m_gate[i] = true;
                }

                m_preGate[i] = true;
                m_set[i] = true;
                const int64_t ratio = input.m_trioCycleRatio[group];
                m_bounds[i].Set(globalPhase, ratio);
                control.m_holdFactor = 1.0 / static_cast<double>(ratio);
            }

            if (m_set[i])
            {
                double thisPhase = m_bounds[i].Process(globalPhase);

                if (0.5 <= thisPhase)
                {
                    m_gate[i] = false;
                    m_preGate[i] = false;
                    if (!input.m_newTrigCanStart[i] || input.m_mute[i])
                    {
                        control.m_release.Set(channel, true);
                        m_set[i] = false;
                    }
                }
            }

            if (m_gate[i])
            {
                m_anyGate = true;
            }
        }
    }    

    struct NonagonTrigLogic
    {
        static constexpr size_t x_numVoices = 9;
        static constexpr size_t x_numTrios = 3;
        static constexpr size_t x_voicesPerTrio = x_numVoices / x_numTrios;

        bool m_pitchChanged[x_numVoices];
        bool m_earlyMuted[x_numVoices];
        bool m_subTrigger[x_numVoices];
        bool m_mute[x_numVoices];

        bool m_trigOnSubTrigger[x_numTrios];
        bool m_trigOnPitchChanged[x_numTrios];

        bool m_interrupt[x_numTrios][x_numTrios];

        int m_unisonMaster[x_numTrios];

        bool m_running;

        bool IsUnisonMaster(size_t voice)
        {
            return m_unisonMaster[voice / x_voicesPerTrio] == -1 || m_unisonMaster[voice / x_voicesPerTrio] == voice;
        }

        NonagonTrigLogic()
            : m_running(false)
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_pitchChanged[i] = false;
                m_earlyMuted[i] = false;
                m_subTrigger[i] = false;
                m_mute[i] = false;
            }

            for (size_t i = 0; i < x_numTrios; ++i)
            {
                m_trigOnSubTrigger[i] = false;
                m_trigOnPitchChanged[i] = true;
                m_unisonMaster[i] = -1;

                for (size_t j = 0; j < x_numTrios; ++j)
                {
                    m_interrupt[i][j] = false;
                }
            }
        }

        void SetInput(Input& input)
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                size_t trioId = i / x_voicesPerTrio;
                size_t ixToCheck = m_unisonMaster[trioId] == -1 ? i : m_unisonMaster[trioId];
                input.m_mute[i] = m_mute[i];
                input.m_trigs[i] = (m_trigOnSubTrigger[trioId] && m_subTrigger[ixToCheck]) || 
                                   (m_trigOnPitchChanged[trioId] && m_pitchChanged[ixToCheck]);
                input.m_trigs[i] &= !m_earlyMuted[ixToCheck];
                input.m_newTrigCanStart[i] = m_running && !m_earlyMuted[ixToCheck];

                for (size_t j = 0; j < i; ++j)
                {
                    size_t jTrioId = j / x_voicesPerTrio;
                    if (jTrioId == trioId && m_unisonMaster[trioId] != -1)
                    {
                        continue;
                    }

                    if (m_interrupt[trioId][jTrioId] && input.m_trigs[j] && !input.m_mute[j])
                    {
                        input.m_trigs[i] = false;
                    }
                }
            }
        }
    };
};
