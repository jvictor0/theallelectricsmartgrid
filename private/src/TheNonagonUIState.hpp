#pragma once

#include "TheoryOfTime.hpp"
#include "NonagonArpUIState.hpp"
#include "ThreadId.hpp"
#include "NonagonVoicePoint.hpp"
#include "NonagonRankedPitches.hpp"
#include "NonagonMelodyWindow.hpp"
#include <algorithm>
#include <atomic>
#include <deque>

struct LogicMatrixUIState
{
    HarmonicSheaf::UIState m_harmonicSheafState;
    std::atomic<uint8_t> m_currentTimeSlice{0};
    std::atomic<HarmonicSheaf::Section> m_currentPitchSection[
        LogicMatrixSettings::x_numLanes][LogicMatrixSettings::x_channelsPerLane]{};
    std::atomic<uint8_t> m_dimensions[HarmonicSheaf::x_rank]{};

    LogicMatrixUIState()
    {
        for (auto& lane : m_currentPitchSection)
        {
            for (auto& pitch : lane)
            {
                pitch.store(HarmonicSheaf::Section{});
            }
        }
    }

    HarmonicSheaf::Lens GetLensForLane(size_t lane) const
    {
        return m_harmonicSheafState.GetLensForVoice(LogicMatrixSettings::x_channelsPerLane * lane);
    }
};

struct TheNonagonUIState
{
    static constexpr size_t x_numVoices = NonagonArpSettings::x_numVoices;

    struct VoicePoint : public TheoryOfTimeBaseUIState::TimePoint
    {
        float m_choiceValue;
        HarmonicSheaf::SectionWithValue m_pitch;
        std::pair<int64_t, int64_t> m_motive{};

        VoicePoint()
            : TheoryOfTimeBaseUIState::TimePoint()
            , m_choiceValue(0)
        {
        }

        VoicePoint(
            const TheoryOfTimeBaseUIState::TimePoint& timePoint,
            float choiceValue,
            const HarmonicSheaf::SectionWithValue& pitch,
            std::pair<int64_t, int64_t> motive)
            : TheoryOfTimeBaseUIState::TimePoint(timePoint)
            , m_choiceValue(choiceValue)
            , m_pitch(pitch)
            , m_motive(motive)
        {
        }
    };

    struct Sequence
    {
        static constexpr size_t x_maxSize = 1024;
        static constexpr size_t x_maxExtend = 128;

        std::deque<VoicePoint> m_points;

        Sequence()
            : m_points()
        {
        }

        int64_t StartPosition() const
        {
            return m_points.front().m_globalTickPosition;
        }

        int64_t EndPosition() const
        {
            return m_points.back().m_globalTickPosition + 1;
        }

        void PushFront(const VoicePoint& point)
        {
            m_points.push_front(point);
        }

        void PushBack(const VoicePoint& point)
        {
            m_points.push_back(point);
        }

        void PopFront()
        {
            m_points.pop_front();
        }

        void PopBack()
        {
            m_points.pop_back();
        }

        VoicePoint GetPoint(int64_t globalTickPosition) const
        {
            return m_points[globalTickPosition - StartPosition()];
        }

        bool HasPoint(int64_t globalTickPosition) const
        {
            return globalTickPosition >= StartPosition() && globalTickPosition < EndPosition();
        }

        void Clear()
        {
            m_points.clear();
        }

        static std::pair<int64_t, int64_t> GetDesiredPositionRange(
            int64_t globalTickPosition,
            int64_t globalPeriodTicks)
        {
            int64_t globalCycleStart = globalTickPosition - PhaseUtils::FloorMod(globalTickPosition, globalPeriodTicks);
            int64_t globalCycleEnd = globalCycleStart + globalPeriodTicks;
            if ((globalCycleEnd - globalCycleStart) * 3 <= x_maxSize)
            {
                return std::make_pair(
                    globalCycleStart - globalPeriodTicks,
                    globalCycleEnd + globalPeriodTicks);
            }
            else if (globalCycleEnd - globalCycleStart <= x_maxSize)
            {
                int64_t buffer = (x_maxSize - (globalCycleEnd - globalCycleStart)) / 2;
                return std::make_pair(globalCycleStart - buffer, globalCycleEnd + buffer);
            }
            else
            {
                return std::make_pair(
                    globalTickPosition - x_maxSize / 2,
                    globalTickPosition + x_maxSize / 2);
            }
        }
    };

