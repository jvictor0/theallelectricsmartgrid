#pragma once

#include "DeepVocoderModule.hpp"
#include "DeepVocoderHostModule.hpp"
#include "DeepVocoderPitch4.hpp"
#include "DeepVocoderPitch1.hpp"
#include "DeepVocoderDirectCapture4.hpp"
#include "DeepVocoderDirectCapture1.hpp"
#include "DeepVocoderInit4.hpp"
#include "DeepVocoderInit1.hpp"
#include "DeepVocoderPrepared4.hpp"
#include "DeepVocoderPrepared1.hpp"
#include "DeepVocoderPreparedNote4.hpp"
#include "DeepVocoderPreparedNote1.hpp"
#include "SmartGridOneEncoders.hpp"

#include "SnapshotUIState.hpp"
#include "DeepVocoderFrame32.hpp"
#include "DeepVocoderFrameHost32.hpp"
#include "DeepVocoderNote32.hpp"
#include "DeepVocoderThreshold32.hpp"
#include "SpectralHannTables.hpp"
#include "PhaseUtils.hpp"
#include "SampleTimer.hpp"
#include "Oversample.hpp"
#include "TheNonagon.hpp"
#include <algorithm>
#include <atomic>
#include <array>
#include <type_traits>
#include <tuple>
#include <optional>

// Analysis runs at the host rate: the engine-rate input is decimated inside,
// and atom frequencies stay in cycles per host sample. Voice pitches are in
// cycles per engine sample; the UI state uses cycles per host sample.
//
struct DeepVocoder
{
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    using Module = std::conditional_t<x_oversample == 4, DeepVocoderModule, DeepVocoderHostModule>;
    using Pitch = std::conditional_t<x_oversample == 4, DeepVocoderPitch4, DeepVocoderPitch1>;
    using DirectCapture = std::conditional_t<x_oversample == 4, DeepVocoderDirectCapture4, DeepVocoderDirectCapture1>;
    using Init = std::conditional_t<x_oversample == 4, DeepVocoderInit4<float, 1>, DeepVocoderInit1<float, 1>>;
    using Prepared = std::conditional_t<x_oversample == 4, DeepVocoderPrepared4, DeepVocoderPrepared1>;
    using PreparedNote = std::conditional_t<x_oversample == 4, DeepVocoderPreparedNote4, DeepVocoderPreparedNote1>;
    using Model = decltype(Module::State::m_processor.m_stream.m_vocoder.m_tracker.m_model);
    using Atom = typename decltype(Model::m_atoms.m_entries)::value_type;
    using Controls = decltype(DeepVocoderNote32::Input::m_controls);
    using FrameHop = std::conditional_t<x_oversample == 4, DeepVocoderFrame32<float, 1>, DeepVocoderFrameHost32<float, 1>>;
    using HannWindow = SpectralHannTables::HannWindow;
    using HannKernel = SpectralHannTables::HannView;
    static constexpr size_t x_tableSize = decltype(Model::m_extraction.m_transform.m_analysis)::x_tableSize;
    static constexpr size_t x_maxComponents = decltype(Model::m_extraction.m_transform.m_analysis)::x_maxComponents;
    static constexpr size_t x_H = x_tableSize / 4;
    static constexpr size_t x_noAtom = std::tuple_size_v<decltype(Model::m_matcher.m_atoms)>;
    static constexpr size_t x_numVoices = TheNonagonInternal::x_numVoices;

    inline static constexpr HannWindow x_window{};
    inline static constexpr HannKernel x_kernel{};
    inline static constexpr Init::Input x_ranges{
        static_cast<float>(SampleTimer::SecondsToHostSamples(0.1) / x_H),
        static_cast<float>(SampleTimer::SecondsToHostSamples(0.5) / x_H),
        static_cast<float>(Tuning::x_middleCHz) * static_cast<float>(SampleTimer::x_samplePeriod)};

    static_assert(x_ranges.m_attackMinimumHops > 0.0f && x_ranges.m_decayMinimumHops > 0.0f);

    DeepVocoder()
    {
        Init::Process(m_state, x_ranges);
    }

    static float MagnitudeThreshold(float omegaCenter, float omegaTest, float slopeUp, float slopeDown, float gainThreshold)
    {
        return DeepVocoderThreshold32::Evaluate(DeepVocoderThreshold32::Input{omegaCenter, omegaTest, slopeUp, slopeDown, gainThreshold});
    }

    struct VoiceInput
    {
        PhaseUtils::ExpParam m_gainThreshold;
        PhaseUtils::ExpParam m_slopeUp;
        PhaseUtils::ExpParam m_slopeDown;
        PhaseUtils::ExpParam m_pitchRatioPre;
        float m_pitchCenter;
        float m_pitchRatioPost;

