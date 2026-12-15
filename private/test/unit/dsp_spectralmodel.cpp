#include "../support/SpectralModelFixture.hpp"
#include "doctest.h"

#include <random>

namespace
{

using Core = SpectralModelFixture;
using Atom = Core::Atom;
using Tracking = TestPartialTracking::Input;
using Peak = std::tuple<float, float, float>;

std::array<float, 4> Uniform(float value)
{
    return {value, value, value, value};
}

Tracking MakeTracking(float density)
{
    return {64, Uniform(1.0f), Uniform(1.0f), Uniform(1.0f), Uniform(1.0f), Uniform(density)};
}

Atom MakeAtom(float frequency, float magnitude, double identity)
{
    return {frequency, std::log2(frequency), magnitude, 0.0f, {}, frequency, magnitude, identity};
}

void Track(Core& core, const Tracking& input, std::initializer_list<Peak> peaks)
{
    core.m_model.m_extraction.m_count = peaks.size();
    std::copy(peaks.begin(), peaks.end(), core.m_model.m_extraction.m_peaks.m_entries.begin());
    TestPartialTracking::Process(core.m_model, input);
}

const Atom* FindAtom(const Core& core, double identity)
{
    const auto* begin = core.m_model.m_atoms.m_entries.data();
    const auto* end = begin + core.m_model.m_count;
    const auto* atom = std::find_if(begin, end, [identity](const Atom& value)
    {
        return std::get<7>(value) == identity;
    });
    return atom == end ? nullptr : atom;
}

float AtOctaveDistance(float frequency, float distance)
{
    return frequency * std::exp2(distance);
}

float Score(const std::tuple<float, float, float>& atom, const std::tuple<float, float>& peak)
{
    const auto [oldLog, oldMagnitude, density] = atom;
    const auto [newLog, newMagnitude] = peak;
    const float distance = std::abs(oldLog - newLog);
    if (density < distance || newMagnitude / oldMagnitude < 0.001f)
    {
        return -1.0f;
    }

    return density == 0.0f ? newMagnitude : newMagnitude * (1.0f - distance / density);
}

double Energy(const Core::MonoDFT& spectrum)
{
    double sum = 0;
    for (size_t k = 1; k < Core::x_maxComponents; ++k)
    {
        sum += std::norm(spectrum.m_components[k][0]);
    }

    return sum;
}

Core::Window Tone(float bin, float amplitude, float phase)
{
    Core::Window window;
    for (size_t i = 0; i < Core::x_tableSize; ++i)
    {
        const double angle = 2.0 * M_PI * (static_cast<double>(bin) * i / Core::x_tableSize + phase);
        window.m_table[i] = amplitude * std::cos(angle) * Math4096::Hann(i);
    }

    return window;
}

}

