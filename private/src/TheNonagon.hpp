#pragma once

#include "SmartGrid.hpp"
#include "TheoryOfTime.hpp"
#include "TheoryOfTimeSmartGrid.hpp"
#include "NonagonSettings.hpp"
#include "NonagonSheafGrid.hpp"
#include "plugin.hpp"
#include "SceneManager.hpp"
#include "StateSaver.hpp"
#include "NonagonAHD.hpp"
#include "NonagonInit.hpp"
#include "NonagonIndicators.hpp"
#include "NonagonNote.hpp"
#include "PercentileSequencer.hpp"
#include "TrioOctaveSwitches.hpp"
#include "Trig.hpp"
#include "ClockSelectCell.hpp"
#include "GangedRandomLFO.hpp"
#include "MessageOut.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "TheNonagonUIState.hpp"
#include "SmartGridOneModulatorColors.hpp"

struct TheNonagonInternal
{
    static constexpr size_t x_numTimeBits = HarmonicSheaf::x_dimension;
    static constexpr size_t x_numVoices = HarmonicSheaf::x_numVoices;
    static constexpr size_t x_numTrios = LogicMatrixSettings::x_numLanes;
    static constexpr size_t x_voicesPerTrio = LogicMatrixSettings::x_channelsPerLane;
    static constexpr size_t x_numExtraTimbres = 3;

    enum class Trio : int
    {
        Water = 0,
        Earth = 1,
        Fire = 2,
        NumTrios = 3
    };

    struct Input
    {
        TheoryOfTime::Input m_theoryOfTimeInput;
        LogicMatrixSettings m_lameJuisInput;
        NonagonTriggerSettings m_trigLogic;
        NonagonArpSettings m_arpInput;
        TrioOctaveSwitches::Input m_trioOctaveSwitchesInput;

        bool m_running = false;
        bool m_restart = false;
        bool m_shift = false;
    };

    struct UIState : public TheNonagonUIState
    {
        std::atomic<int> m_loopMultiplier[x_numTrios];
        std::atomic<bool> m_gate[x_numVoices];
        std::array<std::atomic<bool>, x_numVoices> m_preGate{};
        std::atomic<bool> m_muted[x_numVoices];
        std::atomic<float> m_cyclesPerSamplePitch[x_numVoices];
        std::atomic<float> m_extraTimbre[x_numVoices][x_numExtraTimbres]{};
        const NonagonNoteWriter* m_noteWriter = nullptr;

        UIState()
        {
            for (auto& gate : m_gate)
            {
                gate.store(false);
            }
        }

        int GetLoopMultiplier(int trioIndex)
        {
            return m_loopMultiplier[trioIndex].load();
        }

        void SetLoopMultiplier(int trioIndex, int value)
        {
            m_loopMultiplier[trioIndex].store(value);
        }

        void SetGate(size_t i, bool gate)
        {
            m_gate[i].store(gate);
        }

        void SetMuted(size_t i, bool muted)
        {
            m_muted[i].store(muted);
        }

        void SetCyclesPerSamplePitch(size_t i, float cyclesPerSample)
        {
            m_cyclesPerSamplePitch[i].store(cyclesPerSample);
        }
    };
    
    NonagonNoteWriter m_noteWriter;

    TheoryOfTime m_theoryOfTime;
    NonagonProcess::Input m_nativeInput{};
    NonagonInit::Output m_sequencer{};
    NonagonProcess::Output m_packet{};
    bool m_initialized = false;
    bool m_transportRunning = false;
    NonagonEnvelopeContext m_envelopes{m_packet.m_change, m_packet.m_controls};

    struct Output
    {
        float m_voltPerOct[x_numVoices]{};
        float m_extraTimbre[x_numVoices][x_numExtraTimbres]{};
    };

    Output m_output;
    std::array<bool, x_numVoices> m_noteOpen{};

    struct GridDisplay
    {
        std::array<std::atomic<bool>, x_numTimeBits> m_rowGate{};
        std::array<std::array<std::atomic<bool>, x_numTimeBits>, x_numTimeBits> m_participant{};
        std::array<std::atomic<size_t>, x_numTimeBits> m_activeCount{};
        std::array<std::array<std::atomic<unsigned char>, x_numTimeBits>, x_numTrios> m_reachable{};
        std::array<std::atomic<int>, x_numVoices> m_arpSlot{};

        GridDisplay()
        {
            for (size_t row = 0; row < x_numTimeBits; ++row)
            {
                m_rowGate[row].store(false);
                m_activeCount[row].store(0);
                for (auto& bit : m_participant[row])
                {
                    bit.store(false);
                }
            }

            for (size_t trio = 0; trio < x_numTrios; ++trio)
            {
                for (auto& row : m_reachable[trio])
                {
                    row.store(0);
                }
            }

            for (auto& slot : m_arpSlot)
            {
                slot.store(-1);
            }
        }
    };

    GridDisplay m_display;

    template <typename Bits, typename Flags>
    static Bits Pack(const Flags& flags)
    {
        Bits result = 0;
        for (size_t i = 0; i < std::size(flags); ++i)
        {
            if (flags[i])
            {
                result |= static_cast<Bits>(Bits{1} << i);
            }
        }

        return result;
    }

    static bool Bit(unsigned bits, size_t index)
    {
        return (bits & (1u << index)) != 0;
    }

    template <typename Option>
    static void SetIndex(Option& target, int index, size_t count)
    {
        target.m_present = index >= 0 && static_cast<size_t>(index) < count;
        target.m_value = target.m_present ? static_cast<size_t>(index) : 0;
    }

    template <typename Section>
    static HarmonicSheaf::Section DisplaySection(const Section& section)
    {
        HarmonicSheaf::Section result;
        for (size_t axis = 0; axis < x_numExtraTimbres; ++axis)
        {
            result.m_high[axis] = section.m_high[axis];
            result.m_total[axis] = section.m_total[axis];
        }

        return result;
    }

    void SetSettings(Input& input)
    {
        auto& settings = m_nativeInput.m_settings;
        for (size_t row = 0; row < x_numTimeBits; ++row)
        {
            const auto& source = input.m_lameJuisInput.m_operationInput[row];
            auto& operation = settings.m_matrix.m_operations[row];
            for (size_t bit = 0; bit < x_numTimeBits; ++bit)
            {
                operation.m_inputs[bit] = static_cast<unsigned>(source.m_elements[bit]);
            }

            operation.m_rhs = Pack<unsigned char>(source.m_rhs);
            operation.m_target = x_numExtraTimbres - 1 - static_cast<size_t>(source.m_switch);
        }

        for (size_t trio = 0; trio < x_numTrios; ++trio)
        {
            settings.m_matrix.m_intervals[trio] =
                static_cast<unsigned>(input.m_lameJuisInput.m_accumulatorInput[trio].m_interval);
            auto& chooser = settings.m_matrix.m_laneChooser[trio];
            const auto& lane = input.m_lameJuisInput.m_laneInput[trio];
            chooser.m_lens = static_cast<unsigned char>(
                ~Pack<unsigned char>(lane.m_coMuteInput.m_coMutes) & ((1u << x_numTimeBits) - 1));
            chooser.m_baseStrategy = static_cast<unsigned>(lane.m_chooserInput.m_baseStrategy);
            chooser.m_strategy = static_cast<unsigned>(lane.m_chooserInput.m_strategy);
            SetIndex(settings.m_arp.m_clock[trio], input.m_arpInput.m_clockSelect[trio], x_numTimeBits);
            SetIndex(settings.m_arp.m_reset[trio], input.m_arpInput.m_resetSelect[trio], x_numTimeBits);
            const int master = input.m_trigLogic.m_unisonMaster[trio];
            SetIndex(settings.m_routing.m_unisonMaster[trio],
                master - static_cast<int>(trio * x_voicesPerTrio), x_voicesPerTrio);
            settings.m_routing.m_interrupts[trio] = Pack<unsigned char>(input.m_trigLogic.m_interrupt[trio]);
        }

        settings.m_routing.m_onPitchChange = Pack<unsigned char>(input.m_trigLogic.m_trigOnPitchChanged);
        settings.m_routing.m_onSubTrigger = Pack<unsigned char>(input.m_trigLogic.m_trigOnSubTrigger);
        const auto& arps = input.m_arpInput;
        float previousMax = 0.0f;
        for (size_t voice = 0; voice < x_numVoices; ++voice)
        {
            const size_t trio = voice / x_voicesPerTrio;
            const size_t lane = voice % x_voicesPerTrio;
            const float height = arps.m_zoneHeight[voice];
            const float minimum = lane == 0 ? 0.0f : previousMax - height * arps.m_zoneOverlap[voice];
            const float maximum = minimum + height;
            previousMax = maximum;
            auto& arp = settings.m_arp.m_settings[voice];
            arp.m_offset = arps.m_offset[voice];
            arp.m_interval = arps.m_interval[voice];
            arp.m_pageInterval = arps.m_pageInterval[voice];
            arp.m_min = minimum;
            arp.m_max = maximum;
            arp.m_invert = arps.m_invert[voice];
            arp.m_retro = arps.m_retro[voice];
            arp.m_cycle = arps.m_cycle[voice];
            const auto& rhythm = arps.m_input[voice];
            arp.m_rhythm.m_size = static_cast<size_t>(std::clamp(rhythm.m_rhythmLength, 1,
                static_cast<int>(NonagonArpSettings::x_rhythmLength)));
            arp.m_rhythm.m_gate = Pack<unsigned char>(rhythm.m_rhythm);
            auto& octave = input.m_trioOctaveSwitchesInput;
            settings.m_octaveOffset[voice] = octave.m_octave[trio]
                + TrioOctaveSwitches::SpreadOffset(octave.m_spread[trio], lane);
        }
    }

