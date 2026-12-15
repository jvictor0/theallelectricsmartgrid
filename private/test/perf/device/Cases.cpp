#include "Cases.hpp"
#include "../DensityCase.hpp"
#include "../PolyXFaderWorkload.hpp"
#include "../ResponsesCase.hpp"
#include "../ResynthesisWorkload.hpp"
#include "../ReverbWorkload.hpp"
#include "../TheoryOfTimeWorkload.hpp"
#include <CoreFoundation/CoreFoundation.h>
#include <random>
#include <sstream>
#include <stdexcept>

void RunButterworth(const std::vector<std::string>& arguments, std::ostream& output);
void RunPartialMachine(const std::vector<std::string>& arguments, std::ostream& output);
void RunSynthRig(const std::vector<std::string>& arguments, std::ostream& output);
#if defined(SMARTGRID_PERF_NONAGON)
void RunNonagon(const std::vector<std::string>& arguments, std::ostream& output);
#endif

void RunInverter(const std::vector<std::string>& arguments, std::ostream& output)
{
    std::vector<std::string> words{"inverter"};
    if (arguments.empty())
    {
        words.insert(words.end(), {"current-performance", "0", "16", "3"});
    }
    else
    {
        words.insert(words.end(), arguments.begin(), arguments.end());
    }

    if (words[1] != "current-performance" && words[1] != "tape-performance"
        && words[1] != "write-performance" && words[1] != "self-test")
    {
        throw std::runtime_error("Inverter: current-performance|tape-performance|write-performance "
            "SETTING PERIOD_BITS [REPEATS] [CYCLES], or self-test");
    }

    std::vector<char*> argv;
    for (auto& word : words)
    {
        argv.push_back(word.data());
    }

    std::ostringstream errors;
    if (RunDensity(static_cast<int>(argv.size()), argv.data(), output, errors) != 0)
    {
        throw std::runtime_error(errors.str());
    }
}

void RunTransferResponses(const std::vector<std::string>& arguments, std::ostream& output)
{
    std::vector<std::string> words{"responses"};
    words.insert(words.end(), arguments.begin(), arguments.end());
    std::vector<char*> argv;
    for (auto& word : words)
    {
        argv.push_back(word.data());
    }

    std::ostringstream errors;
    auto url = CFBundleCopyResourceURL(CFBundleGetMainBundle(),
        CFSTR("NaiveReuppingLadderResponse"), CFSTR("bin"), nullptr);
    Require(url != nullptr, "Missing bundled ladder response fixture");
    UInt8 path[4096];
    const bool havePath = CFURLGetFileSystemRepresentation(url, true, path, sizeof(path));
    CFRelease(url);
    Require(havePath, "Could not read path to bundled ladder response");
    if (RunResponses(static_cast<int>(argv.size()), argv.data(),
        reinterpret_cast<const char*>(path), output, errors) != 0)
    {
        throw std::runtime_error(errors.str());
    }
}

void RunQuadReverb(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 2, "Reverb: [REPEATS] [SECONDS_PER_CASE]");
    const int repeats = arguments.empty() ? 7 : Integer(arguments[0].c_str());
    const double seconds = arguments.size() < 2 ? 12 : PositiveSeconds(arguments[1].c_str());
    Require(repeats > 0, "Reverb repeats must be positive");

    using Run = void (*)(double, const char*, std::ostream&);
    const std::array<Run, 12> cases{
        MeasureReverb<0, ReverbImplementation::Legacy>,
        MeasureReverb<0, ReverbImplementation::WanderingEverySample>,
        MeasureReverb<0, ReverbImplementation::Wandering>,
        MeasureReverb<1, ReverbImplementation::Legacy>,
        MeasureReverb<1, ReverbImplementation::WanderingEverySample>,
        MeasureReverb<1, ReverbImplementation::Wandering>,
        MeasureReverb<2, ReverbImplementation::Legacy>,
        MeasureReverb<2, ReverbImplementation::WanderingEverySample>,
        MeasureReverb<2, ReverbImplementation::Wandering>,
        MeasureReverb<3, ReverbImplementation::Legacy>,
        MeasureReverb<3, ReverbImplementation::WanderingEverySample>,
        MeasureReverb<3, ReverbImplementation::Wandering>};
    std::vector<Run> jobs;
    for (int repeat = 0; repeat < repeats; ++repeat)
    {
        jobs.insert(jobs.end(), cases.begin(), cases.end());
    }

    std::mt19937 random(1000);
    std::shuffle(jobs.begin(), jobs.end(), random);

    PrepareCPU();
    SampleTimer::Init(512);
    for (Run run : jobs)
    {
        run(seconds, nullptr, output);
    }
}

void RunResynthesis(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 2, "Resynthesis: [REPEATS] [AUDIO_SECONDS_PER_CASE]");
    const int repeats = arguments.empty() ? 5 : Integer(arguments[0].c_str());
    const double seconds = arguments.size() < 2 ? 8 : PositiveSeconds(arguments[1].c_str());
    Require(repeats > 0, "Resynthesis repeats must be positive");

    PrepareCPU();
    for (int repeat = 0; repeat < repeats; ++repeat)
    {
        MeasureResynthesis<1>(seconds, output);
        MeasureResynthesis<4>(seconds, output);
    }
}

