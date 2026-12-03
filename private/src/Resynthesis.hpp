#pragma once

#include "QuadUtils.hpp"
#include "FourierStorage.hpp"
#include "Q.hpp"
#include "Slew.hpp"
#include "ResynthesisFrame32.hpp"
#include "ResynthesisFrame64.hpp"
#include "ResynthesisCapturedGrain.hpp"
#include "GrainControl32.hpp"
#include "UnisonBase32.hpp"
#include "UnisonBase64.hpp"
#include "Math.hpp"
#include "Array.hpp"
#include "MultiChannelComplex.hpp"
#include "RandomSeed.hpp"
#include "PriorityQueue.hpp"
#include "SampleTimer.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <tuple>

// Controls for one channel. Every channel count shares this type, and a
// multichannel resynthesizer takes one per channel.
//
struct ResynthesizerInput
{
    static constexpr float x_immediateSlewUp = 0.5f;
    static constexpr size_t x_numShifts = 2;

    Q m_shift[x_numShifts - 1];
    float m_fade[x_numShifts - 1];
    float m_unisonGain;
    float m_unisonDetune;
    float m_slewUp;
    float m_slewDown;
    float m_rmsThreshold;
    float m_rmsQuiet;
    float m_rmsLoud;
    float m_loudShift;

    struct OscillatorControl
    {
        bool m_gain;
        float m_value;
        size_t m_oscillator;
    };

    float GetUnisonGainForOscillator(int index) const
    {
        return GrainControl32::Evaluate(OscillatorControl{true, m_unisonGain, static_cast<size_t>(index)});
    }

    float GetUnisonDetune(int index) const
    {
        return GrainControl32::Evaluate(OscillatorControl{false, m_unisonDetune, static_cast<size_t>(index)});
    }

    ResynthesizerInput()
        : m_unisonGain(0.0)
        , m_unisonDetune(1.0)
        , m_slewUp(x_immediateSlewUp)
        , m_slewDown(0.5)
        , m_rmsThreshold(1.0)
        , m_rmsQuiet(0)
        , m_rmsLoud(1)
        , m_loudShift(0.0)
    {
        for (size_t i = 0; i < x_numShifts - 1; ++i)
        {
            m_shift[i] = Q(1, 1);
            m_fade[i] = 0.0f;
        }
    }
};

// Phase vocoder resynthesis of Size independent channels. Transforms and per-bin
// analysis run across channels at once; phase propagation order and shifted
// synthesis depend on each channel's spectrum and run per channel.
//
template<typename Number, size_t Size>
struct ResynthesizerGeneric
{
    using Vector = MultiChannelNumber<Number, Size>;
    using DoubleVector = MultiChannelNumber<double, Size>;
    using Input = ResynthesizerInput;

    static constexpr size_t x_bits = 12;
    static constexpr size_t x_hopDenom = 4;
    static constexpr size_t x_numOscillators = 3;
    static constexpr float x_immediateSlewUp = ResynthesizerInput::x_immediateSlewUp;
    using Buffer = BasicWaveTableGeneric<Number, Size, x_bits>;
    using DFT = DiscreteFourierTransformGeneric<Number, Size, x_bits>;
    using ComplexVector = typename DFT::ComplexVector;
    static constexpr size_t x_tableSize = Buffer::x_tableSize;
    static constexpr size_t x_maxComponents = DFT::x_maxComponents;
    static constexpr size_t x_N = x_tableSize;
    static constexpr size_t x_H = x_N / x_hopDenom;
    static_assert(x_N == 4096 && x_H == 1024 && Size <= 4);
    static_assert(x_maxComponents == 2048);
    static_assert(x_maxComponents - 1 <= std::numeric_limits<int16_t>::max());
    static_assert(x_maxComponents - 1 <= std::numeric_limits<uint16_t>::max());

    static Vector GetUnisonBase()
    {
        struct InputView
        {
            size_t m_count;
        };

        using Kernel = std::conditional_t<std::is_same_v<Number, float>, UnisonBase32, UnisonBase64>;
        const auto values = Kernel::Evaluate(InputView{Size});
        Vector result;
        for (size_t lane = 0; lane < Size; ++lane)
        {
            result[lane] = values.m_lanes[lane];
        }

        return result;
    }

