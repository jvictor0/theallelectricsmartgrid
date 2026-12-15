#include "Bench.hpp"
#include "GangedRandomLFO.hpp"
#include "NormGen.hpp"
#include "PartialMachine.hpp"
#include "PolyXFaderWorkload.hpp"
#include "../support/EffectEncoderFixture.hpp"
#include "QuadDelaySend.hpp"
#include "QuadMasterChain.hpp"
#include "RandomSeed.hpp"
#include "ReverbWorkload.hpp"
#include <cstring>
#include <type_traits>

constexpr size_t x_rate = SampleTimer::x_sampleRate;
constexpr size_t x_ratio = x_rate / 48000;

template <typename V>
void Put(V& v, size_t c, float x)
{
    if constexpr (std::is_arithmetic_v<V>)
    {
        v = x;
    }
    else
    {
        v[c] = x;
    }
}

template <typename V>
std::array<float, 4> Result(const V& v, size_t channels)
{
    std::array<float, 4> result{};
    for (size_t c = 0; c < channels; ++c)
    {
        result[c] = v[c];
    }

    return result;
}

// The clock runs a block ahead in PrepareBlock. Each sample then loads its
// snapshot into one view and records the view's write head into the inverter
// the delay reads, as TheoryOfTime::Process would.
//
struct ClockViews
{
    struct Snapshot
    {
        TheoryOfTimeBase::Sample m_sample;
        double m_globalPeriodSamples;
        decltype(TheoryOfTimeBase::Memory::m_phaseClock) m_phaseClock;
    };

    TheoryOfTime m_clock;
    TheoryOfTime::Input m_input;
    SmartGrid::MessageOutBuffer m_messages;
    std::vector<Snapshot> m_views;
    TheoryOfTime m_view;
    ClockViews() : m_views(128 * x_ratio)
    {
        m_clock.SetupMessageOutBuffer(&m_messages);
        m_input.m_running = true;
        m_input.m_freq = 1.0 / x_rate;
        for (size_t i = 0; i < TheoryOfTimeBase::x_numLoops; ++i)
        {
            m_input.m_input[i].m_parentIndex = static_cast<int>(i + 1);
            m_input.m_input[i].m_parentMult = 2;
        }
    }

    void PrepareBlock(size_t firstSample, size_t)
    {
        for (auto& view : m_views)
        {
            SampleTimer::s_instance->m_sample = firstSample++;
            m_clock.Process(m_input);
            view.m_sample = m_clock.m_sample;
            view.m_globalPeriodSamples = m_clock.m_globalPeriodSamples;
            view.m_phaseClock = m_clock.m_phaseClock;
            m_messages.Clear();
        }
    }

    TheoryOfTime* Advance(size_t n)
    {
        const Snapshot& snapshot = m_views[n % (128 * x_ratio)];
        m_view.m_sample = snapshot.m_sample;
        m_view.m_globalPeriodSamples = snapshot.m_globalPeriodSamples;
        m_view.m_phaseClock = snapshot.m_phaseClock;
        RecordWritePosition(m_view.m_phaseClock.m_phase);
        return &m_view;
    }

    void RecordWritePosition(double phase)
    {
        m_view.m_runtime->m_histories.m_modulated.Write(phase, static_cast<double>(SampleTimer::GetSample()));
    }
};

template <int Mode>
struct Delay
{
    Signals m_signals{x_rate};
    using Param = SmartGridOneEncoders::Param;
    QuadDelaySend m_core;
    EffectEncoderFixture m_controls;
    QuadFloat m_tail{};
    ClockViews m_clock;
    Delay()
    {
        for (size_t lane = 0; lane < 4; ++lane)
        {
            m_controls.SetSwitch(Param::DelayTime, lane, lane % 2);
            m_controls.SetSwitch(Param::DelayReadSpeed, lane, 10);
            m_controls.SetSwitch(Param::DelayRotate, lane, lane + 1);
            m_controls.SetSwitch(Param::ResynthShiftInterval, lane, Mode >= 2 ? 0 : 9);
            m_controls.Knob(Param::DelayTimeFactor)[lane] = 0.25f;
        }

        Set(0);
    }

    void PrepareBlock(size_t n, size_t count)
    {
        m_clock.PrepareBlock(n, count);
    }

