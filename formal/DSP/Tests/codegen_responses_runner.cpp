#include "OnePoleTPTLowPass.hpp"
#include "OnePoleTPTLowPassGeneric.hpp"
#include "OnePoleTPTHighPass.hpp"
#include "OnePoleTPTHighPassGeneric.hpp"
#include "TPTBaseWidth.hpp"
#include "TPTBaseWidthGeneric.hpp"
#include "TPTSVF.hpp"
#include "TPTSVFGeneric.hpp"
#include "TPTSVFLowPassGeneric.hpp"
#include "TPTSVFBandPassGeneric.hpp"
#include "TPTSVFHighPassGeneric.hpp"
#include "TPTSVFNotchGeneric.hpp"
#include "TPTSVFAllPassGeneric.hpp"
#include "MorphingTPTSVF.hpp"
#include "MorphingTPTSVFGeneric.hpp"
#include "TPTSVF4PoleLowPass.hpp"
#include "TPTSVF4PoleLowPassGeneric.hpp"
#include "TPTSVF4PoleBandPass.hpp"
#include "TPTSVF4PoleBandPassGeneric.hpp"
#include "TPTSVF4PoleHighPass.hpp"
#include "TPTSVF4PoleHighPassGeneric.hpp"
#include "TPTLadder.hpp"
#include "TPTLadderGeneric.hpp"

#include <array>
#include <cassert>
#include <cmath>
#include <complex>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <type_traits>

