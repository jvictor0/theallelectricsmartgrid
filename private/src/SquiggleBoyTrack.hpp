#pragma once

#include "ASD.hpp"
#include "SquiggleBoyShape.hpp"
#include "SquiggleBoySource.hpp"
#include "VoiceMachineEnums.hpp"
#include "QuadUtils.hpp"
#include "PhaseUtils.hpp"
#include "Filter.hpp"
#include "Slew.hpp"
#include "LissajousPanInit.hpp"
#include "LissajousPanModule.hpp"
#include "LissajousPanPrepared.hpp"
#include "SubModuleControls.hpp"
#include "SubModuleInit.hpp"
#include "SubModulePrepared.hpp"
#include "PolyXFaderModuleControls.hpp"
#include "PolyXFaderModuleInit.hpp"
#include "PolyXFaderModulePrepared.hpp"
#include "TrackPitchControls.hpp"
#include "TrackPitchInit.hpp"
#include "NonagonAHD.hpp"
#include "ASD.hpp"
#include "GangedRandomLFO.hpp"
#include "Lissajous.hpp"
#include "VoicePan.hpp"
#include "VoicePanSnapshot.hpp"
#include "MultiChannelNumber.hpp"
#include "PolyXFader.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "SampleTimer.hpp"
#include "Oversample.hpp"
#include "RecordingBuffer.hpp"
#include "SquiggleBoyVoiceConfig.hpp"
#include "RecordingManager.hpp"
#include "SubOscillatorVoice.hpp"
#include "Wavefolder.hpp"
#include "VCO.hpp"

#include <algorithm>
#include <cassert>
#include <cstring>
#include <type_traits>

struct TheoryOfTime;
struct AudioBufferBank;

template <size_t Size>
struct SquiggleLFOGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    using PolyXFader = PolyXFaderGeneric<Size>;

    static constexpr size_t x_numPhasors = 6;

    using Module = PolyXFaderModuleControls<float, Size>;
    using Initialize = PolyXFaderModuleInit<float, Size>;
    using Prepared = PolyXFaderModulePrepared<float, Size>;

    typename Module::State m_state{};

    ScopeWriterHolderGeneric<Size> m_scopeWriter;

    struct LiveInput
    {
        struct Fader
        {
            size_t m_size = x_numPhasors;
            std::array<Vector, x_numPhasors> m_externalWeights;
            Vector m_trig;

            Fader()
            {
                m_externalWeights.fill(Vector::Splat(1));
            }
        } m_polyXFaderInput;
    };

    struct Input
    {
        typename PolyXFader::Input m_polyXFaderInput = PolyXFader::MakeInput();

        Input()
        {
            m_polyXFaderInput.m_size = x_numPhasors;
            m_polyXFaderInput.m_mult = Vector::Splat(1);
        }
    };

    Vector Process(Input& input, const TheoryOfTimeBase& time)
    {
        return Process(input, PolyXFader::MakeClockInput(time, PhaseDomain::Modulated));
    }

    Vector Process(Input& input, const PolyXFaderClockInput& clock)
    {
        const auto& frame = input.m_polyXFaderInput;
        assert(frame.m_size <= PolyXFader::x_maxSize);
        using Frame = typename Prepared::template Input<PolyXFaderClockInput, decltype(frame.m_externalWeights)>;
        const Frame prepared{{frame.m_size, {clock}, {{frame.m_externalWeights}, frame.m_trig}},
            {frame.m_attackFrac, frame.m_mult, frame.m_shape, frame.m_amplitude,
                frame.m_center, frame.m_slope, frame.m_phaseShift, frame.m_shFade}};
        const auto output = Prepared::Process(m_state, prepared);
        m_scopeWriter.Write(output.m_sample);
        return output.m_raw;
    }

    template<bool second, class Clock>
    void Process(const SmartGridOneEncoders& encoders, const LiveInput& input, const Clock& clock,
        size_t track)
    {
        const auto& fader = input.m_polyXFaderInput;
        const typename Module::template Input<SmartGridOneEncoders::ContinuousView<Vector>,
            Clock, decltype(fader.m_externalWeights)> frame{
            encoders.BorrowContinuousView<Vector>(), {track, second,
                {fader.m_size, {clock}, {{fader.m_externalWeights}, fader.m_trig}}}};

        const auto result = Module::Process(m_state, frame);
        m_scopeWriter.Write(result.m_sample);
    }

    const Vector& Raw() const
    {
        return m_state.m_processor.m_core.m_rawOutput;
    }

    const Vector& Scaled() const
    {
        return m_state.m_processor.m_core.m_output;
    }

    const Vector& Amplitude() const
    {
        return m_state.m_amplitude;
    }

    auto ComputeLogicalPeriods(const TheoryOfTimeBase& time) const
    {
        return PolyXFader::ComputeLogicalPeriods(m_state.m_processor.m_core, time);
    }

    void PopulateScopeState(const TheoryOfTimeBase& time)
    {
        if (!m_scopeWriter.m_scopeWriter)
        {
            return;
        }

        const double origin = time.GetPhaseClock(PhaseDomain::Modulated).m_transportOrigin;
        auto periods = ComputeLogicalPeriods(time);
        for (size_t i = 0; i < Size; ++i)
        {
            m_scopeWriter.SetPeriodicAtVoice(i, {origin, periods[i]});
        }
    }

    SquiggleLFOGeneric()
    {
        Initialize::Process(m_state, typename Initialize::Input{OPLowPassFilterGeneric<float, 1>::AlphaFromNatFreq(
            static_cast<float>(SampleTimer::HzToCycPerSamp(500.0)))[0]});
    }
};

