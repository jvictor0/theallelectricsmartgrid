#pragma once

#include <algorithm>
#include <array>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include "GangedRandomLFOFrame.hpp"
#include "GangedRandomLFOInstall.hpp"
#include "GangedRandomLFOPlayback.hpp"
#include "GangedRandomLFORound.hpp"
#include "GangedRandomLFORoundBounds.hpp"
#include "MultiChannelNumber.hpp"
#include "RandomLFOSeed.hpp"
#include "SampleEventHistory.hpp"
#include "SampleTimer.hpp"

inline constexpr size_t x_gangedRandomFrameSamples = 32;

struct GangedRandomLFOTiming
{
    double m_muSeconds{0.0};
    double m_sigmaSeconds{0.0};
    double m_internalSigmaHz{0.0};
};

struct GangedRandomLFOInput
{
    GangedRandomLFOTiming m_waiting;
    GangedRandomLFOTiming m_moving;
    float m_targetInternalSigma{0.0f};

    static GangedRandomLFOInput Standard(double waitingMeanSeconds, float targetInternalSigma)
    {
        GangedRandomLFOInput input;
        input.m_waiting.m_muSeconds = waitingMeanSeconds;
        input.m_waiting.m_sigmaSeconds = 0.3 * waitingMeanSeconds;
        input.m_waiting.m_internalSigmaHz = 0.2 / waitingMeanSeconds;
        input.m_moving.m_muSeconds = waitingMeanSeconds / 2.0;
        input.m_moving.m_sigmaSeconds = 0.15 * waitingMeanSeconds;
        input.m_moving.m_internalSigmaHz = 0.4 / waitingMeanSeconds;
        input.m_targetInternalSigma = targetInternalSigma;
        return input;
    }
};

template<size_t Size>
[[gnu::always_inline]]
inline MultiChannelNumber<float, Size> GangedRandomLFOShapedInterpolate(
    const MultiChannelNumber<float, Size>& source,
    const MultiChannelNumber<float, Size>& target,
    const MultiChannelNumber<float, Size>& shape,
    const MultiChannelNumber<double, Size>& progress)
{
    using Vector = MultiChannelNumber<float, Size>;
    using DoubleVector = MultiChannelNumber<double, Size>;
    Vector p = DoubleVector::Min(DoubleVector::Splat(1), DoubleVector::Max(DoubleVector(), progress)).template Convert<float>();
    Vector s = Vector::Min(Vector::Splat(1), Vector::Max(Vector(), shape));
    Vector smooth = Vector::Splat(0.5f) - Math4096::CosPiUnit(p) * 0.5f;
    Vector shaped = s * smooth + (Vector::Splat(1) - s) * p;
    return target * shaped + source * (Vector::Splat(1) - shaped);
}

inline float GangedRandomLFOShapedInterpolate(
    float source,
    float target,
    float shape,
    double progress)
{
    using Vector = MultiChannelNumber<float, 1>;
    return GangedRandomLFOShapedInterpolate<1>(Vector(source), Vector(target), Vector(shape),
        MultiChannelNumber<double, 1>(progress))[0];
}

inline float GangedRandomLFOFrameInterpolate(
    float source,
    float target,
    float shape,
    double waitingSamples,
    double movingIncrement,
    double elapsed)
{
    double frameStart = std::floor(elapsed / x_gangedRandomFrameSamples) * x_gangedRandomFrameSamples;
    float startValue = GangedRandomLFOShapedInterpolate(
        source, target, shape, (frameStart - waitingSamples) * movingIncrement);
    float endValue = GangedRandomLFOShapedInterpolate(
        source, target, shape, (frameStart + x_gangedRandomFrameSamples - waitingSamples) * movingIncrement);
    float fraction = static_cast<float>((elapsed - frameStart) / x_gangedRandomFrameSamples);
    return startValue + fraction * (endValue - startValue);
}

struct GangedRandomLFOVoiceInput
{
    double m_waitingIncrement{0.0};
    double m_movingIncrement{0.0};
    float m_shape{0.0f};
};

struct GangedRandomLFOVoice
{
    enum class State
    {
        Waiting,
        Moving,
        Done,
    };