    TheoryOfTime::UIState m_theoryOfTimeUIState;
    LogicMatrixUIState m_lameJuisUIState;
    NonagonArpUIState m_indexArpUIState;

    struct PublishedPitch
    {
        std::atomic<size_t> m_numerator{1};
        std::atomic<size_t> m_denominator{1};
        std::atomic<size_t> m_octave{0};
        std::atomic<double> m_fractionOctaves{0.0};
        std::atomic<size_t> m_order{0};

        using Pitch = std::tuple<std::tuple<size_t, size_t>, size_t, double>;

        Pitch Read() const
        {
            return {{m_numerator.load(), m_denominator.load()}, m_octave.load(), m_fractionOctaves.load()};
        }

        void Publish(const Pitch& pitch, size_t order)
        {
            m_numerator.store(std::get<0>(std::get<0>(pitch)));
            m_denominator.store(std::get<1>(std::get<0>(pitch)));
            m_octave.store(std::get<1>(pitch));
            m_fractionOctaves.store(std::get<2>(pitch));
            m_order.store(order);
        }
    };

    std::array<PublishedPitch, 64> m_exactPitches;
    std::atomic<bool> m_published{false};
    bool m_hasSnapshot = false;
    NonagonVoicePoint::Input m_generatedView{};

    template <typename Harmonic>
    void PublishExactPitches(const Harmonic& harmonic)
    {
        for (size_t i = 0; i < m_exactPitches.size(); ++i)
        {
            m_exactPitches[i].Publish(std::get<1>(harmonic.m_entries[i]), harmonic.m_pitchOrder[i]);
        }
    }

    bool HasPublication() const
    {
        return m_published.load();
    }

    void FinishPublication()
    {
        m_published.store(true);
    }

    template <typename Option>
    static void SetSelection(Option& selection, int64_t value)
    {
        selection.m_present = 0 <= value && value < static_cast<int64_t>(TheoryOfTimeBase::x_numLoops);
        selection.m_value = selection.m_present ? static_cast<size_t>(value) : 0;
    }

    template <typename Word, typename Flags>
    static Word RhythmBits(const Flags& flags)
    {
        Word bits = 0;
        for (size_t slot = 0; slot < std::size(flags); ++slot)
        {
            if (flags[slot])
            {
                bits |= static_cast<Word>(1u << slot);
            }
        }

        return bits;
    }