// One track of Size voices, one sample per call. Channel i is voice
// track * Size + i.
//
template <size_t Size>
struct SquiggleBoyTrackGeneric
{
    using Vector = MultiChannelNumber<float, Size>;
    using VoiceConfig = SquiggleBoyVoiceConfig;
    using SourceMachine = VoiceMachine::SourceMachine;
    using Param = SmartGridOneEncoders::Param;
    using Source = SquiggleBoySourceGeneric<Size>;
    using Shape = SquiggleBoyShapeGeneric<Size>;
    using SquiggleLFO = SquiggleLFOGeneric<Size>;

    static constexpr size_t x_recordingBufferWriterSize = RecordingManager::x_numVoices;
    static constexpr size_t x_numGangedRandomLFOs = SmartGridOneModulators::x_numVoiceRandoms;

    struct AmpSection
    {
        using Envelope = NonagonAHDGeneric<Size>;
        using Wavefolder = WavefolderGeneric<Size>;
        using SubModule = SubModuleControls<float, Size>;
        using SubInitialize = SubModuleInit<float, Size>;
        using SubPrepared = SubModulePrepared<float, Size>;
        using PreparedSubFrame = typename SubPrepared::template Input<bool[Size], Vector, Vector,
            typename Wavefolder::Table>;

        static constexpr float x_subSlewMinSeconds = 0.001f;

        Envelope m_ahd;
        Envelope m_modulationAHD;
        typename SubModule::State m_subState{};
        const typename Wavefolder::Table& m_subFundamentals = SharedWavefolderFundamentals();
        SampleTopGeneric<Size> m_subTop;

        Vector m_output;
        Vector m_subOut;
        Vector m_subModOut;
        Vector m_voiceModOut;

        ScopeWriterHolderGeneric<Size> m_scopeWriter;
        ScopeWriterHolderGeneric<Size> m_subScopeWriter;
        ScopeWriterHolderGeneric<Size> m_modulationEnvelopeScopeWriter;
        ScopeWriterHolderGeneric<Size> m_ampEnvelopeScopeWriter;

        template<typename EnvelopeInput>
        struct AmpInput
        {
            SourceMachine m_sourceMachine = SourceMachine::DualWaveShapingVCO;
            Vector m_vcoTargetFreq;
            EnvelopeInput m_ahdInput;
            double m_mutingPhaseDelta = 0.0;
            EnvelopeInput m_modulationAHDInput;
            std::array<bool, Size> m_mutingGates{};

