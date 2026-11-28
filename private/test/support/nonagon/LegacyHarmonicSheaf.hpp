#pragma once

#include "HarmonicSheaf.hpp"
#include "Array.hpp"
#include <cmath>

struct LegacyHarmonicSheaf : HarmonicSheaf
{
    struct EvaluatorUIState;
    struct SheafUIState;

    struct Evaluator
    {
        float m_coefficients[x_rank];

        Evaluator()
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                m_coefficients[i] = 0.0f;
            }
        }
        
        float Evaluate(Section& section)
        {
            float sum = 0.0f;
            for (size_t i = 0; i < x_rank; ++i)
            {
                sum += m_coefficients[i] * section.m_high[i];
            }

            return sum;
        }

        void PopulateUIState(EvaluatorUIState* uiState);
    };

    struct EvaluatorUIState
    {
        std::atomic<float> m_coefficients[x_rank];
        Evaluator m_snapshot;

        bool Changed() const
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                if (m_coefficients[i].load() != m_snapshot.m_coefficients[i])
                {
                    return true;
                }
            }

            return false;
        }

        void Snapshot()
        {
            for (size_t i = 0; i < x_rank; ++i)
            {
                m_snapshot.m_coefficients[i] = m_coefficients[i].load();
            }
        }
    };
    
    struct SectionWithValue
    {
        Section m_section;
        float m_value;

        SectionWithValue()
          : m_section()
          , m_value(0.0f)
        {        
        }

        SectionWithValue(Section section, Evaluator& evaluator)
        {
            m_section = section;
            m_value = evaluator.Evaluate(section);
        }

        bool operator<(SectionWithValue other) const
        {
            return m_value < other.m_value;
        }            

        bool operator==(SectionWithValue other) const
        {
            return m_section == other.m_section && m_value == other.m_value;
        }

        bool operator!=(SectionWithValue other) const
        {
            return !(*this == other);
        }

        std::string ToString() const
        {
            return m_section.ToString() + " (" + std::to_string(m_value) + ")";
        }
    };

    struct Sheaf
    {
        static_assert(sizeof(Section) == x_rank * 2);

        Section m_sections[x_numBasePoints];

        Sheaf()
        {
            for (size_t i = 0; i < x_numBasePoints; ++i)
            {
                m_sections[i] = Section{};
            }
        }
        
        void Set(BitVector index, Section& section)
        {
            m_sections[index.m_bits] = section;
        }

        Section& Get(BitVector index)
        {
            return m_sections[index.m_bits];
        }

        float Evaluate(BitVector index, Evaluator& evaluator)
        {
            return evaluator.Evaluate(Get(index));
        }

        void PopulateUIState(SheafUIState* uiState);
    };

    struct SheafUIState
    {
        std::atomic<Section> m_sections[x_numBasePoints];
        static_assert(std::atomic<Section>::is_always_lock_free, "std::atomic<Section> must be lock-free on this platform");
        Sheaf m_snapshot;

        bool Changed() const
        {
            for (size_t i = 0; i < x_numBasePoints; ++i)
            {
                if (m_sections[i].load() != m_snapshot.m_sections[i])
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
                m_snapshot.m_sections[i] = m_sections[i].load();
            }
        }
    };

    struct TimeSliceOrdinalConverter
    {
        Lens m_lens;
        size_t m_lensDimension;
        size_t m_forwardingIndices[x_dimension];

        TimeSliceOrdinalConverter()
            : m_lens(0)
            , m_lensDimension(0)
        {
        }

        TimeSliceOrdinalConverter(Lens lens)
            : m_lens(0)
            , m_lensDimension(0)
            , m_forwardingIndices{}
        {
            SetLens(lens);
        }

        void SetLens(Lens lens)
        {
            m_lens = lens;
            m_lensDimension = lens.CountSetBits();
            
            size_t j = 0;
            for (size_t i = 0; i < m_lensDimension; ++i)
            {
                while (!m_lens.Get(j))
                {
                    ++j;
                }
                
                m_forwardingIndices[i] = j;
                ++j;
            }
        }

        BitVector Convert(uint8_t ordinal)
        {
            BitVector result(0);
            // Shift the bits of ordinal into the unset positions of the lens.
            //
            for (size_t i = 0; i < m_lensDimension; ++i)
            {
                result.Set(m_forwardingIndices[i], BitVector(ordinal).Get(i));
            }
            
            return result;
        }
    };

    struct TimeSliceIterator
    {
        uint8_t m_ordinal = 0;
        TimeSliceOrdinalConverter m_converter;

        TimeSliceIterator(Lens lens)
            : m_converter(lens)
        {
        }

        BitVector Get()
        {
            return m_converter.Convert(m_ordinal);
        }
        
        void Next()
        {
            ++m_ordinal;
        }
        
        bool Done()
        {
            return (1 << m_converter.m_lensDimension) <= m_ordinal;
        }        
    };

    struct SectionChooser
    {
        SectionChoiceStrategy m_strategy;
        Evaluator m_evaluator;
        float m_choiceValue;

        SectionChooser()
         : m_strategy(SectionChoiceStrategy::None)
         , m_evaluator()
         , m_choiceValue(0.0f)
        {
        }

        SectionWithValue ChooseLowest(Sheaf& sheaf, Lens lens, BitVector defaultVector)
        {
            Section lowestSection;
            float lowestScore = std::numeric_limits<float>::max();
            TimeSliceClassIterator iterator(lens, defaultVector);
            while (!iterator.Done())
            {
                BitVector index = iterator.Get();
                Section section = sheaf.Get(index);
                float score = m_evaluator.Evaluate(section);
                if (score < lowestScore)
                {
                    lowestScore = score;
                    lowestSection = section;
                }

                iterator.Next();
            }

            return SectionWithValue(lowestSection, m_evaluator);
        }

        SectionWithValue ChooseGCD(Sheaf& sheaf, Lens lens, BitVector defaultVector)
        {
            Section gcdSection;
            TimeSliceClassIterator iterator(lens, defaultVector);
            while (!iterator.Done())
            {
                BitVector index = iterator.Get();
                Section section = sheaf.Get(index);
                gcdSection = gcdSection.GCD(section);
                iterator.Next();
            }

            return SectionWithValue(gcdSection, m_evaluator);
        }

        SectionWithValue ChooseClosest(Sheaf& sheaf, Lens lens, BitVector defaultVector, float target, bool modOne)
        {
            Section closestSection;
            float closestScore = std::numeric_limits<float>::max();
            TimeSliceClassIterator iterator(lens, defaultVector);
            float targetReduced = modOne ? target - std::floor(target) : target;
            while (!iterator.Done())
            {
                BitVector index = iterator.Get();
                Section section = sheaf.Get(index);
                float value = m_evaluator.Evaluate(section);
                value = modOne ? value - std::floor(value) : value;
                float score = std::abs(value - targetReduced);
                score = modOne && score > 0.5f ? 1.0f - score : score;
                if (score < closestScore)
                {
                    closestScore = score;
                    closestSection = section;
                }

                iterator.Next();
            }

            SectionWithValue result(closestSection, m_evaluator);
            if (modOne)
            {
                result.m_value = result.m_value - std::floor(result.m_value) + std::floor(target);
                if (std::abs(result.m_value - target + 1) < std::abs(result.m_value - target))
                {
                    result.m_value += 1;
                }
                else if (std::abs(result.m_value - target - 1) < std::abs(result.m_value - target))
                {
                    result.m_value -= 1;
                }
            }

            return result;
        }

        SectionWithValue ChoosePercentile(Sheaf& sheaf, Lens lens, BitVector defaultVector, float percentile)
        {
            Array<SectionWithValue, x_numBasePoints> sheafValues;
            TimeSliceClassIterator iterator(lens, defaultVector);
            while (!iterator.Done())
            {
                BitVector index = iterator.Get();
                Section section = sheaf.Get(index);
                sheafValues.Add(SectionWithValue(section, m_evaluator));
                iterator.Next();
            }

            sheafValues.Sort();
            float fractional = percentile - std::floor(percentile);
            size_t ix = static_cast<size_t>(fractional * sheafValues.Size());
            ix = std::min(ix, sheafValues.Size() - 1);
            SectionWithValue result(sheafValues[ix].m_section, m_evaluator);
            result.m_value += std::floor(percentile);
            return result;
        }

        SectionWithValue Choose(Sheaf& sheaf, Lens lens, BitVector defaultVector)
        {
            switch (m_strategy)
            {
                case SectionChoiceStrategy::None:
                    return SectionWithValue(Section(), m_evaluator);
                case SectionChoiceStrategy::Lowest:
                    return ChooseLowest(sheaf, lens, defaultVector);
                case SectionChoiceStrategy::GCD:
                    return ChooseGCD(sheaf, lens, defaultVector);
                case SectionChoiceStrategy::Closest:
                    return ChooseClosest(sheaf, lens, defaultVector, m_choiceValue, false);
                case SectionChoiceStrategy::ClosestModOne:
                    return ChooseClosest(sheaf, lens, defaultVector, m_choiceValue, true);
                case SectionChoiceStrategy::Percentile:
                    return ChoosePercentile(sheaf, lens, defaultVector, m_choiceValue);
            }

            return SectionWithValue(Section(), m_evaluator);
        }

        static SectionWithValue Choose(
            Sheaf& sheaf,
            Lens lens,
            BitVector defaultVector,
            SectionChoiceStrategy baseStrategy,
            SectionChoiceStrategy strategy,
            Evaluator evaluator,
            float choiceValue)
        {
            SectionChooser chooser;
            chooser.m_strategy = baseStrategy;
            chooser.m_evaluator = evaluator;
            chooser.m_choiceValue = choiceValue;
            SectionWithValue baseSection = chooser.Choose(sheaf, lens, defaultVector);

            chooser.m_strategy = strategy;
            chooser.m_choiceValue += baseSection.m_value;
            return chooser.Choose(sheaf, lens, defaultVector);
        }
    };

    struct UIState
    {
        EvaluatorUIState m_evaluatorState;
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

            if (m_evaluatorState.Changed()
                || m_sectionState.Changed())
            {
                return true;
            }

            return false;
        }

        void Snapshot()
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_voiceChooserState[i].Snapshot();
            }

            m_evaluatorState.Snapshot();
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

        SectionWithValue Choose(size_t voiceIndex, BitVector defaultVector, float choiceValue)
        {
            return SectionChooser::Choose(
                m_sectionState.m_snapshot,
                m_voiceChooserState[voiceIndex].m_snapshotLens,
                defaultVector,
                m_voiceChooserState[voiceIndex].m_snapshotBaseStrategy,
                m_voiceChooserState[voiceIndex].m_snapshotStrategy,
                m_evaluatorState.m_snapshot,
                choiceValue);
        }
    };
};

inline void LegacyHarmonicSheaf::Evaluator::PopulateUIState(LegacyHarmonicSheaf::EvaluatorUIState* uiState)
{
    for (size_t i = 0; i < x_rank; ++i)
    {
        uiState->m_coefficients[i].store(m_coefficients[i]);
    }
}

inline void LegacyHarmonicSheaf::Sheaf::PopulateUIState(LegacyHarmonicSheaf::SheafUIState* uiState)
{
    for (size_t i = 0; i < x_numBasePoints; ++i)
    {
        uiState->m_sections[i].store(m_sections[i]);
    }
}