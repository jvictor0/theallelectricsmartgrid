#include "FourierExpandedGrid.hpp"
#include "FourierSameGrid.hpp"
#include "SharedFourierEngine.hpp"
#include "SharedFourierHost.hpp"
#include "FourierStorage.hpp"
#include "GatherRetainingSource.hpp"
#include "ObjectGather.hpp"
#include "PackedWavetableGather.hpp"
#include "ReplaceAfterFiniteRead.hpp"
#include "MorphingWaveTable.hpp"
#include <algorithm>
#include <cassert>
#include <cmath>
#include <iterator>
#include <memory>

template<typename Kernel, size_t Size>
void CheckGather()
{
    auto state = std::make_unique<typename Kernel::State>();
    typename Kernel::Input input{};
    for (size_t lane = 0; lane < Size; ++lane)
    {
        const size_t level = (24 + 19 * lane) % 25;
        const size_t sample = (1023 + 257 * lane) % 1024;
        input.m_level[lane] = level;
        input.m_sample[lane] = sample;
        input.m_age[lane] = 513 * (lane + 1);
        for (size_t component = 0; component < Size; ++component)
        {
            const auto value = static_cast<int>(8 * lane + component);
            state->m_table[level].m_samples[sample][component] = value;
            std::get<0>(state->m_indexed[level])[sample][component] = value + 64;
        }
    }

    for (size_t selected = 0; selected < Size; ++selected)
    {
        input.m_selectedLane = selected;
        const auto output = Kernel::Process(*state, input);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            assert(output.m_fromFunction[lane] == 9 * lane);
            assert(output.m_fromVector[lane] == 9 * lane + 64);
            assert(output.m_broadcast[lane] == 9 * selected);
            assert(output.m_ages[lane] == 513 * (lane + 1));
        }
    }
}

void CheckGatherRetainingSource()
{
    using Kernel = GatherRetainingSource<float, 3>;
    Kernel::Input input{};
    for (size_t lane = 0; lane < 3; ++lane)
    {
        for (size_t component = 0; component < 3; ++component)
        {
            const auto value = static_cast<float>(3 * lane + component);
            input.m_positive[lane][component] = value;
            input.m_negative[lane][component] = -value - 1;
        }
    }

    Kernel::State state{};
    for (size_t selected = 0; selected < 3; ++selected)
    {
        input.m_enabled = static_cast<decltype(input.m_enabled)>(1u << selected);
        const auto output = Kernel::Process(state, input);
        assert(state.m_retained == (selected == 0 ? input.m_positive[0] : input.m_negative[0]));
        for (size_t lane = 0; lane < 3; ++lane)
        {
            const auto& source = lane == selected ? input.m_positive[lane] : input.m_negative[lane];
            assert(output[lane] == source[lane]);
        }
    }
}

