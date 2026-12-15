#pragma once

#include "SquiggleBoySource.hpp"
#include "SquiggleBoyTrack.hpp"
#include "VoiceMachineEnums.hpp"
#include "SmartGridOneEncoders.hpp"
#include "ButterworthFilter.hpp"
#include "QuadUtils.hpp"
#include "PhaseUtils.hpp"
#include "RandomLFO.hpp"
#include "AHD.hpp"
#include "BitCrush.hpp"
#include "Lissajous.hpp"
#include "QuadMixer.hpp"
#include "QuadDelaySend.hpp"
#include "QuadReverb.hpp"
#include "PolyXFader.hpp"
#include "GangedRandomLFO.hpp"
#include "ScopeWriter.hpp"
#include "RandomWaveTable.hpp"
#include "MultibandSaturator.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "SourceMixer.hpp"
#include "VCO.hpp"
#include "DeepVocoder.hpp"
#include "PartialMachine.hpp"
#include "Math.hpp"
#include "SampleTimer.hpp"
#include "StateSaver.hpp"
#include "AudioBuffer.hpp"
#include "RecordingBuffer.hpp"
#include "SquiggleBoyVoiceConfig.hpp"
#include "RecordingManager.hpp"
#include "Saturator.hpp"
#include "SnapshotUIState.hpp"
#include "Oversample.hpp"
#include "NormGen.hpp"
#include "TransferFunction.hpp"

#include <algorithm>
#include <cstring>
#include <type_traits>

struct SquiggleBoy
{
    static constexpr size_t x_numVoices = 9;
    static constexpr size_t x_numTracks = 3;
    static constexpr size_t x_voicesPerTrack = x_numVoices / x_numTracks;
    static constexpr size_t x_numGangedRandomLFOs = SquiggleBoyTrack::x_numGangedRandomLFOs;
    static constexpr size_t x_numQuadGangedRandomLFOs = SmartGridOneModulators::x_numQuadRandoms;

    static_assert(x_voicesPerTrack == 3, "tracks are trios");
    static_assert(x_numTracks == QuadMixerInternal::x_numTracks, "the mixer has one input per track");
    static_assert(x_voicesPerTrack == QuadMixerInternal::x_voicesPerTrack, "mixer tracks are trios");
    static_assert(SourceMixer::x_numSources == QuadMixerInternal::x_numExternalInputs, "the mixer has one external input per source");

    // Host-rate audio input is interpolated to the engine rate for the
    // source mixer. The mixer decimates the output to the host rate.
    //
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    using InputUpsampler = UpsamplerGeneric<float, SourceMixer::x_numPhysicalInputChannels, 8, x_oversample>;