DOCTEST_TEST_CASE("SpectralModel generated ordered matcher maximizes the score and match count")
{
    SpectralMatcher32::State generated{};
    std::mt19937 random(42);
    for (size_t trial = 0; trial < 256; ++trial)
    {
        const size_t oldCount = random() % 25;
        const size_t peakCount = random() % 25;
        const float density = static_cast<float>(random() % 64) / 64.0f;
        float logFrequency = -10.0f;
        for (size_t i = 0; i < oldCount; ++i)
        {
            logFrequency += static_cast<float>(1 + random() % 16) / 64.0f;
            const float magnitude = static_cast<float>(1 + random() % 31) / 32.0f;
            generated.m_atoms[i] = {logFrequency, magnitude, density};
        }

        logFrequency = -10.0f;
        for (size_t i = 0; i < peakCount; ++i)
        {
            logFrequency += static_cast<float>(1 + random() % 16) / 64.0f;
            const float magnitude = static_cast<float>(1 + random() % 31) / 32.0f;
            generated.m_peaks[i] = {logFrequency, magnitude};
        }

        using Result = std::pair<double, size_t>;
        Result optimal[25][25]{};
        for (size_t i = 0; i < oldCount; ++i)
        {
            for (size_t j = 0; j < peakCount; ++j)
            {
                auto& result = optimal[i + 1][j + 1];
                result = std::max(optimal[i][j + 1], optimal[i + 1][j]);
                const float score = Score(generated.m_atoms[i], generated.m_peaks[j]);
                if (0 <= score)
                {
                    const auto [previousScore, previousCount] = optimal[i][j];
                    result = std::max(result, Result(previousScore + score, previousCount + 1));
                }
            }
        }

        SpectralMatcher32::Process(generated, {oldCount, peakCount});
        size_t lower = 0;
        Result actual{};
        for (size_t i = 0; i < oldCount; ++i)
        {
            const size_t match = generated.m_assignment[i];
            if (match == Core::x_maxAtoms)
            {
                continue;
            }

            DOCTEST_REQUIRE(lower <= match);
            DOCTEST_REQUIRE(match < peakCount);
            lower = match + 1;
            const float score = Score(generated.m_atoms[i], generated.m_peaks[match]);
            DOCTEST_CHECK(0 <= score);
            actual.first += score;
            ++actual.second;
        }

        DOCTEST_CAPTURE(trial);
        DOCTEST_CHECK(actual.first == optimal[oldCount][peakCount].first);
        DOCTEST_CHECK(actual.second == optimal[oldCount][peakCount].second);
    }

    generated.m_atoms[0] = {-6.0f, 1e-5f, 1.0f};
    generated.m_atoms[1] = {-3.0f, 0.1f, 1.0f};
    generated.m_peaks[0] = {-6.5f, 0x1p-25f};
    generated.m_peaks[1] = {-6.0f, 0x1p-25f};
    generated.m_peaks[2] = {-3.0f, 1.0f};
    SpectralMatcher32::Process(generated, {2, 3});
    DOCTEST_CHECK(generated.m_assignment[0] == 1);
    DOCTEST_CHECK(generated.m_assignment[1] == 2);
}

DOCTEST_TEST_CASE("SpectralModel tracking weighs strength against octave distance")
{
    for (float frequency : {0.01f, 0.10f})
    {
        for (float farMagnitude : {1.0f, 10.0f})
        {
            Core core;
            core.m_model.m_count = 1;
            core.m_model.m_atoms.m_entries[0] = MakeAtom(frequency, 0.5f, 1.0);
            const float nearby = AtOctaveDistance(frequency, 0.01f);
            const float farther = AtOctaveDistance(frequency, 0.08f);
            Track(core, MakeTracking(0.1f), {{nearby, 0.9f, 0.0f}, {farther, farMagnitude, 0.0f}});
            const auto* atom = FindAtom(core, 1.0);
            DOCTEST_REQUIRE(atom);
            DOCTEST_CHECK(std::get<0>(*atom) == doctest::Approx(farMagnitude == 1.0f ? nearby : farther));
            DOCTEST_CHECK(std::get<2>(*atom) == doctest::Approx(farMagnitude == 1.0f ? 0.9f : farMagnitude));
        }
    }
}

DOCTEST_TEST_CASE("SpectralModel unmatched atoms use the held lane for domination and decay")
{
    const float oldDensities[] = {0.249999f, 0.25f, 0.250001f, 1.0f};
    const float peakDensities[] = {1.0f, 1.0f, 1.0f, 0.01f};
    const bool expectedAlive[] = {true, true, true, false};
    const float low = 0.015625f;
    const float high = AtOctaveDistance(low, 0.25f);
    for (size_t i = 0; i < 4; ++i)
    {
        Core core;
        auto input = MakeTracking(1.0f);
        input.m_decay = Uniform(0.0f);
        input.m_density[0] = oldDensities[i];
        input.m_density[1] = peakDensities[i];
        core.m_model.m_count = 2;
        core.m_model.m_atoms.m_entries[0] = MakeAtom(low, 0.25f, 1.0);
        core.m_model.m_atoms.m_entries[1] = MakeAtom(high, 1.0f, 2.0);
        std::get<4>(core.m_model.m_atoms.m_entries[1]) = {0.0f, 1};
        Track(core, input, {{high, 1.0f, 0.0f}});

        const auto* tail = FindAtom(core, 1.0);
        DOCTEST_REQUIRE((tail != nullptr) == expectedAlive[i]);
        if (tail)
        {
            DOCTEST_CHECK(std::get<6>(*tail) == doctest::Approx(0.25f));
        }

        DOCTEST_CHECK(core.m_model.m_count == (expectedAlive[i] ? 2 : 1));
    }
}

