#pragma once

#include "AudioBuffer.hpp"
#include "DualWaveShapingVCO.hpp"
#include "DualSampleSource.hpp"
#include "MultiChannelNumber.hpp"
#include "PhysicalModelingSource.hpp"
#include "SampleTimer.hpp"
#include "SampleTop.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SourceMixer.hpp"
#include "StateSaver.hpp"
#include "SquiggleBoyVoiceConfig.hpp"
#include "VoiceMachineEnums.hpp"

struct TheoryOfTime;

// Encapsulates source machine selection and dispatch logic. Contains all
// source machines and handles Process dispatch and encoder wiring. One sample
// per call for every channel; channel i is voice track * Size + i.
//
template <size_t Size>
struct SquiggleBoySourceGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    using SourceMachine = VoiceMachine::SourceMachine;
    using DualWaveShapingVCOType = DualWaveShapingVCOGeneric<Size>;
    using PhysicalModelingType = PhysicalModelingSourceGeneric<Size>;
    using SampleSourceType = SampleSourceGeneric<Size>;

    // Source machines
    //
    DualWaveShapingVCOType m_dualWaveShapingVCO;
    PhysicalModelingType m_physicalModeling;
    SampleSourceType m_sampleSource;

    struct ThruMachine
    {
        static constexpr int x_unassigned = -1;
        int m_inputs[Size];
        State* m_states[Size]{};

        ThruMachine()
        {
            for (size_t voice = 0; voice < Size; ++voice)
            {
                m_inputs[voice] = voice == 0 ? 0 : x_unassigned;
            }
        }

        void RegisterConfig(StateSaver& saver, size_t track)
        {
            for (size_t voice = 0; voice < Size; ++voice)
            {
                m_states[voice] = saver.Insert("thruInput", track, voice, &m_inputs[voice])
                    ->RestoreRange(x_unassigned, static_cast<int>(SourceMixer::x_numSources) - 1);
            }
        }

        static bool HasPad(int voice, int input)
        {
            return voice >= 0 && voice < static_cast<int>(Size)
                && input >= 0 && input < static_cast<int>(SourceMixer::x_numSources);
        }

        void HandlePress(int voice, int input)
        {
            if (HasPad(voice, input))
            {
                m_states[voice]->Set(m_inputs[voice] == input ? x_unassigned : input);
            }
        }

        SmartGrid::Color GetColor(int voice, int input) const
        {
            if (!HasPad(voice, input))
            {
                return SmartGrid::Color::Off;
            }

            const auto color = SourceMixer::GetColor(static_cast<size_t>(input));
            return m_inputs[voice] == input ? color : color.Dim();
        }

        float GetSample(const SourceMixer* mixer, size_t voice) const
        {
            const int input = m_inputs[voice];
            if (!mixer || input < 0 || input >= static_cast<int>(SourceMixer::x_numSources))
            {
                return 0.0f;
            }

            return mixer->m_sources[input].m_output[0];
        }
    };

    ThruMachine m_thru;

    void RegisterConfig(StateSaver& saver, size_t track)
    {
        m_dualWaveShapingVCO.RegisterConfig(saver, track);
        m_physicalModeling.RegisterConfig(saver, track);
        m_sampleSource.RegisterConfig(saver, track);
        m_thru.RegisterConfig(saver, track);
    }

    void HandlePress(SourceMachine machine, int x, int y)
    {
        switch (machine)
        {
            case SourceMachine::DualWaveShapingVCO: m_dualWaveShapingVCO.HandlePress(x, y); break;
            case SourceMachine::PhysicalModeling: m_physicalModeling.HandlePress(x, y); break;
            case SourceMachine::Sample: m_sampleSource.HandlePress(x, y); break;
            case SourceMachine::Thru: m_thru.HandlePress(x, y); break;
            default: break;
        }
    }

    SmartGrid::Color GetColor(SourceMachine machine, int x, int y) const
    {
        switch (machine)
        {
            case SourceMachine::DualWaveShapingVCO: return m_dualWaveShapingVCO.GetColor(x, y);
            case SourceMachine::PhysicalModeling: return m_physicalModeling.GetColor(x, y);
            case SourceMachine::Sample: return m_sampleSource.GetColor(x, y);
            case SourceMachine::Thru: return m_thru.GetColor(x, y);
            default: return SmartGrid::Color::Off;
        }
    }

    Vector m_output;
    Vector m_modOut[2];
    SampleTopGeneric<Size> m_top;

    struct Input
    {
        SourceMachine m_sourceMachine;
        SourceMixer* m_sourceMixer;
        TheoryOfTime* m_theoryOfTime;

        typename DualWaveShapingVCOType::Input m_dualWaveShapingVCOInput;
        typename PhysicalModelingType::Input m_physicalModelingInput;
        typename SampleSourceType::Input m_sampleSourceInput;

        AudioBufferBank* m_audioBufferBank[Size];

        Input()
            : m_sourceMachine(SourceMachine::DualWaveShapingVCO)
            , m_sourceMixer(nullptr)
            , m_theoryOfTime(nullptr)
        {
            for (size_t i = 0; i < Size; ++i)
            {
                m_audioBufferBank[i] = nullptr;
            }
        }
    };

    SquiggleBoySourceGeneric()
        : m_physicalModeling(42)
        , m_output(Vector::Splat(0))
    {
    }

    void SetScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_dualWaveShapingVCO.SetScopeWriters(scopeWriter, track);
        m_physicalModeling.SetScopeWriters(scopeWriter, track);
    }

    Vector Process(Input& input)
    {
        switch (input.m_sourceMachine)
        {
            case SourceMachine::DualWaveShapingVCO:
            {
                m_output = m_dualWaveShapingVCO.Process(input.m_dualWaveShapingVCOInput, m_modOut);
                m_top = m_dualWaveShapingVCO.m_vco[0].m_top;
                break;
            }

            case SourceMachine::Thru:
            {
                m_top = {};
                m_modOut[0] = Vector();
                m_modOut[1] = Vector();
                for (size_t i = 0; i < Size; ++i)
                {
                    m_output[i] = m_thru.GetSample(input.m_sourceMixer, i);
                }

                break;
            }

            case SourceMachine::PhysicalModeling:
            {
                m_output = m_physicalModeling.ProcessWithAHD(input.m_physicalModelingInput, m_modOut);
                m_top = m_physicalModeling.AdvanceTop();
                break;
            }

            case SourceMachine::Sample:
            {
                for (size_t i = 0; i < Size; ++i)
                {
                    m_sampleSource.SetAudioBufferBank(i, input.m_audioBufferBank[i]);
                }

                input.m_sampleSourceInput.m_theoryOfTime = input.m_theoryOfTime;
                m_output = m_sampleSource.Process(input.m_sampleSourceInput, m_modOut);
                m_top = m_sampleSource.m_top;
                break;
            }

            default:
                m_top = {};
                break;
        }

        return m_output;
    }

    // Called from SetEncoderParameters to set source-specific encoder params.
    // Dispatches to the active machine.
    //
    void SetEncoderParams(
        SmartGridOneEncoders& encoders,
        Input& input,
        size_t track,
        const Vector& baseFreq)
    {
        switch (input.m_sourceMachine)
        {
            case SourceMachine::DualWaveShapingVCO:
            {
                m_dualWaveShapingVCO.SetEncoderParams(
                    encoders, input.m_dualWaveShapingVCOInput, track, baseFreq);
                break;
            }

            case SourceMachine::Thru:
            {
                // Thru mode uses external audio, no encoder params to set
                //
                input.m_dualWaveShapingVCOInput.m_baseFreq = baseFreq;
                break;
            }

            case SourceMachine::PhysicalModeling:
            {
                m_physicalModeling.SetEncoderParams(encoders, input.m_physicalModelingInput, track, baseFreq);
                break;
            }

            case SourceMachine::Sample:
            {
                m_sampleSource.SetEncoderParams(encoders, input.m_sampleSourceInput, track);
                break;
            }

            default:
                break;
        }
    }
};

using SquiggleBoySource = SquiggleBoySourceGeneric<1>;
using TrioSquiggleBoySource = SquiggleBoySourceGeneric<3>;
