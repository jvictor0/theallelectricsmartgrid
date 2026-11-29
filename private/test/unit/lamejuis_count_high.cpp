#include "doctest.h"

#include "NonagonIndicators.hpp"
#include "NonagonSettings.hpp"

DOCTEST_TEST_CASE("The generated Nonagon reports every reachable high count in the lens class")
{
    using Switch = LogicMatrixSettings::MatrixSwitch;
    constexpr auto x_normal = Switch::Normal;
    constexpr auto x_inverted = Switch::Inverted;
    constexpr auto x_muted = Switch::Muted;
    struct Example
    {
        std::array<Switch, 6> m_switches;
        unsigned m_slice;
        unsigned m_lens;
    };

    constexpr std::array<Example, 5> x_examples{{
        {{x_normal, x_normal, x_muted, x_muted, x_muted, x_muted}, 0b000011, 0b111111},
        {{x_normal, x_normal, x_muted, x_muted, x_muted, x_muted}, 0b000001, 0b111101},
        {{x_normal, x_muted, x_muted, x_muted, x_muted, x_muted}, 0b000001, 0b111101},
        {{x_inverted, x_normal, x_muted, x_muted, x_muted, x_muted}, 0b000001, 0b111101},
        {{x_normal, x_normal, x_normal, x_inverted, x_normal, x_normal}, 0b010101, 0b000000}
    }};
    NonagonIndicators::Input input{};
    input.m_time.m_period.fill(1);
    auto& config = input.m_state.m_logic.m_fst;
    for (const auto& example : x_examples)
    {
        for (size_t loop = 0; loop < example.m_switches.size(); ++loop)
        {
            input.m_time.m_rhythm[loop].m_gates = {1, static_cast<unsigned short>((example.m_slice >> loop) & 1u)};
            config.m_operations[0].m_inputs[loop] = static_cast<unsigned>(example.m_switches[loop]);
        }

        config.m_laneChooser[0].m_lens = static_cast<unsigned char>(example.m_lens);
        unsigned expected = 0;
        for (unsigned candidate = 0; candidate < 64; ++candidate)
        {
            if (((candidate ^ example.m_slice) & example.m_lens) == 0)
            {
                unsigned high = 0;
                for (size_t loop = 0; loop < example.m_switches.size(); ++loop)
                {
                    const bool value = ((candidate >> loop) & 1u) != 0;
                    const auto op = example.m_switches[loop];
                    high += (op == x_normal && value) || (op == x_inverted && !value);
                }

                expected |= 1u << high;
            }
        }

        const auto actual = NonagonIndicators::Evaluate(input);
        DOCTEST_REQUIRE(actual.m_slice == example.m_slice);
        DOCTEST_CHECK(actual.m_reachable[0][0] == expected);
    }
}