    void SetAcceptedTime()
    {
        const auto& clock = m_theoryOfTime.CurrentSample();
        auto& change = m_nativeInput.m_change;
        for (size_t loop = 0; loop < x_numTimeBits; ++loop)
        {
            change.m_time.m_period[loop] = static_cast<size_t>(m_theoryOfTime.GetPeriodTicks(loop));
            auto& rhythm = change.m_time.m_rhythm[loop];
            const auto source = m_theoryOfTime.GetLoop(loop).m_rhythm;
            rhythm.m_gates.m_size = static_cast<size_t>(std::clamp(source.m_size, 1,
                static_cast<int>(TheoryOfTimeRhythm::x_maxSize)));
            rhythm.m_gates.m_gate = Pack<unsigned short>(source.m_gate);
            SetIndex(rhythm.m_reset, source.m_resetLoopIndex, x_numTimeBits);
        }

        change.m_currentTick = clock.m_started ? 0 : clock.m_modulatedGlobalTickPosition;
        change.m_previousTick = {
            clock.m_running && clock.m_anyChange, clock.m_previousModulatedGlobalTickPosition};
        assert(change.m_time.m_period[TheoryOfTimeBase::x_globalLoop] <
            static_cast<uint64_t>(INT64_MAX) - 15);
        const auto history = static_cast<int64_t>(change.m_time.m_period[TheoryOfTimeBase::x_globalLoop]) + 15;
        assert(change.m_currentTick >= INT64_MIN + history);
        assert(!change.m_previousTick.m_present || change.m_previousTick.m_value >= INT64_MIN + history);
    }

    bool Gate(size_t voice) const
    {
        return Bit(m_packet.m_controls.m_gate, voice);
    }

    void PublishOutputs()
    {
        const auto notes = m_packet.m_change.m_present ? m_packet.m_change.m_value.m_noteStarted : 0;
        const double phase = m_theoryOfTime.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Unmodulated);
        const float cyclePosition = static_cast<float>(phase - std::floor(phase));
        for (size_t voice = 0; voice < x_numVoices; ++voice)
        {
            const bool gate = Gate(voice);
            if (Bit(notes, voice))
            {
                const auto note = NonagonNote::EvaluateFields(m_sequencer.m_heldNote[voice]);
                m_output.m_voltPerOct[voice] = static_cast<float>(note.m_volts);
                for (size_t axis = 0; axis < x_numExtraTimbres; ++axis)
                {
                    m_output.m_extraTimbre[voice][axis] = static_cast<float>(note.m_timbre[axis]);
                }

                if (m_envelopes.Triggered(voice))
                {
                    NonagonNoteWriter::EventData event{};
                    event.m_startSample = SampleTimer::GetSample();
                    event.m_voiceIx = voice;
                    event.m_voltPerOct = m_output.m_voltPerOct[voice];
                    event.m_startPosition = cyclePosition;
                    std::copy_n(m_output.m_extraTimbre[voice], x_numExtraTimbres, event.m_timbre);
                    m_noteWriter.RecordNote(event);
                    m_noteOpen[voice] = true;
                }
            }

            if (!gate && m_noteOpen[voice])
            {
                m_noteWriter.RecordNoteEnd(voice, cyclePosition);
                m_noteOpen[voice] = false;
            }
        }
    }

    void Process(Input& input)
    {
        const bool started = input.m_running && (input.m_restart || !m_transportRunning);
        input.m_restart = false;
        m_transportRunning = input.m_running;
        if (started)
        {
            const auto phase = m_theoryOfTime.CurrentSample().m_unmodulatedPhase;
            const auto position = static_cast<float>(phase - std::floor(phase));
            for (size_t voice = 0; voice < x_numVoices; ++voice)
            {
                if (m_noteOpen[voice])
                {
                    m_noteWriter.RecordNoteEnd(voice, position);
                    m_noteOpen[voice] = false;
                }
            }
        }

        input.m_theoryOfTimeInput.m_restart = started;
        input.m_theoryOfTimeInput.m_running = input.m_running || m_packet.m_controls.m_gate != 0;
        m_theoryOfTime.Process(input.m_theoryOfTimeInput);
        ProcessAcceptedTime(input);
    }

    void ProcessAcceptedTime(Input& input)
    {
        if (m_theoryOfTime.CrossedCycleBoundary(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Unmodulated))
        {
            m_noteWriter.RecordStartIndex();
        }

        const auto& clock = m_theoryOfTime.CurrentSample();
        m_nativeInput.m_anyChange = clock.m_anyChange || !m_initialized
            || (!input.m_running && SampleTimer::IsHostFrame());
        if (m_nativeInput.m_anyChange)
        {
            SetSettings(input);
            SetAcceptedTime();
        }

        if (!m_initialized)
        {
            m_sequencer = NonagonInit::Evaluate(m_nativeInput.m_settings);
            m_initialized = true;
        }

        m_nativeInput.m_settings.m_routing.m_muted = Pack<unsigned short>(input.m_trigLogic.m_mute);
        m_nativeInput.m_sample = {clock.m_modulatedPhase,
            {m_theoryOfTime.GetModulatedGlobalPhaseIncrement(), m_theoryOfTime.GetUnmodulatedGlobalPhaseIncrement()},
            input.m_running, clock.m_running, clock.m_started, {}};
        if (clock.m_turnaroundPhase.m_present && input.m_running && m_packet.m_controls.m_transportRunning)
        {
            auto& turn = m_nativeInput.m_sample.m_turnaround;
            turn.m_present = true;
            turn.m_value.m_phase = clock.m_turnaroundPhase.m_value;
            for (size_t trio = 0; trio < x_numTrios; ++trio)
            {
                if (m_packet.m_controls.m_ahd[trio].m_events.m_voiceCellCrossed)
                {
                    turn.m_value.m_previousCrossing |= static_cast<unsigned char>(1u << trio);
                }
            }
        }

        m_packet = NonagonProcess::Process(m_sequencer, m_nativeInput);
        PublishOutputs();
    }

    void SetVoiceTrigger(size_t voice, bool triggered)
    {
        auto& mask = m_packet.m_controls.m_ahd[voice / x_voicesPerTrio].m_events.m_trigger;
        const auto bit = static_cast<unsigned char>(1u << (voice % x_voicesPerTrio));
        mask = triggered ? static_cast<unsigned char>(mask | bit) : static_cast<unsigned char>(mask & ~bit);
    }
};

