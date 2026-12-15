#pragma once

#include "QuadDelay.hpp"
#include "QuadDelayDampingSnapshot.hpp"
#include "QuadDelayModule4.hpp"
#include "QuadDelayModule1.hpp"
#include "QuadDelayModuleInit4.hpp"
#include "QuadDelayModuleInit1.hpp"
#include "RandomSeed.hpp"
#include "SmartGridOneEncoders.hpp"
#include "TheoryOfTime.hpp"

struct QuadDelaySend
{
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    using Module = std::conditional_t<x_oversample == 1, QuadDelayModule1<float, 4>, QuadDelayModule4<float, 4>>;
    using Initialize = std::conditional_t<x_oversample == 1, QuadDelayModuleInit1<float, 4>, QuadDelayModuleInit4<float, 4>>;
    using UIState = QuadDelayUIState;

    template<size_t Bits>
    struct CosineTable
    {
        float operator[](size_t index) const
        {
            return MathGeneric<Bits>::s_instance.m_cosTable.m_segments[index].m_value;
        }
    };

    static constexpr CosineTable<12> x_hannCosine{};
    static constexpr CosineTable<12 + SampleTimer::x_oversampleBits> x_synthesisCosine{};

    using Reader = SmartGridOneEncoders::ContinuousView<QuadFloat>;
    using Input = Module::Input<Reader, QuadFloat, QuadFloat, TheoryOfTime::Inverter,
        decltype(x_hannCosine), decltype(x_synthesisCosine)>;
    using Signal = decltype(Input::m_live.m_signal);

    Module::State m_state;
    double m_writeHead = 0.0;
    ScopeWriterHolderGeneric<4> m_envelopeScopeWriter;
    SampledSnapshotWriter<QuadTPTBaseWidthFilter::UIState> m_responseSampler;

    QuadDelaySend()
    {
        const auto infinity = std::numeric_limits<double>::infinity();
        Initialize::Process(m_state, Initialize::Input{infinity, -infinity, NextRandomSeed()});
    }

    static Signal FrameSignal(const QuadFloat& input, const QuadFloat& tail, const TheoryOfTime& time)
    {
        Signal signal{{input}, {tail}, SampleTimer::GetHostSample(),
            {time.GetPhaseClock(PhaseDomain::Modulated).m_phase, {}, {}},
            TheoryOfTime::Inverter::x_missing, std::numeric_limits<double>::infinity(),
            {time.ModulatedInverse()}, {x_hannCosine}, {x_synthesisCosine}};
        static_assert(TheoryOfTime::Inverter::x_fixedResolution == (1u << 18));
        static_assert(TheoryOfTimeBase::x_maxNominalCycleRatio == 3125);
        assert(TheoryOfTime::Inverter::GridPhaseInRange(signal.m_time.m_phase * TheoryOfTime::Inverter::x_fixedResolution));
        assert((time.ModulatedInverse().m_payload.m_revision.load() & 1u) == 0);
        assert(signal.m_hostSample < (size_t{1} << 53));
        for (size_t loop = 0; loop < TheoryOfTimeBase::x_numLoops; ++loop)
        {
            const auto ratio = time.GetCycleRatio(loop);
            assert(ratio > 0 && static_cast<uint64_t>(ratio) <= TheoryOfTimeBase::x_maxNominalCycleRatio);
            signal.m_time.m_cycleRatio[loop] = static_cast<double>(ratio);
            signal.m_time.m_crossed[loop] = time.CrossedCycleBoundary(loop, PhaseDomain::Modulated);
        }

        return signal;
    }

    auto ProcessWithLoopTicks(const QuadFloat& input, const QuadFloat& tail,
        SmartGridOneEncoders& encoders, const TheoryOfTime& time)
    {
        using Param = SmartGridOneEncoders::Param;
        Input frame{encoders.BorrowContinuousView<QuadFloat>(), {FrameSignal(input, tail, time), {}}};
        auto& switches = frame.m_live.m_switches;
        for (int lane = 0; lane < 4; ++lane)
        {
            switches.m_rotate[lane] = encoders.GetSwitchVal(Param::DelayRotate, lane);
            switches.m_loop[lane] = encoders.GetSwitchVal(Param::DelayTime, lane);
            switches.m_speed[lane] = encoders.GetSwitchVal(Param::DelayReadSpeed, lane);
            switches.m_shift[lane] = encoders.GetSwitchVal(Param::ResynthShiftInterval, lane);
            assert(switches.m_rotate[lane] < 5 && switches.m_loop[lane] < 6
                && switches.m_speed[lane] < 16 && switches.m_shift[lane] < 10);
        }

        const auto output = Module::Process(m_state, frame);
        m_writeHead = output.m_writeHead;
        m_envelopeScopeWriter.Write(m_state.m_processor.m_core.m_audio.m_writer.m_envelope);
        return output;
    }

    QuadFloat Process(const QuadFloat& input, const QuadFloat& tail,
        SmartGridOneEncoders& encoders, const TheoryOfTime& time)
    {
        return ProcessWithLoopTicks(input, tail, encoders, time).m_sample;
    }

    const std::array<size_t, 4>& ActiveLoops() const
    {
        return m_state.m_processor.m_core.m_heads.m_loopSelector;
    }

    const auto& HeadOutput() const
    {
        return m_state.m_processor.m_core.m_headOutput;
    }

    void SetupScopeWriter(UIState* uiState, const TheoryOfTime::Inverter& inverse)
    {
        uiState->m_scopeWriter.SetTimeWarp(0, &inverse);
        m_envelopeScopeWriter = ScopeWriterHolderGeneric<4>(&uiState->m_scopeWriter, 0);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            uiState->m_scopeWriter.SetPeriodic(0, channel, {0.0, 1.0});
        }
    }

    void SetupResponseUIState(UIState* uiState)
    {
        m_responseSampler.Bind(&uiState->m_dampingFilter);
    }

    void PopulateUIStateSample()
    {
        m_responseSampler.PopulateUIStateSample([&]
        {
            const auto snapshot = QuadDelayDampingSnapshot<float, 4>::Process(m_state.m_processor.m_core.m_audio.m_damping);
            return QuadTPTBaseWidthFilter::Snapshot{{snapshot.m_highPass.m_G}, {snapshot.m_lowPass.m_G}};
        });
    }

    void PopulateUIState(UIState* uiState)
    {
        for (size_t channel = 0; channel < 4; ++channel)
        {
            uiState->m_readHeadPhase[channel].store(HeadOutput().m_readPhase[channel]);
        }

        uiState->m_writeHeadPhase.store(m_writeHead);
        uiState->m_scopeWriter.Publish();
    }
};