    // Analysis runs on host-rate buffers. Synthesis interpolates the same
    // spectrum to the engine rate, so a frame covers the analysis window's
    // duration in engine samples.
    //
    static constexpr size_t x_synthesisBits = x_bits + SampleTimer::x_oversampleBits;
    using SynthesisFrame = BasicWaveTableGeneric<Number, Size, x_synthesisBits>;
    static constexpr size_t x_synthesisFrameSize = SynthesisFrame::x_tableSize;

    // Phase propagation order for one channel.
    //
    struct PVDR
    {
        enum class GateState : uint8_t
        {
            Low,
            Triggered,
            High
        };

        struct Result
        {
            int16_t m_bin;
            int16_t m_parent;
            double m_delta;
            bool m_small;

            Result()
                : m_bin(0)
                , m_parent(0)
                , m_delta(0.0f)
                , m_small(false)
            {
            }
        };

        bool IsLeader(int16_t bin)
        {
            return m_results[m_resultIndices[bin]].m_parent == bin && !m_results[m_resultIndices[bin]].m_small;
        }

        GateState m_gate[x_maxComponents]{};
        Result m_results[x_maxComponents];
        uint16_t m_resultIndices[x_maxComponents]{};
        size_t m_size{0};
    };

    struct Oscillator
    {
        explicit Oscillator(ResynthesizerGeneric* owner)
            : m_owner(owner)
        {
        }

        void FixupPhases(const Vector& detune, PVDR* trackers)
        {
            m_owner->RunFrame(FrameStage::Fixup,
                {nullptr, nullptr, nullptr, nullptr, nullptr, trackers, nullptr, &detune},
                {0, 0, static_cast<size_t>(this - m_owner->m_oscillators)});
        }

        void SynthesizeNoShift(DFT& dft, const Vector& gain)
        {
            m_owner->RunFrame(FrameStage::Dry,
                {nullptr, nullptr, nullptr, nullptr, nullptr, m_owner->m_pvdr, &dft, &gain},
                {0, 0, static_cast<size_t>(this - m_owner->m_oscillators)});
        }

        DoubleVector m_synthesisPhase[x_maxComponents];
        ResynthesizerGeneric* m_owner;
    };

    struct FramePorts
    {
        Buffer* m_previous;
        Buffer* m_current;
        DFT* m_dft;
        SynthesisFrame* m_frame;
        const Input* m_controls;
        PVDR* m_trackers;
        DFT* m_output = nullptr;
        const Vector* m_drive = nullptr;
    };

    using Transform = FourierStorage<Number, Size, x_tableSize, x_synthesisFrameSize>;

    template<auto Member>
    struct TrackerColumn
    {
        PVDR* m_trackers;

        decltype(auto) operator[](size_t lane) const
        {
            return (m_trackers[lane].*Member);
        }
    };

    template<auto Member>
    struct LinkColumn
    {
        PVDR* m_trackers;

        struct Row
        {
            typename PVDR::Result* m_links;

            decltype(auto) operator[](size_t slot) const
            {
                return (m_links[slot].*Member);
            }
        };

        Row operator[](size_t lane) const
        {
            return {m_trackers[lane].m_results};
        }
    };

    struct GateColumn
    {
        PVDR* m_trackers;
        using GateState = typename PVDR::GateState;

        struct Cell
        {
            GateState& m_gate;

            operator unsigned() const
            {
                return static_cast<unsigned>(m_gate);
            }

            void operator=(unsigned value) const
            {
                m_gate = static_cast<GateState>(value);
            }
        };

        struct Row
        {
            GateState* m_gate;

            Cell operator[](size_t bin) const
            {
                return {m_gate[bin]};
            }
        };

        Row operator[](size_t lane) const
        {
            return {m_trackers[lane].m_gate};
        }
    };

    struct GraphView
    {
        TrackerColumn<&PVDR::m_size> m_size;
        GateColumn m_gates;
        TrackerColumn<&PVDR::m_resultIndices> m_lookup;
        LinkColumn<&PVDR::Result::m_bin> m_bins;
        LinkColumn<&PVDR::Result::m_parent> m_roots;
        LinkColumn<&PVDR::Result::m_delta> m_deltas;
        LinkColumn<&PVDR::Result::m_small> m_small;
    };