    struct MixerInput : QuadMixerInternal::Input
    {
        ScopeWriterHolderGeneric<4> m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::NumScopes)];

        MixerInput()
        {
        }
    };

    SquiggleBoyWaveTableGenerator m_waveTableGenerator[2];

    SquiggleBoyTrack m_tracks[x_numTracks];
    GangedRandomLFO<4> m_quadGangedRandomLFO[x_numQuadGangedRandomLFOs];
    GangedRandomLFO<1> m_globalGangedRandomLFO[2];
    SquiggleLFOGeneric<4> m_quadSquiggleLFO[2];

    SourceMixer m_sourceMixer;
    SourceMixer::LiveInput m_sourceMixerState;

    DeepVocoder m_deepVocoder;

    PartialMachine m_partialMachine;

    QuadMixerInternal m_mixer;

    QuadDelaySend m_delay;
    QuadReverb m_reverb;


    QuadFloatWithStereoAndSub m_output;

    InputUpsampler m_inputUpsampler;
    size_t m_inputSubSample;

    SquiggleBoyVoiceConfig m_voiceConfig[x_numVoices];
    SquiggleBoyTrack::LiveInput m_trackState[x_numTracks];
    GangedRandomLFOInput m_gangedRandomLFOInput[x_numGangedRandomLFOs];
    GangedRandomLFOInput m_globalGangedRandomLFOInput[2];
    SquiggleLFOGeneric<4>::LiveInput m_quadSquiggleLFOInput[2];
    MixerInput m_mixerState;

    TheoryOfTime* m_theoryOfTime;

    PhaseUtils::SimpleOsc m_panPhase;

    double PanPhase() const
    {
        return m_panPhase.m_phase;
    }

    PhaseUtils::ZeroedExpParam m_masterVolume;
    RGen m_rGen;

    bool m_firstFrame;
    StateSaver* m_stateSaver;

    IoTaskThread* m_ioTaskThread;

    RecordingManager m_recordingManager;

    SquiggleBoy(SmartGridOneContext* context, StateSaver* stateSaver)
        : m_mixer(context)
        , m_stateSaver(stateSaver)
        , m_ioTaskThread(nullptr)
    {
        m_inputSubSample = 0;
        m_theoryOfTime = nullptr;

        for (size_t track = 0; track < x_numTracks; ++track)
        {
            m_tracks[track].m_source.RegisterConfig(*stateSaver, track);
            m_tracks[track].m_shape.RegisterConfig(*stateSaver, track);
            m_trackState[track].m_sourceInput.m_sourceMixer = &m_sourceMixer;
            m_trackState[track].m_gangedRandomLFOInput = m_gangedRandomLFOInput;
            for (size_t i = 0; i < x_voicesPerTrack; ++i)
            {
                m_trackState[track].m_voiceConfig[i] = &m_voiceConfig[track * x_voicesPerTrack + i];
            }
        }

        for (size_t random = 0; random < x_numGangedRandomLFOs; random += 2)
        {
            m_gangedRandomLFOInput[random] = GangedRandomLFOInput::Standard(12.0, 0.1f);
            m_gangedRandomLFOInput[random + 1] = GangedRandomLFOInput::Standard(24.0, 0.3f);
        }

        m_globalGangedRandomLFOInput[0] = GangedRandomLFOInput::Standard(8.0, 0.2f);
        m_globalGangedRandomLFOInput[1] = GangedRandomLFOInput::Standard(16.0, 0.1f);

        m_firstFrame = true;
    }

    const std::string& GetRecordingDirectory() const
    {
        return m_mixer.m_recordingDirectory;
    }

    bool IsRecording() const
    {
        return m_mixer.IsRecording();
    }

    StreamingRecorder::State GetRecordingState() const
    {
        return m_mixer.GetRecordingState();
    }

    StreamingRecorder::Error GetRecordingError() const
    {
        return m_mixer.GetRecordingError();
    }

    bool PrepareRecording()
    {
        return m_mixer.PrepareRecording(static_cast<uint32_t>(SampleTimer::x_hostSampleRate));
    }

    void ShutdownRecording()
    {
        m_mixer.ShutdownRecording();
    }

    bool StartRecording(JSON initialPatch)
    {
        return m_mixer.StartRecording(static_cast<uint32_t>(SampleTimer::x_hostSampleRate), initialPatch);
    }

    void SetRecordingDirectory(const std::string& directory)
    {
        m_mixer.m_recordingDirectory = directory;
    }

    template<class Clock>
    void ProcessQuadLFOs(const Clock& clock, const SmartGridOneEncoders& encoders, const QuadFloat& loopTicks)
    {
        for (auto& lfo : m_quadSquiggleLFOInput)
        {
            lfo.m_polyXFaderInput.m_trig = loopTicks;
        }

        m_quadSquiggleLFO[0].Process<false>(encoders, m_quadSquiggleLFOInput[0], clock, 0);
        m_quadSquiggleLFO[1].Process<true>(encoders, m_quadSquiggleLFOInput[1], clock, 0);
    }

    QuadFloat ProcessSends(SmartGridOneEncoders& encoders)
    {
        const auto delay = m_delay.ProcessWithLoopTicks(m_mixer.m_send[0], m_mixerState.m_return[0], encoders, *m_theoryOfTime);
        m_mixerState.m_return[0] = delay.m_sample;
        m_mixerState.m_return[1] = m_reverb.Process(encoders, m_mixer.m_send[1]);
        m_mixerState.m_return[2] = m_partialMachine.Process(m_mixer.m_send[2], PanPhase(), encoders);
        return delay.m_loopTicks;
    }

    void InitRandomWaveTables()
    {
        for (size_t i = 0; i < 2; ++i)
        {
            for (size_t j = 0; j < x_numTracks; ++j)
            {
                m_waveTableGenerator[i].Clear();
                m_waveTableGenerator[i].GenerateCompletely();
                m_waveTableGenerator[i].SetLeft(m_tracks[j].m_source.m_dualWaveShapingVCO, i);

                m_waveTableGenerator[i].Clear();
                m_waveTableGenerator[i].GenerateCompletely();
                m_waveTableGenerator[i].SetRight(m_tracks[j].m_source.m_dualWaveShapingVCO, i);

                m_waveTableGenerator[i].m_leftVisible[j] = true;
                m_waveTableGenerator[i].m_rightVisible[j] = false;
            }

            m_waveTableGenerator[i].Clear();
        }
    }

    void ProcessWaveTableGenerators()
    {
        for (size_t i = 0; i < 2; ++i)
        {
            m_waveTableGenerator[i].ProcessFrame();
            if (m_waveTableGenerator[i].IsReady())
            {
                for (size_t j = 0; j < x_numTracks; ++j)
                {
                    bool needRight = m_waveTableGenerator[i].m_rightVisible[j];
                    bool needLeft = m_waveTableGenerator[i].m_leftVisible[j];
                    for (size_t k = 0; k < x_voicesPerTrack; ++k)
                    {
                        if (m_tracks[j].m_source.m_dualWaveShapingVCO.MorphValue(i, k) < 1)
                        {
                            needLeft = false;
                            m_waveTableGenerator[i].m_leftVisible[j] = true;
                        }

                        if (m_tracks[j].m_source.m_dualWaveShapingVCO.MorphValue(i, k) > 0)
                        {
                            needRight = false;
                            m_waveTableGenerator[i].m_rightVisible[j] = true;
                        }
                    }

                    if (needRight)
                    {
                        INFO("New right wavetable for VCO %zu track %zu", i, j);
                        m_waveTableGenerator[i].SetRight(m_tracks[j].m_source.m_dualWaveShapingVCO, i);
                        m_waveTableGenerator[i].m_rightVisible[j] = false;
                        m_waveTableGenerator[i].Clear();
                        break;
                    }

                    if (needLeft)
                    {
                        INFO("New left wavetable for VCO %zu track %zu", i, j);
                        m_waveTableGenerator[i].SetLeft(m_tracks[j].m_source.m_dualWaveShapingVCO, i);
                        m_waveTableGenerator[i].m_leftVisible[j] = false;
                        m_waveTableGenerator[i].Clear();
                        break;
                    }
                }                
            }
        }
    }

    void ProcessFrame()
    {
        ProcessWaveTableGenerators();
    }

    // The host input holds for the x_oversample engine samples of its frame.
    //
    AudioInputBuffer UpsampleInputs(const AudioInputBuffer& hostInput)
    {
        if (m_inputSubSample == 0)
        {
            InputUpsampler::Vector lanes;
            for (size_t i = 0; i < SourceMixer::x_numPhysicalInputChannels; ++i)
            {
                lanes[i] = i < hostInput.m_numInputs ? hostInput.m_input[i] : 0.0f;
            }

            m_inputUpsampler.Push(lanes);
        }

        ++m_inputSubSample;
        if (m_inputSubSample == x_oversample)
        {
            m_inputSubSample = 0;
        }

        InputUpsampler::Vector lanes = m_inputUpsampler.Process();
        AudioInputBuffer result;
        result.m_numInputs = std::min(hostInput.m_numInputs, SourceMixer::x_numPhysicalInputChannels);
        for (size_t i = 0; i < result.m_numInputs; ++i)
        {
            result.m_input[i] = lanes[i];
        }

        return result;
    }

    void ProcessSample(const AudioInputBuffer& audioInputBuffer, bool transportRunning, SmartGridOneEncoders& encoders)
    {
        ProcessSample(audioInputBuffer, transportRunning, encoders,
            PolyXFaderInternal::MakeClockInput(*m_theoryOfTime, PhaseDomain::Modulated));
    }

    template<class Clock>
    void ProcessSample(const AudioInputBuffer& audioInputBuffer, bool transportRunning,
        SmartGridOneEncoders& encoders, const Clock& lfoClock)
    {
        m_sourceMixerState.SetInputs(UpsampleInputs(audioInputBuffer));

        if (m_firstFrame)
        {
            m_firstFrame = false;
            InitRandomWaveTables();
        }

        m_panPhase.Process();

        for (size_t j = 0; j < x_numQuadGangedRandomLFOs; ++j)
        {
            m_quadGangedRandomLFO[j].Process(SampleTimer::x_samplePeriod, m_gangedRandomLFOInput[j]);
        }

        m_globalGangedRandomLFO[0].Process(SampleTimer::x_samplePeriod, m_globalGangedRandomLFOInput[0]);
        m_globalGangedRandomLFO[1].Process(SampleTimer::x_samplePeriod, m_globalGangedRandomLFOInput[1]);

        m_sourceMixer.Process(m_sourceMixerState, encoders);

        for (size_t track = 0; track < x_numTracks; ++track)
        {
            SquiggleBoyTrack& squiggleBoyTrack = m_tracks[track];
            m_trackState[track].m_panInput.m_input = static_cast<float>(PanPhase());

            QuadMixerInternal::TrackInput& mixerTrack = m_mixerState.m_tracks[track];
            mixerTrack.m_input = squiggleBoyTrack.Processs(m_trackState[track], lfoClock, encoders, track);
            mixerTrack.m_sub = squiggleBoyTrack.m_amp.m_subOut;
            const auto& pan = squiggleBoyTrack.m_pan.Position();
            mixerTrack.m_x = pan.m_x;
            mixerTrack.m_y = pan.m_y;
        }

        const auto feed = m_sourceMixer.ReadVocoderFeed(m_sourceMixerState);
        m_deepVocoder.Process(feed.m_signal, feed.m_enabled, encoders);

        for (size_t i = 0; i < SourceMixer::x_numSources; ++i)
        {
            const auto position = m_sourceMixerState.m_sources[i].m_monitorPosition;
            const auto pan = SourceMixer::MonitorPan(position);
            QuadMixerInternal::ExternalInput& external = m_mixerState.m_externals[i];
            external.m_input = StereoFloat(m_sourceMixer.m_sources[i].m_output[0], 0.0f);
            external.m_monitor = position != SourceMixer::MonitorPosition::Muted;
            external.m_x = StereoFloat::Splat(pan.m_x);
            external.m_y = StereoFloat::Splat(pan.m_y);
        }

        m_mixer.ProcessInputs(m_mixerState);
        if (m_mixer.m_recordingFrameActive && m_theoryOfTime != nullptr)
        {
            m_mixer.m_recorder->SubmitParameter(0, m_theoryOfTime->CurrentSample().m_unmodulatedPhase);
            m_mixer.m_recorder->SubmitTransport(transportRunning);
        }


        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Dry)].Write(m_mixer.m_dryOutput);
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Sub)].Write(m_mixer.m_subOutput);

        const auto loopTicks = ProcessSends(encoders);

        m_output = m_mixer.ProcessReturns(m_mixerState, encoders);
        ProcessQuadLFOs(lfoClock, encoders, loopTicks);

        WriteQuadScopes();
        
        // Apply master volume with exponential curve for proper gain response
        //
        float masterVolumeGain = m_masterVolume.m_expParam;
        m_output.m_output = m_output.m_output * masterVolumeGain;
        m_output.m_stereoOutput = m_output.m_stereoOutput * masterVolumeGain;
        m_output.m_sub = m_output.m_sub * masterVolumeGain;
    }

    void WriteQuadScopes()
    {
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Delay)].Write(m_mixer.m_returnOutput[0]);
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Reverb)].Write(m_mixer.m_returnOutput[1]);
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::PartialMachine)].Write(m_mixer.m_returnOutput[2]);
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Master)].Write(m_mixer.m_engineOutput.m_output);
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Stereo)].Write(
            m_mixer.m_engineOutput.m_stereoOutput.CombineToQuad(m_mixer.m_quadToStereoMixdown.m_output));
    }
};