template<typename Number, size_t Size>
void CheckMorphingWaveTable()
{
    using Morph = MorphingWaveTableGeneric<Number, Size>;
    using Vector = typename Morph::Vector;
    using Bank = typename Morph::Bank;
    using Table = typename Bank::Table;
    auto packed = std::make_unique<std::array<Bank, 2>>();
    for (size_t side = 0; side < 2; ++side)
    {
        for (size_t level = 0; level < AdaptiveWaveTableLevels::x_maxLevels; ++level)
        {
            for (size_t sample = 0; sample < Table::x_tableSize; ++sample)
            {
                for (size_t lane = 0; lane < Size; ++lane)
                {
                    const auto value = 8 * side + lane + level + sample % 16;
                    (*packed)[side].m_levels[level].m_table[sample][lane] = static_cast<Number>(value) / 32;
                }
            }
        }
    }

    Morph morph;
    const Vector phase = Vector::Splat(static_cast<Number>(0.125));
    const Vector frequency = Vector::Splat(1);
    const Vector limit = Vector::Splat(2);
    Vector expectedLeft, expectedRight;
    for (size_t lane = 0; lane < Size; ++lane)
    {
        expectedLeft[lane] = static_cast<Number>((lane + 0.5) / 32);
        expectedRight[lane] = expectedLeft[lane] + static_cast<Number>(0.25);
    }

    assert(morph.SetLeftBank(&(*packed)[0]) == nullptr);
    assert(morph.Evaluate(phase, frequency, limit, Vector{}) == expectedLeft);
    assert(morph.Evaluate(phase, frequency, limit, Vector::Splat(1)) == Vector{});
    assert(morph.SetRightBank(&(*packed)[1]) == nullptr);
    assert(morph.SetLeftBank(nullptr) == &(*packed)[0]);
    assert(morph.Evaluate(phase, frequency, limit, Vector{}) == Vector{});
    assert(morph.Evaluate(phase, frequency, limit, Vector::Splat(1)) == expectedRight);
    assert(morph.SetLeftBank(&(*packed)[0]) == nullptr);

    using GatherKernel = PackedWavetableGather<Number, Size>;
    typename GatherKernel::Input gatherInput{};
    struct
    {
        typename Morph::PackedTablesView m_banks;
    } gatherState{{(*packed)[0]}};
    for (size_t lane = 0; lane < Size; ++lane)
    {
        gatherInput.m_levels[lane] = (24 + 19 * lane) % AdaptiveWaveTableLevels::x_maxLevels;
        gatherInput.m_samples[lane] = (1023 + 257 * lane) % Table::x_tableSize;
    }

    const auto gathered = GatherKernel::Process(gatherState, gatherInput);
    for (size_t lane = 0; lane < Size; ++lane)
    {
        assert(gathered[lane] == (*packed)[0].m_levels[gatherInput.m_levels[lane]].m_table[gatherInput.m_samples[lane]][lane]);
    }

    const auto& cutoffs = x_adaptiveWaveTableLevels.m_components;
    const auto firstMaximum = std::find(std::begin(cutoffs), std::end(cutoffs), AdaptiveWaveTableLevels::x_maxComponents);
    const auto maxLevel = static_cast<Number>(firstMaximum - std::begin(cutoffs));
    struct PlaybackCase
    {
        Number m_frequency;
        Number m_limit;
        Number m_level;
    };
    const PlaybackCase x_cases[] = {
        {1, 0, -1}, {1, 1, 0}, {1, 2, 0.5}, {1, 3, 1}, {1, 3.5, 1.5}, {1, 4.5, 2.5},
        {0, 1, maxLevel}, {1, 1024, maxLevel},
    };
    for (size_t sample = 0; sample < 2048; ++sample)
    {
        Vector phase, freq, limit, blend, expected;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const auto& playback = x_cases[(sample / 16 + lane) % std::size(x_cases)];
            const size_t index = sample + 31 * lane;
            phase[lane] = static_cast<Number>(index + 0.25) / 1024 - 1;
            freq[lane] = playback.m_frequency;
            limit[lane] = playback.m_limit;
            blend[lane] = static_cast<Number>((sample + 5 * lane) % 17) / 16;
            // The fixture has the same affine ramp in every band, with a
            // discontinuity every 16 samples including the full-table wrap.
            //
            const auto ramp = static_cast<Number>(3 * (index % 16) + (index + 1) % 16) / 4;
            expected[lane] = playback.m_level < 0 ? 0 :
                (static_cast<Number>(lane) + playback.m_level + ramp + 8 * blend[lane]) / 32;
        }

        assert(morph.Evaluate(phase, freq, limit, blend) == expected);
    }

    const Morph empty;
    assert(empty.Evaluate(Vector{}, Vector::Splat(1), Vector{}, Vector{}) == Vector{});
    assert(empty.Evaluate(Vector{}, Vector::Splat(1), Vector::Splat(1), Vector{}) == Vector{});
}