template<size_t Size, int Mode>
void MeasurePolyXFader(double seconds, const char* label, std::ostream& output)
{
    PolyXFaderWorkload<Size, Mode> work;
    Measure(work, label, Mode, SampleTimer::x_sampleRate, seconds, 0.5, nullptr, output);
}

void RunPolyXFader(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 2, "PolyXFader: [REPEATS] [SECONDS_PER_CASE]");
    const int repeats = arguments.empty() ? 5 : Integer(arguments[0].c_str());
    const double seconds = arguments.size() < 2 ? 6 : PositiveSeconds(arguments[1].c_str());
    Require(repeats > 0, "PolyXFader repeats must be positive");

    PrepareCPU();
    SampleTimer::Init(512);
    for (int repeat = 0; repeat < repeats; ++repeat)
    {
        MeasurePolyXFader<1, 0>(seconds, "polyxfader-three-mono", output);
        MeasurePolyXFader<3, 0>(seconds, "polyxfader-trio", output);
        MeasurePolyXFader<4, 0>(seconds, "polyxfader-quad", output);
        MeasurePolyXFader<1, 3>(seconds, "polyxfader-three-mono", output);
        MeasurePolyXFader<3, 3>(seconds, "polyxfader-trio", output);
        MeasurePolyXFader<4, 3>(seconds, "polyxfader-quad", output);
    }
}

const std::vector<BenchmarkCase>& BenchmarkCases()
{
    static const std::vector<BenchmarkCase> x_cases
    {
        {"synthrig", "Render a fresh full SynthRig with transport running after a half-second warmup. "
            "Reports total and per-block thread CPU and wall time, output peak, and engine rate. "
            "Arguments: [init|stress|both] [REPEATS] [AUDIO_SECONDS_PER_CASE] [fixed|sweep|both|right] [full-tape].", RunSynthRig},
#if defined(SMARTGRID_PERF_NONAGON)
        {"nonagon", "Measure generated Nonagon alone and through the app adapter. Measures steady "
            "samples and individual forward or warmed reverse changes with eight or 32 section candidates. "
            "The app case includes audio envelopes and note telemetry. Both receive precomputed clocks. Arguments: [REPEATS] [EVENT_SAMPLES].",
            RunNonagon},
#endif
        {"inverter", "Isolate inverse write/read cost across warp settings. Writes at 192 kHz; "
            "four reads per 1024-host-frame hop. Excludes trajectory generation and allocation; "
            "discards the first half-second. Metrics are CPU ms/audio second and per-hop times. "
            "tape-performance compares the original plain-double tape at 192 kHz against current; "
            "write-performance compares the pre-optimization inverse against current. "
            "These timings do not establish equivalent correctness.", RunInverter},
        {"responses", "Sampled transfer response evaluation at 321, 641 and 1024 frequency columns. "
            "32 captured states, all lanes, cached frequency preparation and production percentile selection. "
            "Compares magnitude overrides with complex magnitude; reports CPU/wall ms per whole plot. "
            "Excludes JUCE path drawing, FFT, audio and concurrent publication. Arguments: [REPEATS] [SECONDS_PER_CASE].",
            RunTransferResponses},
        {"reverb", "Legacy, sample-rate and framed wandering reverbs at 192 kHz with shared traces. "
            "Reports thread CPU ms per audio second for all four control modes after a two-second warmup. "
            "Arguments: [REPEATS] [SECONDS_PER_CASE].", RunQuadReverb},
        {"butterworth", "Direct form I and Lean transposed direct form II at the engine rate. "
            "Times 33 quad second-order decimators and eight quad eighth-order decimators on identical inputs. "
            "Arguments: [REPEATS] [AUDIO_SECONDS_PER_CASE].", RunButterworth},
        {"polyxfader", "Compare three mono instances, one trio and one quad at the engine rate. "
            "Mode 0 holds the controls fixed; mode 3 varies them every sample. "
            "Arguments: [REPEATS] [AUDIO_SECONDS_PER_CASE].", RunPolyXFader},
        {"theory-of-time", "Time the production Theory of Time sample step and both history writes "
            "at the engine rate under linear, warped, and start/stop/rebase workloads. "
            "Arguments: [REPEATS] [AUDIO_SECONDS_PER_CASE].", RunTheoryOfTime},
        {"partial-machine", "Run the Partial Machine on silence, residual-only input, and 12 and 256 tracked tones. "
            "Reports isolated effect timing over 1024-host-frame callbacks. Arguments: [CALLBACKS].", RunPartialMachine},
        {"resynthesis", "Render already-windowed 48 kHz grains through the packed analysis FFTs, "
            "pitch shift, unison and engine-rate IFFT. The four-lane 1x and 4x timings exclude capture, synthesis Hann and overlap-add. "
            "Arguments: [REPEATS] [AUDIO_SECONDS_PER_CASE].", RunResynthesis}
    };
    return x_cases;
}