struct SquiggleBoyWithEncoderBank : SquiggleBoy
{
    using BankMode = SmartGridOneEncoders::BankMode;
    using Bank = SmartGridOneEncoders::Bank;
    using Param = SmartGridOneEncoders::Param;

    static constexpr size_t x_numFaders = 16;

    SmartGridOneEncoders m_encoders;
    BitSet16 m_selectedGesture;
    SmartGridOneContext* m_context;

    struct UIState
    {
        enum class VisualDisplayMode
        {
            Voice,
            Filter,
            PanAndMelody,
            Control,
            Delay,
            Reverb,
            QuadMaster,
            StereoMaster,
            SourceMixer,
            FXMatrix,
            Sub
        };

        struct VoiceFilterUIState : TrioSquiggleBoyShape::UIState
        {
            using TrioSquiggleBoyShape::UIState::UIState;

            std::atomic<VoiceMachine::FilterMachine> m_filterMachine{VoiceMachine::FilterMachine::NaiveReuppingLadder};
        };

        struct VoiceSourceUIState
        {
            std::atomic<SquiggleBoyTrack::VoiceConfig::SourceMachine> m_sourceMachine;

            VoiceSourceUIState()
                : m_sourceMachine(SquiggleBoyTrack::VoiceConfig::SourceMachine::DualWaveShapingVCO)
            {
            }
        };

        std::atomic<VisualDisplayMode> m_visualDisplayMode = VisualDisplayMode::Voice;
        std::atomic<StreamingRecorder::State> m_recordingState = StreamingRecorder::State::Idle;
        std::atomic<StreamingRecorder::Error> m_recordingError = StreamingRecorder::Error::None;

        EncoderBankUIState m_encoderBankUIState;
        ModulationMatrixUIState m_modulationMatrixUIState;
        ScopeWriterGeneric<3, 3 * static_cast<size_t>(SmartGridOne::VoiceScopes::NumScopes)> m_voiceScopeWriter;
        ScopeWriterGeneric<4, static_cast<size_t>(SmartGridOne::QuadScopes::NumScopes)> m_quadScopeWriter;
        ScopeWriterGeneric<1, static_cast<size_t>(SmartGridOne::MonoScopes::NumScopes)> m_monoScopeWriter;
        std::atomic<size_t> m_firstScopeSample{0};

