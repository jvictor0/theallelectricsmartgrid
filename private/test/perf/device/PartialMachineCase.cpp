#include "../Bench.hpp"
#include "PartialMachine.hpp"

namespace
{

struct Workload
{
    const char* m_name;
    size_t m_tones;
    bool m_residualOnly;
};

double MedianSorted(const std::vector<double>& values)
{
    return 0.5 * (values[(values.size() - 1) / 2] + values[values.size() / 2]);
}

void MeasurePartialMachine(size_t callbacks, const Workload& workload, std::ostream& output)
{
    constexpr size_t x_callbackFrames = 1024;
    constexpr size_t x_warmCallbacks = 16;
    constexpr size_t x_ticks = x_callbackFrames * PartialMachine::x_oversample;
    constexpr double x_budgetMicros = 1e6 * x_callbackFrames / SampleTimer::x_hostSampleRate;
    constexpr size_t x_period = PartialMachine::x_tableSize * PartialMachine::x_oversample;

    std::vector<QuadFloat> signal(x_period);
    for (size_t tick = 0; tick < signal.size(); ++tick)
    {
        double mono = 0;
        const double time = static_cast<double>(tick) / x_period;
        for (size_t partial = 0; partial < workload.m_tones; ++partial)
        {
            const double phase = static_cast<double>((partial * partial) % 257) / 257.0;
            const double bin = 17.0 + static_cast<double>(partial) * (workload.m_tones == 256 ? 7 : 13);
            mono += 0.018 * std::sin(6.283185307179586 * (bin * time + phase));
        }

        signal[tick] = QuadFloat::Splat(static_cast<float>(mono * 0.25));
    }

    auto partialMachine = std::make_unique<PartialMachine>();
    partialMachine->m_core.m_residualSeed = 17;
    PartialMachine::Input input;
    if (workload.m_residualOnly)
    {
        input.m_spectralModelInput.m_gainThreshold = 1.0f;
    }

    PartialMachine::InputSetter setter;
    PartialMachine::InputSetter::Input knobs;
    knobs.m_parameterLinearFrequency = QuadFloat(0.1f, 0.2f, 0.3f, 0.4f);
    knobs.m_attack = QuadFloat::Splat(0.1f);
    knobs.m_decay = QuadFloat::Splat(0.5f);
    knobs.m_portamento = QuadFloat::Splat(0.25f);
    knobs.m_density = QuadFloat::Splat(0.0f);
    knobs.m_bwBaseFrequency = QuadFloat::Splat(0.1f);
    knobs.m_bwWidth = QuadFloat::Splat(0.9f);
    knobs.m_bassCutoff = QuadFloat::Splat(0.1f);
    knobs.m_azimuthFactor = QuadFloat::Splat(0.5f);
    knobs.m_reductionFeedback = QuadFloat::Splat(0.5f);
    knobs.m_unison = QuadFloat::Splat(1.0f);
    knobs.m_pitchShiftDepth = QuadFloat::Splat(0.5f);

    std::vector<double> cpuMicros;
    std::vector<double> wallMicros;
    cpuMicros.reserve(callbacks);
    wallMicros.reserve(callbacks);
    size_t overBudget = 0;
    double checksum = 0;
    for (size_t block = 0; block < x_warmCallbacks + callbacks; ++block)
    {
        auto wallStart = std::chrono::steady_clock::now();
        double cpuStart = CPUSeconds();
        knobs.m_pitchShift = QuadFloat::Splat(0.5f + 0.12f * static_cast<float>(std::sin(block * 0.1)));
        QuadFloat sample;
        for (size_t tick = 0; tick < x_ticks; ++tick)
        {
            if (partialMachine->NextProcessDoesAnalysis())
            {
                setter.SetInput(knobs, input);
            }

            sample = partialMachine->Process(signal[(block * x_ticks + tick) % x_period], input);
        }

        const double cpu = (CPUSeconds() - cpuStart) * 1e6;
        const double wall = std::chrono::duration<double, std::micro>(std::chrono::steady_clock::now() - wallStart).count();
        if (x_warmCallbacks <= block)
        {
            cpuMicros.push_back(cpu);
            wallMicros.push_back(wall);
            overBudget += x_budgetMicros < wall;
            checksum += std::abs(sample[0]);
        }
    }

    Require(std::isfinite(checksum) && (workload.m_tones == 0 ? checksum == 0 : checksum > 0),
        "Invalid Partial Machine output");
    auto uiState = std::make_unique<PartialMachine::UIState>();
    partialMachine->PopulateUIState(*uiState, input);
    const size_t trackedAtoms = uiState->GetCurrentSnapshot().m_numAtoms;
    Require(!(workload.m_residualOnly || workload.m_tones == 0) || trackedAtoms == 0,
        "Zero-atom workload tracked a peak");
    std::sort(cpuMicros.begin(), cpuMicros.end());
    std::sort(wallMicros.begin(), wallMicros.end());
    const size_t p99 = (callbacks - 1) * 99 / 100;
    output << "{\"kind\":\"partial-machine\",\"workload\":\"" << workload.m_name << "\",\"tones\":" << workload.m_tones
           << ",\"host_callback_frames\":" << x_callbackFrames << ",\"callbacks\":" << callbacks
           << ",\"tracked_atoms\":" << trackedAtoms << ",\"budget_us\":" << x_budgetMicros
           << ",\"cpu_p50_us\":" << MedianSorted(cpuMicros) << ",\"cpu_p99_us\":" << cpuMicros[p99]
           << ",\"wall_p50_us\":" << MedianSorted(wallMicros)
           << ",\"wall_p99_us\":" << wallMicros[p99] << ",\"wall_max_us\":" << wallMicros.back()
           << ",\"over_budget\":" << overBudget << ",\"checksum\":" << checksum << "}\n";
}

}

void RunPartialMachine(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 1, "Partial Machine: [CALLBACKS]");
    const int callbacks = arguments.empty() ? 128 : Integer(arguments[0].c_str());
    Require(0 < callbacks && callbacks <= 10000, "Partial Machine callbacks must be in [1, 10000]");
    SampleTimer::Init(1024);
    PrepareCPU();
    const Workload workloads[] = {{"silence", 0, false}, {"residual-only", 12, true},
        {"sparse", 12, false}, {"dense", 256, false}};
    for (const auto& workload : workloads)
    {
        MeasurePartialMachine(static_cast<size_t>(callbacks), workload, output);
    }
}
