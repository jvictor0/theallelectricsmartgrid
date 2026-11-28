#pragma once

#include "HarmonicSheaf.hpp"
#include <cstddef>

struct LogicMatrixSettings
{
    static constexpr size_t x_numInputs = HarmonicSheaf::x_dimension;
    static constexpr size_t x_numOperations = 6;
    static constexpr size_t x_numAccumulators = HarmonicSheaf::x_rank;
    static constexpr size_t x_numLanes = 3;
    static constexpr size_t x_channelsPerLane = HarmonicSheaf::x_numVoices / x_numLanes;

    enum class MatrixSwitch : char
    {
        Inverted = 0,
        Muted = 1,
        Normal = 2
    };

    enum class Output : char
    {
        Down = 0,
        Middle = 1,
        Up = 2
    };

    enum class Interval
    {
        Off = 0,
        Octave = 1,
        PerfectFifth = 2,
        MajorThird = 3,
        PerfectFourth = 4,
        MinorThird = 5,
        WholeStep = 6,
        HalfStep = 7,
        SevenHarm = 8,
        ElevenHarm = 9,
        ThirteenHarm = 10,
        ThirtyOneHarm = 11,
        NumIntervals = 12,
    };

    struct Operation
    {
        bool m_rhs[x_numInputs + 1]{};
        Output m_switch = Output::Up;
        MatrixSwitch m_elements[x_numInputs]{};
    };

    struct Accumulator
    {
        Interval m_interval = Interval::Off;
    };

    struct Lane
    {
        struct CoMute
        {
            bool m_coMutes[x_numInputs]{};
        };

        struct Chooser
        {
            HarmonicSheaf::SectionChoiceStrategy m_strategy = HarmonicSheaf::SectionChoiceStrategy::ClosestModOne;
            HarmonicSheaf::SectionChoiceStrategy m_baseStrategy = HarmonicSheaf::SectionChoiceStrategy::None;
        };

        CoMute m_coMuteInput;
        Chooser m_chooserInput;
    };

    Operation m_operationInput[x_numOperations]{};
    Accumulator m_accumulatorInput[x_numAccumulators]{};
    Lane m_laneInput[x_numLanes]{};

    LogicMatrixSettings()
    {
        for (size_t row = 0; row < x_numOperations; ++row)
        {
            auto& operation = m_operationInput[row];
            for (size_t bit = 0; bit < x_numInputs; ++bit)
            {
                operation.m_elements[bit] = bit == row ? MatrixSwitch::Normal : MatrixSwitch::Muted;
            }

            for (size_t count = 0; count <= x_numInputs; ++count)
            {
                operation.m_rhs[count] = count % 2 == 1;
            }
        }

        m_accumulatorInput[0].m_interval = Interval::PerfectFifth;
    }
};

struct NonagonArpSettings
{
    static constexpr size_t x_numTrios = LogicMatrixSettings::x_numLanes;
    static constexpr size_t x_voicesPerTrio = LogicMatrixSettings::x_channelsPerLane;
    static constexpr size_t x_numVoices = HarmonicSheaf::x_numVoices;
    static constexpr size_t x_rhythmLength = 8;

    struct Rhythm
    {
        bool m_rhythm[x_rhythmLength];
        int m_rhythmLength = x_rhythmLength;

        Rhythm()
        {
            for (bool& gate : m_rhythm)
            {
                gate = true;
            }
        }
    };

    Rhythm m_input[x_numVoices];
    int m_clockSelect[x_numTrios]{};
    int m_resetSelect[x_numTrios]{-1, -1, -1};
    float m_zoneHeight[x_numVoices]{};
    float m_zoneOverlap[x_numVoices]{};
    float m_offset[x_numVoices]{};
    float m_interval[x_numVoices]{};
    float m_pageInterval[x_numVoices]{};
    bool m_invert[x_numVoices]{};
    bool m_retro[x_numVoices]{};
    bool m_cycle[x_numVoices]{};
};

struct NonagonTriggerSettings
{
    static constexpr size_t x_numVoices = HarmonicSheaf::x_numVoices;
    static constexpr size_t x_numTrios = LogicMatrixSettings::x_numLanes;
    static constexpr size_t x_voicesPerTrio = LogicMatrixSettings::x_channelsPerLane;

    bool m_mute[x_numVoices]{};
    bool m_trigOnSubTrigger[x_numTrios]{};
    bool m_trigOnPitchChanged[x_numTrios]{true, true, true};
    bool m_interrupt[x_numTrios][x_numTrios]{};
    int m_unisonMaster[x_numTrios]{-1, -1, -1};

    bool IsUnisonMaster(size_t voice) const
    {
        const int master = m_unisonMaster[voice / x_voicesPerTrio];
        return master == -1 || master == static_cast<int>(voice);
    }
};