    State m_state{State::Done};
    double m_currentStateProgress{0.0};
    size_t m_currentStateSamples{0};
    float m_source{0.0f};
    float m_target{0.0f};
    float m_output{0.0f};

    void Reset(float newTarget)
    {
        m_state = State::Waiting;
        m_currentStateProgress = 0.0;
        m_currentStateSamples = 0;
        m_source = m_target;
        m_target = newTarget;
        m_output = m_source;
    }

    float Process(const GangedRandomLFOVoiceInput& input)
    {
        return Process(input, 1);
    }

    // Forecast only this round. A finished voice holds its target until the
    // gang starts another round at a frame boundary.
    //
    float Process(const GangedRandomLFOVoiceInput& input, size_t samples)
    {
        if (m_state == State::Waiting)
        {
            double remaining = input.m_waitingIncrement > 0.0
                ? std::ceil(1.0 / input.m_waitingIncrement) - static_cast<double>(m_currentStateSamples)
                : INFINITY;
            if (remaining > static_cast<double>(samples))
            {
                m_currentStateSamples += samples;
                m_currentStateProgress = m_currentStateSamples * input.m_waitingIncrement;
                m_output = m_source;
                return m_output;
            }

            samples -= static_cast<size_t>(std::max(0.0, remaining));
            m_state = State::Moving;
            m_currentStateSamples = 0;
            m_currentStateProgress = 0.0;
        }

        if (m_state == State::Moving)
        {
            m_currentStateSamples += samples;
            m_currentStateProgress = m_currentStateSamples * input.m_movingIncrement;
            m_output = GangedRandomLFOShapedInterpolate(
                m_source, m_target, input.m_shape, m_currentStateProgress);
            if (m_currentStateProgress >= 1.0)
            {
                m_state = State::Done;
                m_output = m_target;
            }
        }
        else
        {
            m_output = m_target;
        }

        return m_output;
    }

};

struct GangedRandomLFOVoiceSnapshot
{
    GangedRandomLFOVoice::State m_state{GangedRandomLFOVoice::State::Done};
    double m_currentStateProgress{0.0};
    float m_source{0.0f};
    float m_target{0.0f};
    float m_output{0.0f};
    float m_shape{0.0f};
    double m_waitingIncrement{0.0};
    double m_movingIncrement{0.0};
};

template<size_t x_voiceCount>
struct GangedRandomLFOSnapshot
{
    double m_sampleRate{0.0};
    double m_roundElapsedSamples{0.0};
    GangedRandomLFOVoiceSnapshot m_voices[x_voiceCount];
};

struct GangedRandomLFOVoiceUIState
{
    std::atomic<GangedRandomLFOVoice::State> m_state{GangedRandomLFOVoice::State::Done};
    std::atomic<double> m_currentStateProgress{0.0};
    std::atomic<float> m_source{0.0f};
    std::atomic<float> m_target{0.0f};
    std::atomic<float> m_output{0.0f};
    std::atomic<float> m_shape{0.0f};
    std::atomic<double> m_waitingIncrement{0.0};
    std::atomic<double> m_movingIncrement{0.0};
};

template<size_t x_voiceCount>
struct GangedRandomLFOHistory : SampleEventHistory<5 * x_voiceCount + 1, 256>
{
    using History = SampleEventHistory<5 * x_voiceCount + 1, 256>;

    void RecordRound(
        size_t sample,
        const GangedRandomLFOVoice* voices,
        const GangedRandomLFOVoiceInput* inputs)
    {
        RecordRound(sample, voices, inputs, 0.0);
    }

    void RecordRound(
        size_t sample,
        const GangedRandomLFOVoice* voices,
        const GangedRandomLFOVoiceInput* inputs,
        double elapsedSamples)
    {
        typename History::Event event;
        event.m_sample = sample;
        event.m_values[5 * x_voiceCount] = elapsedSamples;
        for (size_t voice = 0; voice < x_voiceCount; ++voice)
        {
            size_t offset = voice * 5;
            event.m_values[offset] = voices[voice].m_source;
            event.m_values[offset + 1] = voices[voice].m_target;
            event.m_values[offset + 2] = inputs[voice].m_waitingIncrement;
            event.m_values[offset + 3] = inputs[voice].m_movingIncrement;
            event.m_values[offset + 4] = inputs[voice].m_shape;
        }

        this->Record(event);
    }

