#include "TimeWarpInverter.hpp"
#include "OwnedInverseWrites.hpp"
#include "reference/LandedTimeWarpInverter.hpp"
#include <array>
#include <cassert>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <string>
#include <type_traits>

namespace
{
double Decode(uint64_t bits)
{
    double value;
    static_assert(sizeof(value) == sizeof(bits));
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::string Encode(double value)
{
    if (std::isnan(value))
    {
        return "missing";
    }

    uint64_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    return std::to_string(bits);
}

void CheckOwnedInverseWrites()
{
    static_assert(!std::is_copy_constructible_v<OwnedInverseWrites::State>);
    OwnedInverseWrites::State state;
    const TimeWarpSource* first = &state.m_first;
    const TimeWarpSource* second = &state.m_second;
    TimeWarpInverter<8, 4> firstReference;
    TimeWarpInverter<16, 8> secondReference;
    assert(first->m_capacity == 8 && first->m_resolution == 4.0);
    assert(second->m_capacity == 16 && second->m_resolution == 8.0);

    const std::array<OwnedInverseWrites::Input, 5> x_steps = {{
        {{0.0, 100.0}, {0.25, 100.0}, true},
        {{0.25, 101.0}, {0.5, 101.0}, false},
        {{0.5, 102.0}, {0.75, 102.0}, true},
        {{0.125, 103.0}, {0.5, 103.0}, true},
        {{0.75, 104.0}, {0.875, 104.0}, true},
    }};
    for (const auto& input : x_steps)
    {
        OwnedInverseWrites::Process(state, input);
        firstReference.Write(input.m_first.m_phase, input.m_first.m_time);
        if (input.m_writeSecond)
        {
            secondReference.Write(input.m_second.m_phase, input.m_second.m_time);
        }

        assert(first == &state.m_first && second == &state.m_second);
        const auto& firstActual = first->m_writer.m_observations.m_value;
        const auto& firstExpected = firstReference.m_writer.m_observations.m_value;
        const auto& secondActual = second->m_writer.m_observations.m_value;
        const auto& secondExpected = secondReference.m_writer.m_observations.m_value;
        assert(firstActual.m_current.m_time == firstExpected.m_current.m_time);
        assert(secondActual.m_current.m_time == secondExpected.m_current.m_time);
        assert(firstActual.m_preceding.m_time == firstExpected.m_preceding.m_time);
        assert(secondActual.m_preceding.m_time == secondExpected.m_preceding.m_time);
        for (double phase : {0.0, 0.125, 0.25, 0.375, 0.5, 0.75})
        {
            const double cutoff = input.m_first.m_time;
            assert(Encode(first->ReadInverse(phase, cutoff))
                == Encode(firstReference.ReadInverse(phase, cutoff)));
            assert(Encode(second->ReadInverse(phase, cutoff))
                == Encode(secondReference.ReadInverse(phase, cutoff)));
        }
    }
}

template<typename Inverter>
int Compare(Inverter& generated, double resolution)
{
    LandedTimeWarpInverter<Inverter::x_maxSamples> reference(resolution);
    char operation;
    uint64_t a;
    uint64_t b;
    size_t row = 0;
    while (std::cin >> operation >> a >> b)
    {
        ++row;
        const double phase = Decode(a);
        const double time = Decode(b);
        if (operation == 'W')
        {
            generated.Write(phase, time);
            reference.Write(phase, time);
            const auto& actual = generated.m_writer.m_observations;
            const auto& expected = reference.m_writer.m_observations;
            if (generated.OldestWarpedTime() != reference.OldestWarpedTime()
                || actual.m_present != expected.m_present
                || actual.m_value.m_current.m_phase != expected.m_value.m_current.m_phase
                || actual.m_value.m_current.m_time != expected.m_value.m_current.m_time
                || actual.m_value.m_preceding.m_phase != expected.m_value.m_preceding.m_phase
                || actual.m_value.m_preceding.m_time != expected.m_value.m_preceding.m_time
                || generated.m_writer.m_islandReassignments != reference.m_islandReassignments)
            {
                std::cerr << "Writer state mismatch at row " << row << '\n';
                return 1;
            }
        }
        else if (operation == 'R')
        {
            const auto actual = Encode(generated.ReadInverse(phase, time));
            const auto expected = Encode(reference.ReadInverse(phase, time));
            if (actual != expected)
            {
                std::cerr << "C++ lookup mismatch at row " << row << '\n';
                return 1;
            }

            std::cout << actual << '\n';
        }
        else
        {
            return 1;
        }
    }

    return std::cin.eof() ? 0 : 1;
}

template<size_t Capacity>
int Compare(double resolution)
{
    constexpr size_t x_fixedResolution = 1 << 18;
    if (resolution == static_cast<double>(x_fixedResolution))
    {
        TimeWarpInverter<Capacity, x_fixedResolution> generated;
        return Compare(generated, resolution);
    }

    TimeWarpInverter<Capacity> generated(resolution);
    return Compare(generated, resolution);
}
}

int main(int argc, char** argv)
{
    if (argc != 3)
    {
        return 1;
    }

    CheckOwnedInverseWrites();
    const double resolution = Decode(std::stoull(argv[2]));
    switch (std::stoul(argv[1]))
    {
        case 1: return Compare<1>(resolution);
        case 4: return Compare<4>(resolution);
        case 37: return Compare<37>(resolution);
        case 1024: return Compare<1024>(resolution);
    }

    return 1;
}
