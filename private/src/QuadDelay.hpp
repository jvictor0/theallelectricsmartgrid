#pragma once

#include "QuadUtils.hpp"
#include "DelayLine.hpp"
#include "TPTBaseWidthFilter.hpp"
#include "ButterworthFilter.hpp"
#include "TheoryOfTime.hpp"
#include "ReadTapeHead.hpp"
#include "QuadDelayStep1.hpp"
#include "QuadDelayStep4.hpp"
#include "QuadDelayControls.hpp"
#include "QuadDelayDampingSnapshot.hpp"
#include "QuadDelayRotationSmoothing.hpp"
#include "Q.hpp"

struct QuadDelay
{
    struct PostFeedbackFilter
    {
        QuadTPTBaseWidthFilter m_bff;

        QuadFloat Process(QuadFloat input)
        {
            return m_bff.Process(input);
        }

        void SetBFFBaseWidth(QuadFloat base, QuadFloat width)
        {
            m_bff.SetBaseWidth(base, width);
        }
    };
    
    // The delay line stores host samples; heads use continuous master phase.
    // Input and feedback are decimated once per host frame; grains play at
    // engine rate. TheoryOfTime owns the inverse wired into the line at startup.
    //
    static constexpr size_t x_oversample = SampleTimer::x_oversample;
    static constexpr size_t x_delayLineSize = size_t{1} << 24;
    using Writer = QuadDelayLineMovableWriter<x_delayLineSize>;
    using WriteDecimator = ButterworthFilterGeneric<float, 4, 8>;
    using Grains = QuadGrainManager<Writer>;
    using Step = std::conditional_t<x_oversample == 1, QuadDelayStep1<float, 4>, QuadDelayStep4<float, 4>>;
    Writer m_delayLine;
    WriteDecimator m_writeDecimator{0.40f / x_oversample};
    size_t m_writeSubSample;
    Grains m_grainManager;

    ScopeWriterHolderGeneric<4> m_envelopeScopeWriter;
    QuadFloat m_envelopeValue;

    PostFeedbackFilter m_postFeedbackFilter;

    QuadFloat m_output;

    QuadDelay()
        : m_writeSubSample(0)
        , m_grainManager(&m_delayLine)
        , m_output()
    {
    }
    
    struct Input
    {
        QuadFloat m_input;
        QuadFloat m_return;
        QuadFloat m_feedback;
        QuadFloat m_rotate;

        double m_writeHeadPhase;
        QuadDouble m_readHeadPhase;
        float m_relativeWriteHeadPosition;
        QuadFloat m_relativeReadHeadPosition;

        QuadFloat m_bffBase;
        QuadFloat m_bffWidth;

        Grains::Input m_grainManagerInput;

        Input()
            : m_feedback(0.5, 0.5, 0.5, 0.5)
            , m_rotate(0, 0, 0, 0)
            , m_writeHeadPhase(0)
            , m_relativeWriteHeadPosition(-1.0f)
            , m_relativeReadHeadPosition(-1.0f, -1.0f, -1.0f, -1.0f)
        {
        }

    };

    struct UIState
    {
        QuadTPTBaseWidthFilter::UIState m_dampingFilter;
        ScopeWriterGeneric<4, 1> m_scopeWriter;
        std::atomic<double> m_readHeadPhase[4]{};
        std::atomic<double> m_writeHeadPhase{0.0};
    };

    void SetupScopeWriter(UIState* uiState)
    {
        assert(m_delayLine.m_inverter);
        uiState->m_scopeWriter.SetTimeWarp(0, m_delayLine.m_inverter);
        m_envelopeScopeWriter = ScopeWriterHolderGeneric<4>(&uiState->m_scopeWriter, 0);
        for (size_t channel = 0; channel < 4; ++channel)
        {
            uiState->m_scopeWriter.SetPeriodic(0, channel, {0.0, 1.0});
        }

    }

    SampledSnapshotWriter<QuadTPTBaseWidthFilter::UIState> m_responseSampler;

    void SetupResponseUIState(UIState* uiState)
    {
        m_responseSampler.Bind(&uiState->m_dampingFilter);
    }

    void PopulateUIStateSample()
    {
        m_responseSampler.PopulateUIStateSample([&]
        {
            const auto snapshot = QuadDelayDampingSnapshot<float, 4>::Process(m_postFeedbackFilter.m_bff);
            return QuadTPTBaseWidthFilter::Snapshot{{snapshot.m_highPass.m_G}, {snapshot.m_lowPass.m_G}};
        });
    }