DOCTEST_TEST_CASE("SpectralModel unclaimed peak suppresses the old tail before its attack")
{
    Core core;
    auto input = MakeTracking(1.0f);
    input.m_density[1] = 0.1f;
    input.m_attack = Uniform(0.1f);
    input.m_decay = Uniform(0.0f);
    const float low = 0.015625f;
    const float middle = AtOctaveDistance(low, 0.25f);
    const float high = AtOctaveDistance(low, 0.5f);
    core.m_model.m_count = 2;
    core.m_model.m_atoms.m_entries[0] = MakeAtom(low, 0.1f, 1.0);
    core.m_model.m_atoms.m_entries[1] = MakeAtom(middle, 0.1f, 2.0);
    std::get<4>(core.m_model.m_atoms.m_entries[1]) = {0.0f, 1};

    Track(core, input, {{middle, 0.3f, 0.0f}, {high, 1.0f, 0.0f}});

    DOCTEST_CHECK(core.m_model.m_matcher.m_assignment[1] == Core::x_maxAtoms);
    DOCTEST_CHECK_FALSE(core.m_model.m_claimed[0]);
    DOCTEST_CHECK(FindAtom(core, 2.0) == nullptr);
    DOCTEST_REQUIRE(core.m_model.m_count == 2);
    DOCTEST_CHECK(std::get<0>(core.m_model.m_atoms.m_entries[1]) == doctest::Approx(middle));
    DOCTEST_CHECK(std::get<6>(core.m_model.m_atoms.m_entries[1]) == doctest::Approx(0.03f));
}

DOCTEST_TEST_CASE("SpectralModel weak matches hold the pitch target and parameter lane")
{
    Core core;
    auto input = MakeTracking(1.0f);
    input.m_attack = Uniform(0.5f);
    input.m_decay = {0.25f, 1.0f, 0.25f, 0.25f};
    input.m_portamento = {0.5f, 1.0f, 0.5f, 0.5f};
    const float low = 0.015625f;
    const float high = AtOctaveDistance(low, 0.25f);
    core.m_model.m_atoms.m_entries[0] = MakeAtom(low, 1.0f, 0.375);
    std::get<5>(core.m_model.m_atoms.m_entries[0]) = 0.5f * low;
    core.m_model.m_count = 1;
    Track(core, input, {{high, 0.5f, 0.25f}});

    DOCTEST_REQUIRE(core.m_model.m_count == 1);
    auto [target, logFrequency, measured, phase, lane, synthesized, level, identity] = core.m_model.m_atoms.m_entries[0];
    DOCTEST_CHECK(target == low);
    DOCTEST_CHECK(logFrequency == std::log2(low));
    DOCTEST_CHECK(measured == 0.5f);
    DOCTEST_CHECK(phase == 0.0f);
    DOCTEST_CHECK(std::get<1>(lane) == 0);
    DOCTEST_CHECK(synthesized == low * 0.75f);
    DOCTEST_CHECK(level == 0.875f);
    DOCTEST_CHECK(identity == 0.375);

    Track(core, input, {{high, 1.0f, 0.25f}});
    DOCTEST_REQUIRE(core.m_model.m_count == 1);
    std::tie(target, logFrequency, measured, phase, lane, synthesized, level, identity) = core.m_model.m_atoms.m_entries[0];
    DOCTEST_CHECK(target == high);
    DOCTEST_CHECK(logFrequency == doctest::Approx(std::log2(high)));
    DOCTEST_CHECK(phase == 0.25f);
    DOCTEST_CHECK(std::get<1>(lane) == 1);
    DOCTEST_CHECK(synthesized == doctest::Approx(high));
    DOCTEST_CHECK(level == 0.9375f);
    DOCTEST_CHECK(identity == 0.375);
}