        GangedRandomLFOUIState<x_voicesPerTrack>
            m_gangedRandomLFOUIState[x_numGangedRandomLFOs][x_numTracks];
        GangedRandomLFOUIState<4> m_quadGangedRandomLFOUIState[x_numQuadGangedRandomLFOs];
        GangedRandomLFOUIState<1> m_globalGangedRandomLFOUIState[2];

        std::atomic<size_t> m_activeTrack = 0;

        VoiceFilterUIState m_voiceFilterUIState[x_numTracks];
        TrioPhysicalModelingSource::UIState m_physicalModelingUIState[x_numTracks];
        VoiceSourceUIState m_voiceSourceUIState[x_numVoices];

        std::atomic<float> m_xPos[x_numVoices];
        std::atomic<float> m_yPos[x_numVoices];

        TrioMeterReader m_trackMeterReader[x_numTracks];
        TrioMeterReader m_subMeterReader[x_numTracks];
        StereoMeterReader m_externalMeterReader[SourceMixer::x_numSources];
        QuadMeterReader m_returnMeterReader[QuadMixerInternal::x_numSends];
        QuadMeterReader m_quadMasterMeterReader;
        StereoMeterReader m_stereoMasterMeterReader;

        MultibandSaturator<4, 2>::UIState m_stereoMasteringChainUIState;

        QuadDelayUIState m_delayUIState;
        QuadReverb::UIState m_reverbUIState;
        PartialMachine::UIState m_partialMachineUIState;

        SourceMixer::UIState m_sourceMixerUIState;
        DeepVocoder::UIState m_deepVocoderUIState;


        void ReadMeters()
        {
            for (size_t i = 0; i < x_numTracks; ++i)
            {
                m_trackMeterReader[i].Process();
                m_subMeterReader[i].Process();
            }

            for (size_t i = 0; i < SourceMixer::x_numSources; ++i)
            {
                m_externalMeterReader[i].Process();
            }

            for (size_t i = 0; i < QuadMixerInternal::x_numSends; ++i)
            {
                m_returnMeterReader[i].Process();
            }

            m_quadMasterMeterReader.Process();
            m_stereoMasterMeterReader.Process();
        }

        void SetMeterReaders(QuadMixerInternal* mixer)
        {
            for (size_t i = 0; i < x_numTracks; ++i)
            {
                m_trackMeterReader[i].SetMeter(&mixer->m_trackMeters[i]);
                m_subMeterReader[i].SetMeter(&mixer->m_subMeters[i]);
            }

            for (size_t i = 0; i < SourceMixer::x_numSources; ++i)
            {
                m_externalMeterReader[i].SetMeter(&mixer->m_externalMeters[i]);
            }

            for (size_t i = 0; i < QuadMixerInternal::x_numSends; ++i)
            {
                m_returnMeterReader[i].SetMeter(&mixer->m_returnMeters[i]);
            }

            m_quadMasterMeterReader.SetMeter(&mixer->m_masterMeter);
            m_stereoMasterMeterReader.SetMeter(&mixer->m_stereoMeter);

            mixer->m_masterChain.m_stereoMasteringChain.m_saturator.SetupUIState(&m_stereoMasteringChainUIState);
        }


        void SetPos(size_t i, float x, float y)
        {
            m_xPos[i].store(x);
            m_yPos[i].store(y);
        }

        std::pair<float, float> GetPos(size_t i)
        {
            return std::make_pair(m_xPos[i].load(), m_yPos[i].load());
        }

        UIState()
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_xPos[i] = 0;
                m_yPos[i] = 0;
            }
        }

        void AdvanceScopeIndices()
        {
            if (m_voiceScopeWriter.m_index == 0)
            {
                m_firstScopeSample.store(SampleTimer::GetSample());
            }

            m_voiceScopeWriter.AdvanceIndex();
            m_quadScopeWriter.AdvanceIndex();
            m_monoScopeWriter.AdvanceIndex();
            m_delayUIState.m_scopeWriter.AdvanceIndex();
        }

        void AcceptScopeSamples()
        {
            size_t voiceEnd = m_voiceScopeWriter.m_publishedIndex.load();
            size_t quadEnd = m_quadScopeWriter.m_publishedIndex.load();
            size_t monoEnd = m_monoScopeWriter.m_publishedIndex.load();
            m_voiceScopeWriter.AcceptSamples(voiceEnd);
            m_quadScopeWriter.AcceptSamples(quadEnd);
            m_monoScopeWriter.AcceptSamples(monoEnd);
            m_delayUIState.m_scopeWriter.AcceptSamples();
        }

    };

    void SetupScopeWriters(UIState* uiState)
    {
        if (m_theoryOfTime)
        {
            m_delay.SetupScopeWriter(&uiState->m_delayUIState, m_theoryOfTime->ModulatedInverse());
            const auto* inverse = &m_theoryOfTime->ModulatedInverse();
            for (auto scope : {SmartGridOne::VoiceScopes::LFO1, SmartGridOne::VoiceScopes::LFO2,
                SmartGridOne::VoiceScopes::ModulationEnvelope, SmartGridOne::VoiceScopes::AmpEnvelope})
            {
                for (size_t track = 0; track < x_numTracks; ++track)
                {
                    uiState->m_voiceScopeWriter.SetTimeWarp(SmartGridOne::VoiceScopeIndex(static_cast<size_t>(scope), track), inverse);
                }
            }

            for (auto scope : {SmartGridOne::QuadScopes::QuadLFO1, SmartGridOne::QuadScopes::QuadLFO2})
            {
                uiState->m_quadScopeWriter.SetTimeWarp(static_cast<size_t>(scope), inverse);
            }
        }

        m_quadSquiggleLFO[0].m_scopeWriter = ScopeWriterHolderGeneric<4>(
            &uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::QuadLFO1));
        m_quadSquiggleLFO[1].m_scopeWriter = ScopeWriterHolderGeneric<4>(
            &uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::QuadLFO2));

        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Delay)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Delay));
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Reverb)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Reverb));
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Master)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Master));
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Dry)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Dry));
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Sub)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Sub));
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::Stereo)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::Stereo));
        m_mixerState.m_scopeWriter[static_cast<size_t>(SmartGridOne::QuadScopes::PartialMachine)] = ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::PartialMachine));

