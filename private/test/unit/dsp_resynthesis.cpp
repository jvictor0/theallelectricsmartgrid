#include "doctest.h"
#include "../support/QuadDelayFrameFixture.hpp"
#include "SampleTimer.hpp"
#include <cmath>
#include <memory>

namespace
{

using Fixture = QuadDelayFrameFixture<SampleTimer::x_oversample>;

void SetBin(Fixture::Spectrum& spectrum, size_t lane, size_t bin, float magnitude, double cycles)
{
    spectrum.m_components[bin].m_real[lane] = magnitude * std::cos(2.0 * M_PI * cycles);
    spectrum.m_components[bin].m_imag[lane] = magnitude * std::sin(2.0 * M_PI * cycles);
}

void Render(Fixture& fixture, Fixture::Spectrum& previous, Fixture::Spectrum& current)
{
    auto& transform = fixture.m_state.m_transform;
    previous.InverseTransform(transform.m_previous, Fixture::Spectrum::x_maxComponents, transform.m_workspace);
    current.InverseTransform(transform.m_current, Fixture::Spectrum::x_maxComponents, transform.m_workspace);
    DOCTEST_REQUIRE(fixture.Process());
}

auto NewFrame()
{
    auto frame = std::make_unique<Fixture>(23);
    frame->m_input.m_present.fill(true);
    frame->m_input.m_controls.fill({std::tuple{1, 1}, 0.0f, 0.5f, 1.01f, 0.5f});
    return frame;
}

}

DOCTEST_TEST_CASE("Delay frame uses the previous peak per lane and rearms the Schmitt gate after silence")
{
    auto frame = NewFrame();
    auto previous = std::make_unique<Fixture::Spectrum>();
    auto current = std::make_unique<Fixture::Spectrum>();
    previous->Init();
    current->Init();
    constexpr size_t x_bin = 200;
    for (size_t lane = 0; lane < 4; ++lane)
    {
        SetBin(*previous, lane, 50, lane % 2 == 0 ? 1.0f : 0.1f, 0);
        SetBin(*current, lane, 50, 0.1f, 0);
        SetBin(*current, lane, x_bin, 0.0002f, 0.25);
    }

    Render(*frame, *previous, *current);
    const auto gate = [&](size_t lane) { return std::get<0>(frame->m_state.m_graph[lane])[x_bin]; };
    DOCTEST_CHECK(gate(0) == 0);
    DOCTEST_CHECK(gate(1) == 1);
    Render(*frame, *current, *current);
    DOCTEST_CHECK(gate(0) == 1);
    DOCTEST_CHECK(gate(1) == 2);

    previous->Init();
    Render(*frame, *current, *previous);
    Render(*frame, *previous, *previous);
    DOCTEST_CHECK(gate(1) == 0);
    Render(*frame, *previous, *current);
    DOCTEST_CHECK(gate(1) == 1);
}

DOCTEST_TEST_CASE("Delay frame snaps new oscillator roots and propagates detuned roots to their followers")
{
    constexpr size_t x_bin = 64;
    auto frame = NewFrame();
    auto previous = std::make_unique<Fixture::Spectrum>();
    auto current = std::make_unique<Fixture::Spectrum>();
    previous->Init();
    current->Init();
    for (size_t lane = 0; lane < 4; ++lane)
    {
        SetBin(*previous, lane, x_bin, 1.0f, 0.075);
        SetBin(*current, lane, x_bin, 1.0f, 0.2);
        SetBin(*current, lane, x_bin - 1, 0.3f, -0.41);
    }

    auto& state = frame->m_state;
    for (auto& phases : state.m_oscillatorPhase)
    {
        phases[x_bin][0] = 123.456;
    }

    Render(*frame, *previous, *current);
    const auto& [gates, visits, indices, count] = state.m_graph[0];
    DOCTEST_REQUIRE(gates[x_bin] == 1);
    DOCTEST_REQUIRE(std::get<1>(visits[indices[x_bin - 1]]) == x_bin);
    for (const auto& phases : state.m_oscillatorPhase)
    {
        DOCTEST_CHECK(phases[x_bin][0] == state.m_analysisPhase[x_bin][0]);
        DOCTEST_CHECK(phases[x_bin - 1][0] == doctest::Approx(state.m_analysisPhase[x_bin - 1][0]));
    }

    SetBin(*previous, 0, x_bin, 1.0f, 0.325);
    SetBin(*previous, 0, x_bin + 1, 0.2f, 0.45);
    const double start = state.m_oscillatorPhase[0][x_bin][0];
    Render(*frame, *current, *previous);
    DOCTEST_REQUIRE(gates[x_bin] == 2);
    DOCTEST_REQUIRE(gates[x_bin + 1] == 1);
    const auto& follower = visits[indices[x_bin + 1]];
    DOCTEST_REQUIRE(std::get<1>(follower) == x_bin);
    const double delta = std::get<2>(visits[indices[x_bin]]);
    const float detunes[] = {1.0f, 1.01f, 1.0f / 1.01f};
    for (size_t osc = 0; osc < state.m_oscillatorPhase.size(); ++osc)
    {
        const auto& phases = state.m_oscillatorPhase[osc];
        DOCTEST_CHECK(phases[x_bin][0] == doctest::Approx(start + delta * detunes[osc]).epsilon(1e-7));
        DOCTEST_CHECK(phases[x_bin + 1][0] == phases[x_bin][0] + std::get<2>(follower));
    }

    frame->m_input.m_present.fill(false);
    DOCTEST_REQUIRE_FALSE(frame->Process());
    DOCTEST_CHECK(count == 0);
    DOCTEST_CHECK(gates[x_bin] == 0);
    for (const auto& phases : state.m_oscillatorPhase)
    {
        DOCTEST_CHECK(phases[x_bin][0] == 0);
    }
}
