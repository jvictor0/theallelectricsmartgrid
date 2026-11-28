#include "../Bench.hpp"
#include "../../support/LegacyNonagon.hpp"
#include "TheNonagon.hpp"
#include "NonagonProcess.hpp"
#include "NonagonInit.hpp"

namespace
{
constexpr int64_t x_period = 192;
constexpr std::array<int64_t, 6> x_ticks{1, 2, 3, 6, 12, x_period};
constexpr std::array<unsigned, 3> x_intervals{2u, 3u, 4u};
constexpr unsigned x_arpRhythm = 0x6d;

enum class Motion
{
    Steady,
    Forward,
    Reverse
};

struct Scenario
{
    unsigned m_lens;
    unsigned m_strategy;
    Motion m_motion;
    size_t m_samplesPerTick = 1;
};

struct Frame
{
    TheoryOfTimeBase::Sample m_clock;
    int64_t m_previous = 0;
};

Frame MakeFrame(Scenario scenario, size_t i)
{
    Frame frame;
    auto& clock = frame.m_clock;
    const bool steady = scenario.m_motion == Motion::Steady;
    const bool reverse = scenario.m_motion == Motion::Reverse;
    const double direction = reverse ? -1.0 : 1.0;
    const double pace = static_cast<double>(scenario.m_samplesPerTick);
    const double origin = reverse ? 4097.0 : 0.0;
    const double position = steady ? 0.125 + static_cast<double>(i % 32) / 128.0
        : origin + direction * (static_cast<double>(i) + 0.25) / pace;
    const double previousPosition = steady ? position : position - direction / pace;
    const int64_t tick = static_cast<int64_t>(std::floor(position));
    frame.m_previous = static_cast<int64_t>(std::floor(previousPosition));
    clock.m_running = true;
    clock.m_previousModulatedGlobalTickPosition = frame.m_previous;
    clock.m_anyChange = frame.m_previous != tick;
    clock.m_modulatedGlobalTickPosition = tick;
    clock.m_unmodulatedGlobalTickPosition = tick;
    clock.m_modulatedPhase = position / x_period;
    clock.m_unmodulatedPhase = clock.m_modulatedPhase;
    clock.m_modulatedPhaseIncrement = steady ? 1.0 / (4.0 * SampleTimer::x_sampleRate)
        : direction / (pace * x_period);
    for (size_t loop = 0; loop < x_ticks.size(); ++loop)
    {
        auto& target = clock.m_loops[loop];
        const int64_t width = x_ticks[loop];
        const int64_t position = PhaseUtils::FloorDiv(tick, width);
        target.m_periodTicks = width;
        target.m_cycleRatio = x_period / width;
        target.m_gate = (position & 1) == 0;
        target.m_modulatedCycleCrossed = position != PhaseUtils::FloorDiv(frame.m_previous, width);
    }

    return frame;
}

NonagonProcess::Input MakeSettings(Scenario scenario)
{
    NonagonProcess::Input input{};
    auto& settings = input.m_settings;
    for (size_t i = 0; i < settings.m_matrix.m_operations.size(); ++i)
    {
        auto& row = settings.m_matrix.m_operations[i];
        row.m_inputs.fill(1u);
        row.m_inputs[i] = 2u;
        row.m_target = i % 3;
        row.m_rhs = 0x2a;
    }

    settings.m_matrix.m_intervals = x_intervals;
    for (auto& chooser : settings.m_matrix.m_laneChooser)
    {
        chooser.m_lens = static_cast<unsigned char>(scenario.m_lens);
        chooser.m_baseStrategy = 0;
        chooser.m_strategy = scenario.m_strategy;
    }

    for (size_t i = 0; i < settings.m_arp.m_settings.size(); ++i)
    {
        auto& arp = settings.m_arp.m_settings[i];
        arp.m_offset = static_cast<double>(i) / 32.0;
        arp.m_interval = 0.125;
        arp.m_pageInterval = 0.0625;
        arp.m_min = 0.0;
        arp.m_max = 1.0;
        arp.m_rhythm.m_size = 7;
        arp.m_rhythm.m_gate = x_arpRhythm;
    }

    for (size_t i = 0; i < settings.m_arp.m_clock.size(); ++i)
    {
        settings.m_arp.m_clock[i].m_present = true;
        settings.m_arp.m_clock[i].m_value = 0;
        settings.m_arp.m_reset[i].m_present = true;
        settings.m_arp.m_reset[i].m_value = 5;
    }

    settings.m_routing.m_onSubTrigger = 7u;
    settings.m_routing.m_onPitchChange = 7u;
    input.m_change.m_previousTick.m_present = true;
    input.m_change.m_time.m_period = {1, 2, 3, 6, 12, x_period};
    for (auto& rhythm : input.m_change.m_time.m_rhythm)
    {
        rhythm.m_gates.m_size = 2;
        rhythm.m_gates.m_gate = 1u;
    }

    input.m_sample.m_transportRunning = true;
    input.m_sample.m_clockRunning = true;
    input.m_sample.m_deltas.m_releaseDelta = 1.0 / (4.0 * SampleTimer::x_sampleRate);
    return input;
}

struct Generated
{
    NonagonProcess::Input m_input;
    NonagonInit::Output m_state;
    NonagonProcess::Output m_output;