    bool ReadValue(size_t voice, double sample, float& value) const
    {
        value = 0.0f;
        typename History::Event event;
        if (voice >= x_voiceCount || !this->FindAtOrBefore(sample, event))
        {
            return false;
        }

        value = Evaluate(event, voice, sample);
        return true;
    }

    float GetValue(size_t voice, double sample) const
    {
        float value = 0.0f;
        ReadValue(voice, sample, value);
        return value;
    }

    static float Evaluate(const typename History::Event& event, size_t voice, double sample)
    {
        size_t offset = voice * 5;
        float source = static_cast<float>(event.m_values[offset]);
        float target = static_cast<float>(event.m_values[offset + 1]);
        double waitingSamples = std::ceil(1.0 / event.m_values[offset + 2]);
        double movingIncrement = event.m_values[offset + 3];
        float shape = static_cast<float>(event.m_values[offset + 4]);
        double elapsed = sample - static_cast<double>(event.m_sample) + event.m_values[5 * x_voiceCount];
        return GangedRandomLFOFrameInterpolate(source, target, shape, waitingSamples, movingIncrement, elapsed);
    }

    bool GetRound(size_t voice, double knownThrough, double sample, float& value,
        double& start, double& end) const
    {
        typename History::Event event;
        if (voice >= x_voiceCount || !this->FindAtOrBefore(knownThrough, event))
        {
            return false;
        }

        start = static_cast<double>(event.m_sample) - event.m_values[5 * x_voiceCount];
        GangedRandomLFORound::State round{};
        for (size_t lane = 0; lane < x_voiceCount; ++lane)
        {
            round.m_waitingIncrement[lane] = event.m_values[lane * 5 + 2];
            round.m_movingIncrement[lane] = event.m_values[lane * 5 + 3];
        }

        GangedRandomLFORoundBounds::Process(round, {x_voiceCount});
        end = start + round.m_roundSamples;
        value = Evaluate(event, voice, sample);
        return true;
    }
};

template<size_t x_voiceCount>
struct GangedRandomLFOUIState
{
    GangedRandomLFOHistory<x_voiceCount> m_history;
    std::atomic<uint32_t> m_revision{0};
    std::atomic<double> m_sampleRate{0.0};
    std::atomic<double> m_roundElapsedSamples{0.0};
    GangedRandomLFOVoiceUIState m_voices[x_voiceCount];

    bool ReadSnapshot(GangedRandomLFOSnapshot<x_voiceCount>& snapshot, unsigned maxRetries = 4) const
    {
        for (unsigned attempt = 0; attempt < maxRetries; ++attempt)
        {
            uint32_t startRevision = m_revision.load(std::memory_order_acquire);
            if ((startRevision & 1u) != 0u)
            {
                continue;
            }

            GangedRandomLFOSnapshot<x_voiceCount> candidate;
            candidate.m_sampleRate = m_sampleRate.load(std::memory_order_relaxed);
            candidate.m_roundElapsedSamples = m_roundElapsedSamples.load(std::memory_order_relaxed);
            for (size_t voice = 0; voice < x_voiceCount; ++voice)
            {
                const GangedRandomLFOVoiceUIState& source = m_voices[voice];
                GangedRandomLFOVoiceSnapshot& destination = candidate.m_voices[voice];
                destination.m_state = source.m_state.load(std::memory_order_relaxed);
                destination.m_currentStateProgress =
                    source.m_currentStateProgress.load(std::memory_order_relaxed);
                destination.m_source = source.m_source.load(std::memory_order_relaxed);
                destination.m_target = source.m_target.load(std::memory_order_relaxed);
                destination.m_output = source.m_output.load(std::memory_order_relaxed);
                destination.m_shape = source.m_shape.load(std::memory_order_relaxed);
                destination.m_waitingIncrement =
                    source.m_waitingIncrement.load(std::memory_order_relaxed);
                destination.m_movingIncrement =
                    source.m_movingIncrement.load(std::memory_order_relaxed);
            }

            uint32_t endRevision = m_revision.load(std::memory_order_acquire);
            if (startRevision == endRevision && (endRevision & 1u) == 0u)
            {
                snapshot = candidate;
                return true;
            }
        }

        return false;
    }
};