template<size_t Size>
void CheckAdaptiveWaveTableBuilder()
{
    using Builder = AdaptiveWaveTableBuilder<float, Size>;
    auto builder = std::make_unique<Builder>();
    auto bank = std::make_unique<typename Builder::Bank>();
    for (size_t bin = 0; bin < builder->m_harmonics.size(); ++bin)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            builder->m_harmonics[bin][lane] = static_cast<float>(
                std::cos(static_cast<double>(bin + lane)) / (bin + 1));
        }
    }

    for (size_t level = 0; level < AdaptiveWaveTableLevels::x_maxLevels; ++level)
    {
        assert(!builder->IsReady());
        builder->BuildNext(*bank);
        assert(builder->m_next == level + 1);
        const auto& spectrum = builder->m_spectrum.m_components;
        const auto rms = bank->m_levels[level].RMSAmplitude();
        const size_t limit = x_adaptiveWaveTableLevels.m_components[level];
        for (size_t lane = 0; lane < Size; ++lane)
        {
            assert(spectrum[0].m_real[lane] == 0);
            assert(spectrum[1].m_real[lane] == 0.5f);
            double slope = 0;
            double alternatingSlope = 0;
            for (size_t bin = 2; bin < builder->m_harmonics.size(); ++bin)
            {
                const float coefficient = spectrum[bin].m_real[lane];
                assert(spectrum[bin].m_imag[lane] == 0);
                if (limit < 3 || limit < bin)
                {
                    assert(coefficient == 0);
                }

                const double weighted = bin * static_cast<double>(coefficient);
                slope += weighted;
                alternatingSlope += bin % 2 == 0 ? weighted : -weighted;
            }

            assert(std::abs(slope) < 2e-5);
            assert(std::abs(alternatingSlope) < 2e-5);
            assert(std::abs(rms[lane] - std::sqrt(0.5)) < 2e-6);
        }
    }

    assert(builder->IsReady());
}

template<typename Kernel, typename Number, size_t Size, size_t OutputSamples>
void CheckTransform()
{
    using Ports = FourierStorage<Number, Size, 1024, OutputSamples>;
    struct Buffers
    {
        typename Ports::Input m_input;
        typename Ports::Spectrum m_analysis;
        typename Ports::Spectrum m_synthesis;
        typename Ports::Output m_output;
        typename Ports::Workspace m_workspace;
    };

    auto buffers = std::make_unique<Buffers>();
    struct State
    {
        Ports m_ports;
    };

    State state{{buffers->m_input, {buffers->m_analysis}, {buffers->m_synthesis},
        buffers->m_output, buffers->m_workspace}};
    const auto turn = [](size_t index, size_t size)
    {
        return 2 * std::acos(-1.0) * index / size;
    };

    const auto tone = [](size_t lane, double angle)
    {
        const double amplitude = (lane + 1) / 16.0;
        return amplitude * std::cos(angle) + (0.5 - amplitude) * std::sin(angle);
    };

    constexpr size_t x_inputSamples = Ports::Input::x_tableSize;
    for (size_t i = 0; i < x_inputSamples; ++i)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const double nyquist = i % 2 == 0 ? 0.125 : -0.125;
            buffers->m_input.m_table[i][lane] =
                static_cast<Number>(lane / 8.0 + tone(lane, turn(i, x_inputSamples)) + nyquist);
        }
    }

    using Vector = typename Ports::Vector;
    Kernel::Process(state, typename Kernel::Input{false, Vector{}, 0, Vector{}});
    constexpr double x_tolerance = 2e-5;
    for (size_t lane = 0; lane < Size; ++lane)
    {
        const double amplitude = (lane + 1) / 16.0;
        const auto& spectrum = buffers->m_analysis.m_components;
        assert(std::abs(spectrum[0].real()[lane] - lane / 8.0) < x_tolerance);
        assert(std::abs(spectrum[1].real()[lane] - amplitude / 2) < x_tolerance);
        assert(std::abs(spectrum[1].imag()[lane] + (0.5 - amplitude) / 2) < x_tolerance);
        assert(std::abs(spectrum[2].real()[lane]) < x_tolerance);
        assert(std::abs(spectrum[2].imag()[lane]) < x_tolerance);
    }

    for (size_t lane = 0; lane < Size; ++lane)
    {
        const double amplitude = (lane + 1) / 16.0;
        buffers->m_synthesis.m_components[0].m_real[lane] = static_cast<Number>(lane / 8.0);
        buffers->m_synthesis.m_components[1].m_real[lane] = static_cast<Number>(amplitude / 2);
        buffers->m_synthesis.m_components[1].m_imag[lane] = static_cast<Number>(-(0.5 - amplitude) / 2);
    }

    constexpr size_t x_adjustedSample = 117;
    Kernel::Process(state, typename Kernel::Input{
        true, Vector::Splat(0.125), x_adjustedSample, Vector::Splat(0.25)});
    constexpr size_t x_outputSamples = Ports::Output::x_tableSize;
    for (size_t i = 0; i < x_outputSamples; ++i)
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            const double adjustment = i == x_adjustedSample ? 0.375 : 0.125;
            const double expected = lane / 8.0 + adjustment + tone(lane, turn(i, x_outputSamples));
            assert(std::abs(buffers->m_output.m_table[i][lane] - expected) < x_tolerance);
        }
    }
}