    explicit Generated(Scenario scenario)
        : m_input(MakeSettings(scenario))
        , m_state(NonagonInit::Evaluate(m_input.m_settings))
    {
    }

    void Load(const Frame& frame)
    {
        m_input.m_change.m_previousTick.m_value = frame.m_previous;
        m_input.m_change.m_currentTick = frame.m_clock.m_modulatedGlobalTickPosition;
        m_input.m_sample.m_modulatedPhase = frame.m_clock.m_modulatedPhase;
        m_input.m_sample.m_deltas.m_deltaPhase = frame.m_clock.m_modulatedPhaseIncrement;
        m_input.m_anyChange = frame.m_clock.m_anyChange;
    }

    void Step()
    {
        m_output = NonagonProcess::Process(m_state, m_input);
        asm volatile("" : : "g"(&m_output), "g"(&m_state) : "memory");
    }

    unsigned Gates() const
    {
        return m_output.m_controls.m_gate;
    }
};

template <typename Input>
void ConfigureAppSettings(Input& input, Scenario scenario)
{
    input.m_running = true;
    static constexpr std::array<LogicMatrixSettings::Output, 3> x_targets{
        LogicMatrixSettings::Output::Up,
        LogicMatrixSettings::Output::Middle,
        LogicMatrixSettings::Output::Down};

    for (size_t i = 0; i < x_ticks.size(); ++i)
    {
        input.m_lameJuisInput.m_operationInput[i].m_switch = x_targets[i % 3];
    }

    for (size_t i = 0; i < x_intervals.size(); ++i)
    {
        input.m_lameJuisInput.m_accumulatorInput[i].m_interval =
            static_cast<LogicMatrixSettings::Interval>(x_intervals[i]);
        auto& lane = input.m_lameJuisInput.m_laneInput[i];
        lane.m_chooserInput.m_strategy = static_cast<HarmonicSheaf::SectionChoiceStrategy>(scenario.m_strategy);
        input.m_trigLogic.m_trigOnSubTrigger[i] = true;
        input.m_arpInput.m_clockSelect[i] = 0;
        input.m_arpInput.m_resetSelect[i] = 5;
        for (size_t bit = 0; bit < x_ticks.size(); ++bit)
        {
            lane.m_coMuteInput.m_coMutes[bit] = (scenario.m_lens & (1u << bit)) == 0;
        }
    }

    for (size_t i = 0; i < 9; ++i)
    {
        auto& arp = input.m_arpInput.m_input[i];
        arp.m_rhythmLength = 7;
        for (size_t slot = 0; slot < 8; ++slot)
        {
            arp.m_rhythm[slot] = (x_arpRhythm & (1u << slot)) != 0;
        }

        input.m_arpInput.m_zoneHeight[i] = 1.0f;
        input.m_arpInput.m_zoneOverlap[i] = 1.0f;
        input.m_arpInput.m_offset[i] = static_cast<float>(i) / 32.0f;
        input.m_arpInput.m_interval[i] = 0.125f;
        input.m_arpInput.m_pageInterval[i] = 0.0625f;
    }

}

struct Legacy
{
    LegacyNonagonInternal m_sequencer;
    LegacyNonagonInternal::Input m_input;