    void SnapshotGeneratedView()
    {
        auto& config = m_generatedView.m_config;
        const auto& time = m_theoryOfTimeUIState;
        const auto& arps = m_indexArpUIState;
        const auto& harmonic = m_lameJuisUIState.m_harmonicSheafState;
        for (size_t loop = 0; loop < config.m_time.m_period.size(); ++loop)
        {
            config.m_time.m_period[loop] = static_cast<size_t>(std::max<int64_t>(1, time.m_snapshotPeriodTicks[loop]));
            const auto& source = time.m_rhythm[loop].m_snapshot;
            auto& rhythm = config.m_time.m_rhythm[loop];
            rhythm.m_gates.m_size = static_cast<size_t>(std::clamp(source.m_size, 1,
                static_cast<int>(TheoryOfTimeRhythm::x_maxSize)));
            rhythm.m_gates.m_gate = RhythmBits<unsigned short>(source.m_gate);
            SetSelection(rhythm.m_reset, source.m_resetLoopIndex);
        }

        for (size_t trio = 0; trio < config.m_arp.m_clock.size(); ++trio)
        {
            SetSelection(config.m_arp.m_clock[trio], arps.GetClockSelect(trio * 3));
            SetSelection(config.m_arp.m_reset[trio], arps.GetResetSelect(trio * 3));
        }

        for (size_t voice = 0; voice < x_numVoices; ++voice)
        {
            const auto& source = arps.m_arpUIState[voice].m_snapshot;
            auto& arp = config.m_arp.m_settings[voice];
            arp = {source.m_offset, source.m_interval, source.m_pageInterval,
                   source.m_min, source.m_max, source.m_invert, source.m_retro, source.m_cycle,
                   {static_cast<size_t>(std::clamp(source.m_rhythmLength, 1, static_cast<int>(NonagonArpSettings::x_rhythmLength))),
                    RhythmBits<unsigned char>(source.m_rhythm)}};
            const auto& chooser = harmonic.m_voiceChooserState[voice];
            config.m_harmonic.m_chooser[voice] = {chooser.m_snapshotLens.m_bits,
                static_cast<unsigned>(chooser.m_snapshotBaseStrategy), static_cast<unsigned>(chooser.m_snapshotStrategy)};
        }

        for (size_t i = 0; i < m_exactPitches.size(); ++i)
        {
            const auto& section = harmonic.m_sectionState.m_snapshot[i];
            auto& entry = config.m_harmonic.m_entries[i];
            auto& high = std::get<0>(std::get<0>(entry));
            auto& total = std::get<1>(std::get<0>(entry));
            std::copy_n(section.m_high, high.size(), high.begin());
            std::copy_n(section.m_total, total.size(), total.begin());
            std::get<1>(entry) = m_exactPitches[i].Read();
            config.m_harmonic.m_pitchOrder[i] = m_exactPitches[i].m_order.load();
        }
    }

    Sequence m_sequences[x_numVoices];

    VoicePoint GetVoicePoint(int64_t globalTickPosition, size_t voiceIndex)
    {
        assert(m_hasSnapshot);
        m_generatedView.m_voice = voiceIndex;
        m_generatedView.m_tick = std::max<int64_t>(INT64_MIN + 15, globalTickPosition);
        const auto point = NonagonVoicePoint::Evaluate(m_generatedView);
        HarmonicSheaf::Section section;
        std::copy_n(point.m_pitch.m_selectedSection.m_high.begin(), 3, section.m_high);
        std::copy_n(point.m_pitch.m_selectedSection.m_total.begin(), 3, section.m_total);
        const float volts = static_cast<float>(
            static_cast<double>(point.m_pitch.m_value.m_octave) + point.m_pitch.m_value.m_fractionOctaves);
        HarmonicSheaf::SectionWithValue pitch;
        pitch.m_section = section;
        pitch.m_value = volts;
        return VoicePoint({point.m_time.m_tick, HarmonicSheaf::BitVector(point.m_time.m_timeSlice),
                           point.m_time.m_clock.m_position, static_cast<int64_t>(point.m_time.m_clock.m_reset)},
                          static_cast<float>(point.m_choice), pitch,
                          {point.m_motive.m_fst, point.m_motive.m_snd});
    }

    NonagonMelodyWindow::Output GetMelodyWindow(int64_t tick, HarmonicSheaf::Lens lens, uint16_t visible) const
    {
        assert(m_hasSnapshot);
        struct Query
        {
            const decltype(NonagonVoicePoint::Input{}.m_config.m_time)& m_time;
            const decltype(NonagonVoicePoint::Input{}.m_config.m_arp)& m_arp;
            uint8_t m_lens;
            uint16_t m_visible;
            int64_t m_tick;
        };

        const auto& config = m_generatedView.m_config;
        return NonagonMelodyWindow::Evaluate(Query{config.m_time, config.m_arp, lens.m_bits, visible, tick});
    }

    void ReadRankedPitches(HarmonicSheaf::Lens lens, HarmonicSheaf::BitVector slice,
        NonagonRankedPitches::State& pitches) const
    {
        assert(m_hasSnapshot);
        struct Query
        {
            const decltype(NonagonVoicePoint::Input{}.m_config.m_harmonic)& m_harmonic;
            uint8_t m_lens;
            uint8_t m_slice;
        };

        NonagonRankedPitches::Process(pitches, Query{m_generatedView.m_config.m_harmonic, lens.m_bits, slice.m_bits});
    }