    void Set(size_t n)
    {
        for (size_t c = 0; c < 4; ++c)
        {
            float move = Motion(m_signals, n, c, Mode);
            m_controls.Knob(Param::DelayFeedback)[c] = 0.4f + 0.025f * move;
            m_controls.Knob(Param::DelayDampBase)[c] = 0.12f + 0.01f * c + 0.03f * move;
            m_controls.Knob(Param::DelayDampWidth)[c] = 0.8f - 0.02f * c + 0.04f * move;
            m_controls.Knob(Param::ResynthSlewUp)[c] = 0.15f;
            m_controls.Knob(Param::ResynthShiftFade)[c] = Mode >= 2 ? 0.45f + 0.1f * move : 0;
            m_controls.Knob(Param::ResynthUnison)[c] = Mode >= 2 ? 0.15f + 0.06f * move : 0;
        }
    }

    std::array<float, 4> Process(size_t n)
    {
        SampleTimer::s_instance->m_sample = n + 1;
        if constexpr (Mode != 0)
        {
            Set(n);
        }

        const auto* clock = m_clock.Advance(n);
        const QuadFloat input(m_signals.m_audio[n % m_signals.m_period].data());
        m_tail = m_core.Process(input, m_tail, m_controls.m_encoders, *clock);
        return Result(m_tail, 4);
    }
};

template <int Mode>
struct Partial
{
    Signals m_signals{x_rate};
    PartialMachine m_core;
    using Param = SmartGridOneEncoders::Param;
    EffectEncoderFixture m_controls;
    Partial()
    {
        m_core.Stream().m_machine.m_residualSeed = 12345;
        Set(0);
    }

    void Set(size_t n)
    {
        for (size_t c = 0; c < 4; ++c)
        {
            float move = Motion(m_signals, n, c, Mode);
            m_controls.Knob(Param::PartialMachineLinearFrequency)[c] = 0.1f + 0.2f * c;
            m_controls.Knob(Param::PartialMachineAttack)[c] = 0.2f + 0.05f * move;
            m_controls.Knob(Param::PartialMachineDecay)[c] = 0.45f + 0.05f * move;
            m_controls.Knob(Param::PartialMachinePortamento)[c] = 0.25f + 0.05f * move;
            m_controls.Knob(Param::PartialMachineDensity)[c] = 0.4f + 0.05f * move;
            m_controls.Knob(Param::PartialMachineBWBase)[c] = 0.4f + 0.03f * move;
            m_controls.Knob(Param::PartialMachineBWWidth)[c] = 0.5f + 0.04f * move;
            m_controls.Knob(Param::PartialMachineBassCutoff)[c] = 0.1f;
            m_controls.Knob(Param::PartialMachineAzimuthFactor)[c] = 0.4f + 0.05f * move;
            m_controls.Knob(Param::PartialMachineReductionFeedback)[c] = 0.1f;
            m_controls.Knob(Param::PartialMachineUnison)[c] = 0.1f;
            m_controls.Knob(Param::PartialMachinePitchShiftDepth)[c] = 0.2f;
            m_controls.Knob(Param::PartialMachinePitchShift)[c] = 0.5f + 0.05f * move;
        }
    }

    std::array<float, 4> Process(size_t n)
    {
        if constexpr (Mode != 0)
        {
            Set(n);
        }

        QuadFloat in;
        for (size_t c = 0; c < 4; ++c)
        {
            in[c] = m_signals.m_audio[n % m_signals.m_period][c];
        }

        return Result(m_core.Process(in, 0.0, m_controls.m_encoders), 4);
    }
};

template <size_t Channels, int Mode>
struct Master
{
    using State = std::conditional_t<Channels == 2, decltype(MasteringModule<float, 4>::State::m_processor.m_stereo),
        decltype(MasteringModule<float, 4>::State::m_processor.m_quad)>;
    Signals m_signals{x_rate};
    MasteringChain<Channels> m_core;
    State m_state{};
    typename MasteringChain<Channels>::Input m_input;
    Master()
    {
        m_core.InitState(m_state);
        Set(0);
    }

    void Set(size_t n)
    {
        float move = Motion(m_signals, n, 1, Mode);
        auto& p = m_input.m_saturatorInput;
        for (size_t b = 0; b < 4; ++b)
        {
            p.m_gain[b].Update(0.6f + 0.04f * b + 0.1f * move);
        }

        p.m_masterGain.Update(0.7f + 0.05f * move);
        p.m_bassFreq.Update(0.3f + 0.04f * move);
        p.m_crossoverFreqFactor[0].Update(0.45f + 0.04f * move);
        p.m_crossoverFreqFactor[1].Update(0.55f + 0.04f * move);
    }

    std::array<float, 4> Process(size_t n)
    {
        if constexpr (Mode != 0)
        {
            Set(n);
        }

        MultiChannelFloat<Channels> in;
        for (size_t c = 0; c < Channels; ++c)
        {
            in[c] = m_signals.m_audio[n % m_signals.m_period][c];
        }

        return Result(m_core.Process(m_state, m_input, in), Channels);
    }
};

