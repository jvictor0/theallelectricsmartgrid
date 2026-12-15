#pragma once

#include "QuadUtils.hpp"
#include "Filter.hpp"
#include "StereoUtils.hpp"
#include "MultibandSaturator.hpp"
#include "MasteringModule.hpp"
#include "MasteringModuleDirect.hpp"
#include "MasteringModuleInit.hpp"
#include "SmartGridOneEncoders.hpp"

struct QuadFloatWithStereoAndSub
{
    QuadFloat m_output;
    StereoFloat m_stereoOutput;
    float m_sub;

    QuadFloatWithStereoAndSub()
    {
        m_output = QuadFloat();
        m_stereoOutput = StereoFloat();
        m_sub = 0.0f;
    }

    QuadFloatWithStereoAndSub(const QuadFloat& output, const StereoFloat& stereoOutput, float sub)
    {
        m_output = output;
        m_stereoOutput = stereoOutput;
        m_sub = sub;
    }
};

template<size_t NumChannels>
struct MasteringChain
{
    using Direct = MasteringModuleDirect<float, NumChannels>;
    using Initialize = MasteringModuleInit<float, NumChannels>;
    using Vector = MultiChannelFloat<NumChannels>;

    MultibandSaturatorMeter<4, NumChannels> m_saturator;

    struct Input
    {
        typename MultibandSaturator<4, NumChannels>::Input m_saturatorInput;
    };

    template<class State>
    static void InitState(State& state)
    {
        const float minBass = SampleTimer::HzToCycPerSamp(SampleTimer::CycPerHostSampToHz(0.5 / 1024.0f));
        const float maxBass = SampleTimer::HzToCycPerSamp(
            SampleTimer::CycPerHostSampToHz(0.5 / std::pow(1024, 2.0f / 3.0f)));
        Initialize::Process(state, typename Initialize::Input{minBass, std::log2(maxBass / minBass)});
    }

    template<class State>
    Vector Process(State& state, const Input& input, const Vector& in)
    {
        const auto& knobs = input.m_saturatorInput;
        const typename Direct::Input frame{{knobs.m_gain[0].m_expParam[0], knobs.m_gain[1].m_expParam[0],
            knobs.m_gain[2].m_expParam[0], knobs.m_gain[3].m_expParam[0], knobs.m_bassFreq.m_expParam[0],
            knobs.m_crossoverFreqFactor[0].m_expParam[0], knobs.m_crossoverFreqFactor[1].m_expParam[0],
            knobs.m_masterGain.m_expParam[0]}, {in, true}};
        return Publish(state, Direct::Process(state, frame));
    }

    template<class State>
    Vector Process(State& state, const Vector& in)
    {
        const auto& curves = state.m_processor.m_curves;
        const typename Direct::Input frame{{curves.m_low.m_mapped, curves.m_lowMid.m_mapped,
            curves.m_highMid.m_mapped, curves.m_high.m_mapped, curves.m_bass.m_mapped,
            curves.m_midFactor.m_mapped, curves.m_highFactor.m_mapped, curves.m_gain.m_mapped}, {in, true}};
        return Publish(state, Direct::Process(state, frame));
    }

    template<class State, class Output>
    Vector Publish(const State& state, const Output& result)
    {
        m_saturator.PopulateUIStateSample(state.m_processor.m_core.m_state);
        return m_saturator.Publish(result);
    }
};

struct DualMasteringChain
{
    MasteringModule<float, 4>::State m_state{};
    MasteringChain<2> m_stereoMasteringChain;
    MasteringChain<4> m_quadMasteringChain;

    struct Input
    {
        typename MasteringChain<2>::Input m_stereoMasteringChainInput;
        typename MasteringChain<4>::Input m_quadMasteringChainInput;

        void SetGain(size_t band, float gain)
        {
            m_stereoMasteringChainInput.m_saturatorInput.m_gain[band].Update(gain);
            m_quadMasteringChainInput.m_saturatorInput.m_gain[band].Update(gain);
        }

        void SetMasterGain(float gain)
        {
            m_stereoMasteringChainInput.m_saturatorInput.m_masterGain.Update(gain);
            m_quadMasteringChainInput.m_saturatorInput.m_masterGain.Update(gain);
        }

        void SetBassFreq(float freq)
        {
            m_stereoMasteringChainInput.m_saturatorInput.m_bassFreq.Update(freq);
            m_quadMasteringChainInput.m_saturatorInput.m_bassFreq.Update(freq);
        }

        void SetCrossoverFreq(size_t band, float freq)
        {
            m_stereoMasteringChainInput.m_saturatorInput.m_crossoverFreqFactor[band].Update(freq);
            m_quadMasteringChainInput.m_saturatorInput.m_crossoverFreqFactor[band].Update(freq);
        }

    };

    DualMasteringChain()
    {
        m_stereoMasteringChain.InitState(m_state.m_processor.m_stereo);
        m_quadMasteringChain.InitState(m_state.m_processor.m_quad);
    }

    QuadFloatWithStereoAndSub Process(const Input& input, QuadFloat quadInput, StereoFloat stereoInput)
    {
        QuadFloat quadOutput = m_quadMasteringChain.Process(m_state.m_processor.m_quad, input.m_quadMasteringChainInput, quadInput);
        StereoFloat stereoOutput = m_stereoMasteringChain.Process(m_state.m_processor.m_stereo, input.m_stereoMasteringChainInput, stereoInput);
        return QuadFloatWithStereoAndSub(quadOutput, stereoOutput, m_quadMasteringChain.m_saturator.m_sub);
    }

    QuadFloatWithStereoAndSub Process(QuadFloat quadInput, StereoFloat stereoInput)
    {
        QuadFloat quadOutput = m_quadMasteringChain.Process(m_state.m_processor.m_quad, quadInput);
        StereoFloat stereoOutput = m_stereoMasteringChain.Process(m_state.m_processor.m_stereo, stereoInput);
        return QuadFloatWithStereoAndSub(quadOutput, stereoOutput, m_quadMasteringChain.m_saturator.m_sub);
    }

    QuadFloatWithStereoAndSub Process(const SmartGridOneEncoders& encoders, QuadFloat quadInput, StereoFloat stereoInput)
    {
        const MasteringModule<float, 4>::Input<SmartGridOneEncoders::ContinuousView<float>> frame{
            encoders.BorrowContinuousView<float>(), {quadInput, stereoInput}};
        const auto output = MasteringModule<float, 4>::Process(m_state, frame);
        QuadFloat quadOutput = m_quadMasteringChain.Publish(m_state.m_processor.m_quad, output.m_quad);
        StereoFloat stereoOutput = m_stereoMasteringChain.Publish(m_state.m_processor.m_stereo, output.m_stereo);
        return QuadFloatWithStereoAndSub(quadOutput, stereoOutput, m_quadMasteringChain.m_saturator.m_sub);
    }

};

typedef MasteringChain<2> StereoMasteringChain;
typedef MasteringChain<4> QuadMasteringChain;
