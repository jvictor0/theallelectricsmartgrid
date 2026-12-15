#include "../Bench.hpp"
#include "support/SynthRig.hpp"

#include <CoreFoundation/CoreFoundation.h>
#include <iomanip>
#include <iterator>

// The headless performance app does not exercise recording or link an encoder.
//
bool RecordingFlacCodec::Encode(const int32_t*, uint32_t, uint32_t, bool,
    std::vector<uint8_t>&, Encoding&, bool& audible)
{
    audible = false;
    return false;
}

namespace
{
constexpr size_t x_chunk = SampleTimer::x_sampleRate / 1000;
constexpr size_t x_warmup = SampleTimer::x_sampleRate / 2;
constexpr size_t x_blendSettle = 12 * SampleTimer::x_sampleRate;

struct TapeBounds
{
    size_t m_capacity;
    double m_first;
    double m_latest;

    bool Full() const
    {
        return m_latest - m_first >= static_cast<double>(m_capacity - 1);
    }
};

template<typename Delay>
auto ReadTapeBounds(const Delay& delay) -> decltype((void)delay.m_delayLine, TapeBounds{})
{
    const auto& tape = delay.m_delayLine;
    return {tape.x_maxDelaySamples, tape.m_firstSampleTime, tape.m_latestSampleTime};
}

template<typename Delay>
auto ReadTapeBounds(const Delay& delay) -> decltype((void)delay.m_state, TapeBounds{})
{
    const auto& tape = delay.m_state.m_processor.m_core.m_audio.m_writer.m_tape;
    return {std::size(tape.m_delayLine), tape.m_firstSampleTime, tape.m_latestSampleTime};
}

struct RenderClock
{
    double m_cpu;
    std::chrono::steady_clock::time_point m_wall;

    static RenderClock Read()
    {
        return {CPUSeconds(), std::chrono::steady_clock::now()};
    }
};

std::string ReadStressPatch()
{
    auto url = CFBundleCopyResourceURL(CFBundleGetMainBundle(), CFSTR("modulation-stress"), CFSTR("json"), nullptr);
    Require(url != nullptr, "Missing bundled modulation-stress patch");
    UInt8 path[4096];
    const bool havePath = CFURLGetFileSystemRepresentation(url, true, path, sizeof(path));
    CFRelease(url);
    Require(havePath, "Could not get path to modulation-stress patch");

    std::ifstream input(reinterpret_cast<const char*>(path));
    Require(input.good(), "Could not open modulation-stress patch");
    return {std::istreambuf_iterator<char>(input), std::istreambuf_iterator<char>()};
}

float Render(synthrig::SynthRig& rig, size_t samples, size_t offset, bool sweep,
    std::vector<RenderClock>* timings)
{
    float peak = 0.0f;
    size_t block = 0;
    for (size_t rendered = 0; rendered < samples;)
    {
        const auto chunk = std::min(x_chunk, samples - rendered);
        if (sweep)
        {
            rig.SetBlend(SweptBlend((offset + rendered) / SampleTimer::x_oversample));
        }

        rig.RunSamples(chunk);
        Require(!rig.SawNaN(), "Nonfinite SynthRig output");
        peak = std::max(peak, rig.OutputPeak());
        rig.ClearOutput();
        rendered += chunk;
        if (timings != nullptr)
        {
            (*timings)[++block] = RenderClock::Read();
        }
    }

    return peak;
}

void MeasureRender(synthrig::SynthRig& rig, const char* name, const std::string& blend,
    int repeat, size_t samples, size_t offset, bool fullTape, std::ostream& output)
{
    const auto tape = ReadTapeBounds(rig.Internal().m_squiggleBoy.m_delay);
    Require(!fullTape || tape.Full(), "SynthRig delay tape did not fill");
    Require(rig.IsSequencerRunning(), "SynthRig transport is stopped");
    std::vector<RenderClock> timings((samples + x_chunk - 1) / x_chunk + 1);
    timings.front() = RenderClock::Read();
    const float peak = Render(rig, samples, offset, blend == "sweep", &timings);
    const double cpu = timings.back().m_cpu - timings.front().m_cpu;
    const double wall = std::chrono::duration<double>(timings.back().m_wall - timings.front().m_wall).count();
    const double audio = static_cast<double>(samples) / SampleTimer::x_sampleRate;
    output << std::setprecision(12) << "{\"patch\":\"" << name << "\",\"repeat\":" << repeat
        << ",\"blend\":\"" << blend << '"'
        << ",\"engine_rate\":" << SampleTimer::x_sampleRate << ",\"host_rate\":" << SampleTimer::x_hostSampleRate
        << ",\"audio_seconds\":" << audio << ",\"cpu_seconds\":" << cpu << ",\"wall_seconds\":" << wall
        << ",\"ms_per_audio_second\":" << cpu * 1000 / audio << ",\"peak\":" << peak
        << ",\"playing_verified\":true,\"finite\":true,\"warmup_engine_samples\":" << offset
        << ",\"tape_capacity_host_samples\":" << tape.m_capacity
        << ",\"full_tape_verified\":" << (tape.Full() ? "true" : "false")
        << ",\"block_engine_samples\":" << x_chunk << ",\"block_us\":[";
    for (size_t i = 1; i < timings.size(); ++i)
    {
        const auto& start = timings[i - 1];
        const auto& end = timings[i];
        const auto cpuUs = std::llround((end.m_cpu - start.m_cpu) * 1e6);
        const auto wallUs = std::chrono::duration_cast<std::chrono::microseconds>(end.m_wall - start.m_wall).count();
        output << (i == 1 ? "[" : ",[") << cpuUs << ',' << wallUs << ']';
    }

    output << "]}\n";
}

void MeasureSynth(const char* name, const std::string& patch, const std::string& blend,
    int firstRepeat, int repeats, size_t samples, bool fullTape, std::ostream& output)
{
    synthrig::SynthRig rig;
    if (!patch.empty())
    {
        Require(rig.LoadPatch(patch), "Could not load modulation-stress patch");
    }

    std::string previous = blend == "both" ? "fixed" : blend;
    rig.SetBlend(previous == "right" ? 1.0f : 0.0f);
    rig.StartSequencer();
    const auto tape = ReadTapeBounds(rig.Internal().m_squiggleBoy.m_delay);
    const size_t warmupSeconds = (tape.m_capacity + SampleTimer::x_hostSampleRate - 1) / SampleTimer::x_hostSampleRate;
    size_t offset = fullTape ? warmupSeconds * SampleTimer::x_sampleRate : x_warmup;
    Render(rig, offset, 0, previous == "sweep", nullptr);

    for (int repeat = firstRepeat; repeat < firstRepeat + repeats; ++repeat)
    {
        const std::vector<std::string> blends = blend != "both" ? std::vector<std::string>{blend}
            : repeat % 2 == 0 ? std::vector<std::string>{"fixed", "sweep"} : std::vector<std::string>{"sweep", "fixed"};
        for (const auto& current : blends)
        {
            if (current != previous)
            {
                rig.SetBlend(current == "right" ? 1.0f : 0.0f);
                Render(rig, x_blendSettle, offset, current == "sweep", nullptr);
                offset += x_blendSettle;
                previous = current;
            }

            MeasureRender(rig, name, current, repeat, samples, offset, fullTape, output);
            offset += samples;
        }
    }
}
}

