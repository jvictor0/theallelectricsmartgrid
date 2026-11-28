#pragma once

#include <algorithm>
#include <atomic>
#include <array>
#include <cstddef>
#include <cstdint>
#include <string>

struct HarmonicSheaf
{
    static constexpr size_t x_rank = 3;
    static constexpr size_t x_numVoices = 9;
    static constexpr size_t x_dimension = 6;
    static constexpr size_t x_numBasePoints = 1 << x_dimension;

    struct BitVector
    {
        BitVector()
            : m_bits(0)
        {
        }

        BitVector(uint8_t bits)
            : m_bits(bits)
        {
        }
        
        bool Get(size_t i)
        {
            return (m_bits & (1 << i)) >> i;
        }

        void Set(size_t i, bool value)
        {
            if (value)
            {
                m_bits |= 1 << i;
            }
            else
            {
                m_bits &= ~(1 << i);
            }
        }

        size_t CountSetBits()
        {
            static const uint8_t x_bitsSet [16] =
                {
                    0, 1, 1, 2, 1, 2, 2, 3, 
                    1, 2, 2, 3, 2, 3, 3, 4
                };
            
            return x_bitsSet[m_bits & 0x0F] + x_bitsSet[m_bits >> 4];
        }

        std::string ToString() 
        {
            std::string ret;
            for (size_t i = 0; i < 6; ++i)
            {
                ret += Get(i) ? "1" : "0";
            }
            return ret;
        }

        bool operator==(BitVector other) const
        {
            return m_bits == other.m_bits;
        }

        bool operator!=(BitVector other) const
        {
            return m_bits != other.m_bits;
        }

        uint8_t m_bits;
    };

    struct Lens : public BitVector
    {
        Lens()
            : BitVector(0)
        {
        }

        Lens(uint8_t bits)
            : BitVector(bits)
        {
        }

        bool Equivalent(BitVector a, BitVector b) const
        {
            // Check if two input vectors are equivalent under the lens
            // This means they differ only in positions where the lens is 0
            //
            uint8_t diff = a.m_bits ^ b.m_bits;
            return (diff & m_bits) == 0;
        }

        BitVector Canonicalize(BitVector timeSlice) const
        {
            return BitVector(m_bits & timeSlice.m_bits);
        }
    };

    struct Section
    {
        uint8_t m_high[x_rank];
        uint8_t m_total[x_rank];

