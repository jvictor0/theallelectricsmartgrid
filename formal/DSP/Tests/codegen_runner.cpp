#include "PackedCopy.hpp"
#include "PolyXFaderCore.hpp"
#include "PolyXFaderMorph.hpp"
#include "TPTSVFLowPass.hpp"
#include "TPTSVFHighPass.hpp"
#include "TPTSVFBandPass.hpp"
#include "TPTSVFNotch.hpp"
#include "TPTSVFAllPass.hpp"
#include "OnePoleZOHLowPass.hpp"
#include "OnePoleTPTLowPass.hpp"
#include "OnePoleTPTHighPass.hpp"
#include "TPTBaseWidth.hpp"
#include "TPTSVF.hpp"
#include "MorphingTPTSVF.hpp"
#include "TPTSVF4PoleHighPass.hpp"
#include "TPTSVF4PoleLowPass.hpp"
#include "TPTSVF4PoleBandPass.hpp"
#include "TPTLadder.hpp"
#include "SwapProcessor.hpp"
#include "GainProcessor.hpp"
#include "FMAProcessor.hpp"
#include "FMAProcessor32.hpp"
#include "CoupledProcessor.hpp"
#include "CompactResetProbe.hpp"
#include "IndexedStateFold.hpp"
#include "BoundedEdit.hpp"
#include "BoundedExit.hpp"
#include "RecordUpdate.hpp"
#include "ReadBorrowedSample.hpp"
#include "ReplaceBorrowedSample.hpp"

#include <algorithm>
#include <array>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <type_traits>

struct BorrowedSampleStorage
{
    std::array<double, 2> m_samples{1.5, 2.75};
    mutable size_t m_reads = 0;

    double GetSample(size_t lane, size_t sample) const
    {
        assert(lane == 0);
        ++m_reads;
        return m_samples[sample];
    }

    void PutSample(size_t lane, size_t sample, double value)
    {
        assert(lane == 0);
        m_samples[sample] = value;
    }
};

struct BorrowedSampleInput
{
    bool m_second;
    double m_replacement;
};

void VerifyBorrowedEffectReturns()
{
    const BorrowedSampleStorage readOnly;
    assert(ReadBorrowedSample::Process(readOnly, BorrowedSampleInput{false, 0}) == 1.5);
    assert(ReadBorrowedSample::Process(readOnly, BorrowedSampleInput{true, 0}) == 2.75);
    assert(readOnly.m_reads == 2);

    BorrowedSampleStorage writable;
    const auto result = ReplaceBorrowedSample::Process(writable, BorrowedSampleInput{false, 4.5});
    assert(result.m_previous == 1.5);
    assert(result.m_current == 4.5);
    assert(writable.m_samples[0] == 4.5);
    assert(writable.m_reads == 2);
}