    struct SeedView
    {
        RandomStream* m_streams;

        uint64_t& operator[](size_t lane) const
        {
            return m_streams[lane].m_seed;
        }
    };

    struct ControlView
    {
        const Input* m_controls;

        auto operator[](size_t lane) const
        {
            const auto& controls = m_controls[lane];
            const auto& shift = controls.m_shift[0];
            return std::make_tuple(std::make_tuple(static_cast<int64_t>(shift.m_num), static_cast<int64_t>(shift.m_denom)),
                static_cast<Number>(controls.m_fade[0]), static_cast<Number>(controls.m_unisonGain),
                static_cast<Number>(controls.m_unisonDetune), static_cast<Number>(controls.m_slewUp));
        }
    };

    struct CosineView
    {
        const typename MathGeneric<x_synthesisBits>::PeriodicTable& m_table;

        float operator[](size_t index) const
        {
            return m_table.m_segments[index].m_value;
        }
    };

    struct OscillatorView
    {
        Oscillator* m_oscillators;

        auto& operator[](size_t oscillator) const
        {
            return m_oscillators[oscillator].m_synthesisPhase;
        }
    };

    // The generated state borrows existing arrays, including the lane and
    // graph layouts used by the public diagnostic accessors.
    //
    struct FrameView
    {
        typename Transform::BorrowedView m_previousTransform;
        typename Transform::BorrowedView m_transform;
        Vector* m_analysisMagnitude;
        Vector* m_previousMagnitude;
        Vector* m_analysisPhase;
        Vector* m_previousPhase;
        DoubleVector* m_omega;
        Vector* m_synthesisMagnitude;
        OscillatorView m_oscillatorPhase;
        GraphView m_graph;
        SeedView m_rng;
        Vector& m_slew;
        PriorityQueueStorage<Number, uint16_t, 2 * x_maxComponents> m_queue;
        CosineView m_windowCosine;
        ControlView m_controls;
        struct DriveView
        {
            const Vector* m_values;

            Number operator[](size_t lane) const
            {
                return (*m_values)[lane];
            }
        };

        DriveView m_drive;
    };

    enum class FrameStage : unsigned
    {
        Process,
        Analyze,
        Prime,
        PrimeSpectrum,
        Measure,
        Copy,
        UpdateFrequency,
        Clear,
        ClearChannel,
        RenderCurrent,
        Track,
        Fixup,
        Dry
    };

    struct FrameOptions
    {
        size_t m_lane = 0;
        size_t m_bin = 0;
        size_t m_oscillator = 0;
        bool m_schmitt = true;
        double m_fixedFloor = 0.0;
    };