            PhaseUtils::ZeroedExpParamGeneric<float, Size> m_gain;
            bool m_subTrig[Size]{};
        };

        using LiveInput = AmpInput<typename Envelope::LiveInput>;

        struct Input : AmpInput<typename Envelope::Input>
        {
            decltype(PreparedSubFrame::m_targets) m_preparedSub{
                Vector::Splat(0), Vector::Splat(0.125f), Vector::Splat(0), Vector::Splat(0),
                Vector::Splat(x_subSlewMinSeconds), Vector::Splat(x_subSlewMinSeconds)};
        };

        AmpSection()
            : m_output(Vector::Splat(0))
            , m_subOut(Vector::Splat(0))
            , m_subModOut(Vector::Splat(0))
            , m_voiceModOut(Vector::Splat(0))
        {
            const auto gainAlpha = OPLowPassFilterGeneric<float, Size>::AlphaFromNatFreq(
                Vector::Splat(SampleTimer::HzToCycPerSamp(250.0)));
            SubInitialize::Process(m_subState,
                typename SubInitialize::Input{Vector::Splat(static_cast<float>(SampleTimer::x_samplePeriod)), gainAlpha});
        }

        template<typename Output>
        void PublishSubTop(const Output& result)
        {
            m_subTop.m_triggered = MultiChannelBool<Size>::FromComparison(result.m_crossed.Load() != 0.0f);
            m_subTop.m_offset = result.m_offset;
        }

        void WriteEnvelopeScopes()
        {
            m_modulationEnvelopeScopeWriter.Write(m_modulationAHD.m_output);
            m_ampEnvelopeScopeWriter.Write(m_ahd.m_output);
            for (size_t i = 0; i < Size; ++i)
            {
                const auto& modulationAHD = m_modulationAHD.Observation(i);
                const auto& ahd = m_ahd.Observation(i);
                if (modulationAHD.m_triggered)
                {
                    m_modulationEnvelopeScopeWriter.RecordStartAtVoice(i, 0.0);
                }

                if (modulationAHD.m_endAfterCrossing && m_modulationEnvelopeScopeWriter.IsStartedAtVoice(i))
                {
                    m_modulationEnvelopeScopeWriter.RecordEndAtVoice(i);
                }

                if (ahd.m_triggered)
                {
                    m_ampEnvelopeScopeWriter.RecordStartAtVoice(i, 0.0);
                }

                if (ahd.m_endAfterCrossing && m_ampEnvelopeScopeWriter.IsStartedAtVoice(i))
                {
                    m_ampEnvelopeScopeWriter.RecordEndAtVoice(i);
                }
            }
        }

        Vector Process(Input& input, const Vector& filterOutput, const Vector& sub)
        {
            return Process(input, filterOutput, sub, nullptr, 0);
        }

#ifndef NDEBUG
        static void CheckSubTargets(const Vector& waveform, const Vector& drive, const Vector& driveKnob,
            const Vector& shape, const Vector& rise, const Vector& fall)
        {
            for (size_t lane = 0; lane < Size; ++lane)
            {
                assert(-1.0f <= waveform[lane] && waveform[lane] <= 1.0f);
                assert(0.125f <= drive[lane] && drive[lane] <= 8.0f);
                assert(0.0f <= driveKnob[lane] && driveKnob[lane] <= 1.0f);
                assert(0.0f <= shape[lane] && shape[lane] <= 1.0f);
                assert(rise[lane] >= x_subSlewMinSeconds);
                assert(fall[lane] >= x_subSlewMinSeconds);
            }
        }
#endif