template<typename To, typename From>
To Bits(From value)
{
    static_assert(sizeof(To) == sizeof(From));
    To result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

std::array<double, 13> ScalarResponses(const std::array<double, 10>& v,
    const ResponseFrequencyGeneric<double>& frequency)
{
    using SVF = TPTSVF;
    SVF first{}, second{};
    first.ComputeCoefficientsFromPrepared({v[0], v[4]});
    second.ComputeCoefficientsFromPrepared({v[1], v[5]});
    const auto s1 = first.MakeSnapshot();
    const auto s2 = second.MakeSnapshot();
    const auto installed = [](double g)
    {
        return g / (1.0 + g);
    };

    return {
        OnePoleTPTLowPass::MagnitudeSquared({installed(v[0])}, frequency),
        OnePoleTPTHighPass::MagnitudeSquared({installed(v[0])}, frequency),
        TPTBaseWidth::MagnitudeSquared({{installed(v[0])}, {installed(v[1])}}, frequency),
        TPTSVF::LowPassMagnitudeSquared(s1, frequency),
        TPTSVF::BandPassMagnitudeSquared(s1, frequency),
        TPTSVF::HighPassMagnitudeSquared(s1, frequency),
        TPTSVF::NotchMagnitudeSquared(s1, frequency),
        TPTSVF::AllPassMagnitudeSquared(s1, frequency),
        MorphingTPTSVF::MagnitudeSquared({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, v[7], v[8], v[9]}, frequency),
        TPTSVF4PoleLowPass::MagnitudeSquared({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, {s2.m_k, s2.m_a1, s2.m_a2, s2.m_a3}}, frequency),
        TPTSVF4PoleBandPass::MagnitudeSquared({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, {s2.m_k, s2.m_a1, s2.m_a2, s2.m_a3}}, frequency),
        TPTSVF4PoleHighPass::MagnitudeSquared({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, {s2.m_k, s2.m_a1, s2.m_a2, s2.m_a3}}, frequency),
        TPTLadder::MagnitudeSquared({installed(v[0]), installed(v[1]), installed(v[2]), installed(v[3]), v[4]}, frequency),
    };
}

template<typename Filter>
auto CheckedPreparedResponse(const typename Filter::Snapshot& snapshot, const typename Filter::Frequency& frequency)
{
    const auto result = Filter::MagnitudeSquaredPrepared(Filter::PrepareResponse(snapshot), frequency);
    assert(result == Filter::MagnitudeSquared(snapshot, frequency));
    return result;
}

template<typename Filter, typename SVF>
auto CheckedSVFResponse(const SVF& snapshot, const typename Filter::Frequency& frequency)
{
    return CheckedPreparedResponse<Filter>(AdaptSVFCoefficients<typename Filter::Snapshot>(snapshot), frequency);
}

template<typename Number, size_t Size>
std::array<MultiChannelNumber<Number, Size>, 13> VectorResponses(const std::array<MultiChannelNumber<Number, Size>, 10>& v,
    const ResponseFrequencyGeneric<MultiChannelNumber<Number, Size>>& frequency)
{
    using SVF = TPTSVFGeneric<Number, Size>;
    SVF first{}, second{};
    first.ComputeCoefficientsFromPrepared({v[0], v[4]});
    second.ComputeCoefficientsFromPrepared({v[1], v[5]});
    const auto s1 = first.MakeSnapshot();
    const auto s2 = second.MakeSnapshot();
    const auto installed = [](MultiChannelNumber<Number, Size> g)
    {
        return g / (MultiChannelNumber<Number, Size>::Splat(static_cast<Number>(1)) + g);
    };

    return {
        OnePoleTPTLowPassGeneric<Number, Size>::MagnitudeSquared({installed(v[0])}, frequency),
        OnePoleTPTHighPassGeneric<Number, Size>::MagnitudeSquared({installed(v[0])}, frequency),
        CheckedPreparedResponse<TPTBaseWidthGeneric<Number, Size>>({{installed(v[0])}, {installed(v[1])}}, frequency),
        CheckedSVFResponse<TPTSVFLowPassGeneric<Number, Size>>(s1, frequency),
        CheckedSVFResponse<TPTSVFBandPassGeneric<Number, Size>>(s1, frequency),
        CheckedSVFResponse<TPTSVFHighPassGeneric<Number, Size>>(s1, frequency),
        CheckedSVFResponse<TPTSVFNotchGeneric<Number, Size>>(s1, frequency),
        CheckedSVFResponse<TPTSVFAllPassGeneric<Number, Size>>(s1, frequency),
        CheckedPreparedResponse<MorphingTPTSVFGeneric<Number, Size>>({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, v[7], v[8], v[9]}, frequency),
        CheckedPreparedResponse<TPTSVF4PoleLowPassGeneric<Number, Size>>({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, {s2.m_k, s2.m_a1, s2.m_a2, s2.m_a3}}, frequency),
        CheckedPreparedResponse<TPTSVF4PoleBandPassGeneric<Number, Size>>({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, {s2.m_k, s2.m_a1, s2.m_a2, s2.m_a3}}, frequency),
        CheckedPreparedResponse<TPTSVF4PoleHighPassGeneric<Number, Size>>({{s1.m_k, s1.m_a1, s1.m_a2, s1.m_a3}, {s2.m_k, s2.m_a1, s2.m_a2, s2.m_a3}}, frequency),
        TPTLadderGeneric<Number, Size>::MagnitudeSquared({installed(v[0]), installed(v[1]), installed(v[2]), installed(v[3]), v[4]}, frequency),
    };
}

// An independent complex transfer calculation uses the digital delay q.
// It exercises the half-angle bridge, output selection, mixing and cascades.
//
std::array<double, 13> ComplexReference(const std::array<double, 10>& v, double cycles)
{
    using C = std::complex<double>;
    const C q = cycles == 0 ? C(1, 0) : cycles == 0.5 ? C(-1, 0) : std::polar(1.0, -2 * std::acos(-1.0) * cycles);
    const C a = 1.0 - q;
    const C b = 1.0 + q;
    const auto lp = [&](double g)
    {
        return g * b / (a + g * b);
    };

    const auto hp = [&](double g)
    {
        return a / (a + g * b);
    };

    const auto svf = [&](double g, double k)
    {
        const C denominator = a * a + k * g * a * b + g * g * b * b;
        return std::array<C, 3>{g * g * b * b / denominator, g * a * b / denominator, a * a / denominator};
    };
    const auto first = svf(v[0], v[4]);
    const auto second = svf(v[1], v[5]);
    const C cascade = lp(v[0]) * lp(v[1]) * lp(v[2]) * lp(v[3]);
    return {std::norm(lp(v[0])), std::norm(hp(v[0])), std::norm(hp(v[0]) * lp(v[1])),
        std::norm(first[0]), std::norm(first[1]), std::norm(first[2]), std::norm(first[0] + first[2]),
        std::norm(first[0] - v[4] * first[1] + first[2]),
        std::norm(v[7] * first[0] + v[8] * first[1] + v[9] * first[2]),
        std::norm(first[0] * second[0]), std::norm(first[1] * second[1]), std::norm(first[2] * second[2]),
        std::norm(cascade / (1.0 + v[4] * cascade))};
}

void CheckComplexReference()
{
    for (double gain : {0.001, 0.1, 1.0, 10.0})
    {
        const std::array<double, 10> values{gain, 0.7, 0.4, 1.3, 0.8, 1.4, 1.8, 0.6, -0.3, 0.9};
        for (double cycles : {0.0, 1e-6, 0.01, 0.1, 0.25, 0.499, 0.5})
        {
            const double sine = cycles == 0.5 ? 1 : std::sin(std::acos(-1.0) * cycles);
            const double cosine = cycles == 0.5 ? 0 : std::cos(std::acos(-1.0) * cycles);
            const ResponseFrequencyGeneric<double> frequency{cycles, sine, cosine, {1 - 2 * sine * sine, -2 * sine * cosine}};
            const auto actual = ScalarResponses(values, frequency);
            const auto expected = ComplexReference(values, cycles);
            for (size_t i = 0; i < actual.size(); ++i)
            {
                assert(std::isfinite(actual[i]));
                assert(std::abs(actual[i] - expected[i]) <= 1e-11 * (1 + expected[i]));
            }
        }
    }
}

template<typename Number, size_t Size>
void Run()
{
    using Vector = MultiChannelNumber<Number, Size>;
    using Integer = std::conditional_t<std::is_same_v<Number, float>, uint32_t, uint64_t>;
    std::array<Vector, 10> values;
    ResponseFrequencyGeneric<Vector> frequency;
    for (size_t lane = 0; lane < Size; ++lane)
    {
        Integer bits;
        for (auto& value : values)
        {
            std::cin >> bits;
            value[lane] = Bits<Number>(bits);
        }

        for (auto* value : {&frequency.m_cyclesPerSample, &frequency.m_sinHalf, &frequency.m_cosHalf,
                 &frequency.m_zInverse.m_real, &frequency.m_zInverse.m_imag})
        {
            std::cin >> bits;
            (*value)[lane] = Bits<Number>(bits);
        }
    }

    const auto results = VectorResponses<Number, Size>(values, frequency);
    for (size_t lane = 0; lane < Size; ++lane)
    {
        if constexpr (std::is_same_v<Number, double>)
        {
            std::array<double, 10> scalarValues;
            for (size_t i = 0; i < values.size(); ++i)
            {
                scalarValues[i] = values[i][lane];
            }

            const ResponseFrequencyGeneric<double> scalarFrequency{frequency.m_cyclesPerSample[lane],
                frequency.m_sinHalf[lane], frequency.m_cosHalf[lane], frequency.m_zInverse[lane]};
            const auto scalar = ScalarResponses(scalarValues, scalarFrequency);
            for (size_t i = 0; i < results.size(); ++i)
            {
                assert(Bits<uint64_t>(scalar[i]) == Bits<uint64_t>(results[i][lane]));
            }
        }

        for (size_t i = 0; i < results.size(); ++i)
        {
            if (lane != 0 || i != 0)
            {
                std::cout << ' ';
            }

            std::cout << Bits<Integer>(results[i][lane]);
        }
    }

    std::cout << '\n';
}

template<typename Number>
void Dispatch(size_t width)
{
    switch (width)
    {
        case 1: Run<Number, 1>(); break;
        case 2: Run<Number, 2>(); break;
        case 3: Run<Number, 3>(); break;
        case 4: Run<Number, 4>(); break;
        default: assert(false);
    }
}

int main()
{
    CheckComplexReference();
    int precision;
    size_t width;
    while (std::cin >> precision >> width)
    {
        if (precision == 32)
        {
            Dispatch<float>(width);
        }
        else
        {
            assert(precision == 64);
            Dispatch<double>(width);
        }
    }
}