        VoiceInput()
            : m_gainThreshold(0.001f, 0.2f)
            , m_slopeUp(1.0f / 16.0f, 16.0f)
            , m_slopeDown(1.0f / 16.0f, 16.0f)
            , m_pitchRatioPre(1.0f / 16.0f, 8.0f)
            , m_pitchCenter(0.0f)
            , m_pitchRatioPost(1.0f)
        {
        }
    };

    using VoiceControls = decltype(FrameHop::Input::m_controls);
    using TrackingInput = decltype(FrameHop::Input::m_tracking);

    struct Input
    {
        PhaseUtils::ExpParam m_slewUp;
        PhaseUtils::ExpParam m_slewDown;
        bool m_enabled;
        VoiceInput m_voiceInput[x_numVoices];
        size_t m_numAtoms;

        Input()
            : m_slewUp(SampleTimer::SecondsToHostSamples(0.1) / x_H, SampleTimer::SecondsToHostSamples(10.0) / x_H)
            , m_slewDown(SampleTimer::SecondsToHostSamples(0.5) / x_H, SampleTimer::SecondsToHostSamples(60.0) / x_H)
            , m_enabled(false)
            , m_numAtoms(64)
        {
        }

        void SetSlew(float slewUpKnob, float slewDownKnob)
        {
            m_slewUp.Update(slewUpKnob);
            m_slewDown.Update(slewDownKnob);
        }

        TrackingInput Tracking() const
        {
            return {std::min(m_numAtoms, x_noAtom), m_slewUp.m_expParam, m_slewDown.m_expParam};
        }
    };

    auto& TrackerModel()
    {
        return m_state.m_processor.m_stream.m_vocoder.m_tracker.m_model;
    }

    static float AtomFrequency(const Atom& atom)
    {
        return std::get<5>(atom);
    }

    static float AtomMagnitude(const Atom& atom)
    {
        return std::get<6>(atom);
    }

    static Controls ReadControls(const VoiceInput& input)
    {
        return {input.m_gainThreshold.m_expParam, input.m_slopeUp.m_expParam, input.m_slopeDown.m_expParam,
            input.m_pitchRatioPre.m_expParam, input.m_pitchCenter, input.m_pitchRatioPost};
    }

    static VoiceControls ReadVoiceControls(const Input& input)
    {
        VoiceControls controls;
        for (size_t voice = 0; voice < x_numVoices; ++voice)
        {
            const auto values = ReadControls(input.m_voiceInput[voice]);
            controls[voice] = {values.m_gainThreshold, values.m_slopeUp, values.m_slopeDown,
                values.m_pitchPre, values.m_pitchCenter, values.m_pitchPost};
        }

        return controls;
    }

    void Process(float inputSample, bool enabled)
    {
        using Frame = DirectCapture::Input<HannWindow, HannKernel>;
        DirectCapture::Process(m_state, Frame{inputSample, enabled, {x_window}, {x_kernel}});
    }

    void Process(float inputSample, bool enabled, const SmartGridOneEncoders& encoders)
    {
        using Frame = Module::Input<SmartGridOneEncoders::ContinuousView<float>, HannWindow, HannKernel>;
        Module::Process(m_state, Frame{encoders.BorrowContinuousView<float>(),
            {inputSample, enabled, {x_window}, {x_kernel}}});
    }

    void Process(float inputSample, const Input& input)
    {
        const struct VoiceReader
        {
            const VoiceInput (&m_voices)[x_numVoices];

            auto operator[](size_t voice) const
            {
                const auto values = ReadControls(m_voices[voice]);
                return std::tuple{values.m_gainThreshold, values.m_slopeUp, values.m_slopeDown,
                    values.m_pitchPre, values.m_pitchCenter, values.m_pitchPost};
            }
        } reader{input.m_voiceInput};
        using Frame = Prepared::Input<HannWindow, HannKernel, VoiceReader>;
        Prepared::Process(m_state, Frame{{inputSample, input.m_enabled, {x_window}, {x_kernel}},
            {reader}, {input.m_numAtoms, input.m_slewUp.m_expParam[0], input.m_slewDown.m_expParam[0]}});
    }

    [[gnu::always_inline]] bool ProcessPitch(const SmartGridOneEncoders& encoders, size_t voice, bool triggered,
        float noteRatio, float masterTune, float pitchPost)
    {
        assert(voice < x_numVoices);
        assert(std::isfinite(pitchPost) && pitchPost > 0.0f);
        const Pitch::Input<SmartGridOneEncoders::ContinuousView<float>> frame{encoders.BorrowContinuousView<float>(),
            {voice, triggered, noteRatio, masterTune, pitchPost, static_cast<float>(x_oversample)}};
        return Pitch::Process(m_state, frame);
    }

    float& BaseFrequency(size_t voice)
    {
        return m_state.m_processor.m_baseFrequencies[voice];
    }

    const auto& BaseFrequencies() const
    {
        return m_state.m_processor.m_baseFrequencies;
    }