        template<typename Channels, typename Encoders>
        Vector Process(Channels& input, const Vector& filterOutput, const Vector& sub,
            const Encoders& encoders, size_t track)
        {
            const auto triggered = input.m_ahdInput.TriggerMask();
            const Vector& gain = input.m_gain.m_expParam;

            const typename Envelope::Muting muting{input.m_mutingGates, input.m_mutingPhaseDelta};
            const Vector ahdEnv = [&]()
            {
                if constexpr (!std::is_same_v<Encoders, std::nullptr_t>)
                {
                    using Role = typename Envelope::Role;
                    m_modulationAHD.template Process<Role::Modulation>(encoders, track,
                        input.m_modulationAHDInput, nullptr);
                    return m_ahd.template Process<Role::Amp>(encoders, track, input.m_ahdInput, muting);
                }
                else
                {
                    m_modulationAHD.Process(input.m_modulationAHDInput);
                    return m_ahd.Process(input.m_ahdInput, muting);
                }
            }();

            for (size_t i = 0; i < Size; ++i)
            {
                if (m_ahd.Observation(i).m_endBeforeTrigger)
                {
                    m_scopeWriter.RecordEndAtVoice(i);
                }
            }

            static_assert(SampleTimer::x_samplePeriod / x_subSlewMinSeconds <= 0.05);
#ifndef NDEBUG
            // The track and encoder mappings supply a full-scale sine, normalized
            // Drive and Shape, and positive slew times.
            //
            if constexpr (std::is_same_v<Encoders, std::nullptr_t>)
            {
                const auto& targets = input.m_preparedSub;
                CheckSubTargets(sub, targets.m_drive, targets.m_driveKnob, targets.m_shape,
                    targets.m_riseSeconds, targets.m_fallSeconds);
            }
#endif
            const auto source = static_cast<unsigned>(input.m_sourceMachine);
            const auto period = Vector::Splat(static_cast<float>(SampleTimer::x_samplePeriod));
            const double engineRate = SampleTimer::x_sampleRate;
            const auto publish = [&](const auto& amp)
            {
                m_subModOut = amp.m_sub.m_modulation;
                m_subOut = amp.m_sub.m_audio;
                m_voiceModOut = amp.m_voiceTap;
                m_output = amp.m_audio;
            };
            if constexpr (std::is_same_v<Encoders, std::nullptr_t>)
            {
                const PreparedSubFrame frame{{sub, ahdEnv, period, gain,
                    {triggered, {input.m_subTrig}, {input.m_vcoTargetFreq}, source, engineRate, {filterOutput}},
                    {m_subFundamentals}}, input.m_preparedSub};
                publish(SubPrepared::Process(m_subState, frame));
            }
            else
            {
                const typename SubModule::template Input<SmartGridOneEncoders::ContinuousView<Vector>,
                    bool[Size], Vector, Vector, typename Wavefolder::Table> frame{encoders.template BorrowContinuousView<Vector>(),
                    {track, {sub, ahdEnv, period, gain,
                        {triggered, {input.m_subTrig}, {input.m_vcoTargetFreq}, source, engineRate, {filterOutput}}},
                        {m_subFundamentals}}};
                const auto result = SubModule::Process(m_subState, frame);
#ifndef NDEBUG
                const auto& processor = m_subState.m_processor;
                const auto& curves = processor.m_mapping;
                CheckSubTargets(result.m_oscillator.m_sample, curves.m_drive.m_mapped, curves.m_drive.m_previous,
                    processor.m_shape, curves.m_rise.m_mapped, curves.m_fall.m_mapped);
#endif
                PublishSubTop(result.m_oscillator);
                publish(result.m_amp);
            }

            m_scopeWriter.Write(m_voiceModOut);
            m_subScopeWriter.Write(m_subModOut);

            for (size_t i = 0; i < Size; ++i)
            {
                const auto& ahd = m_ahd.Observation(i);
                if (ahd.m_triggered)
                {
                    m_scopeWriter.RecordStartAtVoice(i, 0.0);
                }

                if (ahd.m_endAfterCrossing && m_scopeWriter.IsStartedAtVoice(i))
                {
                    m_scopeWriter.RecordEndAtVoice(i);
                }
            }

            WriteEnvelopeScopes();

            return m_output;
        }
    };

    struct PanSection
    {
        using Capture = VoicePanSnapshot<float, Size>;
        using Module = LissajousPanModule<float, Size>;
        using Initialize = LissajousPanInit<float, Size>;
        using Prepared = LissajousPanPrepared<float, Size>;