    explicit Legacy(Scenario scenario)
    {
        m_input.m_multiPhasorGateInput.m_numTrigs = 9;
        m_sequencer.m_theoryOfTime.m_globalPeriodSamples = 4.0 * SampleTimer::x_sampleRate;
        ConfigureAppSettings(m_input, scenario);
        m_sequencer.m_lameJuis.Process(m_input.m_lameJuisInput);
    }

    void Load(const Frame& frame)
    {
        m_sequencer.m_theoryOfTime.m_sample = frame.m_clock;
    }

    void Step()
    {
        // The production sequencer body after Theory of Time, ending at the
        // pitch and AHD-control state. Its note-writer telemetry is outside the benchmark.
        //
        if (m_sequencer.m_theoryOfTime.AnyChange())
        {
            m_sequencer.SetIndexArpInputs(m_input);
            m_sequencer.m_indexArp.Process(m_input.m_arpInput);
            m_sequencer.SetLameJuisInput(m_input);
            m_sequencer.m_lameJuis.Process(m_input.m_lameJuisInput);
        }

        m_sequencer.SetMultiPhasorGateInputs(m_input);
        m_sequencer.m_multiPhasorGate.Process(m_input.m_multiPhasorGateInput);
        asm volatile("" : : "g"(&m_sequencer) : "memory");
    }

    unsigned Gates() const
    {
        unsigned bits = 0;
        for (size_t i = 0; i < 9; ++i)
        {
            bits |= static_cast<unsigned>(m_sequencer.m_multiPhasorGate.m_gate[i]) << i;
        }
        return bits;
    }
};

struct Live
{
    TheNonagonInternal m_sequencer;
    TheNonagonInternal::Input m_input;
    using Bank = NonagonAHDGeneric<3>;
    std::array<std::array<Bank, 3>, 3> m_envelopes;
    std::array<std::array<Bank::Input, 3>, 3> m_envelopeInputs;

    explicit Live(Scenario scenario)
    {
        ConfigureAppSettings(m_input, scenario);
        m_sequencer.m_theoryOfTime.m_globalPeriodSamples = 4.0 * SampleTimer::x_sampleRate;
        for (size_t trio = 0; trio < m_envelopes.size(); ++trio)
        {
            for (auto& input : m_envelopeInputs[trio])
            {
                input.m_nonagon = &m_sequencer.m_envelopes;
                input.m_firstVoice = trio * 3;
                for (auto& lane : input.m_channels)
                {
                    lane.m_attackIncrement = 2048.0f;
                    lane.m_decayIncrement = 512.0f;
                    lane.m_holdLoops = 0.25;
                }
            }
        }
    }

    void Load(const Frame& frame)
    {
        m_sequencer.m_theoryOfTime.m_sample = frame.m_clock;
    }

    void Step()
    {
        m_sequencer.ProcessAcceptedTime(m_input);
        for (size_t trio = 0; trio < m_envelopes.size(); ++trio)
        {
            for (size_t bank = 0; bank < m_envelopes[trio].size(); ++bank)
            {
                auto& input = m_envelopeInputs[trio][bank];
                input.Set(m_sequencer.m_ahdControl[trio]);
                m_envelopes[trio][bank].Process(input);
            }
        }

        asm volatile("" : : "g"(&m_sequencer), "g"(&m_envelopes) : "memory");
    }