template<typename Kernel, size_t OutputSamples>
static void CheckSharedFourier()
{
    using Ports = FourierStorage<float, 4, 1024, OutputSamples>;
    using State = typename Kernel::State;
    static_assert(sizeof(State::m_workspace) == sizeof(typename Ports::Workspace));
    auto state = std::make_unique<State>();
    typename Ports::Spectrum analysis;
    typename Ports::Output output;
    typename Ports::Workspace workspace;

    for (size_t i = 0; i < Ports::Input::x_tableSize; ++i)
    {
        for (size_t lane = 0; lane < 4; ++lane)
        {
            state->m_previous.m_table[i][lane] = std::sin(static_cast<float>(i + lane) * 0.027f);
            state->m_current.m_table[i][lane] = std::cos(static_cast<float>(i + lane) * 0.041f);
        }
    }

    for (bool previous : {true, false})
    {
        const auto& selected = previous ? state->m_previous : state->m_current;
        analysis.Transform(selected, workspace);
        const auto observed = Kernel::Process(*state, {previous, false});
        assert(observed == analysis.m_components[1].m_real[2]);
        for (size_t bin = 0; bin < Ports::Spectrum::x_maxComponents; ++bin)
        {
            assert(state->m_analysis.m_components[bin].m_real == analysis.m_components[bin].m_real);
            assert(state->m_analysis.m_components[bin].m_imag == analysis.m_components[bin].m_imag);
            state->m_synthesis.m_components[bin] = analysis.m_components[bin];
        }
    }

    analysis.InverseTransform(output, Ports::Spectrum::x_maxComponents - 1, workspace);
    Kernel::Process(*state, {false, true});
    for (size_t sample = 0; sample < OutputSamples; ++sample)
    {
        assert(state->m_output.m_table[sample] == output.m_table[sample]);
    }
}

int main()
{
    CheckGather<ObjectGather<float, 1>, 1>();
    CheckGather<ObjectGather<float, 3>, 3>();
    CheckGather<ObjectGather<double, 5>, 5>();
    CheckGather<ObjectGather<float, 8>, 8>();
    CheckGatherRetainingSource();
    ReplaceAfterFiniteRead::State state{{21.0f, 37.0f}};
    const auto saved = ReplaceAfterFiniteRead::Process(state, {1, 58.0f});
    assert(saved == 37.0f && state.m_values[0] == 58.0f && state.m_values[1] == 58.0f);
    CheckMorphingWaveTable<float, 1>();
    CheckMorphingWaveTable<float, 2>();
    CheckMorphingWaveTable<float, 3>();
    CheckMorphingWaveTable<double, 4>();
    CheckMorphingWaveTable<double, 5>();
    CheckMorphingWaveTable<float, 8>();
    CheckAdaptiveWaveTableBuilder<1>();
    CheckAdaptiveWaveTableBuilder<3>();
    CheckTransform<FourierSameGrid<float, 1>, float, 1, 1024>();
    CheckTransform<FourierSameGrid<double, 2>, double, 2, 1024>();
    CheckTransform<FourierSameGrid<float, 3>, float, 3, 1024>();
    CheckTransform<FourierExpandedGrid<double, 4>, double, 4, 2048>();
    CheckTransform<FourierExpandedGrid<float, 5>, float, 5, 2048>();
    CheckTransform<FourierExpandedGrid<float, 8>, float, 8, 2048>();
    CheckSharedFourier<SharedFourierHost, 1024>();
    CheckSharedFourier<SharedFourierEngine, 4096>();
}