    bool RunFrame(FrameStage stage, FramePorts ports, FrameOptions options, const std::array<bool, 4>* present)
    {
        struct FrameInput
        {
            unsigned m_stage;
            size_t m_count;
            size_t m_frameSize;
            size_t m_lane;
            size_t m_bin;
        };

        struct SlewUpView
        {
            const Input* m_controls;

            Number operator[](size_t index) const
            {
                return m_controls[index].m_slewUp;
            }
        };

        struct InputView
        {
            FrameInput m_frame;
            SlewUpView m_slewUp;
            size_t m_oscillator;
            bool m_schmitt;
            double m_fixedFloor;
        };

        using Kernel = std::conditional_t<std::is_same_v<Number, float>, ResynthesisFrame32, ResynthesisFrame64>;
        auto& output = ports.m_output ? *ports.m_output : m_synthDft;
        auto& analysis = ports.m_dft ? *ports.m_dft : m_analysisDft;
        const typename Transform::BorrowedView current{ports.m_current, analysis, output, ports.m_frame, m_workspace};
        const typename Transform::BorrowedView previous{ports.m_previous, analysis, output, ports.m_frame, m_workspace};
        auto* graph = ports.m_trackers;
        FrameView storage{previous, current, AnalysisMagnitudes().data(), m_prevAnalysisMagnitudes,
            m_analysisPhase, m_prevAnalysisPhase, m_omegaInstantaneous, SynthesisMagnitudes().data(), {m_oscillators},
            {{graph}, {graph}, {graph}, {graph}, {graph}, {graph}, {graph}}, {m_phaseRandom.data()},
            m_slewCutoff, {}, {MathGeneric<x_synthesisBits>::s_instance.m_cosTable}, {ports.m_controls},
            {ports.m_drive}};
        const InputView input{
            {static_cast<unsigned>(stage), Size, x_synthesisFrameSize, options.m_lane, options.m_bin},
            {ports.m_controls}, options.m_oscillator, options.m_schmitt, options.m_fixedFloor};
        if constexpr (std::is_same_v<Number, float>)
        {
            if (present)
            {
                struct CapturedView
                {
                    const ResynthesisFrame32::Input& m_runtime;
                    const std::array<bool, 4>& m_present;
                };

                ResynthesisFrame32::Input runtime{
                    {input.m_frame.m_stage, Size, x_synthesisFrameSize, 0, 0}, {}, 0, true, 0.0};
                for (size_t lane = 0; lane < Size; ++lane)
                {
                    runtime.m_slewUp[lane] = input.m_slewUp[lane];
                }

                const bool rendered = ResynthesisCapturedGrain::Process(storage, CapturedView{runtime, *present});
                assert(storage.m_queue.IsEmpty());
                return rendered;
            }
        }

        Kernel::Process(storage, input);
        assert(storage.m_queue.IsEmpty());
        return true;
    }

    void RunFrame(FrameStage stage, FramePorts ports, FrameOptions options)
    {
        RunFrame(stage, ports, options, nullptr);
    }

    void ClearChannel(size_t channel)
    {
        RunFrame(FrameStage::ClearChannel, {nullptr, nullptr, nullptr, nullptr, nullptr, m_pvdr}, {channel});
    }

    void Clear()
    {
        RunFrame(FrameStage::Clear, {nullptr, nullptr, nullptr, nullptr, nullptr, m_pvdr}, {});
    }

    ResynthesizerGeneric()
        : ResynthesizerGeneric(NextRandomSeed())
    {
    }

    explicit ResynthesizerGeneric(uint64_t seed)
        : m_oscillators{Oscillator(this), Oscillator(this), Oscillator(this)}
    {
        for (size_t lane = 0; lane < Size; ++lane)
        {
            m_phaseRandom[lane].m_seed = seed + lane;
        }

        Clear();
    }

    ResynthesizerGeneric(const ResynthesizerGeneric&) = delete;
    ResynthesizerGeneric& operator=(const ResynthesizerGeneric&) = delete;

    void SetSlewUp(const Vector& cyclesPerSample)
    {
        m_slewCutoff = cyclesPerSample;
    }

    void PrimePhases(DFT& dft)
    {
        RunFrame(FrameStage::PrimeSpectrum, {nullptr, nullptr, &dft, nullptr, nullptr, m_pvdr}, {});
    }

    void PrimeFromPrevious()
    {
        RunFrame(FrameStage::Copy, {nullptr, nullptr, nullptr, nullptr, nullptr, m_pvdr}, {});
    }

    void ProcessPhases(DFT& dft)
    {
        RunFrame(FrameStage::Measure, {nullptr, nullptr, &dft, nullptr, nullptr, m_pvdr}, {});
    }

    static double PrincArg(double arg)
    {
        double wrapped = arg - std::floor(arg);
        return 0.5 < wrapped ? wrapped - 1.0 : wrapped;
    }

    void SetAnalysisOmega(int bin)
    {
        RunFrame(FrameStage::UpdateFrequency, {nullptr, nullptr, nullptr, nullptr, nullptr, m_pvdr},
            {0, static_cast<size_t>(bin - 1)});
    }

    void Analyze(PVDR* trackers, Buffer& buffer)
    {
        RunFrame(FrameStage::Analyze, {nullptr, &buffer, &m_analysisDft, nullptr, nullptr, trackers}, {});
    }