template<typename Value, typename Bits>
Value FromBits(Bits bits)
{
    static_assert(sizeof(Value) == sizeof(Bits));
    Value value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

template<typename Bits, typename Value>
Bits ToBits(Value value)
{
    static_assert(sizeof(Value) == sizeof(Bits));
    Bits bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

// Read compact memory followed by exposed observations, process once, and
// compare the retained values with the original Lean model.
//
template<typename Processor, size_t Count, size_t Outputs>
bool RunFlat()
{
    static_assert(sizeof(typename Processor::State) == (Count - Outputs) * sizeof(double));
    std::array<double, Count> values;
    for (double& value : values)
    {
        uint64_t bits;
        if (!(std::cin >> bits))
        {
            return false;
        }

        value = FromBits<double>(bits);
    }

    uint64_t x;
    if (!(std::cin >> x))
    {
        return false;
    }

    Processor processor{};
    std::memcpy(&processor.m_state, values.data(), sizeof(processor.m_state));
    if constexpr (Outputs != 0)
    {
        static_assert(sizeof(processor.m_output) == Outputs * sizeof(double));
        std::memcpy(&processor.m_output, values.data() + Count - Outputs, sizeof(processor.m_output));
    }

    typename Processor::Input input{FromBits<double>(x)};
    processor.Process(input);
    std::memcpy(values.data(), &processor.m_state, sizeof(processor.m_state));
    if constexpr (Outputs != 0)
    {
        std::memcpy(values.data() + Count - Outputs, &processor.m_output, sizeof(processor.m_output));
    }

    for (size_t i = 0; i < Count; ++i)
    {
        std::cout << (i == 0 ? "" : " ") << ToBits<uint64_t>(values[i]);
    }

    std::cout << '\n';
    return true;
}

bool RunFlatKind(const std::string& kind, bool& known)
{
    known = true;
    if (kind == "zoh")
    {
        return RunFlat<OnePoleZOHLowPass, 2, 0>();
    }

    if (kind == "tpt")
    {
        return RunFlat<OnePoleTPTLowPass, 3, 1>();
    }

    if (kind == "tptHigh")
    {
        return RunFlat<OnePoleTPTHighPass, 3, 1>();
    }

    if (kind == "baseWidth")
    {
        return RunFlat<TPTBaseWidth, 5, 1>();
    }

    if (kind == "svfLowPass")
    {
        return RunFlat<TPTSVFLowPass, 7, 1>();
    }

    if (kind == "svfHighPass")
    {
        return RunFlat<TPTSVFHighPass, 7, 1>();
    }

    if (kind == "svfBandPass")
    {
        return RunFlat<TPTSVFBandPass, 7, 1>();
    }

    if (kind == "svfNotch")
    {
        return RunFlat<TPTSVFNotch, 7, 1>();
    }

    if (kind == "svfAllPass")
    {
        return RunFlat<TPTSVFAllPass, 7, 1>();
    }

    if (kind == "svf")
    {
        return RunFlat<TPTSVF, 11, 5>();
    }

    if (kind == "morph")
    {
        return RunFlat<MorphingTPTSVF, 10, 1>();
    }

    if (kind == "svf4High")
    {
        return RunFlat<TPTSVF4PoleHighPass, 13, 1>();
    }

    if (kind == "svf4Low")
    {
        return RunFlat<TPTSVF4PoleLowPass, 13, 1>();
    }

    if (kind == "svf4Band")
    {
        return RunFlat<TPTSVF4PoleBandPass, 13, 1>();
    }

    if (kind == "ladder")
    {
        return RunFlat<TPTLadder, 10, 1>();
    }

    known = false;
    return true;
}

template<typename Processor, typename Number, typename Bits>
bool RunFMA()
{
    Bits a, c, b;
    if (!(std::cin >> a >> c >> b))
    {
        return false;
    }

    Processor processor{};
    processor.m_state = {FromBits<Number>(a), FromBits<Number>(c)};
    typename Processor::Input input{FromBits<Number>(b)};
    processor.Process(input);
    std::cout << ToBits<Bits>(processor.m_state.m_left) << ' '
              << ToBits<Bits>(processor.m_state.m_right) << ' '
              << ToBits<Bits>(processor.m_output.m_x) << '\n';
    return true;
}

template<typename Number, size_t Size>
auto PolyXFaderInput(size_t firstLane)
{
    typename PolyXFaderCore<Number, Size>::Input input{};
    input.m_size = 2;
    input.m_phaseTravel = 0.000125;
    input.m_maxSlewCycles = 0.03125;
    input.m_slewStepScale = 0.5;
    input.m_slewDoublings = 1;
    input.m_cycleRatio = {2.125, 3.375};
    input.m_minWaveMultLimit = 2;
    input.m_waveMultLimits = {3, 2};
    for (size_t lane = 0; lane < Size; ++lane)
    {
        const auto channel = static_cast<Number>(firstLane + lane);
        input.m_phaseShift[lane] = channel * 0.125;
        input.m_mult[lane] = 1.25 + channel * 0.75;
        input.m_attackFrac[lane] = 0.25 + channel * 0.125;
        input.m_shape[lane] = 0.25 + channel * 0.25;
        input.m_slope[lane] = 0.125 + 0.25 * channel;
        input.m_center[lane] = 0.125 + 0.25 * channel;
        input.m_externalWeights[0][lane] = 1;
        input.m_externalWeights[1][lane] = 0.5;
        input.m_shFade[lane] = 0.25 * channel;
        input.m_amplitude[lane] = 0.875;
    }

    return input;
}

template<typename Number, size_t Size>
void CheckPolyXFaderChannels()
{
    using Core = PolyXFaderCore<Number, Size>;
    using Mono = PolyXFaderCore<Number, 1>;
    auto input = PolyXFaderInput<Number, Size>(0);
    typename Core::State state{};
    static_assert(std::is_same_v<decltype(state.m_mixOutput), MultiChannelNumber<double, Size>>);
    state.m_holdAlpha = 0.125;
    std::array<typename Mono::Input, Size> referenceInput;
    std::array<typename Mono::State, Size> referenceState{};
    for (size_t lane = 0; lane < Size; ++lane)
    {
        referenceInput[lane] = PolyXFaderInput<Number, 1>(lane);
        referenceState[lane].m_holdAlpha = state.m_holdAlpha;
    }

    for (size_t step = 0; step < 128; ++step)
    {
        input.m_masterPhase = 67108864.0 + 0.03125 * step;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            input.m_trig[lane] = (step + lane) % 11 == 0 ? 1 : 0;
        }

        Core::Process(state, input);
        for (size_t lane = 0; lane < Size; ++lane)
        {
            auto& monoInput = referenceInput[lane];
            auto& monoState = referenceState[lane];
            monoInput.m_masterPhase = input.m_masterPhase;
            monoInput.m_trig[0] = input.m_trig[lane];
            Mono::Process(monoState, monoInput);
            assert(std::abs(state.m_output[lane] - monoState.m_output[0]) < 2e-6);
            assert(std::abs(state.m_mixOutput[lane] - monoState.m_mixOutput[0]) < 2e-6);
        }
    }

    assert(state.m_mixOutput[0] > 0.03);
}

void CheckPolyXFaderShapes()
{
    constexpr size_t x_samples = 16384;
    for (size_t i = 0; i <= x_samples; ++i)
    {
        const auto ramp = static_cast<float>(i) / x_samples;
        const double raised = (1 - std::cos(M_PI * ramp)) * 0.5;
        const double t = 8 * (2 * raised - 1);
        const double square = t * t;
        const double hard = (1 + std::clamp(t * (27 + square) / (27 + 9 * square), -1.0, 1.0)) * 0.5;
        assert(std::abs(PolyXFaderMorph::Evaluate({0.5f}, ramp) - raised) < 3e-6);
        assert(std::abs(PolyXFaderMorph::Evaluate({1.0f}, ramp) - hard) < 3e-5);
        const auto phases = MultiChannelNumber<float, 3>(ramp, 1 - ramp, 0.5f * ramp);
        assert(Math4096::Cos2piUnit(phases) == Math4096::Cos2pi(phases));
        assert(Math4096::Sin2piUnit(phases) == Math4096::Sin2pi(phases));
        assert(std::abs(0.5f * (1 - Math4096::CosPiUnit(phases)[0]) - raised) < 3e-6);
        assert(std::abs(0.5f * (1 + Math4096::SatNegCosPiUnit(phases)[0]) - hard) < 3e-5);
    }
}

int main()
{
    using Copy = PackedCopy<float, 3>;
    using PackedFloat = Copy::Vector;
    const Copy::Input packedInput{{PackedFloat(1.0f, 2.0f, 3.0f), PackedFloat(-4.0f, 5.0f, 6.0f)}};
    Copy::State packedState{};
    Copy::Process(packedState, packedInput);
    assert(packedState.m_samples == packedInput.m_samples);

    CheckPolyXFaderShapes();
    CheckPolyXFaderChannels<float, 3>();
    CheckPolyXFaderChannels<float, 4>();
    CheckPolyXFaderChannels<double, 3>();

    struct RecordState
    {
        double m_left;
        double m_right;
        std::array<double, 2> m_values;
    };

    RecordState record{1, 2, {3, 4}};
    const auto swapped = RecordUpdate::Process(record, {true, false, 1});
    assert(swapped == 2);
    assert(record.m_left == 2 && record.m_right == 1 && record.m_values[1] == 2);
    const auto incremented = RecordUpdate::Process(record, {false, false, 0});
    assert(incremented == 4);
    assert(record.m_left == 2 && record.m_right == 2 && record.m_values[0] == 2);
    record = {5, 6, {7, 8}};
    const auto restored = RecordUpdate::Process(record, {true, true, 0});
    assert(restored == 11);
    assert(record.m_left == 5 && record.m_right == 6 && record.m_values[0] == 7);
    VerifyBorrowedEffectReturns();

    IndexedStateFold fold{};
    IndexedStateFold::Input indexedInput{};
    fold.m_state = {1, 2};
    indexedInput.m_values.back() = 7;
    fold.Process(indexedInput);
    assert(fold.m_state.m_left == 2);
    assert(fold.m_state.m_right == 8);
    assert(fold.m_output.m_x == 385);

    BoundedEdit edit{};
    BoundedEdit::Input editInput{256, 2, true};
    edit.Process(editInput);
    assert(edit.m_state.m_values[255] == 2);
    assert(edit.m_state.m_values[256] == 0);
    editInput = {257, 3, true};
    edit.Process(editInput);
    assert(edit.m_state.m_values[255] == 5);
    assert(edit.m_state.m_values[256] == 3);
    editInput.m_enabled = false;
    edit.Process(editInput);
    assert(edit.m_state.m_values[255] == 5);
    assert(edit.m_state.m_values[256] == 3);

    BoundedExit exit{};
    BoundedExit::Input exitInput{257, 2, true};
    exit.Process(exitInput);
    assert(exit.m_state.m_x == 8);

    CompactResetProbe resetProbe{};
    resetProbe.m_state = {0.25, 3.75};
    resetProbe.m_output.m_x = -7;
    resetProbe.Reset();
    assert(resetProbe.m_state.m_G == 0.25);
    assert(resetProbe.m_state.m_s == 0);
    assert(resetProbe.m_output.m_x == 3.75);

    std::string kind;
    while (std::cin >> kind)
    {
        bool known;
        if (!RunFlatKind(kind, known))
        {
            return 1;
        }

        if (known)
        {
            continue;
        }

        if (kind == "fma" || kind == "fma32")
        {
            const bool success = kind == "fma" ? RunFMA<FMAProcessor, double, uint64_t>()
                : RunFMA<FMAProcessor32, float, uint32_t>();
            if (!success)
            {
                return 1;
            }
        }
        else if (kind == "swap")
        {
            uint64_t left, right, x;
            unsigned reset;
            if (!(std::cin >> left >> right >> x >> reset))
            {
                return 1;
            }

            SwapProcessor processor{{FromBits<double>(left), FromBits<double>(right)}, {0.0, 0.0}};
            SwapProcessor::Input input{FromBits<double>(x), reset != 0};
            processor.Process(input);
            std::cout << ToBits<uint64_t>(processor.m_state.m_left) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_right) << ' '
                      << ToBits<uint64_t>(processor.m_output.m_oldLeft) << ' '
                      << ToBits<uint64_t>(processor.m_output.m_sum) << '\n';
        }
        else if (kind == "gain")
        {
            uint32_t gain, x;
            if (!(std::cin >> gain >> x))
            {
                return 1;
            }

            GainProcessor processor{{FromBits<float>(gain)}, {0.0f, false}};
            GainProcessor::Input input{FromBits<float>(x)};
            processor.Process(input);
            std::cout << ToBits<uint32_t>(processor.m_state.m_gain) << ' '
                      << ToBits<uint32_t>(processor.m_output.m_y) << ' '
                      << static_cast<unsigned>(processor.m_output.m_same) << '\n';
        }
        else if (kind == "coupled")
        {
            uint64_t first, second, x;
            if (!(std::cin >> first >> second >> x))
            {
                return 1;
            }

            CoupledProcessor processor{};
            processor.m_state.m_model.m_A = {{{0.75, -0.125}, {0.25, 0.5}}};
            processor.m_state.m_model.m_B = {0.5, -0.25};
            processor.m_state.m_model.m_C = {0.75, -0.5};
            processor.m_state.m_model.m_D = 0.125;
            processor.m_state.m_q = {FromBits<double>(first), FromBits<double>(second)};
            CoupledProcessor::Input input{FromBits<double>(x)};
            processor.Process(input);
            std::cout << ToBits<uint64_t>(processor.m_state.m_model.m_A[0][0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_A[0][1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_A[1][0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_A[1][1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_B[0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_B[1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_C[0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_C[1]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_model.m_D) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_q[0]) << ' '
                      << ToBits<uint64_t>(processor.m_state.m_q[1]) << ' '
                      << ToBits<uint64_t>(processor.m_output.m_y) << '\n';
        }
        else
        {
            std::cerr << "Unknown processor: " << kind << '\n';
            return 1;
        }
    }
}