#define F(tap, envelope, audio) \
        m_mixer.m_envelopeFollowers[static_cast<size_t>(MixerModulationTap::tap)].m_audioScopeWriter = \
            ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::audio)); \
        m_mixer.m_envelopeFollowers[static_cast<size_t>(MixerModulationTap::tap)].m_envelopeScopeWriter = \
            ScopeWriterHolderGeneric<4>(&uiState->m_quadScopeWriter, static_cast<size_t>(SmartGridOne::QuadScopes::envelope));
#include "ForEachMixerModulationTap.hpp"
#undef F

        m_partialMachine.SetupAudioScopeWriter(&uiState->m_monoScopeWriter);

        m_sourceMixer.SetupScopeWriters(&uiState->m_quadScopeWriter);
        
        for (size_t track = 0; track < x_numTracks; ++track)
        {
            m_tracks[track].SetupAudioScopeWriters(&uiState->m_voiceScopeWriter, track);
            m_tracks[track].SetupControlScopeWriters(&uiState->m_voiceScopeWriter, track);
        }
    }

    SampledSnapshotWriter<TrioSquiggleBoyShape::UIState> m_filterSamplers[x_numTracks];
    SampledSnapshotWriter<TrioPhysicalModelingSource::UIState> m_sourceSamplers[x_numTracks];

    void PopulateUIStateSample()
    {
        if (!SampleTimer::IsHostFrame())
        {
            return;
        }

        for (size_t track = 0; track < x_numTracks; ++track)
        {
            auto filter = m_voiceConfig[track * x_voicesPerTrack].m_filterMachine;
            auto source = m_voiceConfig[track * x_voicesPerTrack].m_sourceMachine;
            m_filterSamplers[track].SetSource(static_cast<size_t>(filter));
            m_sourceSamplers[track].SetSource(static_cast<size_t>(source));
            m_tracks[track].m_shape.PopulateUIStateSample(m_filterSamplers[track], filter);
            if (source == VoiceMachine::SourceMachine::PhysicalModeling)
            {
                m_tracks[track].m_source.m_physicalModeling.PopulateUIStateSample(m_sourceSamplers[track]);
            }
        }

        m_delay.PopulateUIStateSample();
        m_reverb.PopulateUIStateSample();
    }

    void SetupUIState(UIState* uiState)
    {
        for (size_t track = 0; track < x_numTracks; ++track)
        {
            m_filterSamplers[track].Bind(&uiState->m_voiceFilterUIState[track]);
            m_sourceSamplers[track].Bind(&uiState->m_physicalModelingUIState[track]);
        }

        m_delay.SetupResponseUIState(&uiState->m_delayUIState);
        m_reverb.SetupResponseUIState(&uiState->m_reverbUIState);

        for (size_t random = 0; random < x_numGangedRandomLFOs; ++random)
        {
            for (size_t track = 0; track < x_numTracks; ++track)
            {
                m_tracks[track].m_gangedRandomLFO[random].m_history =
                    &uiState->m_gangedRandomLFOUIState[random][track].m_history;
            }
        }

        for (size_t random = 0; random < x_numQuadGangedRandomLFOs; ++random)
        {
            m_quadGangedRandomLFO[random].m_history =
                &uiState->m_quadGangedRandomLFOUIState[random].m_history;
        }

        for (size_t random = 0; random < 2; ++random)
        {
            m_globalGangedRandomLFO[random].m_history =
                &uiState->m_globalGangedRandomLFOUIState[random].m_history;
        }

        uiState->SetMeterReaders(&m_mixer);
        m_sourceMixer.SetupUIState(&uiState->m_sourceMixerUIState);
        SetupScopeWriters(uiState);
    }

    struct Input
    {
        float m_sheafyModulators[x_numVoices][3];

        float m_faders[x_numFaders];
        PhaseUtils::ExpParam m_masterTune;
        bool m_transportRunning = false;

        float GetGainFader(size_t i)
        {
            return m_faders[5 + i / x_numTracks];
        }

        Input()
            : m_masterTune(SampleTimer::HzToCycPerSamp(Tuning::x_minMasterTuneHz),
                SampleTimer::HzToCycPerSamp(Tuning::x_maxMasterTuneHz))
        {
            m_masterTune.Update(Tuning::x_defaultMasterTune);
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_sheafyModulators[i][0] = 0;
                m_sheafyModulators[i][1] = 0;
                m_sheafyModulators[i][2] = 0;
            }

            for (size_t i = 0; i < x_numFaders; ++i)
            {
                m_faders[i] = 0;
            }

        }
    };

    void SelectGesture(int gesture, bool select)
    {
        if (gesture == -1)
        {
            m_selectedGesture.Clear();
        }
        else
        {
            m_selectedGesture.Set(gesture, select);
        }

        m_encoders.SelectGesture(m_selectedGesture);
    }

    SmartGrid::Color GetSelectorColor(Bank bank)
    {
        return m_encoders.GetSelectorColor(bank);
    }

    SmartGrid::Color GetBankColor(Bank bank)
    {
        return m_encoders.GetBankColor(bank);
    }

    void CopyToScene(int scene)
    {
        m_encoders.CopyToScene(scene);
    }

    void SelectEncoderBank(Bank bank)
    {
        if (m_context->m_sceneManager.m_shift)
        {
            ResetBank(bank);
        }
        else
        {
            m_encoders.SelectBank(bank);
        }
    }

    bool AreVoiceEncodersActive()
    {
        return m_encoders.IsVoiceBankSelected();
    }

    struct SelectorCell : SmartGrid::Cell
    {
        SquiggleBoyWithEncoderBank* m_owner;
        Bank m_bank;
        
        SelectorCell(SquiggleBoyWithEncoderBank* owner, Bank bank)
            : m_owner(owner)
            , m_bank(bank)
        {
        }

        virtual SmartGrid::Color GetColor() override
        {
            return m_owner->GetSelectorColor(m_bank);
        }

        virtual void OnPress(uint8_t velocity) override
        {
            m_owner->SelectEncoderBank(m_bank);
        }
    };

    void Config(Input& input)
    {
        for (size_t track = 0; track < x_numTracks; ++track)
        {

            for (size_t i = 0; i < x_voicesPerTrack; ++i)
            {
                size_t voice = track * x_voicesPerTrack + i;
                m_tracks[track].m_recordingBuffer[i].m_theoryOfTime = m_theoryOfTime;
                m_recordingManager.m_voiceRecordingBuffers[voice] = &m_tracks[track].m_recordingBuffer[i];
                m_recordingManager.m_voiceBufferWriters[voice] = &m_tracks[track].m_recordingBufferWriter[i];
                m_recordingManager.m_voiceConfig[voice] = &m_voiceConfig[voice];
            }
        }

        m_recordingManager.m_ioTaskThread = m_ioTaskThread;

    }

    SquiggleBoyWithEncoderBank(SmartGridOneContext* context, StateSaver* stateSaver)
        : SquiggleBoy(context, stateSaver)
        , m_encoders(context)
        , m_context(context)
    {
    }

    void SetTrack(size_t track)
    {
        UpdateEncodersForMachine(track);
        m_encoders.SetTrack(track);
    }

    void UpdateEncodersForMachine(size_t track)
    {
        size_t voiceIx = track * x_voicesPerTrack;
        m_encoders.UpdateEncodersForMachine(
            m_voiceConfig[voiceIx].m_sourceMachine,
            m_voiceConfig[voiceIx].m_filterMachine,
            track);
    }

    void UpdateEncodersForMachine()
    {
        UpdateEncodersForMachine(static_cast<size_t>(m_encoders.GetCurrentTrack()));
    }

    void ResetBank(Bank bank)
    {
        m_encoders.ResetBank(bank);
    }

    void SetVoiceModulators(Input& input, bool beginHostFrame)
    {
        using SmartGridOneModulators::GetSource;
        auto& modulatorManager = m_encoders.GetModulatorManager();
        for (size_t track = 0; track < x_numTracks; ++track)
        {
            SquiggleBoyTrack& squiggleBoyTrack = m_tracks[track];
            for (size_t trackVoice = 0; trackVoice < x_voicesPerTrack; ++trackVoice)
            {
                size_t voice = track * x_voicesPerTrack + trackVoice;
                modulatorManager.Set(GetSource(VoiceModulator::SourceMod1, track), trackVoice, squiggleBoyTrack.m_source.m_modOut[0][trackVoice]);
                modulatorManager.Set(GetSource(VoiceModulator::SourceMod2, track), trackVoice, squiggleBoyTrack.m_source.m_modOut[1][trackVoice]);
                modulatorManager.Set(GetSource(VoiceModulator::Sub, track), trackVoice, 0.5f + 0.5f * squiggleBoyTrack.m_amp.m_subModOut[trackVoice]);
                modulatorManager.Set(GetSource(VoiceModulator::Voice, track), trackVoice, 0.5f + 0.5f * squiggleBoyTrack.m_amp.m_voiceModOut[trackVoice]);
                for (size_t j = 0; j < x_numGangedRandomLFOs; ++j)
                {
                    modulatorManager.Set(GetSource(SmartGridOneModulators::GetVoiceRandom(j), track), trackVoice, squiggleBoyTrack.m_gangedRandomLFO[j].Output(trackVoice));
                }

                const auto& modulationAHD = squiggleBoyTrack.m_amp.m_modulationAHD.Observation(trackVoice);
                const auto& ampAHD = squiggleBoyTrack.m_amp.m_ahd.Observation(trackVoice);
                modulatorManager.Set(GetSource(VoiceModulator::ModulationEnvelope, track), trackVoice,
                    squiggleBoyTrack.m_amp.m_modulationAHD.RawOutput(trackVoice));
                modulatorManager.Set(GetSource(VoiceModulator::AmpEnvelope, track), trackVoice,
                    squiggleBoyTrack.m_amp.m_ahd.RawOutput(trackVoice));
                modulatorManager.SetAmplitude(GetSource(VoiceModulator::ModulationEnvelope, track), trackVoice, modulationAHD.m_amplitude);
                modulatorManager.SetAmplitude(GetSource(VoiceModulator::AmpEnvelope, track), trackVoice, ampAHD.m_amplitude);

                modulatorManager.Set(GetSource(VoiceModulator::LFO1, track), trackVoice, squiggleBoyTrack.m_squiggleLFO[0].Raw()[trackVoice]);
                modulatorManager.Set(GetSource(VoiceModulator::LFO2, track), trackVoice, squiggleBoyTrack.m_squiggleLFO[1].Raw()[trackVoice]);
                modulatorManager.SetAmplitude(GetSource(VoiceModulator::LFO1, track), trackVoice, squiggleBoyTrack.m_squiggleLFO[0].Amplitude()[trackVoice]);
                modulatorManager.SetAmplitude(GetSource(VoiceModulator::LFO2, track), trackVoice, squiggleBoyTrack.m_squiggleLFO[1].Amplitude()[trackVoice]);

                modulatorManager.Set(GetSource(VoiceModulator::Sheaf1, track), trackVoice, input.m_sheafyModulators[voice][0]);
                modulatorManager.Set(GetSource(VoiceModulator::Sheaf2, track), trackVoice, input.m_sheafyModulators[voice][1]);
                modulatorManager.Set(GetSource(VoiceModulator::Sheaf3, track), trackVoice, input.m_sheafyModulators[voice][2]);

                modulatorManager.Set(GetSource(VoiceModulator::Spread, track), trackVoice, static_cast<float>(trackVoice) / (x_voicesPerTrack - 1));

                if (beginHostFrame)
                {
                    modulatorManager.Set(GetSource(VoiceModulator::Noise, track), trackVoice, m_rGen.UniGen());
                }
            }
        }
    }

    void SetQuadModulators(bool beginHostFrame)
    {
        using SmartGridOneModulators::GetSource;
        auto& modulatorManager = m_encoders.GetModulatorManager();
    
#define F(tap, envelope, audio) \
        modulatorManager.Set(GetSource(QuadModulator::envelope), m_mixer.m_envelopeFollowers[static_cast<size_t>(MixerModulationTap::tap)].m_envelope); \
        modulatorManager.Set(GetSource(QuadModulator::audio), m_mixer.m_envelopeFollowers[static_cast<size_t>(MixerModulationTap::tap)].m_audio * 0.5f + 0.5f);
#include "ForEachMixerModulationTap.hpp"
#undef F

        for (size_t i = 0; i < 4; ++i)
        {
            for (size_t random = 0; random < x_numQuadGangedRandomLFOs; ++random)
            {
                modulatorManager.Set(GetSource(SmartGridOneModulators::GetQuadRandom(random)), i, m_quadGangedRandomLFO[random].Output(i));
            }


            modulatorManager.Set(GetSource(QuadModulator::LFO1), i, m_quadSquiggleLFO[0].Raw()[i]);
            modulatorManager.Set(GetSource(QuadModulator::LFO2), i, m_quadSquiggleLFO[1].Raw()[i]);
            modulatorManager.SetAmplitude(GetSource(QuadModulator::LFO1), i, m_quadSquiggleLFO[0].Amplitude()[i]);
            modulatorManager.SetAmplitude(GetSource(QuadModulator::LFO2), i, m_quadSquiggleLFO[1].Amplitude()[i]);

            modulatorManager.Set(GetSource(QuadModulator::Spread), i, static_cast<float>(i % 4) / 3);

            if (beginHostFrame)
            {
                modulatorManager.Set(GetSource(QuadModulator::Noise), i, m_rGen.UniGen());
            }
        }
    }

    void SetGlobalModulators(bool beginHostFrame)
    {
        using SmartGridOneModulators::GetSource;
        auto& modulatorManager = m_encoders.GetModulatorManager();

        modulatorManager.Set(GetSource(GlobalModulator::Random1), 0, m_globalGangedRandomLFO[0].Output(0));
        modulatorManager.Set(GetSource(GlobalModulator::Random2), 0, m_globalGangedRandomLFO[1].Output(0));

        if (beginHostFrame)
        {
            modulatorManager.Set(GetSource(GlobalModulator::Noise), 0, m_rGen.UniGen());
        }
    }

    void PrepareMixAndTracks(Input& input)
    {
        for (size_t track = 0; track < x_numTracks; ++track)
        {
            const SquiggleBoyTrack::Vector targetFreq(
                m_deepVocoder.BaseFrequencies().data() + track * x_voicesPerTrack);
            m_tracks[track].PrepareTrackInputs(
                m_encoders,
                m_trackState[track],
                track,
                targetFreq,
                SquiggleBoyTrack::Vector::Splat(input.GetGainFader(track * x_voicesPerTrack)));
        }

        for (size_t track = 0; track < x_numTracks; ++track)
        {
            QuadMixerInternal::TrackInput& mixerTrack = m_mixerState.m_tracks[track];
            mixerTrack.m_gain.Update(m_encoders.GetValue<Param::AmpGain>(track));
            mixerTrack.m_sendGain[0].Update(m_encoders.GetValue<Param::DelaySend>(track));
            mixerTrack.m_sendGain[1].Update(m_encoders.GetValue<Param::ReverbSend>(track));
            mixerTrack.m_sendGain[2].Update(m_encoders.GetValue<Param::PartialMachineSend>(track));
        }

        m_mixerState.m_returnSendGain[0][1].Update(m_encoders.GetValue<Param::DelayReverbSend>()[0]);
        m_mixerState.m_returnSendGain[0][2].Update(m_encoders.GetValue<Param::DelayPartialMachineSend>()[0]);
        m_mixerState.m_returnGain[0].Update(m_encoders.GetValue<Param::DelayReturn>()[0]);
        m_mixerState.m_returnSendGain[1][0].Update(m_encoders.GetValue<Param::ReverbDelaySend>()[0]);
        m_mixerState.m_returnSendGain[1][2].Update(m_encoders.GetValue<Param::ReverbPartialMachineSend>()[0]);
        m_mixerState.m_returnGain[1].Update(m_encoders.GetValue<Param::ReverbReturn>()[0]);
        m_mixerState.m_returnSendGain[2][0].Update(m_encoders.GetValue<Param::PartialMachineDelaySend>()[0]);
        m_mixerState.m_returnSendGain[2][1].Update(m_encoders.GetValue<Param::PartialMachineReverbSend>()[0]);
        m_mixerState.m_returnGain[2].Update(m_encoders.GetValue<Param::PartialMachineVolume>()[0]);
        m_masterVolume.Update(m_encoders.GetValue<Param::MasterVolume>()[0]);
    }

    JSON ToJSON(JsonArena& a)
    {
        return m_encoders.ToJSON(a);
    }

    void FromJSON(JSON rootJ)
    {
        m_encoders.FromJSON(rootJ);
    }

    void RevertToDefault(bool allScenes, bool allTracks)
    {
        std::ignore = allTracks;
        m_encoders.RevertToDefault(allScenes);
    }

    void ClearGesture(int gesture)
    {
        m_encoders.ClearGesture(gesture);
    }

    BitSet16 GetGesturesAffectingBankForTrack(Bank bank, size_t track)
    {
        BankMode mode = m_encoders.GetModeForBank(bank);
        size_t effectiveTrack = SmartGridOneEncoders::IsVoiceMode(mode) ? track : 0;
        return m_encoders.GetGesturesAffectingBankForTrack(bank, effectiveTrack);
    }

    bool IsGestureAffectingBank(int gesture, Bank bank, size_t track)
    {
        BankMode mode = m_encoders.GetModeForBank(bank);
        size_t effectiveTrack = SmartGridOneEncoders::IsVoiceMode(mode) ? track : 0;
        return m_encoders.IsGestureAffectingBank(gesture, bank, effectiveTrack);
    }

    bool IsGestureAffectingAnyBank(int gesture)
    {
        return m_encoders.IsGestureAffecting(gesture);
    }

    SmartGrid::Color GetGestureColor(int gesture)
    {
        SmartGrid::Color result = m_encoders.GetGestureColor(gesture);
        if (result == SmartGrid::Color::Off)
        {
            return SmartGrid::Color::Grey.Dim();
        }

        return result;
    }

    void Apply(SmartGrid::MessageIn msg)
    {
        m_encoders.Apply(msg);
    }

    void PopulateUIState(UIState* uiState)
    {
        uiState->m_recordingState.store(GetRecordingState());
        uiState->m_recordingError.store(GetRecordingError());
        SmartGridOneModulators::SourceMachines machines;
        for (size_t trio = 0; trio < x_numTracks; ++trio)
        {
            machines[trio] = m_voiceConfig[trio * x_voicesPerTrack].m_sourceMachine;
        }

        m_encoders.PopulateUIState(&uiState->m_encoderBankUIState, machines);
        m_encoders.PopulateModulationMatrixUIState(&uiState->m_modulationMatrixUIState);
        uiState->m_activeTrack.store(m_encoders.GetCurrentTrack());

        for (size_t random = 0; random < x_numGangedRandomLFOs; ++random)
        {
            for (size_t track = 0; track < x_numTracks; ++track)
            {
                m_tracks[track].m_gangedRandomLFO[random].PopulateUIState(
                    &uiState->m_gangedRandomLFOUIState[random][track]);
            }
        }

        for (size_t random = 0; random < x_numQuadGangedRandomLFOs; ++random)
        {
            m_quadGangedRandomLFO[random].PopulateUIState(
                &uiState->m_quadGangedRandomLFOUIState[random]);
        }

        for (size_t random = 0; random < 2; ++random)
        {
            m_globalGangedRandomLFO[random].PopulateUIState(
                &uiState->m_globalGangedRandomLFOUIState[random]);
        }

        if (m_theoryOfTime)
        {
            for (auto& track : m_tracks)
            {
                for (auto& lfo : track.m_squiggleLFO)
                {
                    lfo.PopulateScopeState(*m_theoryOfTime);
                }
            }

            for (auto& lfo : m_quadSquiggleLFO)
            {
                lfo.PopulateScopeState(*m_theoryOfTime);
            }

            const double origin = m_theoryOfTime->GetPhaseClock(PhaseDomain::Modulated).m_transportOrigin;
            for (size_t channel = 0; channel < 4; ++channel)
            {
                double period = m_delay.HeadOutput().m_loopPeriod[channel];
                uiState->m_delayUIState.m_scopeWriter.SetPeriodic(0, channel, {origin, period});
            }
        }

        uiState->m_voiceScopeWriter.Publish();
        uiState->m_quadScopeWriter.Publish();
        uiState->m_monoScopeWriter.Publish();

        uiState->ReadMeters();

        for (size_t track = 0; track < x_numTracks; ++track)
        {
            SquiggleBoyTrack& squiggleBoyTrack = m_tracks[track];
            const auto pan = squiggleBoyTrack.m_pan.MakeSnapshot();
            for (size_t i = 0; i < x_voicesPerTrack; ++i)
            {
                size_t voice = track * x_voicesPerTrack + i;
                uiState->SetPos(voice, pan.m_x[i], pan.m_y[i]);
                uiState->m_voiceFilterUIState[track].m_filterMachine.store(m_voiceConfig[track * x_voicesPerTrack].m_filterMachine);
                uiState->m_voiceSourceUIState[voice].m_sourceMachine.store(m_voiceConfig[voice].m_sourceMachine);
            }
        }

        uiState->m_stereoMasteringChainUIState.Process();
        m_delay.PopulateUIState(&uiState->m_delayUIState);
        m_partialMachine.PopulateUIState(uiState->m_partialMachineUIState, PanPhase());

        m_deepVocoder.PopulateUIState(&uiState->m_deepVocoderUIState);

        Bank selectedBank = SmartGridOneEncoders::BankForTrio(m_encoders.m_selectedBank, 0);
        switch (selectedBank)
        {
            case Bank::Source:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Voice);
                break;
            }
            case Bank::Shape:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Filter);
                break;
            }
            case Bank::FXMatrix:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::FXMatrix);
                break;
            }
            case Bank::Sub:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Sub);
                break;
            }
            case Bank::PanningAndSequencing:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::PanAndMelody);
                break;
            }
            case Bank::VoiceLFOs:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Control);
                break;
            }
            case Bank::Delay:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Delay);
                break;
            }
            case Bank::Reverb:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Reverb);
                break;
            }
            case Bank::PartialMachine:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::QuadMaster);
                break;
            }
            case Bank::QuadLFOs:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Control);
                break;
            }
            case Bank::TheoryOfTime:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::QuadMaster);
                break;
            }
            case Bank::Mastering:
            case Bank::Inputs:
            case Bank::DeepVocoder:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::StereoMaster);
                break;
            }
            default:
            {
                uiState->m_visualDisplayMode.store(UIState::VisualDisplayMode::Voice);
                break;
            }
        }
    }

    void PrepareEncoders(Input& input, size_t framePosition)
    {
        const bool beginHostFrame = framePosition == 0;
        SetVoiceModulators(input, beginHostFrame);
        SetGlobalModulators(beginHostFrame);
        SetQuadModulators(beginHostFrame);
        if (beginHostFrame)
        {
            m_encoders.GetModulatorManager().SetGestureWeights(input.m_faders);
        }

        m_encoders.Process(framePosition);
        input.m_masterTune.Update(m_encoders.GetValue<Param::MasterTune>()[0]);
    }

    void ProcessSample(Input& input, float deltaT, const AudioInputBuffer& audioInputBuffer)
    {
        PrepareEncoders(input, SampleTimer::GetHostFramePosition());
        ProcessPreparedSample(input, audioInputBuffer);
    }

    void ProcessPreparedSample(Input& input, const AudioInputBuffer& audioInputBuffer)
    {
        ProcessPreparedSample(input, audioInputBuffer,
            PolyXFaderInternal::MakeClockInput(*m_theoryOfTime, PhaseDomain::Modulated));
    }

    template<class Clock>
    void ProcessPreparedSample(Input& input, const AudioInputBuffer& audioInputBuffer, const Clock& lfoClock)
    {
        PrepareMixAndTracks(input);

        this->SquiggleBoy::ProcessSample(audioInputBuffer, input.m_transportRunning, m_encoders, lfoClock);
        PopulateUIStateSample();
    }
};