    void AnalyzeTrackers(PVDR* trackers)
    {
        RunFrame(FrameStage::Track, {nullptr, nullptr, nullptr, nullptr, nullptr, trackers}, {});
    }

    void AnalyzeTrackers(PVDR* trackers, double fixedFloor)
    {
        RunFrame(FrameStage::Track, {nullptr, nullptr, nullptr, nullptr, nullptr, trackers},
            {0, 0, 0, false, fixedFloor});
    }

    void PrimeAnalysis(Buffer& waveTable)
    {
        RunFrame(FrameStage::Prime, {&waveTable, nullptr, &m_analysisDft, nullptr, nullptr, m_pvdr}, {});
    }

    void Synthesize(Buffer& buffer, SynthesisFrame& frame, Input* input)
    {
        RunFrame(FrameStage::RenderCurrent, {nullptr, &buffer, &m_analysisDft, &frame, input, m_pvdr}, {});
    }

    void Process(Buffer& previousWaveTable, Buffer& buffer, SynthesisFrame& frame, Input* input)
    {
        RunFrame(FrameStage::Process, {&previousWaveTable, &buffer, &m_analysisDft, &frame, input, m_pvdr}, {});
    }

    bool ProcessCaptured(Buffer& previous, Buffer& current, SynthesisFrame& frame, const Input* input,
        const std::array<bool, 4>& present)
    {
        static_assert(std::is_same_v<Number, float>);
        return RunFrame(FrameStage::Process, {&previous, &current, &m_analysisDft, &frame, input, m_pvdr}, {}, &present);
    }

    void PrintTopStuff()
    {
        for (size_t channel = 0; channel < Size; ++channel)
        {
            double maxMag = 0.0;
            for (size_t i = 1; i < x_maxComponents; ++i)
            {
                maxMag = std::max<double>(maxMag, SynthesisMagnitudes()[i][channel]);
            }

            if (maxMag < 1e-4)
            {
                continue;
            }

            INFO("========================");
            for (size_t i = 1; i < x_maxComponents; ++i)
            {
                if (SynthesisMagnitudes()[i][channel] > maxMag / 10)
                {
                    INFO("%p channel %zu High bin: %zu, mag: %f, omega instantaneous: %f, an phase: %f, synth phase: %f", 
                        this, channel, i, SynthesisMagnitudes()[i][channel],
                        m_omegaInstantaneous[i][channel], m_analysisPhase[i][channel], m_oscillators[0].m_synthesisPhase[i][channel]);
                }
            }
        }
    }

    // Analysis hop in host samples.
    //
    static constexpr size_t GetGrainLaunchSamples()
    {
        return x_H;
    }

    // Synthesis hop in engine samples: the analysis hop's duration.
    //
    static constexpr size_t GetSynthesisHopSamples()
    {
        return x_H * SampleTimer::x_oversample;
    }

    auto& SynthesisMagnitudes()
    {
        return m_synthesisMagnitudes;
    }

    const auto& SynthesisMagnitudes() const
    {
        return m_synthesisMagnitudes;
    }

    auto& AnalysisMagnitudes()
    {
        return m_analysisMagnitudes;
    }

    const auto& AnalysisMagnitudes() const
    {
        return m_analysisMagnitudes;
    }

    std::array<Vector, x_maxComponents> m_synthesisMagnitudes{};
    std::array<Vector, x_maxComponents> m_analysisMagnitudes{};
    Vector m_slewCutoff{};
    Vector m_prevAnalysisMagnitudes[x_maxComponents];
    DoubleVector m_omegaInstantaneous[x_maxComponents];
    Vector m_analysisPhase[x_maxComponents];
    Vector m_prevAnalysisPhase[x_maxComponents];
    Oscillator m_oscillators[x_numOscillators];
    PVDR m_pvdr[Size];
    DFT m_analysisDft;
    DFT m_synthDft;
    // Shared by the analysis transform and the larger synthesis transform.
    //
    ComplexVector m_workspace[x_synthesisFrameSize];
    // Keep RNG state after the transform buffers so it cannot shift their SIMD alignment.
    //
    std::array<RandomStream, Size> m_phaseRandom;
};

using Resynthesizer = ResynthesizerGeneric<float, 1>;