void RunSynthRig(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 5,
        "SynthRig: [init|stress|both] [REPEATS] [AUDIO_SECONDS_PER_CASE] [fixed|sweep|both|right] [full-tape]");
    const std::string mode = arguments.empty() ? "init" : arguments[0];
    const int repeats = arguments.size() < 2 ? 3 : Integer(arguments[1].c_str());
    const double seconds = arguments.size() < 3 ? 2 : PositiveSeconds(arguments[2].c_str());
    const std::string blend = arguments.size() < 4 ? "fixed" : arguments[3];
    const bool fullTape = arguments.size() == 5;
    Require(mode == "init" || mode == "stress" || mode == "both", "Unknown SynthRig patch");
    Require(blend == "fixed" || blend == "sweep" || blend == "both" || blend == "right", "Unknown SynthRig Blend mode");
    Require(!fullTape || arguments[4] == "full-tape", "Unknown SynthRig warmup mode");
    Require(repeats > 0, "SynthRig repeats must be positive");
    const auto samples = static_cast<size_t>(seconds * SampleTimer::x_sampleRate);
    Require(samples > 0, "Duration must include an engine sample");

    const auto stress = mode == "init" ? std::string{} : ReadStressPatch();
    PrepareCPU();
    if (fullTape)
    {
        if (mode != "stress")
        {
            MeasureSynth("init", {}, blend, 0, repeats, samples, true, output);
        }

        if (mode != "init")
        {
            MeasureSynth("stress", stress, blend, 0, repeats, samples, true, output);
        }

        return;
    }

    for (int repeat = 0; repeat < repeats; ++repeat)
    {
        const std::vector<std::string> blends = blend != "both" ? std::vector<std::string>{blend}
            : repeat % 2 == 0 ? std::vector<std::string>{"fixed", "sweep"} : std::vector<std::string>{"sweep", "fixed"};
        for (const auto& renderBlend : blends)
        {
            if (mode != "stress")
            {
                MeasureSynth("init", {}, renderBlend, repeat, 1, samples, false, output);
            }

            if (mode != "init")
            {
                MeasureSynth("stress", stress, renderBlend, repeat, 1, samples, false, output);
            }
        }
    }
}
