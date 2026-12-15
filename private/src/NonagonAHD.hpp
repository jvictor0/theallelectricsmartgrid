#pragma once

#include "AHD.hpp"
#include "AHDHistoryPlayback.hpp"
#include "AHDPreparedMono.hpp"
#include "AHDPreparedTrio.hpp"
#include "AHDModule.hpp"
#include "AHDModuleInit.hpp"
#include "AHDTrioModule.hpp"
#include "AHDTrioModuleInit.hpp"
#include "NonagonProcess.hpp"
#include "NonagonSettings.hpp"

#include <array>
#include <memory>
#include <type_traits>
#include <utility>

struct NonagonEnvelopeContext
{
    using Control = decltype(NonagonProcess::Output{}.m_controls.m_ahd)::value_type;
    static constexpr size_t x_voicesPerTrio = LogicMatrixSettings::x_channelsPerLane;

    const decltype(NonagonProcess::Output{}.m_change)& m_change;
    const decltype(NonagonProcess::Output{}.m_controls)& m_controls;

    const Control& ControlForVoice(size_t voice) const
    {
        return m_controls.m_ahd[voice / x_voicesPerTrio];
    }

    bool Triggered(size_t voice) const
    {
        return (ControlForVoice(voice).m_events.m_trigger & (1u << (voice % x_voicesPerTrio))) != 0;
    }

    static const NonagonEnvelopeContext& Empty()
    {
        static const NonagonProcess::Output x_empty{};
        static const NonagonEnvelopeContext x_context{x_empty.m_change, x_empty.m_controls};
        return x_context;
    }

};

template <size_t Size>
struct NonagonAHDGeneric
{
    using Base = AHDGeneric<Size>;
    using Vector = typename Base::Vector;
    using InputSetter = typename Base::InputSetter;
    using Module = std::conditional_t<Size == 3, AHDTrioModule<float, Size>, AHDModule>;
    enum class Profile
    {
        Voice,
        Excitation
    };

    enum class Role : unsigned
    {
        Amp,
        Modulation,
        Excitation
    };

    Vector m_output;
    std::unique_ptr<typename Module::State> m_state{new typename Module::State{}};

    template<typename Channels>
    struct SignalInput : Channels
    {
        const NonagonEnvelopeContext* m_nonagon = nullptr;
        size_t m_firstVoice = 0;

        bool Triggered(size_t lane) const
        {
            return m_nonagon != nullptr ? m_nonagon->Triggered(m_firstVoice + lane) : this->m_channels[lane].m_trig;
        }

        unsigned char TriggerMask() const
        {
            if (m_nonagon != nullptr)
            {
                if constexpr (Size == 1)
                {
                    return static_cast<unsigned char>(m_nonagon->Triggered(m_firstVoice));
                }
                else
                {
                    return m_nonagon->ControlForVoice(m_firstVoice).m_events.m_trigger;
                }
            }

            unsigned char mask = 0;
            for (size_t lane = 0; lane < Size; ++lane)
            {
                if (this->m_channels[lane].m_trig)
                {
                    mask |= static_cast<unsigned char>(1u << lane);
                }
            }

            return mask;
        }
    };

    using Input = SignalInput<typename Base::Input>;
    using LiveInput = SignalInput<typename Base::LiveInput>;

    struct Muting
    {
        const std::array<bool, Size>& m_gates;
        double m_phaseDelta;
    };

    NonagonAHDGeneric()
        : NonagonAHDGeneric(Profile::Voice)
    {
    }

    explicit NonagonAHDGeneric(Profile profile)
    {
        if constexpr (Size == 3)
        {
            using Initialize = AHDTrioModuleInit<float, Size>;
            Initialize::Process(*m_state, typename Initialize::Input{profile == Profile::Excitation});
        }
        else
        {
            using Initialize = AHDModuleInit<float, 1>;
            Initialize::Process(*m_state, Initialize::Input{profile == Profile::Excitation});
        }
    }

    auto& Voice(size_t lane)
    {
        auto& core = m_state->m_processor.m_core;
        if constexpr (Size == 3)
        {
            return core.m_localVoices[lane];
        }
        else
        {
            return core;
        }
    }

    auto& Observation(size_t lane)
    {
        return Voice(lane).m_observation;
    }

    AHDHistoryPlayback::State& Playback(size_t lane)
    {
        auto& core = m_state->m_processor.m_core;
        if constexpr (Size == 3)
        {
            return core.m_historyVoices[lane];
        }
        else
        {
            return core.m_playback;
        }
    }

    double RawOutput(size_t lane)
    {
        return Voice(lane).m_standalone.m_rawOutput;
    }

    template<typename Channels>
    static void ConsumeEvents(size_t lane, SignalInput<Channels>& input)
    {
        auto& envelope = input.m_channels[lane];
        envelope.m_trig = false;
        envelope.m_release = false;
        envelope.m_voiceCellCrossed = false;
    }

    template<typename Signal, typename Run>
    static auto WithPreparedSignal(Input& input, const Muting* muting, Run run)
    {
        using Standalone = AHDProcess::Input;
        const bool useHistory = input.m_nonagon != nullptr;
        const auto& packet = useHistory ? *input.m_nonagon : NonagonEnvelopeContext::Empty();
        std::array<Standalone, Size> standalone;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const auto& envelope = input.m_channels[lane];
            if (!useHistory)
            {
                assert(!envelope.m_trig || envelope.m_holdFactor > 0.0);
                standalone[lane] = {envelope.m_deltaPhase, envelope.m_releaseDelta,
                    envelope.m_holdFactor, envelope.m_attackIncrement, envelope.m_holdLoops,
                    envelope.m_decayIncrement, envelope.m_releaseFactor, envelope.m_trig, envelope.m_release};
            }
        }