DOCTEST_TEST_CASE("SpectralModel weak matches cannot move the anchor outside the density window")
{
    Core core;
    auto input = MakeTracking(0.25f);
    input.m_decay = Uniform(0.0f);
    constexpr float initial = 0.1f;
    core.m_model.m_count = 1;
    core.m_model.m_atoms.m_entries[0] = MakeAtom(initial, 1.0f, 1.0);
    Track(core, input, {{AtOctaveDistance(initial, 0.2f), 0.1f, 0.0f}});
    DOCTEST_REQUIRE(core.m_model.m_count == 1);
    DOCTEST_CHECK(core.m_model.m_matcher.m_assignment[0] == 0);
    DOCTEST_CHECK(std::get<0>(core.m_model.m_atoms.m_entries[0]) == initial);

    const float outside = AtOctaveDistance(initial, 0.4f);
    Track(core, input, {{outside, 0.1f, 0.0f}});
    DOCTEST_CHECK(core.m_model.m_matcher.m_assignment[0] == Core::x_maxAtoms);
    DOCTEST_REQUIRE(core.m_model.m_count == 2);
    DOCTEST_CHECK(std::get<0>(core.m_model.m_atoms.m_entries[0]) == initial);
    DOCTEST_CHECK(std::get<6>(core.m_model.m_atoms.m_entries[0]) == 1.0f);
    DOCTEST_CHECK(std::get<0>(core.m_model.m_atoms.m_entries[1]) == outside);
}

DOCTEST_TEST_CASE("SpectralModel pitch takeover compares the raw peak to the pre-merge envelope")
{
    for (float magnitude : {0.999f, 1.0f, 1.001f})
    {
        Core core;
        core.m_model.m_count = 1;
        core.m_model.m_atoms.m_entries[0] = MakeAtom(0.125f, 1.0f, 1.0);
        Track(core, MakeTracking(1.0f), {{0.1875f, magnitude, 0.0f}});
        DOCTEST_REQUIRE(core.m_model.m_count == 1);
        const auto& atom = core.m_model.m_atoms.m_entries[0];
        const float target = magnitude < 1.0f ? 0.125f : 0.1875f;
        DOCTEST_CHECK(std::get<0>(atom) == target);
        DOCTEST_CHECK(std::get<5>(atom) == target);
        DOCTEST_CHECK(std::get<6>(atom) == magnitude);
    }
}

DOCTEST_TEST_CASE("SpectralModel clears stale matches when either side is empty")
{
    Core core;
    const auto input = MakeTracking(0.25f);
    Track(core, input, {{0.0625f, 1.0f, 0.0f}});
    DOCTEST_REQUIRE(core.m_model.m_count == 1);
    Track(core, input, {{0.0625f, 1.0f, 0.0f}});
    DOCTEST_CHECK(core.m_model.m_matcher.m_assignment[0] == 0);
    DOCTEST_CHECK(core.m_model.m_claimed[0]);

    Track(core, input, {});
    DOCTEST_CHECK(core.m_model.m_matcher.m_assignment[0] == Core::x_maxAtoms);
    DOCTEST_CHECK(core.m_model.m_count == 0);
    Track(core, input, {{0.0625f, 1.0f, 0.0f}});
    DOCTEST_REQUIRE(core.m_model.m_count == 1);
    DOCTEST_CHECK_FALSE(core.m_model.m_claimed[0]);
}

