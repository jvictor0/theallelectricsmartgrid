#pragma once

#include "NaiveReuppingLadderShape.hpp"
#include "MultiChannelNumber.hpp"
#include "SampleTimer.hpp"
#include "SampleTop.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "SquiggleBoyShapeBase.hpp"
#include "SVF2PoleShape.hpp"
#include "VoiceShapeDCBlocker.hpp"
#include "VoiceShapeMachines.hpp"
#include "VoiceShapeMachinesInit.hpp"
#include "VoiceMachineEnums.hpp"

// Encapsulates filter machine selection and dispatch logic. Contains all
// filter machines and handles Process dispatch and encoder wiring. One sample
// per call for every channel; channel i is voice track * Size + i.
//
template <size_t Size>
struct SquiggleBoyShapeGeneric : SquiggleBoyShapeBase
{
    using Vector = MultiChannelNumber<float, Size>;
    using SourceMachine = VoiceMachine::SourceMachine;
    using FilterMachine = VoiceMachine::FilterMachine;
    using NaiveReuppingLadderShape = NaiveReuppingLadderShapeGeneric<Size>;
    using SVF2PoleShape = SVF2PoleShapeGeneric<Size>;
    using Machines = VoiceShapeMachines<float, Size>;
    using Initialize = VoiceShapeMachinesInit<float, Size>;
    using DCBlocker = VoiceShapeDCBlocker<float, Size>;

    struct RateConstants
    {
        Vector operator[](size_t index) const
        {
            constexpr float values[] = {
                static_cast<float>(SampleTimer::HzToCycPerSamp(80.0)), x_lpTrackingPivot, x_maxCutoff};
            return Vector::Splat(values[index]);
        }
    };

    static constexpr RateConstants x_rates{};

    struct Snapshot : PowerResponseSnapshot<Size>
    {
        using Base = PowerResponseSnapshot<Size>;
        using typename Base::Frequency;
        using typename Base::ResponseVector;
        FilterMachine m_filterMachine = FilterMachine::NaiveReuppingLadder;
        typename NaiveReuppingLadderShape::Snapshot m_naiveReuppingLadder;
        typename SVF2PoleShape::Snapshot m_svf;

        Vector m_srrRate = Vector::Splat(1);

        struct PreparedResponse
        {
            typename decltype(m_naiveReuppingLadder)::PreparedResponse m_ladder;
            typename decltype(m_svf)::PreparedResponse m_svf;
        };

        void PrepareResponse(PreparedResponse& response) const
        {
            if (m_filterMachine == FilterMachine::NaiveReuppingLadder)
            {
                m_naiveReuppingLadder.PrepareResponse(response.m_ladder);
            }
            else
            {
                m_svf.PrepareResponse(response.m_svf);
            }
        }

        ResponseVector PreSrrPower(const Frequency& frequency, const PreparedResponse& response) const
        {
            if (m_filterMachine == FilterMachine::NaiveReuppingLadder)
            {
                return m_naiveReuppingLadder.m_lp.MagnitudeSquaredResponses(frequency, response.m_ladder.m_lp);
            }

            return m_svf.m_lp.MagnitudeSquaredResponses(frequency, response.m_svf.m_lp);
        }

        ResponseVector PostSrrPower(const Frequency& frequency, const PreparedResponse& response) const
        {
            if (m_filterMachine == FilterMachine::NaiveReuppingLadder)
            {
                return m_naiveReuppingLadder.m_hp.MagnitudeSquaredResponses(frequency, response.m_ladder.m_hp);
            }

            return m_svf.m_hp.MagnitudeSquaredResponses(frequency, response.m_svf.m_hp);
        }

        ResponseVector PreSrrPower(const Frequency& frequency) const
        {
            switch (m_filterMachine)
            {
                case FilterMachine::NaiveReuppingLadder:
                    return m_naiveReuppingLadder.m_lp.MagnitudeSquaredResponses(frequency);
                case FilterMachine::SVF2Pole:
                default:
                    return m_svf.m_lp.MagnitudeSquaredResponses(frequency);
            }
        }

        ResponseVector PostSrrPower(const Frequency& frequency) const
        {
            switch (m_filterMachine)
            {
                case FilterMachine::NaiveReuppingLadder:
                    return m_naiveReuppingLadder.m_hp.MagnitudeSquaredResponses(frequency);
                case FilterMachine::SVF2Pole:
                default:
                    return m_svf.m_hp.MagnitudeSquaredResponses(frequency);
            }
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency) const override
        {
            return PreSrrPower(frequency) * PostSrrPower(frequency);
        }