        const auto signal = [&](size_t lane, auto* slot)
        {
            using Lane = std::remove_pointer_t<decltype(slot)>;
            const auto& envelope = input.m_channels[lane];
            return Lane{useHistory, {{packet}, input.m_firstVoice + lane,
                    {envelope.m_attackIncrement, envelope.m_holdLoops, envelope.m_decayIncrement, envelope.m_releaseFactor}},
                {standalone[lane]}, envelope.m_voiceCellCrossed,
                envelope.m_amplitude, envelope.m_amplitudePolarity,
                {muting != nullptr, muting != nullptr && muting->m_gates[lane],
                    muting == nullptr ? 0.0 : muting->m_phaseDelta},
                static_cast<float>(envelope.m_attackIncrement), static_cast<float>(envelope.m_decayIncrement)};
        };
        if constexpr (Size == 3)
        {
            return run(Signal{signal(0, static_cast<decltype(Signal::m_first)*>(nullptr)),
                signal(1, static_cast<decltype(Signal::m_second)*>(nullptr)),
                signal(2, static_cast<decltype(Signal::m_third)*>(nullptr)), muting != nullptr});
        }
        else
        {
            return run(signal(0, static_cast<Signal*>(nullptr)));
        }
    }

    template<bool useVoiceGain, typename Channels, typename Result>
    Vector Publish(SignalInput<Channels>& input, const Result& result)
    {
        if constexpr (Size == 3)
        {
            m_output[0] = result.m_first.m_sample;
            m_output[1] = result.m_second.m_sample;
            m_output[2] = result.m_third.m_sample;
        }
        else
        {
            m_output[0] = result.m_voice.m_sample;
        }

        for (size_t lane = 0; lane < Size; ++lane)
        {
            ConsumeEvents(lane, input);
        }

        if constexpr (useVoiceGain && Size == 1)
        {
            return Vector::Splat(result.m_voiceGain);
        }
        else if constexpr (useVoiceGain)
        {
            return result.m_voiceGain;
        }
        else
        {
            return m_output;
        }
    }

    template<bool useVoiceGain>
    Vector ProcessPrepared(Input& input, const Muting* muting)
    {
        using History = NonagonEnvelopeContext;
        using Standalone = AHDProcess::Input;
        if constexpr (Size == 3)
        {
            using Prepared = AHDPreparedTrio<float, Size>;
            using Frame = typename Prepared::template Input<History, Standalone, History, Standalone, History, Standalone>;
            return WithPreparedSignal<Frame>(input, muting, [&](const Frame& frame)
            {
                return Publish<useVoiceGain>(input, Prepared::Process(*m_state, frame));
            });
        }
        else
        {
            using Frame = AHDPreparedMono::Input<History, Standalone>;
            return WithPreparedSignal<Frame>(input, muting, [&](const Frame& frame)
            {
                return Publish<useVoiceGain>(input, AHDPreparedMono::Process(*m_state, frame));
            });
        }
    }

    Vector Process(Input& input)
    {
        return ProcessPrepared<false>(input, nullptr);
    }

    Vector Process(Input& input, const Muting& muting)
    {
        return ProcessPrepared<true>(input, &muting);
    }

    template<typename Signal, typename Channels, typename Run>
    static auto WithLiveSignal(SignalInput<Channels>& input, const Muting* muting, Run run)
    {
        const bool useHistory = input.m_nonagon != nullptr;
        const auto& packet = useHistory ? *input.m_nonagon : NonagonEnvelopeContext::Empty();
        if constexpr (Size == 3)
        {
            return run(Signal{useHistory, {packet}, {input.m_channels}, input.m_firstVoice,
                muting != nullptr ? muting->m_gates : std::array<bool, Size>{},
                muting != nullptr ? muting->m_phaseDelta : 0.0, muting != nullptr});
        }
        else
        {
            const auto& envelope = input.m_channels[0];
            AHDProcess::Input standalone;
            if (!useHistory)
            {
                standalone = {envelope.m_deltaPhase, envelope.m_releaseDelta, envelope.m_holdFactor,
                    0.0, 0.0, 0.0, envelope.m_releaseFactor, envelope.m_trig, envelope.m_release};
            }

            return run(Signal{useHistory, {{{packet}, input.m_firstVoice, envelope.m_releaseFactor}, {standalone},
                envelope.m_voiceCellCrossed, {muting != nullptr, muting != nullptr && muting->m_gates[0],
                    muting != nullptr ? muting->m_phaseDelta : 0.0}}});
        }
    }

    template<Role role, class Encoders, typename Channels>
    Vector Process(const Encoders& encoders, size_t trio, SignalInput<Channels>& input,
        const std::conditional_t<role == Role::Amp, Muting, std::nullptr_t>& muting)
    {
        assert(trio < Encoders::x_numTrios);
        static_assert(Size == 1 || Size == 3);
        using Control = std::conditional_t<Size == 1, float, Vector>;
        using Reader = typename Encoders::template ContinuousView<Control>;
        using Events = std::conditional_t<Size == 3, decltype(input.m_channels), AHDProcess::Input>;
        using Frame = typename Module::template Input<Reader, NonagonEnvelopeContext, Events>;
        using Signal = decltype(Frame::m_live.m_signal);
        const Muting* settings = nullptr;
        if constexpr (role == Role::Amp)
        {
            settings = &muting;
        }

        return WithLiveSignal<Signal>(input, settings, [&](const Signal& signal)
        {
            const Frame frame{encoders.template BorrowContinuousView<Control>(), {trio, static_cast<unsigned>(role), signal}};
            return Publish<role == Role::Amp>(input, Module::Process(*m_state, frame));
        });
    }
};