DOCTEST_TEST_CASE("SpectralModel residual smoothing attacks and decays independently per bin")
{
    Core core;
    const Core::TrackingInput input{{2.0f}, {0, Uniform(1.0f), Uniform(0.5f), Uniform(0.25f), Uniform(1.0f), Uniform(1.0f)}};
    for (size_t k : {12, 200})
    {
        core.m_analysis.m_components[k].m_real[0] = 1.0f;
    }

    core.AnalyzeSpectrum(input);
    for (size_t k : {12, 200})
    {
        DOCTEST_CHECK(core.m_model.m_residual[k] == 0.5f);
        core.m_analysis.m_components[k].m_real[0] = 0.0f;
    }

    core.AnalyzeSpectrum(input);
    DOCTEST_CHECK(core.m_model.m_residual[12] == 0.375f);
    DOCTEST_CHECK(core.m_model.m_residual[200] == 0.375f);
    DOCTEST_CHECK(core.m_model.m_residual[13] == 0.0f);
    const auto& cached = Core::x_binLogs.m_values;
    DOCTEST_CHECK(cached[0] == cached[1]);
    DOCTEST_CHECK(cached[12] == doctest::Approx(std::log2(12.0f / Core::x_tableSize) + 10.0f));
}

DOCTEST_TEST_CASE("SpectralModel extracts Hann tone magnitude and phase and cancels its spectrum")
{
    for (float bin : {32.0f, 32.125f, 32.25f, 32.499f, 32.5f, 32.501f, 32.75f, 32.875f})
    {
        for (float phase : {0.0f, 0.125f, 0.37f, 0.9f})
        {
            for (float amplitude : {0.01f, 0.1f})
            {
                DOCTEST_CAPTURE(bin);
                DOCTEST_CAPTURE(phase);
                DOCTEST_CAPTURE(amplitude);
                Core core;
                auto window = Tone(bin, amplitude, phase);
                Core::MonoDFT raw;
                raw.Transform(window);
                core.Analyze(window, {{1e-4f}, {8, Uniform(1.0f), Uniform(1.0f), Uniform(1.0f), Uniform(1.0f), Uniform(1.0f)}});
                DOCTEST_REQUIRE(core.m_model.m_extraction.m_count == 1);
                const auto [frequency, magnitude, startPhase] = core.m_model.m_extraction.m_peaks.m_entries[0];
                DOCTEST_CHECK(std::abs(std::remainder(startPhase - phase, 1.0f)) < (bin == 32.0f ? 1e-5 : 0.01));
                DOCTEST_CHECK(std::abs(magnitude - amplitude / 4.0f) < amplitude / 4.0f * 0.005f);
                DOCTEST_CHECK(Energy(core.m_analysis) < (bin == 32.0f ? 1e-7 : 0.002) * Energy(raw));
            }
        }
    }
}

DOCTEST_TEST_CASE("SpectralModel retains residual bins and never increases overlapping tone energy")
{
    for (size_t budget : {1, 8})
    {
        for (float spacing : {1.0f, 1.5f, 2.0f, 4.0f})
        {
            for (int phaseIndex = 0; phaseIndex < 32; ++phaseIndex)
            {
                DOCTEST_CAPTURE(budget);
                DOCTEST_CAPTURE(spacing);
                DOCTEST_CAPTURE(phaseIndex);
                auto window = Tone(32.0f, 0.1f, 0.0f);
                const auto second = Tone(32.0f + spacing, 0.1f, phaseIndex / 32.0f);
                for (size_t i = 0; i < Core::x_tableSize; ++i)
                {
                    window.m_table[i] += second.m_table[i];
                }

                Core core;
                Core::MonoDFT raw;
                raw.Transform(window);
                core.Analyze(window, {{1e-4f}, {budget, Uniform(1.0f), Uniform(1.0f), Uniform(1.0f), Uniform(1.0f), Uniform(1.0f)}});
                DOCTEST_REQUIRE(core.m_model.m_extraction.m_count > 0);
                DOCTEST_CHECK(Energy(core.m_analysis) <= Energy(raw) * (1.0 + 1e-6));
                for (size_t k = 1; k < Core::x_maxComponents; ++k)
                {
                    DOCTEST_CHECK(core.m_model.m_residual[k] == doctest::Approx(std::abs(core.m_analysis.m_components[k][0])).epsilon(1e-6));
                }
            }
        }
    }
}