template<size_t x_voiceCount>
struct GangedRandomLFO : GangedRandomLFOPlayback<float, x_voiceCount>::State
{
    static_assert(x_voiceCount >= 1 && x_voiceCount <= 4);
    using Vector = MultiChannelNumber<float, x_voiceCount>;
    using DoubleVector = MultiChannelNumber<double, x_voiceCount>;
    using Kernel = GangedRandomLFOPlayback<float, x_voiceCount>;
    using Frame = GangedRandomLFOFrame<float, x_voiceCount>;
    using Install = GangedRandomLFOInstall<float, x_voiceCount>;
    using State = typename Kernel::State;
    using Round = GangedRandomLFORound::State;

    using State::m_framePosition;
    using State::m_frameStartSamples;
    using State::m_hasRound;
    using State::m_movingIncrement;
    using State::m_output;
    using State::m_sampleRate;
    using State::m_shape;
    using State::m_source;
    using State::m_target;

    DoubleVector m_waitingIncrement;
    DoubleVector m_laneEndSamples;
    uint64_t m_seed;
    GangedRandomLFOHistory<x_voiceCount>* m_history = nullptr;

    GangedRandomLFO()
        : GangedRandomLFO(NextRandomLFOSeed())
    {
    }

    explicit GangedRandomLFO(uint64_t seed)
        : State{}
        , m_seed(seed)
    {
        m_framePosition = x_gangedRandomFrameSamples;
    }

    void SetSeed(uint64_t seed)
    {
        static_cast<State&>(*this) = {};
        m_framePosition = x_gangedRandomFrameSamples;
        m_waitingIncrement = {};
        m_laneEndSamples = {};
        m_seed = seed;
    }

    [[gnu::always_inline]]
    void Process(double dt, const GangedRandomLFOInput& input)
    {
        if (!std::isfinite(dt) || dt <= 0.0)
        {
            return;
        }

        if (!Kernel::Process(*this))
        {
            ProcessFrame(dt, input);
        }
    }

    // One engine sample, the same Process shape as the other per-voice DSP.
    //
    [[gnu::always_inline]]
    Vector Process(const GangedRandomLFOInput& input)
    {
        Process(SampleTimer::x_samplePeriod, input);
        return GetOutput();
    }

    float Output(size_t voice) const
    {
        return m_output[voice];
    }

    Vector GetOutput() const
    {
        return m_output;
    }

    double GetRoundElapsedSamples() const
    {
        const auto lastIndex = m_framePosition > 0 ? m_framePosition - 1 : 0;
        return m_hasRound ? static_cast<double>(m_frameStartSamples) + static_cast<double>(lastIndex) : 0.0;
    }

    void LoadRound(const Round& round)
    {
        m_waitingIncrement = DoubleVector(round.m_waitingIncrement.data());
        m_laneEndSamples = DoubleVector(round.m_laneEndSamples.data());
        Install::Process(*this, typename Install::Input{
            Vector(round.m_source.data()),
            Vector(round.m_target.data()),
            Vector(round.m_shape.data()),
            DoubleVector(round.m_waitingSamples.data()),
            DoubleVector(round.m_movingIncrement.data()),
            round.m_initialFrameStart,
            round.m_initialPosition,
            round.m_roundSamples});
    }

    void ResetRound()
    {
        Round round{};
        for (size_t lane = 0; lane < x_voiceCount; ++lane)
        {
            round.m_source[lane] = m_source[lane];
            round.m_target[lane] = m_target[lane];
            round.m_shape[lane] = m_shape[lane];
            round.m_waitingIncrement[lane] = m_waitingIncrement[lane];
            round.m_movingIncrement[lane] = m_movingIncrement[lane];
        }

        GangedRandomLFORoundBounds::Process(round, GangedRandomLFORoundBounds::Input{x_voiceCount});
        LoadRound(round);
    }

