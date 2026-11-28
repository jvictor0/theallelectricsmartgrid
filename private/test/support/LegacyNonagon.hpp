#pragma once

#include "nonagon/IndexArp.hpp"
#include "nonagon/LameJuis.hpp"
#include "nonagon/MultiPhasorGate.hpp"
#include "TheoryOfTime.hpp"

// Reference sequencer for the iPad comparison.
//
struct LegacyNonagonInternal
{
    static constexpr size_t x_numTimeBits = 6;
    static constexpr size_t x_numVoices = 9;
    static constexpr size_t x_numTrios = 3;
    static constexpr size_t x_voicesPerTrio = 3;
    static_assert(x_voicesPerTrio == MultiPhasorGateInternal::x_channelsPerControl);
    static constexpr size_t x_numExtraTimbres = 3;

    struct Input
    {
        LameJuisInternal::Input m_lameJuisInput;
        MultiPhasorGateInternal::NonagonTrigLogic m_trigLogic;
        MultiPhasorGateInternal::Input m_multiPhasorGateInput;
        NonagonIndexArp::Input m_arpInput;
        bool m_running = false;
    };

    TheoryOfTime m_theoryOfTime;
    LameJuisInternal m_lameJuis;
    MultiPhasorGateInternal m_multiPhasorGate;
    NonagonIndexArp m_indexArp;

    void SetLameJuisInput(Input& input)
    {
        input.m_lameJuisInput.m_running = input.m_running;
        for (size_t i = 0; i < x_numTimeBits; ++i)
        {
            input.m_lameJuisInput.m_inputBitInput[i].m_value = m_theoryOfTime.GetLoop(i).m_gate;
            input.m_lameJuisInput.m_inputBitInput[i].m_ticked = m_theoryOfTime.AnyTick(i);
        }

        for (size_t i = 0; i < x_numTrios; ++i)
        {
            for (size_t j = 0; j < x_voicesPerTrio; ++j)
            {
                const size_t voice = i * x_voicesPerTrio + j;
                const auto& arp = m_indexArp.m_arp[voice];
                input.m_lameJuisInput.m_laneInput[i].m_updateChan[j] =
                    input.m_arpInput.m_input[voice].m_read || arp.m_triggered || arp.m_choiceChanged;
                input.m_lameJuisInput.m_laneInput[i].m_chooserInput.m_choiceValue[j] = arp.m_choiceValue;
            }
        }
    }

    void SetMultiPhasorGateInputs(Input& input)
    {
        input.m_trigLogic.m_running = input.m_running;
        for (size_t i = 0; i < x_numVoices; ++i)
        {
            bool pitchChanged = m_lameJuis.m_lanes[i / x_voicesPerTrio].m_trigger[i % x_voicesPerTrio];
            bool anyChange = m_theoryOfTime.AnyChange();
            input.m_trigLogic.m_pitchChanged[i] = anyChange && pitchChanged;
            input.m_trigLogic.m_earlyMuted[i] = false;
            input.m_trigLogic.m_subTrigger[i] = m_indexArp.m_arp[i].m_triggered && anyChange;
        }

        input.m_trigLogic.SetInput(input.m_multiPhasorGateInput);

        input.m_multiPhasorGateInput.m_theoryOfTime = &m_theoryOfTime;

        // Recompute on time changes; crossings are events for this sample only.
        //
        for (size_t trio = 0; trio < x_numTrios; ++trio)
        {
            VoiceCycleRatioResult cycle;
            if (m_theoryOfTime.AnyChange())
            {
                cycle = VoiceCycleRatio(input, trio);
            }

            input.m_multiPhasorGateInput.m_trioCellCrossed[trio] = cycle.m_crossed;
            if (m_theoryOfTime.AnyChange())
            {
                input.m_multiPhasorGateInput.m_trioCycleRatio[trio] = cycle.m_ratio;
            }
        }
    }

    struct VoiceCycleRatioResult
    {
        int64_t m_ratio = 1;
        bool m_crossed = false;
    };

    // The finest grid the trio's unmuted time bits and clock select tick on.
    //
    VoiceCycleRatioResult VoiceCycleRatio(const Input& input, size_t trio) const
    {
        VoiceCycleRatioResult result;
        int voiceClock = input.m_arpInput.m_clockSelect[trio];
        if (voiceClock >= 0)
        {
            result.m_ratio = m_theoryOfTime.GetCycleRatio(voiceClock);
            result.m_crossed = m_theoryOfTime.AnyTick(voiceClock);
        }

        for (size_t j = 0; j < x_numTimeBits; ++j)
        {
            if (!m_lameJuis.m_lanes[trio].m_coMuteState.m_coMutes[j])
            {
                result.m_ratio = std::lcm(result.m_ratio, m_theoryOfTime.GetCycleRatio(j));
                result.m_crossed |= m_theoryOfTime.AnyTick(j);
            }
        }

        return result;
    }

    void SetIndexArpInputs(Input& input)
    {
        for (size_t j = 0; j < x_numVoices; ++j)
        {
            input.m_arpInput.m_input[j].m_read = false;
        }

        for (size_t i = 0; i < x_numTimeBits; ++i)
        {            
            bool ticked = m_theoryOfTime.AnyTick(i);
            input.m_arpInput.m_clocks[i] = ticked;
            if (m_theoryOfTime.AnyChange())
            {
                for (size_t j = 0; j < x_numVoices; ++j)
                {                    
                    bool coMute = m_lameJuis.m_lanes[j / x_voicesPerTrio].m_coMuteState.m_coMutes[i];
                    if (!coMute && ticked)
                    {
                        input.m_arpInput.m_input[j].m_read = true;
                    }
                }
            }
        }

        if (m_theoryOfTime.AnyChange())
        {
            for (size_t j = 0; j < x_numTrios; ++j)
            {                    
                if (input.m_arpInput.m_clockSelect[j] < 0)
                {
                    input.m_arpInput.m_clockPosition[j] = 0;
                    input.m_arpInput.m_resetCycleCount[j] = 0;
                }
                else if (m_theoryOfTime.AnyTick(input.m_arpInput.m_clockSelect[j]))
                {
                    input.m_arpInput.m_clockPosition[j] = m_theoryOfTime.GetLoopCyclePosition(
                        input.m_arpInput.m_clockSelect[j],
                        input.m_arpInput.m_resetSelect[j]);
                    input.m_arpInput.m_resetCycleCount[j] = m_theoryOfTime.GetResetCycleCount(
                        input.m_arpInput.m_clockSelect[j],
                        input.m_arpInput.m_resetSelect[j]);
                }
            }
        }
    }

};