struct TheNonagonSmartGrid
{
    TheNonagonInternal::Input m_state;
    TheNonagonInternal m_nonagon;
    TheNonagonInternal::UIState& m_uiState;
    SmartGrid::GridHolder m_gridHolder;

    ScenedStateSaver m_stateSaver;
    SmartGridOneContext* m_context;

    NonagonSheafGrid::CellInfo GetCellInfo(size_t trio, uint8_t x, uint8_t y) const
    {
        const auto& matrix = m_uiState.m_lameJuisUIState;
        const auto lens = matrix.GetLensForLane(trio);
        NonagonSheafGrid::TimeSliceXYConverter converter;
        converter.SetLens(lens);
        NonagonSheafGrid::CellInfo result;
        result.m_baseTimeSlice = converter.Convert(x, y);
        result.m_isCurrentSlice = lens.Equivalent(HarmonicSheaf::BitVector(matrix.m_currentTimeSlice.load()), result.m_baseTimeSlice);
        result.m_localHarmonicPosition = matrix.m_harmonicSheafState.GetSection(result.m_baseTimeSlice);
        for (size_t lane = 0; lane < TheNonagonInternal::x_voicesPerTrio; ++lane)
        {
            result.m_isPlaying[lane] =
                matrix.m_currentPitchSection[trio][lane].load() == result.m_localHarmonicPosition;
        }

        return result;
    }

    JSON ToJSON(JsonArena& a)
    {
        return m_stateSaver.ToJSON(a);
    }

    void FromJSON(JSON jin)
    {
        m_stateSaver.SetFromJSON(jin);
    }
    
    SmartGrid::Cell* TimeBitCell(size_t ix)
    {
        struct TimeGateCell : SmartGrid::Cell
        {
            const TheoryOfTimeBase& m_time;
            size_t m_loop;

            TimeGateCell(const TheoryOfTimeBase& time, size_t loop) : m_time(time), m_loop(loop)
            {
            }

            SmartGrid::Color GetColor() override
            {
                return m_time.Gate(m_loop) ? SmartGrid::Color::White : SmartGrid::Color::Off;
            }
        };

        return new TimeGateCell(m_nonagon.m_theoryOfTime, ix);
    }

    SmartGrid::Cell* StartStopCell()
    {
        return new SmartGrid::RuntimeStateCell(
                        SmartGrid::Color::Green /*onColor*/,
                        SmartGrid::Color::White /*offColor*/,
                        &m_state.m_running,
                        SmartGrid::RuntimeStateCell::Mode::Toggle);
    }

    struct IndicatorFlash
    {
        const std::atomic<bool>* m_value;

        bool IsFlashing() const
        {
            return m_value->load();
        }
    };

    struct OutputBitCell : SmartGrid::Cell
    {
        const std::atomic<bool>& m_gate;

        explicit OutputBitCell(const std::atomic<bool>& gate)
            : m_gate(gate)
        {
        }

        SmartGrid::Color GetColor() override
        {
            return m_gate.load() ? SmartGrid::Color::White : SmartGrid::Color::Off;
        }
    };

    SmartGrid::Cell* OutBitCell(size_t ix)
    {
        return new OutputBitCell(m_nonagon.m_display.m_rowGate[ix]);
    }

    using Trio = TheNonagonInternal::Trio;
    
    static SmartGrid::Color TrioColor(Trio t)
    {
        switch (t)
        {
            case Trio::Fire: return SmartGrid::Color::Red;
            case Trio::Earth: return SmartGrid::Color::Green;
            case Trio::Water: return SmartGrid::Color::Blue;
            case Trio::NumTrios: return SmartGrid::Color::White.Dim();
        }
    }

    static SmartGrid::Color TrioCompanionColor(Trio t)
    {
        switch (t)
        {
            case Trio::Fire: return SmartGrid::Color::Orange;
            case Trio::Earth: return SmartGrid::Color::Yellow;
            case Trio::Water: return SmartGrid::Color::Indigo;
            case Trio::NumTrios: return SmartGrid::Color::White.Dim();
        }
    }

    static SmartGrid::Color TrioCompanionDimColor(Trio t)
    {
        switch (t)
        {
            case Trio::Fire: return SmartGrid::Color::Orange.Dim();
            case Trio::Earth: return SmartGrid::Color::Yellow.Dim();
            case Trio::Water: return SmartGrid::Color::Indigo.Dim();
            case Trio::NumTrios: return SmartGrid::Color::White.Dim();
        }
    }

    static SmartGrid::ColorScheme TrioColorScheme(Trio t)
    {
        switch (t)
        {
            case Trio::Fire: return SmartGrid::ColorScheme::Reds;
            case Trio::Earth: return SmartGrid::ColorScheme::Greens;
            case Trio::Water: return SmartGrid::ColorScheme::Blues;
            case Trio::NumTrios: return SmartGrid::ColorScheme::Whites;
        }
    }

    static SmartGrid::Color VoiceColor(Trio t, size_t relVoice)
    {
        return TrioColorScheme(t)[relVoice];
    }

    static SmartGrid::Color VoiceColor(size_t absVoice)
    {
        return VoiceColor(static_cast<Trio>(absVoice / TheNonagonInternal::x_voicesPerTrio), absVoice % TheNonagonInternal::x_voicesPerTrio);
    }

    size_t m_numClockSelectsHeld[TheNonagonInternal::x_numVoices];
    size_t m_numClockSelectsMaxHeld[TheNonagonInternal::x_numVoices];
    
    SmartGrid::Cell* MkClockSelectCell(Trio trio, size_t clockIx)
    {
        size_t trioIx = static_cast<size_t>(trio);
        return new ClockSelectCell(
            m_stateSaver.Get("IndexArpClockSelect", trioIx),
            m_stateSaver.Get("IndexArpResetSelect", trioIx),
            trioIx,
            &m_numClockSelectsHeld[trioIx],
            &m_numClockSelectsMaxHeld[trioIx],
            clockIx,
            TrioColor(trio).Dim(),
            SmartGrid::Color::White,
            SmartGrid::Color::Grey);
    }

    Trio GetActiveTrio()
    {
        if (m_activeTrio)
        {
            return *m_activeTrio;
        }

        return Trio::Fire;
    }

    void PlaceMutes(Trio t, int x, int y, SmartGrid::Grid* grid)
    {
        for (size_t i = 0; i < TheNonagonInternal::x_voicesPerTrio; ++i)
        {
            int xPos = (i == 0) ? x : x + 1;
            int yPos = (i < 2) ? y - 1 : y;
            grid->Put(xPos, yPos, MakeMuteCell(t, i));
        }
    }

    struct ActiveTrioCoMuteCell : public SmartGrid::Cell
    {
        TheNonagonSmartGrid* m_owner;
        size_t m_bit;
        State* m_states[TheNonagonInternal::x_numTrios];

        ActiveTrioCoMuteCell(TheNonagonSmartGrid* owner, size_t bit)
            : m_owner(owner)
            , m_bit(bit)
        {
            for (size_t i = 0; i < TheNonagonInternal::x_numTrios; ++i)
            {
                m_states[i] = m_owner->m_stateSaver.Get("LameJuisCoMute", m_bit, i);
            }
        }

        bool CoMute()
        {
            size_t tId = static_cast<size_t>(m_owner->GetActiveTrio());
            return m_states[tId]->Get<bool>();
        }

        virtual SmartGrid::Color GetColor() override
        {
            return CoMute() ? TrioColor(m_owner->GetActiveTrio()) : SmartGrid::Color::White;
        }