        Section()
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                m_high[i] = 0;
                m_total[i] = 0;
            }
        }

        float Coefficient(size_t i) const
        {
            return m_total[i] > 0 ? static_cast<float>(m_high[i]) / static_cast<float>(m_total[i]) : 0.0f;
        }

        Section GCD(Section other) const
        {
            Section result;
            for (size_t i = 0; i < x_rank; ++i)
            {
                result.m_high[i] = std::min(m_high[i], other.m_high[i]);
            }

            return result;
        }

        void Clear()
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                m_high[i] = 0;
                m_total[i] = 0;
            }
        }

        std::string ToString() const
        {
            std::string ret = "<";
            for (size_t i = 0; i < x_rank; ++i)
            {
                ret += std::to_string(m_high[i]) + "/" + std::to_string(m_total[i]) + ", ";
            }
            ret += ">";
            return ret;
        }

        bool operator==(Section other) const
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                if (m_high[i] != other.m_high[i])
                {
                    return false;
                }

                if (m_total[i] != other.m_total[i])
                {
                    return false;
                }
            }

            return true;
        }

        bool operator!=(Section other) const
        {
            return !(*this == other);
        }

        bool operator<(Section other) const
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                if (m_high[i] != other.m_high[i])
                {
                    return m_high[i] < other.m_high[i];
                }
            }

            return false;
        }

        size_t RotateAvoidOffset(size_t lane)
        {
            return lane % x_rank;
        }

        uint8_t Timbre256(size_t i) const
        {
            float c = Coefficient(i % x_rank);
            return static_cast<uint8_t>(std::min(255.0f, std::max(0.0f, c * 255.0f)));
        }

        float Timbre(size_t i) const
        {
            return Coefficient(i % x_rank);
        }
    };

    struct SectionWithValue
    {
        Section m_section;
        float m_value = 0.0f;
    };

    struct SheafUIState
    {
        std::atomic<Section> m_sections[x_numBasePoints];
        static_assert(std::atomic<Section>::is_always_lock_free, "std::atomic<Section> must be lock-free on this platform");
        std::array<Section, x_numBasePoints> m_snapshot{};

        SheafUIState()
        {
            for (auto& section : m_sections)
            {
                section.store(Section{});
            }
        }

        bool Changed() const
        {
            for (size_t i = 0; i < x_numBasePoints; ++i)
            {
                if (m_sections[i].load() != m_snapshot[i])
                {
                    return true;
                }
            }

            return false;
        }

        void Snapshot()
        {
            for (size_t i = 0; i < x_numBasePoints; ++i)
            {
                m_snapshot[i] = m_sections[i].load();
            }
        }
    };

    struct TimeSliceClassOrdinalConverter
    {
        Lens m_lens;
        size_t m_lensCoDimension;
        size_t m_forwardingIndices[x_dimension];

        TimeSliceClassOrdinalConverter()
            : m_lens(0)
            , m_lensCoDimension(0)
        {
        }

        TimeSliceClassOrdinalConverter(Lens lens)
            : m_lens(0)
            , m_lensCoDimension(0)
            , m_forwardingIndices{}
        {
            SetLens(lens);
        }

        void SetLens(Lens lens)
        {
            m_lens = lens;
            m_lensCoDimension = x_dimension - lens.CountSetBits();
            
            size_t j = 0;
            for (size_t i = 0; i < m_lensCoDimension; ++i)
            {
                while (m_lens.Get(j))
                {
                    ++j;
                }
                
                m_forwardingIndices[i] = j;
                ++j;
            }
        }

        BitVector Convert(BitVector representative, uint8_t ordinal)
        {
            // Shift the bits of ordinal into the set positions of the lens.
            //
            for (size_t i = 0; i < m_lensCoDimension; ++i)
            {
                representative.Set(m_forwardingIndices[i], BitVector(ordinal).Get(i));
            }

            return representative;
        }
    };

    struct TimeSliceClassIterator
    {
        uint8_t m_ordinal = 0;
        BitVector m_defaultVector;
        TimeSliceClassOrdinalConverter m_converter;

        TimeSliceClassIterator(Lens lens, BitVector defaultVector)
            : m_defaultVector(defaultVector)
            , m_converter(lens)
        {
        }

        BitVector Get()
        {
            return m_converter.Convert(m_defaultVector, m_ordinal);
        }
        
        void Next()
        {
            ++m_ordinal;
        }
        
        bool Done()
        {
            return (1 << m_converter.m_lensCoDimension) <= m_ordinal;
        }        
    };

    enum class SectionChoiceStrategy : int
    {
        None = 0,
        Lowest = 1,
        GCD = 2,
        Closest = 3,
        ClosestModOne = 4,
        Percentile = 5
    };

    struct VoiceChooserUIState
    {
        std::atomic<SectionChoiceStrategy> m_baseStrategy;
        std::atomic<SectionChoiceStrategy> m_strategy;
        std::atomic<Lens> m_lens;

        SectionChoiceStrategy m_snapshotBaseStrategy;
        SectionChoiceStrategy m_snapshotStrategy;
        Lens m_snapshotLens;

        VoiceChooserUIState()
            : m_baseStrategy(SectionChoiceStrategy::None)
            , m_strategy(SectionChoiceStrategy::ClosestModOne)
            , m_lens(Lens())
            , m_snapshotBaseStrategy(SectionChoiceStrategy::None)
            , m_snapshotStrategy(SectionChoiceStrategy::ClosestModOne)
            , m_snapshotLens()
        {
        }

        bool Changed() const
        {
            if (m_lens.load() != m_snapshotLens
                || m_baseStrategy.load() != m_snapshotBaseStrategy
                || m_strategy.load() != m_snapshotStrategy)
            {
                return true;
            }

            return false;
        }

        void Snapshot()
        {
            m_snapshotLens = m_lens.load();
            m_snapshotBaseStrategy = m_baseStrategy.load();
            m_snapshotStrategy = m_strategy.load();
        }
    };

    struct UIState
    {
        SheafUIState m_sectionState;
        VoiceChooserUIState m_voiceChooserState[x_numVoices];

        bool Changed() const
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                if (m_voiceChooserState[i].Changed())
                {
                    return true;
                }
            }

            return m_sectionState.Changed();
        }

        void Snapshot()
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_voiceChooserState[i].Snapshot();
            }

            m_sectionState.Snapshot();
        }

        Section GetSection(BitVector timeSlice) const
        {
            return m_sectionState.m_sections[timeSlice.m_bits].load();
        }

        Lens GetLensForVoice(size_t voiceIndex) const
        {
            return m_voiceChooserState[voiceIndex].m_lens.load();
        }
    };
};