    void PopulateUIState(UIState* uiState, Input& input)
    {
        for (size_t channel = 0; channel < 4; ++channel)
        {
            uiState->m_readHeadPhase[channel].store(input.m_readHeadPhase[channel]);
        }

        uiState->m_writeHeadPhase.store(input.m_writeHeadPhase);
        uiState->m_scopeWriter.Publish();
    }

    void WriteEnvelopeScope()
    {
        m_envelopeScopeWriter.Write(m_envelopeValue);
    }

    void WriteAudio(const QuadFloat& audio, size_t hostSample)
    {
        m_delayLine.Write(audio, hostSample);
        m_envelopeValue = audio.Abs();
    }

    QuadFloat Process(Input& input)
    {
        struct WriterView
        {
            typename WriteDecimator::Core::State& m_decimator;
            size_t& m_subSample;
            Writer& m_tape;
            QuadFloat& m_envelope;
        };

        struct StateView
        {
            WriterView m_writer;
            Grains::PlaybackView m_playback;
            QuadTPTBaseWidthFilter& m_damping;
        };

        struct InputView
        {
            struct WriteInput
            {
                const QuadFloat& m_sample;
                const QuadFloat& m_feedback;
                const QuadFloat& m_tail;
                size_t m_hostSample;
            } m_write;

            const QuadFloat& m_phaseModulation;
            const QuadFloat& m_rotation;
            const QuadFloat& m_dampingBase;
            const QuadFloat& m_dampingWidth;
            bool m_playbackReady;
        };

        const auto hostSample = SampleTimer::GetHostSample();
        assert(hostSample < (size_t{1} << 53));
        for (size_t lane = 0; lane < 4; ++lane)
        {
            assert(0.0f <= input.m_rotate[lane] && input.m_rotate[lane] <= 1.0f);
        }

        const bool playbackReady = m_grainManager.m_audioBuffer != nullptr;
        if (playbackReady)
        {
            Grains::SynthesisOLA::ValidatePhaseModulation(input.m_grainManagerInput.m_phaseModulation);
        }

        StateView state{{m_writeDecimator.m_core.m_state, m_writeSubSample, m_delayLine, m_envelopeValue},
            m_grainManager.BorrowPlayback(), m_postFeedbackFilter.m_bff};
        const auto step = Step::Process(state, InputView{{input.m_input, input.m_feedback, input.m_return, hostSample},
            input.m_grainManagerInput.m_phaseModulation, input.m_rotate, input.m_bffBase, input.m_bffWidth, playbackReady});
        WriteEnvelopeScope();
        if (step.m_launch)
        {
            m_grainManager.Launch(input.m_readHeadPhase, QuadFloat(), input.m_grainManagerInput, Grains::Resynth::x_N,
                m_delayLine.GetOldestSampleTime(), m_delayLine.GetLatestSampleTime());
        }

        m_output = step.m_sample;

        return m_output;
    }           
};

struct QuadDelayInputSetter
{
    using Mapping = QuadDelayControls<float, 4>;
    Mapping::State m_rotation{};
    const QuadFloat m_unisonLog2Base = ResynthesizerGeneric<float, 4>::GetUnisonBase().Log2();

    static constexpr size_t x_globalLoop = TheoryOfTimeBase::x_globalLoop;
    static_assert(std::tuple_size_v<decltype(ReadTapeHead::Input::m_cycleRatio)> == TheoryOfTimeBase::x_numLoops);
    ReadTapeHead m_readTapeHead{
        {{x_globalLoop, x_globalLoop, x_globalLoop, x_globalLoop}},
        {{}, {}, {1.0, 1.0, 1.0, 1.0}}};

    struct Input
    {
        QuadFloat m_delayTimeFactorKnob;
        int m_readHeadSpeedSwitchVal[4];
        int m_loopSelectorSwitchVal[4];
        int m_rotateSwitchVal[4];
        QuadFloat m_feedbackKnob;
        QuadFloat m_dampingBaseKnob;
        QuadFloat m_dampingWidthKnob;

        QuadFloat m_resynthShiftFadeKnob;
        QuadFloat m_resynthUnisonKnob;
        int m_resynthShiftSwitchVal[4];
        QuadFloat m_resynthSlewUpKnob;
        QuadFloat m_phaseModulationKnob;
        
        TheoryOfTime* m_theoryOfTime;

        Input()
            : m_delayTimeFactorKnob(QuadFloat::Splat(0.75f))
            , m_feedbackKnob()
            , m_dampingBaseKnob()
            , m_dampingWidthKnob()
            , m_resynthShiftFadeKnob()
            , m_resynthUnisonKnob()
            , m_resynthSlewUpKnob()
            , m_phaseModulationKnob()
            , m_theoryOfTime(nullptr)
        {
            for (int i = 0; i < 4; ++i)
            {
                m_readHeadSpeedSwitchVal[i] = 10;
                m_loopSelectorSwitchVal[i] = 0;
                m_rotateSwitchVal[i] = 1;
                m_resynthShiftSwitchVal[i] = 9;
            }
        }
    };