        virtual void OnPress(uint8_t) override
        {
            size_t tId = static_cast<size_t>(m_owner->GetActiveTrio());
            bool coMute = CoMute();
            m_states[tId]->Set(!coMute);
        }
    };

    SmartGrid::Cell* MakeMuteCell(Trio t, size_t voiceOffset)
    {
        size_t voiceIx = static_cast<size_t>(t) * TheNonagonInternal::x_voicesPerTrio + voiceOffset;
        State* muteState = m_stateSaver.Get("Mute", voiceIx);
        return new SmartGrid::StateCell<bool, IndicatorFlash>(
            SmartGrid::Color::White.Dim(),
            VoiceColor(voiceIx),
            SmartGrid::Color::Grey,
            TrioColor(t),
            muteState,
            IndicatorFlash{&m_uiState.m_preGate[voiceIx]},
            false,
            true,
            SmartGrid::StateCell<bool, IndicatorFlash>::Mode::Toggle);
    }
    
    struct TheoryOfTimeTopologyPage : public SmartGrid::Grid
    {
        static constexpr int x_maxParentMultiplier = static_cast<int>(TheoryOfTimeBase::x_maxTopologyMultiplier);
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;
        bool m_isPan;
        TheoryOfTime::Input* m_timeState;
        
        TheoryOfTimeTopologyPage(TheNonagonSmartGrid* owner, bool isPan)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
            , m_isPan(isPan)
        {
            SetColors(SmartGrid::Color::Fuscia, SmartGrid::Color::Fuscia.Dim());
            m_timeState = &m_state->m_theoryOfTimeInput;

            InitGrid();
        }
        
        void InitGrid()
        {
            for (size_t i = 0; i < TheNonagonInternal::x_numTimeBits - 1; ++i)
            {
                size_t xPos = i;

                State* multState = m_owner->m_stateSaver.Insert(
                    "TheoryOfTimeMult", i, &m_timeState->m_input[i].m_parentMult)
                    ->RestoreRange(1, x_maxParentMultiplier);

                for (int mult = 2; mult <= x_maxParentMultiplier; ++mult)
                {
                    Put(
                        xPos,
                        mult - 2,
                        new SmartGrid::StateCell<int>(
                            SmartGrid::Color::Fuscia /*offColor*/,
                            SmartGrid::Color::White /*onColor*/,
                            multState,
                            mult,
                            1,
                            SmartGrid::StateCell<int>::Mode::Toggle));
                }

                if (i < TheNonagonInternal::x_numTimeBits - 2)
                {
                    State* parentState = m_owner->m_stateSaver.Insert(
                        "TheoryOfTimeParentIx", i, &m_timeState->m_input[i].m_parentIndex)
                        ->RestoreRange(static_cast<int>(i + 1), static_cast<int>(TheoryOfTimeBase::x_globalLoop));
                    Put(xPos, 4, new SmartGrid::StateCell<int>(
                            SmartGrid::Color::Ocean /*offColor*/,
                            SmartGrid::Color::White /*onColor*/,
                            parentState,
                            i + 2,
                            i + 1,
                            SmartGrid::StateCell<int>::Mode::Toggle));
                }
                
                Put(xPos, 7, m_owner->TimeBitCell(i));
            }

            Put(6, 7, m_owner->TimeBitCell(TheNonagonInternal::x_numTimeBits - 1));
        }
    };

    struct TheoryOfTimeRhythmPage : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;

        TheoryOfTimeRhythmPage(TheNonagonSmartGrid* owner)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
        {
            SetColors(SmartGrid::Color::Purple, SmartGrid::Color::Purple.Dim());
            InitGrid();
        }