    unsigned Gates() const
    {
        return m_sequencer.m_packet.m_controls.m_gate;
    }
};

template<typename Processor>
void MeasureNonagon(Scenario scenario, const char* implementation, size_t count, int round,
    std::ostream& output)
{
    const bool steady = scenario.m_motion == Motion::Steady;
    const size_t tile = steady ? 64 : count + 64;
    std::vector<Frame> trace;
    trace.reserve(tile);
    for (size_t i = 0; i < tile; ++i)
    {
        trace.push_back(MakeFrame(scenario, i));
    }

    auto processor = std::make_unique<Processor>(scenario);
    processor->Load(MakeFrame({scenario.m_lens, scenario.m_strategy, Motion::Forward}, 0));
    processor->Step();
    for (size_t i = 0; i < 64; ++i)
    {
        processor->Load(trace[i]);
        processor->Step();
    }

    size_t checkedGates = 0;
    double cpu = 0;
    double wall = 0;
    std::vector<double> latencies;
    if (steady)
    {
        const double before = CPUSeconds();
        const auto start = std::chrono::steady_clock::now();
        for (size_t i = 0; i < count; ++i)
        {
            processor->Load(trace[i % tile]);
            processor->Step();
        }

        wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        cpu = CPUSeconds() - before;
        checkedGates = processor->Gates() != 0;
    }
    else
    {
        // Measure change latency separately so a cheap steady sample cannot
        // dilute the cost of a clock transition.
        //
        latencies.reserve(count);
        const double before = CPUSeconds();
        const auto start = std::chrono::steady_clock::now();
        for (size_t i = 0; i < count; ++i)
        {
            const auto& frame = trace[i + 64];
            processor->Load(frame);
            if (frame.m_clock.m_anyChange)
            {
                const auto callStart = std::chrono::steady_clock::now();
                processor->Step();
                const auto callEnd = std::chrono::steady_clock::now();
                latencies.push_back(std::chrono::duration<double, std::nano>(callEnd - callStart).count());
            }
            else
            {
                processor->Step();
            }


            checkedGates += processor->Gates() != 0;
        }

        wall = std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count();
        cpu = CPUSeconds() - before;
    }

    std::sort(latencies.begin(), latencies.end());
    const auto percentile = [&](size_t n)
    {
        return latencies.empty() ? 0 : latencies[(latencies.size() - 1) * n / 100];
    };

    const char* motion = steady ? "steady" : scenario.m_motion == Motion::Forward ? "forward" : "reverse";
    output << "{\"implementation\":\"" << implementation << "\",\"round\":" << round
        << ",\"motion\":\"" << motion << "\",\"lens\":" << scenario.m_lens
        << ",\"strategy\":" << scenario.m_strategy << ",\"samples\":" << count
        << ",\"samples_per_tick\":" << scenario.m_samplesPerTick
        << ",\"engine_rate\":" << SampleTimer::x_sampleRate
        << ",\"cpu_ns_per_sample\":" << cpu * 1e9 / count
        << ",\"wall_ns_per_sample\":" << wall * 1e9 / count
        << ",\"change_wall_ns_p50\":" << percentile(50)
        << ",\"change_wall_ns_p95\":" << percentile(95)
        << ",\"change_wall_ns_p99\":" << percentile(99)
        << ",\"change_wall_ns_max\":" << percentile(100)
        << ",\"gate_samples_checked\":" << checkedGates << "}\n";
}
}

void RunNonagon(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 2, "Nonagon: [REPEATS] [EVENT_SAMPLES]");
    const int repeats = arguments.empty() ? 5 : Integer(arguments[0].c_str());
    const int events = arguments.size() < 2 ? 2048 : Integer(arguments[1].c_str());
    Require(repeats > 0 && events >= 128 && events <= 16384, "Use positive repeats and 128..16384 events");
    constexpr std::array<Scenario, 8> cases{{
        {7u, 4u, Motion::Steady},
        {7u, 4u, Motion::Forward},
        {7u, 4u, Motion::Reverse},
        {1u, 4u, Motion::Forward},
        {1u, 4u, Motion::Reverse},
        {1u, 5u, Motion::Forward},
        {1u, 4u, Motion::Forward, 512},
        {1u, 4u, Motion::Reverse, 512}
    }};

    PrepareCPU();
    SampleTimer::Init(128);
    for (int round = 0; round < repeats; ++round)
    {
        for (const auto& scenario : cases)
        {
            const size_t count = scenario.m_motion == Motion::Steady || scenario.m_samplesPerTick > 1
                ? 131072 : static_cast<size_t>(events);
            if (round % 2 == 0)
            {
                MeasureNonagon<Legacy>(scenario, "legacy", count, round, output);
                MeasureNonagon<Generated>(scenario, "generated", count, round, output);
                MeasureNonagon<Live>(scenario, "live-with-ahd", count, round, output);
            }
            else
            {
                MeasureNonagon<Live>(scenario, "live-with-ahd", count, round, output);
                MeasureNonagon<Generated>(scenario, "generated", count, round, output);
                MeasureNonagon<Legacy>(scenario, "legacy", count, round, output);
            }
        }
    }
}