    QuadDelayInputSetter()
    {
        struct SmoothingInput
        {
            double m_ratio;
        };

        const SmoothingInput smoothing{static_cast<double>(SampleTimer::x_oversample)};
        m_rotation.m_alpha = QuadDelayRotationSmoothing::Evaluate(smoothing).m_alpha;
    }

    // TheoryOfTime has already advanced continuous phase this sample.
    //
    void Process(Input& input, QuadDelay::Input& delayInput)
    {
        double writePhase = input.m_theoryOfTime->GetPhaseClock(PhaseDomain::Modulated).m_phase;
        Mapping::Input controls{};
        controls.m_writePhase = writePhase;
        controls.m_ratio = static_cast<float>(SampleTimer::x_oversample);
        controls.m_dampingBase = input.m_dampingBaseKnob;
        controls.m_dampingWidth = input.m_dampingWidthKnob;
        controls.m_feedback = input.m_feedbackKnob;
        controls.m_unison = input.m_resynthUnisonKnob;
        controls.m_slew = input.m_resynthSlewUpKnob;
        controls.m_phaseModulation = input.m_phaseModulationKnob;
        controls.m_unisonLog2Base = m_unisonLog2Base;
        for (size_t lane = 0; lane < 4; ++lane)
        {
            controls.m_rotateSwitch[lane] = static_cast<size_t>(input.m_rotateSwitchVal[lane]);
            controls.m_loopSwitch[lane] = static_cast<size_t>(input.m_loopSelectorSwitchVal[lane]);
            controls.m_speedSwitch[lane] = static_cast<size_t>(input.m_readHeadSpeedSwitchVal[lane]);
            controls.m_shiftSwitch[lane] = static_cast<size_t>(input.m_resynthShiftSwitchVal[lane]);
            assert(controls.m_rotateSwitch[lane] <= 4);
            assert(controls.m_loopSwitch[lane] <= x_globalLoop);
            assert(controls.m_speedSwitch[lane] < 16);
            assert(controls.m_shiftSwitch[lane] < 10);
        }

        const auto mapped = Mapping::Process(m_rotation, controls);
        delayInput.m_writeHeadPhase = writePhase;
        delayInput.m_relativeWriteHeadPosition = mapped.m_relativeWrite;
        delayInput.m_rotate = QuadFloat(mapped.m_rotation.data());
        delayInput.m_feedback = mapped.m_feedback;
        delayInput.m_bffBase = mapped.m_base;
        delayInput.m_bffWidth = mapped.m_width;
        delayInput.m_grainManagerInput.m_phaseModulation = mapped.m_phaseModulation;

        ReadTapeHead::Input tapeHeads;
        tapeHeads.m_writePhase = writePhase;
        tapeHeads.m_requestedLoop = mapped.m_requestedLoop;
        tapeHeads.m_speed = mapped.m_speed;
        for (size_t loop = 0; loop < TheoryOfTimeBase::x_numLoops; ++loop)
        {
            const auto ratio = input.m_theoryOfTime->GetCycleRatio(loop);
            assert(ratio > 0);
            tapeHeads.m_cycleRatio[loop] = static_cast<double>(ratio);
            tapeHeads.m_crossed[loop] = input.m_theoryOfTime->CrossedCycleBoundary(loop, PhaseDomain::Modulated);
        }

        for (size_t i = 0; i < 4; ++i)
        {
            tapeHeads.m_fraction[i] = input.m_delayTimeFactorKnob[i];
            const auto [numerator, denominator] = mapped.m_shift[i];
            Resynthesizer::Input& resynthInput = delayInput.m_grainManagerInput.m_resynthInput[i];
            resynthInput.m_shift[0] = Q(static_cast<int64_t>(numerator), static_cast<int64_t>(denominator));
            resynthInput.m_fade[0] = input.m_resynthShiftFadeKnob[i];
            resynthInput.m_unisonDetune = mapped.m_unisonDetune[i];
            resynthInput.m_unisonGain = mapped.m_unisonGain[i];
            resynthInput.m_slewUp = mapped.m_slew[i];
        }

        m_readTapeHead.Process(tapeHeads);
        delayInput.m_readHeadPhase = QuadDouble(m_readTapeHead.m_output.m_readPhase.data());
        delayInput.m_relativeReadHeadPosition = QuadFloat(m_readTapeHead.m_output.m_relativeReadPosition.data());
    }
};
