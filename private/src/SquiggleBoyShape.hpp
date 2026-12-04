#pragma once

#include "Filter.hpp"
#include "NaiveReuppingLadderShape.hpp"
#include "MultiChannelNumber.hpp"
#include "SampleTimer.hpp"
#include "SampleTop.hpp"
#include "ScopeWriter.hpp"
#include "SmartGridOneEncoders.hpp"
#include "SmartGridOneScopeEnums.hpp"
#include "SquiggleBoyShapeBase.hpp"
#include "SVF2PoleShape.hpp"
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
            snapshot.m_naiveReuppingLadder = m_naiveReuppingLadder.MakeSnapshot();
            snapshot.m_srrRate = snapshot.m_naiveReuppingLadder.m_srrRate;
        }
        else
        {
            snapshot.m_svf = m_svf2Pole.MakeSnapshot();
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

    // DC blocker before the filter machines (5 Hz)
    //
    OPHighPassFilterGeneric<float, Size> m_dcBlocker;

    // Filter machines
    //
    NaiveReuppingLadderShape m_naiveReuppingLadder;
    SVF2PoleShape m_svf2Pole;

    Vector m_output;

    ScopeWriterHolderGeneric<Size> m_scopeWriter;

    void RegisterConfig(StateSaverTemp<1>& saver, size_t track)
    {
        m_naiveReuppingLadder.RegisterConfig(saver, track);
        m_svf2Pole.RegisterConfig(saver, track);
    }

    void HandlePress(FilterMachine machine, int x, int y)
    {
        switch (machine)
        {
            case FilterMachine::NaiveReuppingLadder: m_naiveReuppingLadder.HandlePress(x, y); break;
            case FilterMachine::SVF2Pole: m_svf2Pole.HandlePress(x, y); break;
            default: break;
        }
    }

    SmartGrid::Color GetColor(FilterMachine machine, int x, int y) const
    {
        switch (machine)
        {
            case FilterMachine::NaiveReuppingLadder: return m_naiveReuppingLadder.GetColor(x, y);
            case FilterMachine::SVF2Pole: return m_svf2Pole.GetColor(x, y);
            default: return SmartGrid::Color::Off;
        }
    }

    struct Input
    {
        SourceMachine m_sourceMachine;
        FilterMachine m_filterMachine;

        typename NaiveReuppingLadderShape::Input m_naiveReuppingLadderInput;
        typename SVF2PoleShape::Input m_svf2PoleInput;

        Input()
            : m_sourceMachine(SourceMachine::DualWaveShapingVCO)
            , m_filterMachine(FilterMachine::NaiveReuppingLadder)
        {
        }
    };

    SquiggleBoyShapeGeneric()
        : m_output(Vector::Splat(0))
    {
        m_dcBlocker.SetAlphaFromNatFreq(SampleTimer::HzToCycPerSamp(5.0));
    }

    void SetScopeWriters(ScopeWriterInput<Size>* scopeWriter, size_t track)
    {
        m_scopeWriter = ScopeWriterHolderGeneric<Size>(scopeWriter,
            SmartGridOne::VoiceScopeIndex(static_cast<size_t>(SmartGridOne::VoiceScopes::PostFilter), track));
    }

    Vector Process(Input& input, const Vector& x)
    {
        Vector dcBlocked = m_dcBlocker.Process(x);
        switch (input.m_filterMachine)
        {
            case FilterMachine::NaiveReuppingLadder:
            {
                m_output = m_naiveReuppingLadder.Process(input.m_naiveReuppingLadderInput, dcBlocked);
                break;
            }

            case FilterMachine::SVF2Pole:
            default:
            {
                m_output = m_svf2Pole.Process(input.m_svf2PoleInput, dcBlocked);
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

    // Called from SetEncoderParameters to set the shape encoder params.
    // Dispatches to the active filter machine.
    //
    void SetEncoderParams(
        SmartGridOneEncoders& encoders,
        Input& input,
        size_t track,
        const Vector& baseFreq)
    {
        // Thru has no pitch, so the filters track a fixed 80 Hz.
        //
        Vector filterBaseFreq = baseFreq;
        if (input.m_sourceMachine == SourceMachine::Thru)
        {
            filterBaseFreq = Vector::Splat(SampleTimer::HzToCycPerSamp(80.0));
        }

        switch (input.m_filterMachine)
        {
            case FilterMachine::NaiveReuppingLadder:
            {
                m_naiveReuppingLadder.SetEncoderParams(encoders, input.m_naiveReuppingLadderInput, track, filterBaseFreq);
                break;
            }

            case FilterMachine::SVF2Pole:
            default:
            {
                m_svf2Pole.SetEncoderParams(encoders, input.m_svf2PoleInput, track, filterBaseFreq);
                break;
            }
        }
    }

};

using SquiggleBoyShape = SquiggleBoyShapeGeneric<1>;
using TrioSquiggleBoyShape = SquiggleBoyShapeGeneric<3>;