        typename Module::State m_state{};

        PanSection()
        {
            Initialize::Process(m_state);
        }

        struct Input
        {
            float m_input = 0;
        };

        void Process(const Input& input)
        {
            Prepared::Process(m_state, typename Prepared::Input{Vector::Splat(input.m_input)});
        }

        void Process(const SmartGridOneEncoders& encoders, const Input& input, size_t track)
        {
            assert(track < SmartGridOneLayout::x_numTrios);
            const typename Module::template Input<SmartGridOneEncoders::ContinuousView<Vector>> frame{
                encoders.BorrowContinuousView<Vector>(),
                {Vector::Splat(input.m_input), track, static_cast<float>(Size * Size)}};
            Module::Process(m_state, frame);
        }

        const auto& Position() const
        {
            return m_state.m_processor.m_core.m_position;
        }

        typename Capture::Output MakeSnapshot() const
        {
            return Capture::Process(m_state.m_processor.m_core);
        }
    };

    void SetupAudioScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_source.SetScopeWriters(scopeWriter, track);
        m_shape.SetScopeWriters(scopeWriter, track);
        m_amp.m_scopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::PostAmp), track));
        m_amp.m_subScopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::Sub), track));
    }

    void SetupControlScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_squiggleLFO[0].m_scopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::LFO1), track));
        m_squiggleLFO[1].m_scopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::LFO2), track));
        m_amp.m_modulationEnvelopeScopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::ModulationEnvelope), track));
        m_amp.m_ampEnvelopeScopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::AmpEnvelope), track));
    }

    // Double state: the slowest portamento stalls short of the target pitch in
    // float at the engine rate.
    //
    using PitchControls = TrackPitchControls<float, Size>;
    static constexpr float x_minPortamentoCutoff = SampleTimer::HzToCycPerSamp(0.125);
    static_assert(0.0f < x_minPortamentoCutoff && x_minPortamentoCutoff <= 1.0f / 8192.0f);
    typename PitchControls::State m_pitch{};
    GangedRandomLFO<Size> m_gangedRandomLFO[x_numGangedRandomLFOs];
    Source m_source;
    Shape m_shape;
    AmpSection m_amp;
    PanSection m_pan;
    SquiggleLFO m_squiggleLFO[2];

    Vector m_output;

    // Recording buffers hold host-rate samples: the track output is decimated
    // and written once per host frame.
    //
    using RecordingDecimator = DownsamplerGeneric<float, Size, 8, SampleTimer::x_oversample>;
    RecordingBuffer m_recordingBuffer[Size];
    RecordingBufferWriter<x_recordingBufferWriterSize> m_recordingBufferWriter[Size];
    RecordingDecimator m_recordingDecimator;
    size_t m_recordingSubSample;

    struct LiveInput
    {
        struct SubInput
        {
            Vector m_baseFreq;

            SubInput()
                : m_baseFreq(Vector::Splat(0))
            {
            }
        };

        VoiceConfig* m_voiceConfig[Size];
        const NonagonEnvelopeContext* m_nonagon = nullptr;
        size_t m_firstNonagonVoice = 0;
        ASD::ASDControl m_mutingControl[Size];
        const GangedRandomLFOInput* m_gangedRandomLFOInput;

        SubInput m_subInput;
        typename Source::LiveInput m_sourceInput;
        typename Shape::LiveInput m_shapeInput;
        typename AmpSection::LiveInput m_ampInput;
        typename PanSection::Input m_panInput;
        typename SquiggleLFO::LiveInput m_squiggleLFOInput[2];

        LiveInput()
            : m_voiceConfig{}
            , m_gangedRandomLFOInput(nullptr)
        {
        }

        // Machines are chosen per track; the UI keeps them equal across the
        // track's voices, so the first voice's config stands for the track.
        //
        void SetMachines()
        {
            m_sourceInput.m_sourceMachine = m_voiceConfig[0]->m_sourceMachine;
            m_shapeInput.m_sourceMachine = m_voiceConfig[0]->m_sourceMachine;
            m_shapeInput.m_filterMachine = m_voiceConfig[0]->m_filterMachine;
            m_ampInput.m_sourceMachine = m_voiceConfig[0]->m_sourceMachine;
        }

        void SetGates()
        {
            auto setContext = [&](auto& envelope)
            {
                envelope.m_nonagon = m_nonagon;
                envelope.m_firstVoice = m_firstNonagonVoice;
            };
            setContext(m_ampInput.m_ahdInput);
            setContext(m_ampInput.m_modulationAHDInput);
            setContext(m_sourceInput.m_physicalModelingInput.m_ahdInput);
            for (size_t i = 0; i < Size; ++i)
            {
                m_ampInput.m_mutingGates[i] = m_mutingControl[i].m_gate;

                const bool triggered = m_ampInput.m_ahdInput.Triggered(i);
                m_squiggleLFOInput[0].m_polyXFaderInput.m_trig[i] = triggered;
                m_squiggleLFOInput[1].m_polyXFaderInput.m_trig[i] = triggered;
            }
        }
    };

    SquiggleBoyTrackGeneric()
        : m_output(Vector::Splat(0))
        , m_recordingSubSample(0)
    {
        using PitchInit = TrackPitchInit<float, Size>;
        PitchInit::Process(m_pitch, typename PitchInit::Input{Vector::Splat(x_minPortamentoCutoff)});
    }

    // targetFreq is the note frequency per voice in cycles per sample before
    // portamento; gainFader is the track fader.
    //
    void PrepareTrackInputs(
        SmartGridOneEncoders& encoders,
        LiveInput& input,
        size_t track,
        const Vector& targetFreq,
        const Vector& gainFader)
    {
        const typename PitchControls::template Input<SmartGridOneEncoders::ContinuousView<Vector>> frame{
            encoders.BorrowContinuousView<Vector>(), {track, targetFreq, Vector::Splat(x_minPortamentoCutoff)}};
        const Vector baseFreq = PitchControls::Process(m_pitch, frame);

        input.SetMachines();

        input.m_subInput.m_baseFreq = baseFreq;

        input.m_ampInput.m_vcoTargetFreq = targetFreq;
        input.m_ampInput.m_gain.Update(gainFader);

        input.SetGates();
    }

    template<class Clock>
    Vector Processs(LiveInput& input, const Clock& clock,
        const SmartGridOneEncoders& encoders, size_t track)
    {
        for (size_t i = 0; i < x_numGangedRandomLFOs; ++i)
        {
            m_gangedRandomLFO[i].Process(SampleTimer::x_samplePeriod, input.m_gangedRandomLFOInput[i]);
        }

        input.SetMachines();

        Vector source = m_source.Process(input.m_sourceInput, encoders, track, input.m_subInput.m_baseFreq);
        const Vector shaped = m_shape.Process(encoders, input.m_shapeInput, track, input.m_subInput.m_baseFreq, source);

        m_shape.WriteScopes(m_source.m_top);
        m_output = m_amp.Process(input.m_ampInput, shaped, input.m_subInput.m_baseFreq, encoders, track);
        m_amp.m_subScopeWriter.RecordStarts(m_amp.m_subTop);

        m_pan.Process(encoders, input.m_panInput, track);
        m_squiggleLFO[0].template Process<false>(encoders, input.m_squiggleLFOInput[0], clock, track);
        m_squiggleLFO[1].template Process<true>(encoders, input.m_squiggleLFOInput[1], clock, track);

        Vector recorded = m_recordingDecimator.Process(m_output);
        ++m_recordingSubSample;
        if (m_recordingSubSample == SampleTimer::x_oversample)
        {
            m_recordingSubSample = 0;
            for (size_t i = 0; i < Size; ++i)
            {
                m_recordingBufferWriter[i].Process(recorded[i]);
            }
        }

        return m_output;
    }
};

using SquiggleBoyTrack = SquiggleBoyTrackGeneric<3>;