    bool Changed() const
    {
        if (!m_hasSnapshot || m_theoryOfTimeUIState.Changed()
            || m_lameJuisUIState.m_harmonicSheafState.Changed() || m_indexArpUIState.Changed())
        {
            return true;
        }

        const auto& harmonic = m_generatedView.m_config.m_harmonic;
        for (size_t i = 0; i < m_exactPitches.size(); ++i)
        {
            if (m_exactPitches[i].Read() != std::get<1>(harmonic.m_entries[i])
                || m_exactPitches[i].m_order.load() != harmonic.m_pitchOrder[i])
            {
                return true;
            }
        }

        return false;
    }

    void Snapshot()
    {
        assert(HasPublication());
        m_theoryOfTimeUIState.Snapshot();
        m_lameJuisUIState.m_harmonicSheafState.Snapshot();
        m_indexArpUIState.Snapshot();
        SnapshotGeneratedView();
        m_hasSnapshot = true;
        for (auto& sequence : m_sequences)
        {
            sequence.Clear();
        }
    }

    void PreProcess(int64_t globalTickPosition)
    {
        if (Changed())
        {
            Snapshot();
        }

        PreProcess(globalTickPosition, m_theoryOfTimeUIState.GetGlobalPeriodTicks());
    }

    // An explicit view period belongs to the caller's current snapshot. Keep that
    // snapshot fixed while preparing and filling its cache window.
    //
    void PreProcess(int64_t globalTickPosition, int64_t viewPeriodTicks)
    {
        assert(viewPeriodTicks > 0);
        std::pair<int64_t, int64_t> desiredPositionRange = Sequence::GetDesiredPositionRange(
            globalTickPosition,
            viewPeriodTicks);
        for (size_t i = 0; i < x_numVoices; ++i)
        {
            if (m_sequences[i].m_points.empty()
                || !m_sequences[i].HasPoint(globalTickPosition)
                || m_sequences[i].EndPosition() <= desiredPositionRange.first
                || desiredPositionRange.second <= m_sequences[i].StartPosition())
            {
                m_sequences[i].Clear();
                m_sequences[i].PushBack(GetVoicePoint(globalTickPosition, i));
            }
        }
    }

    void Process(int64_t globalTickPosition, size_t voiceIndex)
    {
        Process(globalTickPosition, voiceIndex, m_theoryOfTimeUIState.GetGlobalPeriodTicks());
    }

    void Process(int64_t globalTickPosition, size_t voiceIndex, int64_t viewPeriodTicks)
    {
        assert(GetCurrentThreadId() != ThreadId::Audio);
        assert(viewPeriodTicks > 0);
        std::pair<int64_t, int64_t> desiredPositionRange = Sequence::GetDesiredPositionRange(
            globalTickPosition,
            viewPeriodTicks);
        while (m_sequences[voiceIndex].StartPosition() < desiredPositionRange.first)
        {
            m_sequences[voiceIndex].PopFront();
        }

        while (desiredPositionRange.second < m_sequences[voiceIndex].EndPosition())
        {
            m_sequences[voiceIndex].PopBack();
        }

        for (int64_t i = 0; i < Sequence::x_maxExtend; ++i)
        {
            if (m_sequences[voiceIndex].StartPosition() <= desiredPositionRange.first)
            {
                break;
            }

            int64_t previousPosition = m_sequences[voiceIndex].StartPosition() - 1;
            m_sequences[voiceIndex].PushFront(GetVoicePoint(previousPosition, voiceIndex));
        }

        for (int64_t i = 0; i < Sequence::x_maxExtend; ++i)
        {
            if (m_sequences[voiceIndex].EndPosition() >= desiredPositionRange.second)
            {
                break;
            }

            int64_t nextPosition = m_sequences[voiceIndex].EndPosition();
            m_sequences[voiceIndex].PushBack(GetVoicePoint(nextPosition, voiceIndex));
        }
    }
};