        ResponseVector MagnitudeSquaredResponses(const Frequency& frequency, const PreparedResponse& response) const
        {
            return PreSrrPower(frequency, response) * PostSrrPower(frequency, response);
        }
    };

    using UIState = TransferFunctionGeneric<Snapshot>;

    Snapshot MakeSnapshot(FilterMachine machine) const
    {
        Snapshot snapshot;
        snapshot.m_filterMachine = machine;
        if (machine == FilterMachine::NaiveReuppingLadder)
        {
            snapshot.m_naiveReuppingLadder = NaiveReuppingLadderShape::MakeSnapshot(m_state.m_ladder);
            snapshot.m_srrRate = snapshot.m_naiveReuppingLadder.m_srrRate;
        }
        else
        {
            snapshot.m_svf = SVF2PoleShape::MakeSnapshot(m_state.m_svf);
            snapshot.m_srrRate = snapshot.m_svf.m_srrRate;
        }

        return snapshot;
    }

    void PopulateUIStateSample(SampledSnapshotWriter<UIState>& writer, FilterMachine machine) const
    {
        writer.PopulateUIStateSample([&]
        {
            return MakeSnapshot(machine);
        });
    }

    typename Machines::State m_state{};
    Vector m_output;

    ScopeWriterHolderGeneric<Size> m_scopeWriter;

    void HandlePress(FilterMachine, int, int)
    {
    }

    SmartGrid::Color GetColor(FilterMachine, int, int) const
    {
        return SmartGrid::Color::Off;
    }

    struct LiveInput
    {
        SourceMachine m_sourceMachine = SourceMachine::DualWaveShapingVCO;
        FilterMachine m_filterMachine = FilterMachine::NaiveReuppingLadder;
    };

    struct Input : LiveInput
    {
        typename NaiveReuppingLadderShape::Input m_naiveReuppingLadderInput;
        typename SVF2PoleShape::Input m_svf2PoleInput;
    };

    SquiggleBoyShapeGeneric()
        : m_output(Vector::Splat(0))
    {
        const auto cutoff = Vector::Splat(0.1f);
        const auto q = Vector::Splat(0.5f);
        Initialize::Process(m_state, typename Initialize::Input{
            Vector::Splat(SampleTimer::HzToCycPerSamp(5.0)),
            {{cutoff, Vector(), q}, {cutoff, q}, Vector::Splat(1)},
            {{cutoff, q}, {cutoff, q}, Vector::Splat(1), Vector::Splat(0.25f)}});
    }

    void SetScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_scopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::PostFilter), track));
    }

    Vector Process(Input& input, const Vector& x)
    {
        const Vector dcBlocked = DCBlocker::Process(m_state.m_dc, typename DCBlocker::Input{x});
        switch (input.m_filterMachine)
        {
            case FilterMachine::NaiveReuppingLadder:
            {
                m_output = NaiveReuppingLadderShape::ProcessPrepared(m_state.m_ladder,
                    input.m_naiveReuppingLadderInput, dcBlocked);
                break;
            }

            case FilterMachine::SVF2Pole:
            default:
            {
                m_output = SVF2PoleShape::ProcessPrepared(m_state.m_svf, input.m_svf2PoleInput, dcBlocked);
                break;
            }
        }

        return m_output;
    }

    // Writes the post-filter scopes, starting a cycle at each source top.
    //
    void WriteScopes(const SampleTopGeneric<Size>& top)
    {
        m_scopeWriter.Write(m_output);
        m_scopeWriter.RecordStarts(top);
    }

    Vector Process(const SmartGridOneEncoders& encoders, const LiveInput& input, size_t track,
        const Vector& baseFreq, const Vector& sample)
    {
        assert(track < SmartGridOneLayout::x_numTrios);
        const bool thru = input.m_sourceMachine == SourceMachine::Thru;
        assert(thru || Vector::IfLess(Vector(), baseFreq, Vector::Splat(1), Vector()) == Vector::Splat(1));
        const typename Machines::template Input<SmartGridOneEncoders::ContinuousView<Vector>, Vector, RateConstants> frame{
            encoders.BorrowContinuousView<Vector>(), {{sample}, baseFreq, {x_rates}, track,
                input.m_filterMachine == FilterMachine::NaiveReuppingLadder, thru}};
        m_output = Machines::Process(m_state, frame);
        return m_output;
    }

};

using SquiggleBoyShape = SquiggleBoyShapeGeneric<1>;
using TrioSquiggleBoyShape = SquiggleBoyShapeGeneric<3>;