template <int Mode>
struct Random
{
    GangedRandomLFO<3> m_core{12345};
    GangedRandomLFOInput m_input = GangedRandomLFOInput::Standard(0.08, 0.25f);
    Random()
    {
        if constexpr (Mode == 0)
        {
            m_input = GangedRandomLFOInput::Standard(10000, 0.25f);
        }

        if constexpr (Mode == 3)
        {
            m_input.m_waiting = {1e-6, 0, 0};
            m_input.m_moving = {10000, 0, 0};
        }
    }

    std::array<float, 4> Process(size_t)
    {
        m_core.Process(1.0 / x_rate, m_input);
        return {m_core.Output(0), m_core.Output(1), m_core.Output(2), 0};
    }
};

template <int Mode>
void Run(const char* kind, int size, double seconds, const char* path)
{
    if (std::strcmp(kind, "reverb") == 0)
    {
        MeasureReverb<Mode, ReverbImplementation::Legacy>(seconds, path, std::cout);
    }
    else if (std::strcmp(kind, "reverb_generated") == 0)
    {
        MeasureReverb<Mode, ReverbImplementation::Wandering>(seconds, path, std::cout);
    }
    else if (std::strcmp(kind, "reverb_every_sample") == 0)
    {
        MeasureReverb<Mode, ReverbImplementation::WanderingEverySample>(seconds, path, std::cout);
    }
    else if (std::strcmp(kind, "delay") == 0)
    {
        auto w = std::make_unique<Delay<Mode>>();
        const double peak = Measure(*w, kind, Mode, x_rate, seconds, 4, path);
        Require(peak > 0.0, "Delay benchmark produced silence");
    }
    else if (std::strcmp(kind, "partial") == 0)
    {
        auto w = std::make_unique<Partial<Mode>>();
        const double peak = Measure(*w, kind, Mode, x_rate, seconds, 2, path);
        Require(peak > 0.0, "Partial benchmark produced silence");
    }
    else if (std::strcmp(kind, "stereo_master") == 0)
    {
        auto w = std::make_unique<Master<2, Mode>>();
        Measure(*w, kind, Mode, x_rate, seconds, 1, path);
    }
    else if (std::strcmp(kind, "quad_master") == 0)
    {
        auto w = std::make_unique<Master<4, Mode>>();
        Measure(*w, kind, Mode, x_rate, seconds, 1, path);
    }
    else if (std::strcmp(kind, "random") == 0)
    {
        auto w = std::make_unique<Random<Mode>>();
        Measure(*w, kind, Mode, x_rate, seconds, 2, path);
    }
    else
    {
        if (size == 4)
        {
            auto w = std::make_unique<PolyXFaderWorkload<4, Mode>>();
            Measure(*w, kind, Mode, x_rate, seconds, 1, path);
        }
        else if (size == 3)
        {
            auto w = std::make_unique<PolyXFaderWorkload<3, Mode>>();
            Measure(*w, kind, Mode, x_rate, seconds, 1, path);
        }
        else
        {
            auto w = std::make_unique<PolyXFaderWorkload<1, Mode>>();
            Measure(*w, kind, Mode, x_rate, seconds, 1, path);
        }
    }
}

int main(int argc, char** argv)
{
    return BenchmarkMain(argc, argv, [](const ComponentOptions& options)
    {
        std::string kind(options.m_kind);
        int size = options.m_lanes;
        bool valid = ((kind == "reverb" || kind == "reverb_generated" || kind == "reverb_every_sample" ||
                      kind == "delay" || kind == "partial" || kind == "quad_master") &&
                      size == 4) ||
                     (kind == "stereo_master" && size == 2) || (kind == "random" && size == 3) ||
                     (kind == "polyxfader" && (size == 1 || size == 3 || size == 4));
        Require(valid, "Unknown effect or unsupported lane count");
        RGen::s_gen.seed(12345);
        RandomSeedCounter().store(12345, std::memory_order_relaxed);
        switch (options.m_mode)
        {
        case 0:
            Run<0>(options.m_kind, size, options.m_seconds, options.m_dump);
            break;
        case 1:
            Run<1>(options.m_kind, size, options.m_seconds, options.m_dump);
            break;
        case 2:
            Run<2>(options.m_kind, size, options.m_seconds, options.m_dump);
            break;
        case 3:
            Run<3>(options.m_kind, size, options.m_seconds, options.m_dump);
            break;
        }
    });
}
