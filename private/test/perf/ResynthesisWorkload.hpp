#pragma once

#include "Bench.hpp"
#include "../support/QuadDelayFrameFixture.hpp"

template<size_t Rate>
void MeasureResynthesis(double seconds, std::ostream& report)
{
    using Fixture = QuadDelayFrameFixture<Rate>;
    constexpr size_t x_lanes = 4;
    constexpr size_t x_hop = 1024;
    constexpr size_t x_rate = 48000;
    constexpr size_t x_fixtures = 8;
    constexpr size_t x_warmGrains = 24;
    constexpr double x_tau = 6.2831853071795864769;
    const auto grains = static_cast<size_t>(seconds * x_rate / x_hop);
    Require(grains != 0, "Resynthesis duration must include at least one grain");

    std::vector<typename Fixture::Buffer> previous(x_fixtures);
    std::vector<typename Fixture::Buffer> current(x_fixtures);
    auto fixture = std::make_unique<Fixture>(17);
    for (size_t lane = 0; lane < x_lanes; ++lane)
    {
        fixture->m_input.m_present[lane] = true;
        fixture->m_input.m_controls[lane] = {std::tuple{lane % 2 == 0 ? 3 : 1, 2}, 0.75f, 0.75f,
            1.015625f + 0.00390625f * lane, 0.0625f};
        const auto signal = [lane](double sample)
        {
            double value = 0.0;
            for (size_t partial = 1; partial <= 12; ++partial)
            {
                const double frequency = (133.7 + 41.0 * lane) * partial + 0.7 * partial * partial;
                value += std::sin(x_tau * frequency * sample / x_rate) / (8.0 * partial);
            }

            return static_cast<float>(value);
        };

        for (size_t fixture = 0; fixture < x_fixtures; ++fixture)
        {
            for (size_t sample = 0; sample < Fixture::Buffer::x_tableSize; ++sample)
            {
                const double time = 701.0 * fixture + sample;
                const float window = Math4096::Hann(sample);
                previous[fixture].m_table[sample][lane] = window * signal(time - x_hop);
                current[fixture].m_table[sample][lane] = window * signal(time);
            }
        }
    }

    auto& transform = fixture->m_state.m_transform;
    auto load = [&](size_t grain)
    {
        transform.m_previous = previous[grain % x_fixtures];
        transform.m_current = current[grain % x_fixtures];
    };
    for (size_t grain = 0; grain < x_warmGrains; ++grain)
    {
        load(grain);
        fixture->Process();
    }

    std::vector<double> wallMicros(grains);
    double cpuSeconds = 0;
    double checksum = 0;
    for (size_t grain = 0; grain < grains; ++grain)
    {
        load(grain);
        const auto wallStart = std::chrono::steady_clock::now();
        const double cpuStart = CPUSeconds();
        fixture->Process();
        asm volatile("" : : "g"(&transform.m_output) : "memory");
        cpuSeconds += CPUSeconds() - cpuStart;
        wallMicros[grain] = std::chrono::duration<double, std::micro>(
            std::chrono::steady_clock::now() - wallStart).count();
        for (size_t lane = 0; lane < x_lanes; ++lane)
        {
            checksum += std::abs(transform.m_output.m_table[2048 * Rate + grain % x_fixtures][lane]);
        }
    }

    Require(std::isfinite(checksum) && checksum > 0, "Invalid resynthesis output");
    std::sort(wallMicros.begin(), wallMicros.end());
    const double audioSeconds = static_cast<double>(grains * x_hop) / x_rate;
    report << "{\"kind\":\"resynthesis\",\"lanes\":" << x_lanes << ",\"engine_oversample\":" << Rate << ",\"grains\":" << grains
           << ",\"cpu_us_per_grain\":" << cpuSeconds * 1e6 / grains
           << ",\"ms_per_audio_second\":" << cpuSeconds * 1e3 / audioSeconds
           << ",\"wall_p50_us\":" << wallMicros[grains / 2]
           << ",\"wall_p95_us\":" << wallMicros[(grains - 1) * 95 / 100]
           << ",\"wall_max_us\":" << wallMicros.back() << ",\"checksum\":" << checksum << "}\n";
}