    void BeginRound(const GangedRandomLFOInput& input)
    {
        Round round{};
        round.m_seed = m_seed;
        for (size_t lane = 0; lane < x_voiceCount; ++lane)
        {
            round.m_target[lane] = m_target[lane];
        }

        GangedRandomLFORound::Process(round, GangedRandomLFORound::Input{
            {{input.m_waiting.m_muSeconds, input.m_waiting.m_sigmaSeconds, input.m_waiting.m_internalSigmaHz},
                {input.m_moving.m_muSeconds, input.m_moving.m_sigmaSeconds, input.m_moving.m_internalSigmaHz},
                input.m_targetInternalSigma},
            m_sampleRate, x_voiceCount, !m_hasRound});
        m_seed = round.m_seed;
        LoadRound(round);
    }

    [[gnu::noinline]]
    void ProcessFrame(double dt, const GangedRandomLFOInput& input)
    {
        const bool newRound = Frame::Process(*this, typename Frame::Input{dt});
        if (newRound)
        {
            BeginRound(input);
        }

        Kernel::Process(*this);
        if (newRound)
        {
            RecordRound(GetRoundElapsedSamples());
        }
    }

    void RecordRound(double elapsed)
    {
        if (m_history)
        {
            GangedRandomLFOVoice voices[x_voiceCount];
            GangedRandomLFOVoiceInput inputs[x_voiceCount];
            for (size_t voice = 0; voice < x_voiceCount; ++voice)
            {
                voices[voice].m_source = m_source[voice];
                voices[voice].m_target = m_target[voice];
                inputs[voice] = GetVoiceInput(voice);
            }

            m_history->RecordRound(SampleTimer::GetSample(), voices, inputs, elapsed);
        }
    }

    GangedRandomLFOVoiceInput GetVoiceInput(size_t voice) const
    {
        return {m_waitingIncrement[voice], m_movingIncrement[voice], m_shape[voice]};
    }

    GangedRandomLFOVoice GetVoiceState(size_t voice) const
    {
        GangedRandomLFOVoice source;
        if (m_hasRound)
        {
            source.m_target = m_source[voice];
            source.Reset(m_target[voice]);
            auto input = GetVoiceInput(voice);
            source.Process(input, static_cast<size_t>(std::min(static_cast<double>(m_frameStartSamples), m_laneEndSamples[voice])));
            source.Process(input, m_framePosition > 0 ? m_framePosition - 1 : 0);
        }

        source.m_output = m_output[voice];
        return source;
    }

    void PopulateUIState(GangedRandomLFOUIState<x_voiceCount>* uiState) const
    {
        if (!uiState)
        {
            return;
        }

        uint32_t startRevision = uiState->m_revision.fetch_add(1, std::memory_order_acq_rel);
        uiState->m_sampleRate.store(m_sampleRate, std::memory_order_relaxed);
        uiState->m_roundElapsedSamples.store(GetRoundElapsedSamples(), std::memory_order_relaxed);
        for (size_t voice = 0; voice < x_voiceCount; ++voice)
        {
            GangedRandomLFOVoice source = GetVoiceState(voice);
            GangedRandomLFOVoiceInput input = GetVoiceInput(voice);
            GangedRandomLFOVoiceUIState& destination = uiState->m_voices[voice];
            destination.m_state.store(source.m_state, std::memory_order_relaxed);
            destination.m_currentStateProgress.store(
                source.m_currentStateProgress,
                std::memory_order_relaxed);
            destination.m_source.store(source.m_source, std::memory_order_relaxed);
            destination.m_target.store(source.m_target, std::memory_order_relaxed);
            destination.m_output.store(source.m_output, std::memory_order_relaxed);
            destination.m_shape.store(input.m_shape, std::memory_order_relaxed);
            destination.m_waitingIncrement.store(
                input.m_waitingIncrement,
                std::memory_order_relaxed);
            destination.m_movingIncrement.store(
                input.m_movingIncrement,
                std::memory_order_relaxed);
        }

        uiState->m_revision.store(startRevision + 2u, std::memory_order_release);
    }
};

using TrioGangedRandomLFO = GangedRandomLFO<3>;
using QuadGangedRandomLFO = GangedRandomLFO<4>;