        void InitGrid()
        {
            for (size_t i = 0; i < TheNonagonInternal::x_numTimeBits; ++i)
            {
                State* sizeState = m_owner->m_stateSaver.Insert(
                    "TheoryOfTimeRhythmSize", i, &m_state->m_theoryOfTimeInput.m_rhythm[i].m_size)
                    ->RestoreRange(1, static_cast<int>(TheoryOfTimeRhythm::x_maxSize));
                State* resetState = m_owner->m_stateSaver.Insert(
                    "TheoryOfTimeRhythmReset", i, &m_state->m_theoryOfTimeInput.m_rhythm[i].m_resetLoopIndex)
                    ->RestoreRange(-1, static_cast<int>(TheoryOfTimeBase::x_globalLoop));

                for (size_t j = 0; j < 8; ++j)
                {
                    State* gateState = m_owner->m_stateSaver.Insert(
                        "TheoryOfTimeRhythm", i, j, &m_state->m_theoryOfTimeInput.m_rhythm[i].m_gate[j]);
                    Put(i, j, new TheoryOfTimeRhythmCell(
                            &m_nonagon->m_theoryOfTime,
                            gateState,
                            sizeState,
                            resetState,
                            i,
                            j,
                            &m_state->m_shift));
                }
            }
        }
    };

    struct TheoryOfTimeRhythmResetPage : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;

        TheoryOfTimeRhythmResetPage(TheNonagonSmartGrid* owner)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
        {
            SetColors(SmartGrid::Color::Blue, SmartGrid::Color::Blue.Dim());
            InitGrid();
        }

        void InitGrid()
        {
            for (size_t i = 0; i < TheNonagonInternal::x_numTimeBits; ++i)
            {
                Put(i, 7, m_owner->TimeBitCell(i));
                State* resetState = m_owner->m_stateSaver.Get("TheoryOfTimeRhythmReset", i);
                for (size_t j = 0; j < TheNonagonInternal::x_numTimeBits; ++j)
                {
                    Put(i, j, new TheoryOfTimeRhythmResetCell(
                            &m_nonagon->m_theoryOfTime,
                            resetState,
                            i,
                            j));
                }
            }
        }
    };

    void SetFrequency(float voct)
    {
        m_state.m_theoryOfTimeInput.m_freq = pow(2, voct) / 128;
    }

    struct LameJuisCoMutePage : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;        
        LameJuisCoMutePage(TheNonagonSmartGrid* owner)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
        {
            InitGrid();
        }
        
        void InitGrid()
        {
            for (size_t i = 0; i < TheNonagonInternal::x_numTimeBits; ++i)
            {
                Put(i, 7, m_owner->TimeBitCell(i));
                if (i < TheNonagonInternal::x_numTimeBits - 2)
                {
                    State* parentState = m_owner->m_stateSaver.Get("TheoryOfTimeParentIx", i);
                    Put(i, 6, new SmartGrid::StateCell<int>(
                            SmartGrid::Color::Ocean /*offColor*/,
                            SmartGrid::Color::White /*onColor*/,
                            parentState,
                            i + 2,
                            i + 1,
                            SmartGrid::StateCell<int>::Mode::Toggle));
                }
                    
                for (Trio t : {Trio::Fire, Trio::Earth, Trio::Water})
                {
                    size_t tId = static_cast<size_t>(t);
                    size_t coMuteY = tId * 2;
                    size_t seqY = coMuteY + 1;
                    State* coMuteState = m_owner->m_stateSaver.Insert(
                        "LameJuisCoMute", i, tId, &m_state->m_lameJuisInput.m_laneInput[tId].m_coMuteInput.m_coMutes[i]);

                    Put(i, coMuteY, new SmartGrid::StateCell<bool>(
                            SmartGrid::Color::White /*offColor*/,
                            TrioColor(t) /*onColor*/,
                            coMuteState,
                            true,
                            false,
                            SmartGrid::StateCell<bool>::Mode::Toggle));

                    Put(i, seqY, m_owner->MkClockSelectCell(t, i));

                    m_owner->PlaceMutes(t, 6, seqY, this);
                }                                
            }

            if (m_owner->m_isStandalone)
            {
                Put(7, 7, m_owner->StartStopCell());
            }
        }
    };
    
    static SmartGrid::Color EquationColor(size_t i)
    {
        if (i == 0)
        {
            return SmartGridOneModulatorColors::x_ocean;
        }
        else if (i == 1)
        {
            return SmartGridOneModulatorColors::x_indigo;
        }
        else
        {
            return SmartGridOneModulatorColors::x_seaGreen;
        }
    }
    
    SmartGrid::Cell* EquationOutputSwitch(State* state)
    {
        SmartGrid::ColorScheme colorScheme(std::vector<SmartGrid::Color>({
                    EquationColor(2), EquationColor(1), EquationColor(0)}));
        return new SmartGrid::CycleCell<LogicMatrixSettings::Output>(
            colorScheme,
            state);
    }
    
    struct LameJuisMatrixPage : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;        
        LameJuisMatrixPage(TheNonagonSmartGrid* owner)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
        {
            SetColors(EquationColor(0), EquationColor(0).Dim());
            InitGrid();
        }        
        
        void InitGrid()
        {
            SmartGrid::ColorScheme colorScheme(std::vector<SmartGrid::Color>({
                        SmartGrid::Color::Yellow, SmartGrid::Color::White.Dim(), EquationColor(0)}));
            SmartGrid::ColorScheme dimColorScheme(std::vector<SmartGrid::Color>({
                        SmartGrid::Color::Yellow.Dim(), SmartGrid::Color::White.Dim(), EquationColor(0).Dim()}));
            for (size_t i = 0; i < TheNonagonInternal::x_numTimeBits; ++i)
            {
                Put(i, 6, m_owner->TimeBitCell(i));

                for (size_t j = 0; j < LogicMatrixSettings::x_numOperations; ++j)
                {
                    State* matrixSwitchState = m_owner->m_stateSaver.Insert(
                        "LameJuisMatrixSwitch", i, j, &m_state->m_lameJuisInput.m_operationInput[j].m_elements[i])
                        ->RestoreRange(LogicMatrixSettings::MatrixSwitch::Inverted,
                            LogicMatrixSettings::MatrixSwitch::Normal);
                    Put(i, SmartGrid::x_baseGridSize - j - 3, new SmartGrid::CycleCell<LogicMatrixSettings::MatrixSwitch, IndicatorFlash>(
                            dimColorScheme,
                            colorScheme,
                            matrixSwitchState,
                            IndicatorFlash{&m_nonagon->m_display.m_participant[j][i]}));
                }

                Put(6, SmartGrid::x_baseGridSize - i - 3, m_owner->OutBitCell(i));
                State* equationOutputSwitchState = m_owner->m_stateSaver.Insert(
                    "LameJuisEquationOutputSwitch", i, &m_state->m_lameJuisInput.m_operationInput[i].m_switch)
                    ->RestoreRange(LogicMatrixSettings::Output::Down, LogicMatrixSettings::Output::Up);
                Put(7, SmartGrid::x_baseGridSize - i - 3, m_owner->EquationOutputSwitch(equationOutputSwitchState));
            }

            for (size_t i = 0; i < TheNonagonInternal::x_numTimeBits; ++i)
            {
                Put(i, 7, new ActiveTrioCoMuteCell(m_owner, i));
            }
        }
    };

    struct LameJuisRHSPage : public SmartGrid::Grid
    {
        struct CountHighFiberFlash
        {
            TheNonagonSmartGrid* m_owner;
            int m_operation;
            size_t m_count;

            CountHighFiberFlash(TheNonagonSmartGrid* owner, int operation, size_t count)
                : m_owner(owner)
                , m_operation(operation)
                , m_count(count)
            {
            }

            bool IsFlashing()
            {
                const size_t trio = static_cast<size_t>(m_owner->GetActiveTrio());
                return TheNonagonInternal::Bit(
                    m_owner->m_nonagon.m_display.m_reachable[trio][m_operation].load(), m_count);
            }
        };

        struct Cell : public SmartGrid::StateCell<bool, CountHighFiberFlash>
        {
            int m_i;
            int m_j;
            TheNonagonInternal* m_nonagon;

            Cell(int i, int j, State* state, TheNonagonSmartGrid* owner)
                : SmartGrid::StateCell<bool, CountHighFiberFlash>(
                    SmartGrid::Color::White.Dim(),
                    EquationColor(1).Dim(),
                    SmartGrid::Color::Yellow,
                    EquationColor(1),
                    state,
                    CountHighFiberFlash(owner, i, static_cast<size_t>(j)),
                    true,
                    false,
                    SmartGrid::StateCell<bool, CountHighFiberFlash>::Mode::Toggle),
                  m_i(i),
                  m_j(j),
                  m_nonagon(&owner->m_nonagon)
            {
            }

            virtual SmartGrid::Color GetColor() override
            {
                SmartGrid::Color c = SmartGrid::StateCell<bool, CountHighFiberFlash>::GetColor();
                if (m_nonagon->m_display.m_activeCount[m_i].load() < static_cast<size_t>(m_j))
                {
                    return c.Dim();
                }

                return c;
            }
        };
        
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;        
        LameJuisRHSPage(TheNonagonSmartGrid* owner)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
        {
            SetColors(EquationColor(1), EquationColor(1).Dim());
            InitGrid();
        }        
        
        void InitGrid()
        {
            for (size_t i = 0; i < LogicMatrixSettings::x_numOperations; ++i)
            {
                for (size_t j = 0; j < TheNonagonInternal::x_numTimeBits + 1; ++j)
                {
                    State* rhsState = m_owner->m_stateSaver.Insert(
                        "LameJuisRHS", i, j, &m_state->m_lameJuisInput.m_operationInput[i].m_rhs[j]);
                    Put(j, SmartGrid::x_baseGridSize - i - 3, new Cell(i, j, rhsState, m_owner));
                }

                State* equationOutputSwitchState = m_owner->m_stateSaver.Get("LameJuisEquationOutputSwitch", i);
                Put(7, SmartGrid::x_baseGridSize - i - 3, m_owner->EquationOutputSwitch(equationOutputSwitchState));
            }

            m_owner->PlaceMutes(Trio::Water, 2, 7, this);
            m_owner->PlaceMutes(Trio::Earth, 4, 7, this);
            m_owner->PlaceMutes(Trio::Fire, 6, 7, this);
        }
    };

    struct LameJuisIntervalPage : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;        
        LameJuisIntervalPage(TheNonagonSmartGrid* owner)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
        {
            SetColors(EquationColor(2), EquationColor(2).Dim());
            InitGrid();
        }        
        
        void InitGrid()
        {
            for (size_t i = 0; i < LogicMatrixSettings::x_numAccumulators; ++i)
            {
                State* intervalState = m_owner->m_stateSaver.Insert(
                    "LameJuisInterval", i, &m_state->m_lameJuisInput.m_accumulatorInput[i].m_interval)
                    ->RestoreRange(LogicMatrixSettings::Interval::Off, LogicMatrixSettings::Interval::ThirtyOneHarm);
                for (size_t j = 0; j < static_cast<size_t>(LogicMatrixSettings::Interval::NumIntervals); ++j)
                {
                    size_t xPos = 2 * i + (j == 0 || 6 < j ? 1 : 0);
                    size_t yPos = j == 0 ? 5 : (j - 1) % 6;
                    Put(xPos, yPos, new SmartGrid::StateCell<LogicMatrixSettings::Interval>(
                            EquationColor(i),
                            SmartGrid::Color::White,
                            intervalState,
                            static_cast<LogicMatrixSettings::Interval>(j),
                            LogicMatrixSettings::Interval::Off,
                            SmartGrid::StateCell<LogicMatrixSettings::Interval>::Mode::SetOnly));
                }
            }
        }
    };

    static SmartGrid::Color FadeColor(Trio trio, int ord, int ordMax)
    {
        if (ordMax % 2 == 1 && ord == ordMax / 2)
        {
            return TrioColor(trio);
        }
        else
        {
            bool low = ord < ordMax / 2;
            size_t trioIx = static_cast<size_t>(trio);
            Trio o = static_cast<Trio>((low ? trioIx + 2 : trioIx + 1) % 3);
            float perc;
            if (low)
            {
                perc = 0.5 + static_cast<float>(ord) / ordMax;
            }
            else
            {
                perc = 1.0 - static_cast<float>(ord) / (2 * ordMax);
            }
            
            return TrioColor(o).Interpolate(TrioColor(trio), perc);
        }
    }
    

    struct SheafViewCell : public SmartGrid::Cell
    {
        int m_x;
        int m_y;
        Trio m_trio;
        TheNonagonSmartGrid* m_owner;

        SheafViewCell(int x, int y, Trio trio, TheNonagonSmartGrid* owner)
            : m_x(x)
            , m_y(y)
            , m_trio(trio)
            , m_owner(owner)
        {
        }

        virtual SmartGrid::Color GetColor() override
        {
            size_t outputId = static_cast<size_t>(m_trio);
            NonagonSheafGrid::CellInfo cellInfo = m_owner->GetCellInfo(outputId, static_cast<uint8_t>(m_x), static_cast<uint8_t>(m_y));

            size_t rotateOffset = cellInfo.m_localHarmonicPosition.RotateAvoidOffset(outputId);
            SmartGrid::Color baseColor = SmartGrid::Color(
                cellInfo.m_localHarmonicPosition.Timbre256((rotateOffset + 0) % TheNonagonInternal::x_numTrios),
                cellInfo.m_localHarmonicPosition.Timbre256((rotateOffset + 1) % TheNonagonInternal::x_numTrios),
                cellInfo.m_localHarmonicPosition.Timbre256((rotateOffset + 2) % TheNonagonInternal::x_numTrios));
            
            baseColor = baseColor.Interpolate(TrioColor(m_trio), 0.3);

            if (!cellInfo.m_isCurrentSlice)
            {
                 return baseColor.AdjustBrightness(0.20);
            }
            else
            {
                for (size_t i = 0; i < TheNonagonInternal::x_voicesPerTrio; ++i)
                {
                    size_t voiceIndex = outputId * TheNonagonInternal::x_voicesPerTrio + i;
                    if (cellInfo.m_isPlaying[i] && m_owner->m_uiState.m_gate[voiceIndex].load())
                    {
                        return baseColor;
                    }
                }

                return baseColor.AdjustBrightness(0.66);
            }
        }

        virtual void OnPress(uint8_t velocity) override
        {
        }
    };

    struct SheafViewGrid : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;
        Trio m_trio;
        
        SheafViewGrid(TheNonagonSmartGrid* owner, Trio t)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
            , m_trio(t)
        {
            SetColors(TrioColor(t), TrioColor(t).Dim());
            InitGrid();
        }

        void InitGrid()
        {
            for (size_t i = 0; i < SmartGrid::x_baseGridSize; ++i)
            {
                for (size_t j = 0; j < SmartGrid::x_baseGridSize; ++j)
                {
                    Put(i, j, new SheafViewCell(SmartGrid::x_baseGridSize - i - 1, SmartGrid::x_baseGridSize - j - 1, m_trio, m_owner));
                }
            }
        }
    };
    
    struct IndexArpPage : public SmartGrid::Grid
    {
        TheNonagonInternal::Input* m_state;
        TheNonagonInternal* m_nonagon;
        TheNonagonSmartGrid* m_owner;
        Trio m_trio;
        IndexArpPage(TheNonagonSmartGrid* owner, Trio t)
            : SmartGrid::Grid()
            , m_state(&owner->m_state)
            , m_nonagon(&owner->m_nonagon)
            , m_owner(owner)
            , m_trio(t)
        {
            SetColors(TrioColor(t), TrioColor(t).Dim());
            InitGrid();
        }

        struct RhythmCell : public SmartGrid::Cell
        {
            const std::atomic<int>* m_arpSlot;
            int m_rhythmSlotIndex;
            bool* m_shift;
            Trio m_trio;
            SmartGrid::Color m_color;
            State* m_rhythmState;
            State* m_rhythmLengthState;

            RhythmCell(
                TheNonagonSmartGrid* owner,
                size_t voice,
                const std::atomic<int>* arpSlot,
                int rhythmSlotIndex,
                bool* shift,
                Trio trio)
                : m_arpSlot(arpSlot)
                , m_rhythmSlotIndex(rhythmSlotIndex)
                , m_shift(shift)
                , m_trio(trio)
                , m_rhythmState(owner->m_stateSaver.Get("IndexArpRhythm", voice, rhythmSlotIndex))
                , m_rhythmLengthState(owner->m_stateSaver.Get("IndexArpRhythmLength", voice))
            {
            }
            
            virtual void OnPress(uint8_t velocity) override
            {
                if (*m_shift)
                {
                    m_rhythmLengthState->Set(m_rhythmSlotIndex + 1);
                }
                else
                {
                    m_rhythmState->Set(!m_rhythmState->Get<bool>());
                }
            }
            
            virtual SmartGrid::Color GetColor() override
            {
                if (m_rhythmLengthState->Get<int>() <= m_rhythmSlotIndex)
                {
                    return SmartGrid::Color::Off;
                }

                SmartGrid::Color result;
                if (m_arpSlot->load() != m_rhythmSlotIndex)
                {
                    result = SmartGrid::Color::White;
                }
                else
                {
                    result = TrioColor(m_trio);
                }

                if (!m_rhythmState->Get<bool>())
                {
                    result = result.Dim();
                }

                return result;
            }            
        };

        void InitGrid()
        {
            size_t tId = static_cast<size_t>(m_trio);
            for (size_t i = 0; i < TheNonagonInternal::x_voicesPerTrio; ++i)
            {
                size_t voice = tId * TheNonagonInternal::x_voicesPerTrio + i;
                size_t yPos = i;

                m_owner->m_stateSaver.Insert(
                    "IndexArpRhythmLength", voice, &m_state->m_arpInput.m_input[voice].m_rhythmLength)
                    ->RestoreRange(1, static_cast<int>(NonagonArpSettings::x_rhythmLength));
                
                for (size_t j = 0; j < SmartGrid::x_baseGridSize; ++j)
                {
                    m_owner->m_stateSaver.Insert(
                        "IndexArpRhythm", voice, j, &m_state->m_arpInput.m_input[voice].m_rhythm[j]);
                    Put(j, yPos, new RhythmCell(
                            m_owner,
                            voice,
                            &m_nonagon->m_display.m_arpSlot[voice],
                            j,
                            &m_state->m_shift,
                            m_trio));
                }
            }

            if (m_owner->m_isStandalone)
            {
                Put(7, 7, new SmartGrid::RuntimeStateCell(
                        SmartGrid::Color::White /*onColor*/,
                        SmartGrid::Color::White.Dim() /*offColor*/,
                        &m_owner->m_state.m_shift,
                        SmartGrid::RuntimeStateCell::Mode::Momentary));
            }

            State* trioOctaveState = m_owner->m_stateSaver.Insert(
                "TrioOctave", tId, &m_state->m_trioOctaveSwitchesInput.m_octave[tId])
                ->RestoreRange(-3, 2);
            for (int i = -3; i < 3; ++i)
            {
                Put(5 + i, 6, new SmartGrid::StateCell<int>(
                        TrioCompanionColor(m_trio),
                        SmartGrid::Color::White /*onColor*/,
                        trioOctaveState,
                        i,
                        0,
                        SmartGrid::StateCell<int>::Mode::SetOnly));
            }

            State* trioSpreadState = m_owner->m_stateSaver.Insert(
                "TrioSpread", tId, &m_state->m_trioOctaveSwitchesInput.m_spread[tId])
                ->RestoreRange(TrioOctaveSwitches::Spread::Tight, TrioOctaveSwitches::Spread::Loose);
            for (size_t i = 0; i < 4; ++i)
            {
                TrioOctaveSwitches::Spread spread = static_cast<TrioOctaveSwitches::Spread>(i);
                Put(3 + i, 7, new SmartGrid::StateCell<TrioOctaveSwitches::Spread>(
                        TrioCompanionColor(m_trio),
                        SmartGrid::Color::White /*onColor*/,
                        trioSpreadState,
                        spread,
                        spread,
                        SmartGrid::StateCell<TrioOctaveSwitches::Spread>::Mode::SetOnly));
            }

            for (size_t i = 0; i < TheNonagonInternal::x_numTrios; ++i)
            {
                for (size_t j = 0; j <= i; ++j)
                {
                    State* interruptState = m_owner->m_stateSaver.Get("Interrupt", i, j);
                    Put(j, 3 + i, new SmartGrid::StateCell<bool>(
                            TrioColor(static_cast<Trio>(i)).Dim() /*offColor*/,
                            TrioColor(static_cast<Trio>(i)) /*onColor*/,
                            interruptState,
                            true,
                            false,
                            SmartGrid::StateCell<bool>::Mode::Toggle));
                }
            }

            State* strategyState = m_owner->m_stateSaver.Insert(
                "LameJuisStrategy", tId, &m_state->m_lameJuisInput.m_laneInput[tId].m_chooserInput.m_strategy)
                ->RestoreRange(HarmonicSheaf::SectionChoiceStrategy::None,
                    HarmonicSheaf::SectionChoiceStrategy::Percentile);
            Put(0, 6, new SmartGrid::StateCell<HarmonicSheaf::SectionChoiceStrategy>(
                    SmartGrid::Color::Fuscia.Dim() /*offColor*/,
                    SmartGrid::Color::Fuscia /*onColor*/,
                    strategyState,
                    HarmonicSheaf::SectionChoiceStrategy::Percentile,
                    HarmonicSheaf::SectionChoiceStrategy::ClosestModOne,
                    SmartGrid::StateCell<HarmonicSheaf::SectionChoiceStrategy>::Mode::Toggle));

            State* trigOnPitchChangedState = m_owner->m_stateSaver.Insert(
                "TrigOnPitchChanged", tId, &m_state->m_trigLogic.m_trigOnPitchChanged[tId]);
            Put(0, 7, new SmartGrid::StateCell<bool>(
                    SmartGrid::Color::White.Dim() /*offColor*/,
                    SmartGrid::Color::White /*onColor*/,
                    trigOnPitchChangedState,
                    true,
                    false,
                    SmartGrid::StateCell<bool>::Mode::Toggle));

            State* trigOnSubTriggerState = m_owner->m_stateSaver.Insert(
                "TrigOnSubTrigger", tId, &m_state->m_trigLogic.m_trigOnSubTrigger[tId]);
            Put(1, 7, new SmartGrid::StateCell<bool>(
                    SmartGrid::Color::White.Dim() /*offColor*/,
                    SmartGrid::Color::White /*onColor*/,
                    trigOnSubTriggerState,
                    true,
                    false,
                    SmartGrid::StateCell<bool>::Mode::Toggle));

            State* unisonMasterState = m_owner->m_stateSaver.Insert(
                "UnisonMaster", tId, &m_state->m_trigLogic.m_unisonMaster[tId])
                ->ValidateRestore<int>([tId](int value)
                {
                    const int first = static_cast<int>(TheNonagonInternal::x_voicesPerTrio * tId);
                    const int end = first + static_cast<int>(TheNonagonInternal::x_voicesPerTrio);
                    return value == -1 || (first <= value && value < end);
                });
            for (size_t i = 0; i < TheNonagonInternal::x_voicesPerTrio; ++i)
            {
                Put(7, 3 + i, new SmartGrid::StateCell<int>(
                        SmartGrid::Color::Orange.Dim() /*offColor*/,
                        SmartGrid::Color::Orange /*onColor*/,
                        unisonMasterState,
                        TheNonagonInternal::x_voicesPerTrio * tId + i,
                        -1,
                        SmartGrid::StateCell<int>::Mode::Toggle));
            }

        }
    };

    SmartGrid::Grid* m_theoryOfTimeTopologyGrid;
    SmartGrid::Grid* m_theoryOfTimeRhythmGrid;
    SmartGrid::Grid* m_theoryOfTimeRhythmResetGrid;
    SmartGrid::Grid* m_lameJuisCoMuteGrid;
    SmartGrid::Grid* m_lameJuisMatrixGrid;
    SmartGrid::Grid* m_lameJuisRHSGrid;
    SmartGrid::Grid* m_lameJuisIntervalGrid;
    SmartGrid::Grid* m_indexArpFireGrid;
    SmartGrid::Grid* m_indexArpEarthGrid;
    SmartGrid::Grid* m_indexArpWaterGrid;
    SmartGrid::Grid* m_sheafViewGridFireGrid;
    SmartGrid::Grid* m_sheafViewGridEarthGrid;
    SmartGrid::Grid* m_sheafViewGridWaterGrid;

    Trio* m_activeTrio;
    bool m_isStandalone;

    
    TheNonagonSmartGrid(bool isStandalone, SmartGridOneContext* context, TheNonagonInternal::UIState& uiState)
        : m_uiState(uiState)
        , m_stateSaver(context)
        , m_context(context)
        , m_activeTrio(nullptr)
        , m_isStandalone(isStandalone)
    {
        InitState();
        InitGrid();
        m_stateSaver.Finalize();
    }

    void InitState()
    {
        for (size_t i = 0; i < TheNonagonInternal::x_numVoices; ++i)
        {
            m_numClockSelectsHeld[i] = 0;
            m_numClockSelectsMaxHeld[i] = 0;
            m_stateSaver.Insert("Mute", i, &m_state.m_trigLogic.m_mute[i]);
        }

        for (size_t i = 0; i < TheNonagonInternal::x_numTrios; ++i)
        {
            m_stateSaver.Insert("IndexArpClockSelect", i, &m_state.m_arpInput.m_clockSelect[i])
                ->RestoreRange(-1, static_cast<int>(TheoryOfTimeBase::x_globalLoop));
            m_stateSaver.Insert("IndexArpResetSelect", i, &m_state.m_arpInput.m_resetSelect[i])
                ->RestoreRange(-1, static_cast<int>(TheoryOfTimeBase::x_globalLoop));

            for (size_t j = 0; j <= i; ++j)
            {
                m_stateSaver.Insert("Interrupt", i, j, &m_state.m_trigLogic.m_interrupt[i][j]);
            }
        }
    }
    
    void InitGrid()
    {
        // TheoryOfTime
        //
        m_theoryOfTimeTopologyGrid = new TheoryOfTimeTopologyPage(this, false /*isPan*/);
        m_gridHolder.AddGrid(m_theoryOfTimeTopologyGrid);

        m_theoryOfTimeRhythmGrid = new TheoryOfTimeRhythmPage(this);
        m_gridHolder.AddGrid(m_theoryOfTimeRhythmGrid);

        m_theoryOfTimeRhythmResetGrid = new TheoryOfTimeRhythmResetPage(this);
        m_gridHolder.AddGrid(m_theoryOfTimeRhythmResetGrid);
        
        // LaMeJuIS
        //
        m_lameJuisCoMuteGrid = new LameJuisCoMutePage(this);
        m_gridHolder.AddGrid(m_lameJuisCoMuteGrid);
        
        m_lameJuisMatrixGrid = new LameJuisMatrixPage(this);
        m_gridHolder.AddGrid(m_lameJuisMatrixGrid);
        
        m_lameJuisRHSGrid = new LameJuisRHSPage(this);
        m_gridHolder.AddGrid(m_lameJuisRHSGrid);
        
        m_lameJuisIntervalGrid = new LameJuisIntervalPage(this);
        m_gridHolder.AddGrid(m_lameJuisIntervalGrid);
 
        // Sequencers
        //
        m_indexArpFireGrid = new IndexArpPage(this, Trio::Fire);
        m_gridHolder.AddGrid(m_indexArpFireGrid);
        
        m_indexArpEarthGrid = new IndexArpPage(this, Trio::Earth);
        m_gridHolder.AddGrid(m_indexArpEarthGrid);
        
        m_indexArpWaterGrid = new IndexArpPage(this, Trio::Water);
        m_gridHolder.AddGrid(m_indexArpWaterGrid);

        // Palettes
        //
        m_sheafViewGridFireGrid = new SheafViewGrid(this, Trio::Fire);
        m_gridHolder.AddGrid(m_sheafViewGridFireGrid);
        
        m_sheafViewGridEarthGrid = new SheafViewGrid(this, Trio::Earth);
        m_gridHolder.AddGrid(m_sheafViewGridEarthGrid);
        
        m_sheafViewGridWaterGrid = new SheafViewGrid(this, Trio::Water);
        m_gridHolder.AddGrid(m_sheafViewGridWaterGrid);

    }

    void SetupMonoScopeWriter(ScopeWriterInput<1>* scopeWriter)
    {
        m_nonagon.m_theoryOfTime.SetupMonoScopeWriter(scopeWriter);
    }

    void SetupMessageOutBuffer(SmartGrid::MessageOutBuffer* messageOutBuffer)
    {
        m_nonagon.m_theoryOfTime.SetupMessageOutBuffer(messageOutBuffer);
    }


    void CopyToScene(int scene)
    {
        m_stateSaver.CopyToScene(scene);
    }

    bool IsSceneActive(size_t sceneIx)
    {
        return m_context->m_sceneManager.IsSceneActive(sceneIx);
    }

    void RevertToDefault(bool allScenes)
    {
        for (size_t s = 0; s < 8; ++s)
        {
            if (!allScenes && !IsSceneActive(s))
            {
                continue;
            }

            m_stateSaver.RevertToDefaultForScene(s);
        }
    }

    void PopulateUIState()
    {
        double phase = m_nonagon.m_theoryOfTime.GetPhase(TheoryOfTimeBase::x_globalLoop, PhaseDomain::Unmodulated);
        m_nonagon.m_noteWriter.SetCurPosition(static_cast<float>(phase - std::floor(phase)));
        m_nonagon.m_theoryOfTime.PopulateUIState(&m_uiState.m_theoryOfTimeUIState);
        if (!m_nonagon.m_initialized)
        {
            return;
        }

        const auto& native = m_nonagon.m_nativeInput;
        const auto& sequencer = m_nonagon.m_sequencer;
        const auto indicators = NonagonIndicators::EvaluateFields(
            native.m_change.m_time, native.m_settings.m_arp, sequencer, native.m_change.m_currentTick);
        auto& display = m_nonagon.m_display;
        auto& matrix = m_uiState.m_lameJuisUIState;
        auto& arpUI = m_uiState.m_indexArpUIState;
        auto& harmonic = matrix.m_harmonicSheafState;
        matrix.m_currentTimeSlice.store(indicators.m_slice);
        for (size_t row = 0; row < indicators.m_rows.size(); ++row)
        {
            const auto& observed = indicators.m_rows[row];
            display.m_rowGate[row].store(observed.m_gate);
            display.m_activeCount[row].store(observed.m_activeCount);
            for (size_t bit = 0; bit < TheNonagonInternal::x_numTimeBits; ++bit)
            {
                display.m_participant[row][bit].store(TheNonagonInternal::Bit(observed.m_high, bit));
            }
        }

        const auto& arpConfig = native.m_settings.m_arp;
        for (size_t trio = 0; trio < TheNonagonInternal::x_numTrios; ++trio)
        {
            const auto& clock = arpConfig.m_clock[trio];
            const auto& reset = arpConfig.m_reset[trio];
            arpUI.m_clockSelect[trio].store(clock.m_present ? static_cast<int>(clock.m_value) : -1);
            arpUI.m_resetSelect[trio].store(reset.m_present ? static_cast<int>(reset.m_value) : -1);
            m_uiState.SetLoopMultiplier(trio, static_cast<int>(indicators.m_cellRatios[trio]));
            matrix.m_dimensions[trio].store(indicators.m_dimensions[trio]);
            for (size_t row = 0; row < indicators.m_rows.size(); ++row)
            {
                display.m_reachable[trio][row].store(indicators.m_reachable[trio][row]);
            }
        }

        const auto& sheaf = sequencer.m_logic.m_snd;
        for (size_t index = 0; index < sheaf.m_entries.size(); ++index)
        {
            HarmonicSheaf::Section section;
            const auto& counts = std::get<0>(sheaf.m_entries[index]);
            const auto& high = std::get<0>(counts);
            const auto& total = std::get<1>(counts);
            std::copy_n(high.begin(), high.size(), section.m_high);
            std::copy_n(total.begin(), total.size(), section.m_total);
            harmonic.m_sectionState.m_sections[index].store(section);
        }

        m_uiState.PublishExactPitches(sheaf);
        for (size_t i = 0; i < TheNonagonInternal::x_numVoices; ++i)
        {
            const size_t trio = i / TheNonagonInternal::x_voicesPerTrio;
            const size_t lane = i % TheNonagonInternal::x_voicesPerTrio;
            const auto& held = sequencer.m_heldNote[i];
            const auto heldSection = TheNonagonInternal::DisplaySection(held.m_pitch.m_selectedSection);
            matrix.m_currentPitchSection[trio][lane].store(heldSection);
            const auto& chooser = sheaf.m_chooser[i];
            auto& chooserUI = harmonic.m_voiceChooserState[i];
            chooserUI.m_lens.store(HarmonicSheaf::Lens(chooser.m_lens));
            chooserUI.m_baseStrategy.store(static_cast<HarmonicSheaf::SectionChoiceStrategy>(chooser.m_baseStrategy));
            chooserUI.m_strategy.store(static_cast<HarmonicSheaf::SectionChoiceStrategy>(chooser.m_strategy));

            const auto& arp = arpConfig.m_settings[i];
            auto& voiceArp = arpUI.m_arpUIState[i];
            voiceArp.m_offset.store(static_cast<float>(arp.m_offset));
            voiceArp.m_interval.store(static_cast<float>(arp.m_interval));
            voiceArp.m_min.store(static_cast<float>(arp.m_min));
            voiceArp.m_max.store(static_cast<float>(arp.m_max));
            voiceArp.m_pageInterval.store(static_cast<float>(arp.m_pageInterval));
            voiceArp.m_invert.store(arp.m_invert);
            voiceArp.m_retro.store(arp.m_retro);
            voiceArp.m_cycle.store(arp.m_cycle);
            voiceArp.m_rhythmLength.store(static_cast<int>(arp.m_rhythm.m_size));
            for (size_t slot = 0; slot < NonagonArpSettings::x_rhythmLength; ++slot)
            {
                voiceArp.m_rhythm[slot].store(TheNonagonInternal::Bit(arp.m_rhythm.m_gate, slot));
            }

            const auto& arpSlot = indicators.m_arpSlots[i];
            display.m_arpSlot[i].store(arpSlot.m_present ? static_cast<int>(arpSlot.m_value) : -1);
            m_uiState.SetGate(i, m_nonagon.Gate(i));
            m_uiState.m_preGate[i].store(TheNonagonInternal::Bit(m_nonagon.m_packet.m_controls.m_preGate, i));
            m_uiState.SetMuted(i, m_state.m_trigLogic.m_mute[i]);
            float cyclesPerSample = PhaseUtils::VOctToNatural(m_nonagon.m_output.m_voltPerOct[i], SampleTimer::x_samplePeriod);
            m_uiState.SetCyclesPerSamplePitch(i, cyclesPerSample);
            for (size_t axis = 0; axis < TheNonagonInternal::x_numExtraTimbres; ++axis)
            {
                m_uiState.m_extraTimbre[i][axis].store(m_nonagon.m_output.m_extraTimbre[i][axis]);
            }
        }

        m_uiState.FinishPublication();
    }

    void ProcessSample()
    {
        m_stateSaver.Process();
        m_nonagon.Process(m_state);
    }

    void ProcessFrame()
    {
        PopulateUIState();
    }
};
