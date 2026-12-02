#pragma once

#include "Bench.hpp"
#include "TheoryOfTime.hpp"

struct TheoryOfTimeWorkload
{
    TheoryOfTime m_time;
    TheoryOfTime::Input m_input;
    const int m_mode;

    explicit TheoryOfTimeWorkload(int mode) : m_mode(mode)
    {
        m_input.m_freq = SampleTimer::HzToCycPerSamp(4.0);
        m_input.m_running = true;
        m_input.m_restart = true;
    }

    void ApplyControls(double skew, double mult, double shape, double center, double slope, double depth)
    {
#if __has_include("../../../formal/PhaseTime/generated/TheoryOfTimeStep.hpp")
        m_input.m_targets = TheoryOfTime::Targets{skew, mult, shape, center, slope, depth};
#else
        m_input.m_phaseModLFOInput.m_attackFrac = static_cast<float>(m_input.m_lfoSkewFilter.Process(skew)[0]);
        m_input.m_lfoMult.Update(static_cast<float>(m_input.m_lfoMultFilter.Process(mult)[0]));
        m_input.m_phaseModLFOInput.m_shape = static_cast<float>(m_input.m_lfoShapeFilter.Process(shape)[0]);
        m_input.m_phaseModLFOInput.m_center = static_cast<float>(1.0 - m_input.m_lfoCenterFilter.Process(center)[0]);
        m_input.m_phaseModLFOInput.m_slope = static_cast<float>(m_input.m_lfoSlopeFilter.Process(slope)[0]);
        m_input.m_modIndex.Update(static_cast<float>(m_input.m_lfoIndexFilter.Process(depth)[0]));
#endif
    }

    std::array<float, 4> Process(size_t sample)
    {
        if (m_mode == 2)
        {
            const size_t segment = sample % SampleTimer::x_sampleRate;
            m_input.m_running = segment < 7 * SampleTimer::x_sampleRate / 8;
            m_input.m_restart = segment == 0 || segment == SampleTimer::x_sampleRate / 2;
            if (segment == 0)
            {
                m_input.m_input[0].m_parentMult = sample / SampleTimer::x_sampleRate % 2 == 0 ? 3 : 5;
            }
        }

        const double depth = m_mode == 0 ? 0.0 : 0.91;
        ApplyControls(0.4, 0.48, 0.65, 0.2, 0.3, depth);
        m_time.Process(m_input);
        return {static_cast<float>(m_time.GetPhase(5, PhaseDomain::Modulated)),
            static_cast<float>(m_time.GetPhase(5, PhaseDomain::Unmodulated)),
            static_cast<float>(m_time.GetModulatedGlobalPhaseIncrement()),
            static_cast<float>(m_time.GetCycleRatio(0))};
    }
};

inline void RunTheoryOfTime(const std::vector<std::string>& arguments, std::ostream& output)
{
    Require(arguments.size() <= 2, "Theory of Time: [REPEATS] [AUDIO_SECONDS_PER_CASE]");
    const int repeats = arguments.empty() ? 5 : Integer(arguments[0].c_str());
    const double seconds = arguments.size() < 2 ? 8 : PositiveSeconds(arguments[1].c_str());
    Require(repeats > 0, "Theory of Time repeats must be positive");

    PrepareCPU();
    SampleTimer::Init(512);
    constexpr std::array<const char*, 3> x_labels{
        "theory-of-time-linear", "theory-of-time-warped", "theory-of-time-transport"};
    for (int repeat = 0; repeat < repeats; ++repeat)
    {
        for (size_t offset = 0; offset < x_labels.size(); ++offset)
        {
            const size_t mode = (static_cast<size_t>(repeat) + offset) % x_labels.size();
            TheoryOfTimeWorkload work(static_cast<int>(mode));
            Measure(work, x_labels[mode], static_cast<int>(mode), SampleTimer::x_sampleRate, seconds, 0.5, nullptr, output);
        }
    }
}