    std::optional<float> TransformNote(size_t voice, const Input& input)
    {
        assert(voice < x_numVoices);
        const auto c = ReadControls(input.m_voiceInput[voice]);
        const auto result = PreparedNote::Process(m_state,
            {{voice, input.m_enabled, static_cast<float>(x_oversample)},
                {c.m_gainThreshold, c.m_slopeUp, c.m_slopeDown, c.m_pitchPre, c.m_pitchCenter, c.m_pitchPost}});
        return result.m_present ? std::optional<float>{result.m_value} : std::nullopt;
    }

    struct UISnapshot
    {
        size_t m_numFrequencies;
        float m_frequencies[x_maxComponents];
        float m_magnitudes[x_maxComponents];
    };

    struct UIState : SnapshotUIState<UISnapshot>
    {
        struct VoiceUIState
        {
            std::atomic<float> m_threshold;
            std::atomic<float> m_slopeUp;
            std::atomic<float> m_slopeDown;
            std::atomic<float> m_pitchCenter;
            std::atomic<float> m_usedOmega;
            std::atomic<float> m_atomMagnitude;

            float MagnitudeThreshold(float testFrequency) const
            {
                float omegaCenter = m_pitchCenter.load();
                if (omegaCenter <= 0.0f)
                {
                    return 0.0f;
                }

                return DeepVocoder::MagnitudeThreshold(omegaCenter, testFrequency, m_slopeUp.load(), m_slopeDown.load(), m_threshold.load());
            }
        };
        
        VoiceUIState m_voiceUIState[x_numVoices];

        UIState()
            : m_voiceUIState{}
        {
            for (size_t i = 0; i < x_numVoices; ++i)
            {
                m_voiceUIState[i].m_threshold.store(0.0f);
                m_voiceUIState[i].m_slopeUp.store(1.0f);
                m_voiceUIState[i].m_slopeDown.store(1.0f);
                m_voiceUIState[i].m_pitchCenter.store(0.0f);
                m_voiceUIState[i].m_usedOmega.store(0.0f);
                m_voiceUIState[i].m_atomMagnitude.store(0.0f);
            }
        }

        float GetThreshold(size_t index)
        {
            return m_voiceUIState[index].m_threshold.load();
        }

        float GetSlopeUp(size_t index)
        {
            return m_voiceUIState[index].m_slopeUp.load();
        }

        float GetSlopeDown(size_t index)
        {
            return m_voiceUIState[index].m_slopeDown.load();
        }

        float GetPitchCenter(size_t index)
        {
            return m_voiceUIState[index].m_pitchCenter.load();
        }

        size_t GetNumFrequencies() const
        {
            return GetCurrentSnapshot().m_numFrequencies;
        }

        float GetFrequency(size_t index) const
        {
            return GetCurrentSnapshot().m_frequencies[index];
        }

        float GetMagnitude(size_t index) const
        {
            return GetCurrentSnapshot().m_magnitudes[index];
        }

        float GetUsedOmega(size_t index)
        {
            return m_voiceUIState[index].m_usedOmega.load();
        }

        float GetAtomMagnitude(size_t index)
        {
            return m_voiceUIState[index].m_atomMagnitude.load();
        }
    };

    void PopulateUIState(UIState* uiState)
    {
        const auto& state = m_state.m_processor.m_stream.m_vocoder;
        const auto& tracker = state.m_tracker.m_model;
        for (size_t i = 0; i < x_numVoices; ++i)
        {
            const auto& [controls, atomIndex] = state.m_voices[i];
            const auto& [gain, slopeUp, slopeDown, pitchPre, pitchCenter, pitchPost] = controls;
            uiState->m_voiceUIState[i].m_threshold.store(gain);
            uiState->m_voiceUIState[i].m_slopeUp.store(slopeUp);
            uiState->m_voiceUIState[i].m_slopeDown.store(slopeDown);
            uiState->m_voiceUIState[i].m_pitchCenter.store(pitchCenter * pitchPre * static_cast<float>(x_oversample));

            if (atomIndex != x_noAtom)
            {
                const auto& atom = tracker.m_atoms.m_entries[atomIndex];
                uiState->m_voiceUIState[i].m_usedOmega.store(AtomFrequency(atom));
                uiState->m_voiceUIState[i].m_atomMagnitude.store(AtomMagnitude(atom));
            }
            else
            {
                uiState->m_voiceUIState[i].m_usedOmega.store(-1.0);
                uiState->m_voiceUIState[i].m_atomMagnitude.store(0.0f);
            }
        }

        UISnapshot& snapshot = uiState->BeginSnapshot();
        size_t numFreqs = tracker.m_count;

        for (size_t i = 0; i < numFreqs; ++i)
        {
            snapshot.m_frequencies[i] = AtomFrequency(tracker.m_atoms.m_entries[i]);
            snapshot.m_magnitudes[i] = AtomMagnitude(tracker.m_atoms.m_entries[i]);
        }

        snapshot.m_numFrequencies = numFreqs;
        uiState->CommitSnapshot();
    }

    Module::State m_state;
};
