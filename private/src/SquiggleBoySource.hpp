#pragma once

#include "ThruModule.hpp"

#include "DualWaveShapingVCO.hpp"
#include "MultiChannelNumber.hpp"
#include "PhysicalModelingSource.hpp"
#include "SampleTimer.hpp"
#include "SampleTop.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SourceMixer.hpp"
#include "StateSaver.hpp"
#include "SquiggleBoyVoiceConfig.hpp"
#include "VoiceMachineEnums.hpp"
#include <type_traits>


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

    // Source machines
    //
    DualWaveShapingVCOType m_dualWaveShapingVCO;
    PhysicalModelingType m_physicalModeling;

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
            struct Channels
            {
                const SourceMixer* m_mixer;

                float operator[](size_t channel) const
                {
                    return m_mixer->m_sources[channel].m_output[0];
                }
            } channels{mixer};

            const ThruModule::Input<Channels> input{{{channels}, mixer != nullptr, m_inputs[voice]}};
            return ThruModule::Process(input);
        }
    };

    ThruMachine m_thru;

    void RegisterConfig(StateSaver& saver, size_t track)
    {
        m_dualWaveShapingVCO.RegisterConfig(saver, track);
        m_physicalModeling.RegisterConfig(saver, track);
        m_thru.RegisterConfig(saver, track);
    }

    void HandlePress(SourceMachine machine, int x, int y)
    {
        switch (machine)
        {
            case SourceMachine::DualWaveShapingVCO: m_dualWaveShapingVCO.HandlePress(x, y); break;
            case SourceMachine::PhysicalModeling: m_physicalModeling.HandlePress(x, y); break;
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
            case SourceMachine::Thru: return m_thru.GetColor(x, y);
            default: return SmartGrid::Color::Off;
        }
    }

    Vector m_output;
    Vector m_modOut[2];
    SampleTopGeneric<Size> m_top;

    template<typename PhysicalInput>
    struct SourceInput
    {
        SourceMachine m_sourceMachine = SourceMachine::DualWaveShapingVCO;
        SourceMixer* m_sourceMixer = nullptr;
        PhysicalInput m_physicalModelingInput;
    };

    using LiveInput = SourceInput<typename PhysicalModelingType::LiveInput>;

    struct Input : SourceInput<typename PhysicalModelingType::Input>
    {
        typename DualWaveShapingVCOType::Input m_dualWaveShapingVCOInput;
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
        return Process(input, nullptr, 0, Vector());
    }

    template<typename Channels, typename Encoders>
    Vector Process(Channels& input, const Encoders& encoders, size_t track, const Vector& baseFreq)
    {
        switch (input.m_sourceMachine)
        {
            case SourceMachine::DualWaveShapingVCO:
            {
                if constexpr (std::is_same_v<Encoders, std::nullptr_t>)
                {
                    m_output = m_dualWaveShapingVCO.Process(input.m_dualWaveShapingVCOInput, m_modOut);
                }
                else
                {
                    m_output = m_dualWaveShapingVCO.Process(encoders, track, baseFreq, m_modOut);
                }

                m_top = m_dualWaveShapingVCO.GetTop(0);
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
                if constexpr (std::is_same_v<Encoders, std::nullptr_t>)
                {
                    m_output = m_physicalModeling.ProcessWithAHD(input.m_physicalModelingInput, m_modOut, m_top);
                }
                else
                {
                    m_output = m_physicalModeling.Process(encoders, input.m_physicalModelingInput,
                        track, baseFreq, m_modOut, m_top);
                }

                break;
            }

            default:
                m_top = {};
                break;
        }

        return m_output;
    }

};

using SquiggleBoySource = SquiggleBoySourceGeneric<1>;
using TrioSquiggleBoySource = SquiggleBoySourceGeneric<3>;
