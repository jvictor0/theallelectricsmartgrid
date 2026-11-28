#pragma once

#include "NonagonSettings.hpp"

struct NonagonSheafGrid
{
    static constexpr size_t x_numInputs = HarmonicSheaf::x_dimension;
    static constexpr size_t x_channelsPerLane = LogicMatrixSettings::x_channelsPerLane;
    static constexpr size_t x_gridSizeBits = 3;
    static constexpr size_t x_gridSize = 1 << x_gridSizeBits;

    struct CellInfo
    {
        HarmonicSheaf::BitVector m_baseTimeSlice;
        bool m_isCurrentSlice;
        HarmonicSheaf::Section m_localHarmonicPosition;
        bool m_isPlaying[x_channelsPerLane];

        CellInfo()
            : m_baseTimeSlice(0)
            , m_isCurrentSlice(false)
            , m_localHarmonicPosition()
            , m_isPlaying{}
        {
        }
    };

    struct TimeSliceXYConverter
    {
        HarmonicSheaf::Lens m_lens;
        size_t m_lensCoDimension;
        size_t m_forwardingIndex[x_numInputs];

        TimeSliceXYConverter()
            : m_lens()
            , m_lensCoDimension(0)
            , m_forwardingIndex{}
        {
        }

        void SetLens(HarmonicSheaf::Lens lens)
        {
            m_lens = lens;
            m_lensCoDimension = x_numInputs - lens.CountSetBits();

            // First populate a backward index
            //
            size_t j = 0;
            for (size_t i = 0; i < x_numInputs; ++i)
            {
                if (!lens.Get(i))
                {
                    m_forwardingIndex[i] = j / 2 + x_gridSizeBits * (j % 2);
                    ++j;
                }
                else
                {
                    size_t readIx = i - j;
                    m_forwardingIndex[i] = readIx + (m_lensCoDimension + 1) / 2 < x_gridSizeBits
                                     ? readIx + (m_lensCoDimension + 1) / 2
                                     : readIx + m_lensCoDimension;
                }
            }
        }

        HarmonicSheaf::BitVector Convert(uint8_t x, uint8_t y)
        {
            HarmonicSheaf::BitVector xy(x | (y << x_gridSizeBits));
            HarmonicSheaf::BitVector result;
            for (size_t i = 0; i < x_numInputs; ++i)
            {
                result.Set(i, xy.Get(m_forwardingIndex[i]));
            }

            return result;
        }
    };
};
