#pragma once

// Generated from DSP.SquiggleBoyQuadReverb.Runtime.processFramed64. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "Math.hpp"

#include "CircularBuffer.hpp"
#include "WanderingRandomLFOFramed64.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct SquiggleBoyQuadReverbFramed64
{
    static_assert(std::is_same_v<Number, float> || std::is_same_v<Number, double>);
    using Vector = MultiChannelNumber<Number, Size>;

    static_assert(std::numeric_limits<double>::is_iec559 && std::numeric_limits<double>::digits == 53);
    static_assert(std::numeric_limits<float>::is_iec559 && std::numeric_limits<float>::digits == 24);

    struct State
    {
        struct
        {
            struct
            {
                CircularBufferGeneric<Number, Size, 2048> m_history;
                struct
                {
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                double m_p0;
                                double m_p1;
                                double m_p2;
                                double m_p3;
                                double m_beforePrevious;
                                double m_previous;
                                double m_width;
                                double m_next;
                                double m_afterNext;
                            } m_segment;

                            struct
                            {
                                double m_a;
                                double m_b;
                                double m_c;
                                double m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        double m_left;
                        double m_right;
                        double m_slope;
                        size_t m_position;
                    } m_lane0;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                double m_p0;
                                double m_p1;
                                double m_p2;
                                double m_p3;
                                double m_beforePrevious;
                                double m_previous;
                                double m_width;
                                double m_next;
                                double m_afterNext;
                            } m_segment;

                            struct
                            {
                                double m_a;
                                double m_b;
                                double m_c;
                                double m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        double m_left;
                        double m_right;
                        double m_slope;
                        size_t m_position;
                    } m_lane1;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                double m_p0;
                                double m_p1;
                                double m_p2;
                                double m_p3;
                                double m_beforePrevious;
                                double m_previous;
                                double m_width;
                                double m_next;
                                double m_afterNext;
                            } m_segment;

                            struct
                            {
                                double m_a;
                                double m_b;
                                double m_c;
                                double m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        double m_left;
                        double m_right;
                        double m_slope;
                        size_t m_position;
                    } m_lane2;

                    struct
                    {
                        struct
                        {
                            struct
                            {
                                double m_p0;
                                double m_p1;
                                double m_p2;
                                double m_p3;
                                double m_beforePrevious;
                                double m_previous;
                                double m_width;
                                double m_next;
                                double m_afterNext;
                            } m_segment;

                            struct
                            {
                                double m_a;
                                double m_b;
                                double m_c;
                                double m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        double m_left;
                        double m_right;
                        double m_slope;
                        size_t m_position;
                    } m_lane3;

                } m_clock;

            } m_fst;

            struct
            {
                struct
                {
                    CircularBufferGeneric<Number, Size, 2048> m_history;
                    struct
                    {
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    double m_a;
                                    double m_b;
                                    double m_c;
                                    double m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            double m_left;
                            double m_right;
                            double m_slope;
                            size_t m_position;
                        } m_lane0;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    double m_a;
                                    double m_b;
                                    double m_c;
                                    double m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            double m_left;
                            double m_right;
                            double m_slope;
                            size_t m_position;
                        } m_lane1;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    double m_a;
                                    double m_b;
                                    double m_c;
                                    double m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            double m_left;
                            double m_right;
                            double m_slope;
                            size_t m_position;
                        } m_lane2;

                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    double m_p0;
                                    double m_p1;
                                    double m_p2;
                                    double m_p3;
                                    double m_beforePrevious;
                                    double m_previous;
                                    double m_width;
                                    double m_next;
                                    double m_afterNext;
                                } m_segment;

                                struct
                                {
                                    double m_a;
                                    double m_b;
                                    double m_c;
                                    double m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            double m_left;
                            double m_right;
                            double m_slope;
                            size_t m_position;
                        } m_lane3;

                    } m_clock;

                } m_fst;

                struct
                {
                    struct
                    {
                        CircularBufferGeneric<Number, Size, 2048> m_history;
                        struct
                        {
                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        double m_a;
                                        double m_b;
                                        double m_c;
                                        double m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                double m_left;
                                double m_right;
                                double m_slope;
                                size_t m_position;
                            } m_lane0;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        double m_a;
                                        double m_b;
                                        double m_c;
                                        double m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                double m_left;
                                double m_right;
                                double m_slope;
                                size_t m_position;
                            } m_lane1;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        double m_a;
                                        double m_b;
                                        double m_c;
                                        double m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                double m_left;
                                double m_right;
                                double m_slope;
                                size_t m_position;
                            } m_lane2;

                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        double m_p0;
                                        double m_p1;
                                        double m_p2;
                                        double m_p3;
                                        double m_beforePrevious;
                                        double m_previous;
                                        double m_width;
                                        double m_next;
                                        double m_afterNext;
                                    } m_segment;

                                    struct
                                    {
                                        double m_a;
                                        double m_b;
                                        double m_c;
                                        double m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                double m_left;
                                double m_right;
                                double m_slope;
                                size_t m_position;
                            } m_lane3;

                        } m_clock;

                    } m_fst;

                    struct
                    {
                        struct
                        {
                            CircularBufferGeneric<Number, Size, 2048> m_history;
                            struct
                            {
                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            double m_a;
                                            double m_b;
                                            double m_c;
                                            double m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    double m_left;
                                    double m_right;
                                    double m_slope;
                                    size_t m_position;
                                } m_lane0;

                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            double m_a;
                                            double m_b;
                                            double m_c;
                                            double m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    double m_left;
                                    double m_right;
                                    double m_slope;
                                    size_t m_position;
                                } m_lane1;

                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            double m_a;
                                            double m_b;
                                            double m_c;
                                            double m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    double m_left;
                                    double m_right;
                                    double m_slope;
                                    size_t m_position;
                                } m_lane2;

                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            double m_p0;
                                            double m_p1;
                                            double m_p2;
                                            double m_p3;
                                            double m_beforePrevious;
                                            double m_previous;
                                            double m_width;
                                            double m_next;
                                            double m_afterNext;
                                        } m_segment;

                                        struct
                                        {
                                            double m_a;
                                            double m_b;
                                            double m_c;
                                            double m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    double m_left;
                                    double m_right;
                                    double m_slope;
                                    size_t m_position;
                                } m_lane3;

                            } m_clock;

                        } m_fst;

                        struct
                        {
                            struct
                            {
                                CircularBufferGeneric<Number, Size, 8192> m_history;
                                struct
                                {
                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                double m_a;
                                                double m_b;
                                                double m_c;
                                                double m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        double m_left;
                                        double m_right;
                                        double m_slope;
                                        size_t m_position;
                                    } m_lane0;

                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                double m_a;
                                                double m_b;
                                                double m_c;
                                                double m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        double m_left;
                                        double m_right;
                                        double m_slope;
                                        size_t m_position;
                                    } m_lane1;

                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                double m_a;
                                                double m_b;
                                                double m_c;
                                                double m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        double m_left;
                                        double m_right;
                                        double m_slope;
                                        size_t m_position;
                                    } m_lane2;

                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                double m_p0;
                                                double m_p1;
                                                double m_p2;
                                                double m_p3;
                                                double m_beforePrevious;
                                                double m_previous;
                                                double m_width;
                                                double m_next;
                                                double m_afterNext;
                                            } m_segment;

                                            struct
                                            {
                                                double m_a;
                                                double m_b;
                                                double m_c;
                                                double m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        double m_left;
                                        double m_right;
                                        double m_slope;
                                        size_t m_position;
                                    } m_lane3;

                                } m_clock;

                            } m_fst;

                            struct
                            {
                                struct
                                {
                                    CircularBufferGeneric<Number, Size, 8192> m_history;
                                    struct
                                    {
                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    double m_a;
                                                    double m_b;
                                                    double m_c;
                                                    double m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            double m_left;
                                            double m_right;
                                            double m_slope;
                                            size_t m_position;
                                        } m_lane0;

                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    double m_a;
                                                    double m_b;
                                                    double m_c;
                                                    double m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            double m_left;
                                            double m_right;
                                            double m_slope;
                                            size_t m_position;
                                        } m_lane1;

                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    double m_a;
                                                    double m_b;
                                                    double m_c;
                                                    double m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            double m_left;
                                            double m_right;
                                            double m_slope;
                                            size_t m_position;
                                        } m_lane2;

                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    double m_p0;
                                                    double m_p1;
                                                    double m_p2;
                                                    double m_p3;
                                                    double m_beforePrevious;
                                                    double m_previous;
                                                    double m_width;
                                                    double m_next;
                                                    double m_afterNext;
                                                } m_segment;

                                                struct
                                                {
                                                    double m_a;
                                                    double m_b;
                                                    double m_c;
                                                    double m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            double m_left;
                                            double m_right;
                                            double m_slope;
                                            size_t m_position;
                                        } m_lane3;

                                    } m_clock;

                                } m_fst;

                                struct
                                {
                                    struct
                                    {
                                        CircularBufferGeneric<Number, Size, 16384> m_history;
                                        struct
                                        {
                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        double m_a;
                                                        double m_b;
                                                        double m_c;
                                                        double m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                double m_left;
                                                double m_right;
                                                double m_slope;
                                                size_t m_position;
                                            } m_lane0;

                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        double m_a;
                                                        double m_b;
                                                        double m_c;
                                                        double m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                double m_left;
                                                double m_right;
                                                double m_slope;
                                                size_t m_position;
                                            } m_lane1;

                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        double m_a;
                                                        double m_b;
                                                        double m_c;
                                                        double m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                double m_left;
                                                double m_right;
                                                double m_slope;
                                                size_t m_position;
                                            } m_lane2;

                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        double m_p0;
                                                        double m_p1;
                                                        double m_p2;
                                                        double m_p3;
                                                        double m_beforePrevious;
                                                        double m_previous;
                                                        double m_width;
                                                        double m_next;
                                                        double m_afterNext;
                                                    } m_segment;

                                                    struct
                                                    {
                                                        double m_a;
                                                        double m_b;
                                                        double m_c;
                                                        double m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                double m_left;
                                                double m_right;
                                                double m_slope;
                                                size_t m_position;
                                            } m_lane3;

                                        } m_clock;

                                    } m_fst;

                                    struct
                                    {
                                        struct
                                        {
                                            CircularBufferGeneric<Number, Size, 16384> m_history;
                                            struct
                                            {
                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            double m_a;
                                                            double m_b;
                                                            double m_c;
                                                            double m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    double m_left;
                                                    double m_right;
                                                    double m_slope;
                                                    size_t m_position;
                                                } m_lane0;

                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            double m_a;
                                                            double m_b;
                                                            double m_c;
                                                            double m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    double m_left;
                                                    double m_right;
                                                    double m_slope;
                                                    size_t m_position;
                                                } m_lane1;

                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            double m_a;
                                                            double m_b;
                                                            double m_c;
                                                            double m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    double m_left;
                                                    double m_right;
                                                    double m_slope;
                                                    size_t m_position;
                                                } m_lane2;

                                                struct
                                                {
                                                    struct
                                                    {
                                                        struct
                                                        {
                                                            double m_p0;
                                                            double m_p1;
                                                            double m_p2;
                                                            double m_p3;
                                                            double m_beforePrevious;
                                                            double m_previous;
                                                            double m_width;
                                                            double m_next;
                                                            double m_afterNext;
                                                        } m_segment;

                                                        struct
                                                        {
                                                            double m_a;
                                                            double m_b;
                                                            double m_c;
                                                            double m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    double m_left;
                                                    double m_right;
                                                    double m_slope;
                                                    size_t m_position;
                                                } m_lane3;

                                            } m_clock;

                                        } m_fst;

                                        struct
                                        {
                                        } m_snd;

                                    } m_snd;

                                } m_snd;

                            } m_snd;

                        } m_snd;

                    } m_snd;

                } m_snd;

            } m_snd;

        } m_diffusion;

        CircularBufferGeneric<Number, Size, 262144> m_delay;
        struct
        {
            Vector m_delaySamples;
            Vector m_feedback;
            Vector m_saturatorGain;
        } m_settings;

        struct
        {
            CircularBufferGeneric<Number, Size, 8192> m_history;
            struct
            {
                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane0;

                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane1;

                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane2;

                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane3;

            } m_clock;

        } m_first;

        struct
        {
            struct
            {
                struct
                {
                    struct
                    {
                        Vector m_G;
                        Vector m_s;
                    } m_lowPass;

                } m_highPass;

                struct
                {
                    Vector m_G;
                    Vector m_s;
                } m_lowPass;

            } m_filter;

            struct
            {
                struct
                {
                    Vector m_g;
                } m_highPass;

                struct
                {
                    Vector m_g;
                } m_lowPass;

            } m_snapshot;

        } m_damping;

        struct
        {
            CircularBufferGeneric<Number, Size, 32768> m_history;
            struct
            {
                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane0;

                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane1;

                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane2;

                struct
                {
                    struct
                    {
                        struct
                        {
                            double m_p0;
                            double m_p1;
                            double m_p2;
                            double m_p3;
                            double m_beforePrevious;
                            double m_previous;
                            double m_width;
                            double m_next;
                            double m_afterNext;
                        } m_segment;

                        struct
                        {
                            double m_a;
                            double m_b;
                            double m_c;
                            double m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    double m_left;
                    double m_right;
                    double m_slope;
                    size_t m_position;
                } m_lane3;

            } m_clock;

        } m_second;

        Vector m_wet;
    };

    struct Input
    {
        Vector m_x;
    };

    template<typename State, typename InputView>
    static Vector Process(State& state, [[maybe_unused]] const InputView& input)
    {
        [[maybe_unused]] const auto v0 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v1 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v2 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v3 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v4{};
        for (std::size_t v5 = 0; v5 < 4; ++v5)
        {
            const bool v6 = (v5 == 0);
            bool v7;
            if (v6)
            {
                v7 = true;
            }
            else
            {
                v7 = false;
            }

            const bool v8 = (v7 == true);
            double v17;
            if (v8)
            {
                v17 = v0;
            }
            else
            {
                const bool v9 = (v5 == 1);
                bool v10;
                if (v9)
                {
                    v10 = true;
                }
                else
                {
                    v10 = false;
                }

                const bool v11 = (v10 == true);
                double v16;
                if (v11)
                {
                    v16 = v1;
                }
                else
                {
                    const bool v12 = (v5 == 2);
                    bool v13;
                    if (v12)
                    {
                        v13 = true;
                    }
                    else
                    {
                        v13 = false;
                    }

                    const bool v14 = (v13 == true);
                    double v15;
                    if (v14)
                    {
                        v15 = v2;
                    }
                    else
                    {
                        v15 = v3;
                    }

                    v16 = v15;
                }

                v17 = v16;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v4[v5] = v17;
        }

        const Vector v18 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v20 = Vector::IfLess(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v21 = Vector::IfLess(v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v4, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v23 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v20, v21, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v24 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v23);
        const Vector v25 = (v18 * v24);
        const Vector v26 = (-v25);
        const Vector v27 = v26.Floor();
        const Vector v28 = (-v27);
        const Vector v29 = (v28 - v25);
        const std::uint64_t v30 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v31 = Vector::Splat(static_cast<Number>(v30));
        const std::uint64_t v32 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v33 = Vector::Splat(static_cast<Number>(v32));
        const std::uint64_t v34 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v35 = Vector::Splat(static_cast<Number>(v34));
        const std::uint64_t v36 = (static_cast<std::uint64_t>(293ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v37 = Vector::Splat(static_cast<Number>(v36));
        static_assert(Size == 4);
        const Vector v38 = Vector::FromVector(typename Vector::Vector{v31[0], v33[1], v35[2], v37[3]});
        const Vector v39 = (v38 + v28);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v40 = v39.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v41 = state.m_diffusion.m_fst.m_history.ReadAgeOffsets(v40, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v42 = (v41[2] - v41[0]);
        const Vector v44 = (v41[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v45 = Vector::FusedMultiplyAdd(v41[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v44);
        const Vector v46 = Vector::FusedMultiplyAdd(v41[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v45);
        const Vector v47 = (v46 - v41[3]);
        const Vector v48 = (v41[1] - v41[2]);
        const Vector v49 = (v41[3] - v41[0]);
        const Vector v50 = Vector::FusedMultiplyAdd(v48, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v49);
        const Vector v51 = (v29 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v52 = Vector::FusedMultiplyAdd(v29, v50, v47);
        const Vector v53 = Vector::FusedMultiplyAdd(v29, v52, v42);
        const Vector v54 = Vector::FusedMultiplyAdd(v51, v53, v41[1]);
        const Vector v56 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), input.m_x, v54);
        const Vector v57 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v56, input.m_x);
        state.m_diffusion.m_fst.m_history.Push(v57);
        [[maybe_unused]] const auto v58 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v59 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v60 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v61 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v62{};
        for (std::size_t v63 = 0; v63 < 4; ++v63)
        {
            const bool v64 = (v63 == 0);
            bool v65;
            if (v64)
            {
                v65 = true;
            }
            else
            {
                v65 = false;
            }

            const bool v66 = (v65 == true);
            double v75;
            if (v66)
            {
                v75 = v58;
            }
            else
            {
                const bool v67 = (v63 == 1);
                bool v68;
                if (v67)
                {
                    v68 = true;
                }
                else
                {
                    v68 = false;
                }

                const bool v69 = (v68 == true);
                double v74;
                if (v69)
                {
                    v74 = v59;
                }
                else
                {
                    const bool v70 = (v63 == 2);
                    bool v71;
                    if (v70)
                    {
                        v71 = true;
                    }
                    else
                    {
                        v71 = false;
                    }

                    const bool v72 = (v71 == true);
                    double v73;
                    if (v72)
                    {
                        v73 = v60;
                    }
                    else
                    {
                        v73 = v61;
                    }

                    v74 = v73;
                }

                v75 = v74;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v62[v63] = v75;
        }

        const Vector v76 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v78 = Vector::IfLess(v62, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v62, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v79 = Vector::IfLess(v62, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v62, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v81 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v78, v79, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v82 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v81);
        const Vector v83 = (v76 * v82);
        const Vector v84 = (-v83);
        const Vector v85 = v84.Floor();
        const Vector v86 = (-v85);
        const Vector v87 = (v86 - v83);
        const std::uint64_t v88 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v89 = Vector::Splat(static_cast<Number>(v88));
        const std::uint64_t v90 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v91 = Vector::Splat(static_cast<Number>(v90));
        const std::uint64_t v92 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v93 = Vector::Splat(static_cast<Number>(v92));
        const std::uint64_t v94 = (static_cast<std::uint64_t>(487ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v95 = Vector::Splat(static_cast<Number>(v94));
        static_assert(Size == 4);
        const Vector v96 = Vector::FromVector(typename Vector::Vector{v89[0], v91[1], v93[2], v95[3]});
        const Vector v97 = (v96 + v86);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v98 = v97.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v99 = state.m_diffusion.m_snd.m_fst.m_history.ReadAgeOffsets(v98, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v100 = (v99[2] - v99[0]);
        const Vector v102 = (v99[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v103 = Vector::FusedMultiplyAdd(v99[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v102);
        const Vector v104 = Vector::FusedMultiplyAdd(v99[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v103);
        const Vector v105 = (v104 - v99[3]);
        const Vector v106 = (v99[1] - v99[2]);
        const Vector v107 = (v99[3] - v99[0]);
        const Vector v108 = Vector::FusedMultiplyAdd(v106, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v107);
        const Vector v109 = (v87 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v110 = Vector::FusedMultiplyAdd(v87, v108, v105);
        const Vector v111 = Vector::FusedMultiplyAdd(v87, v110, v100);
        const Vector v112 = Vector::FusedMultiplyAdd(v109, v111, v99[1]);
        const Vector v114 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v56, v112);
        const Vector v115 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v114, v56);
        state.m_diffusion.m_snd.m_fst.m_history.Push(v115);
        [[maybe_unused]] const auto v116 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v117 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v118 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v119 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v120{};
        for (std::size_t v121 = 0; v121 < 4; ++v121)
        {
            const bool v122 = (v121 == 0);
            bool v123;
            if (v122)
            {
                v123 = true;
            }
            else
            {
                v123 = false;
            }

            const bool v124 = (v123 == true);
            double v133;
            if (v124)
            {
                v133 = v116;
            }
            else
            {
                const bool v125 = (v121 == 1);
                bool v126;
                if (v125)
                {
                    v126 = true;
                }
                else
                {
                    v126 = false;
                }

                const bool v127 = (v126 == true);
                double v132;
                if (v127)
                {
                    v132 = v117;
                }
                else
                {
                    const bool v128 = (v121 == 2);
                    bool v129;
                    if (v128)
                    {
                        v129 = true;
                    }
                    else
                    {
                        v129 = false;
                    }

                    const bool v130 = (v129 == true);
                    double v131;
                    if (v130)
                    {
                        v131 = v118;
                    }
                    else
                    {
                        v131 = v119;
                    }

                    v132 = v131;
                }

                v133 = v132;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v120[v121] = v133;
        }

        const Vector v134 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v136 = Vector::IfLess(v120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v137 = Vector::IfLess(v120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v120, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v139 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v136, v137, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v140 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v139);
        const Vector v141 = (v134 * v140);
        const Vector v142 = (-v141);
        const Vector v143 = v142.Floor();
        const Vector v144 = (-v143);
        const Vector v145 = (v144 - v141);
        const std::uint64_t v146 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v147 = Vector::Splat(static_cast<Number>(v146));
        const std::uint64_t v148 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v149 = Vector::Splat(static_cast<Number>(v148));
        const std::uint64_t v150 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v151 = Vector::Splat(static_cast<Number>(v150));
        const std::uint64_t v152 = (static_cast<std::uint64_t>(907ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v153 = Vector::Splat(static_cast<Number>(v152));
        static_assert(Size == 4);
        const Vector v154 = Vector::FromVector(typename Vector::Vector{v147[0], v149[1], v151[2], v153[3]});
        const Vector v155 = (v154 + v144);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v156 = v155.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v157 = state.m_diffusion.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v156, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v158 = (v157[2] - v157[0]);
        const Vector v160 = (v157[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v161 = Vector::FusedMultiplyAdd(v157[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v160);
        const Vector v162 = Vector::FusedMultiplyAdd(v157[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v161);
        const Vector v163 = (v162 - v157[3]);
        const Vector v164 = (v157[1] - v157[2]);
        const Vector v165 = (v157[3] - v157[0]);
        const Vector v166 = Vector::FusedMultiplyAdd(v164, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v165);
        const Vector v167 = (v145 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v168 = Vector::FusedMultiplyAdd(v145, v166, v163);
        const Vector v169 = Vector::FusedMultiplyAdd(v145, v168, v158);
        const Vector v170 = Vector::FusedMultiplyAdd(v167, v169, v157[1]);
        const Vector v172 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v114, v170);
        const Vector v173 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v172, v114);
        state.m_diffusion.m_snd.m_snd.m_fst.m_history.Push(v173);
        [[maybe_unused]] const auto v174 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v175 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v176 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v177 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v178{};
        for (std::size_t v179 = 0; v179 < 4; ++v179)
        {
            const bool v180 = (v179 == 0);
            bool v181;
            if (v180)
            {
                v181 = true;
            }
            else
            {
                v181 = false;
            }

            const bool v182 = (v181 == true);
            double v191;
            if (v182)
            {
                v191 = v174;
            }
            else
            {
                const bool v183 = (v179 == 1);
                bool v184;
                if (v183)
                {
                    v184 = true;
                }
                else
                {
                    v184 = false;
                }

                const bool v185 = (v184 == true);
                double v190;
                if (v185)
                {
                    v190 = v175;
                }
                else
                {
                    const bool v186 = (v179 == 2);
                    bool v187;
                    if (v186)
                    {
                        v187 = true;
                    }
                    else
                    {
                        v187 = false;
                    }

                    const bool v188 = (v187 == true);
                    double v189;
                    if (v188)
                    {
                        v189 = v176;
                    }
                    else
                    {
                        v189 = v177;
                    }

                    v190 = v189;
                }

                v191 = v190;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v178[v179] = v191;
        }

        const Vector v192 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v194 = Vector::IfLess(v178, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v178, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v195 = Vector::IfLess(v178, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v178, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v197 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v194, v195, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v198 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v197);
        const Vector v199 = (v192 * v198);
        const Vector v200 = (-v199);
        const Vector v201 = v200.Floor();
        const Vector v202 = (-v201);
        const Vector v203 = (v202 - v199);
        const std::uint64_t v204 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v205 = Vector::Splat(static_cast<Number>(v204));
        const std::uint64_t v206 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v207 = Vector::Splat(static_cast<Number>(v206));
        const std::uint64_t v208 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v209 = Vector::Splat(static_cast<Number>(v208));
        const std::uint64_t v210 = (static_cast<std::uint64_t>(1433ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v211 = Vector::Splat(static_cast<Number>(v210));
        static_assert(Size == 4);
        const Vector v212 = Vector::FromVector(typename Vector::Vector{v205[0], v207[1], v209[2], v211[3]});
        const Vector v213 = (v212 + v202);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v214 = v213.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v215 = state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v214, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v216 = (v215[2] - v215[0]);
        const Vector v218 = (v215[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v219 = Vector::FusedMultiplyAdd(v215[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v218);
        const Vector v220 = Vector::FusedMultiplyAdd(v215[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v219);
        const Vector v221 = (v220 - v215[3]);
        const Vector v222 = (v215[1] - v215[2]);
        const Vector v223 = (v215[3] - v215[0]);
        const Vector v224 = Vector::FusedMultiplyAdd(v222, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v223);
        const Vector v225 = (v203 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v226 = Vector::FusedMultiplyAdd(v203, v224, v221);
        const Vector v227 = Vector::FusedMultiplyAdd(v203, v226, v216);
        const Vector v228 = Vector::FusedMultiplyAdd(v225, v227, v215[1]);
        const Vector v230 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v172, v228);
        const Vector v231 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v230, v172);
        state.m_diffusion.m_snd.m_snd.m_snd.m_fst.m_history.Push(v231);
        [[maybe_unused]] const auto v232 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v233 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v234 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v235 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v236{};
        for (std::size_t v237 = 0; v237 < 4; ++v237)
        {
            const bool v238 = (v237 == 0);
            bool v239;
            if (v238)
            {
                v239 = true;
            }
            else
            {
                v239 = false;
            }

            const bool v240 = (v239 == true);
            double v249;
            if (v240)
            {
                v249 = v232;
            }
            else
            {
                const bool v241 = (v237 == 1);
                bool v242;
                if (v241)
                {
                    v242 = true;
                }
                else
                {
                    v242 = false;
                }

                const bool v243 = (v242 == true);
                double v248;
                if (v243)
                {
                    v248 = v233;
                }
                else
                {
                    const bool v244 = (v237 == 2);
                    bool v245;
                    if (v244)
                    {
                        v245 = true;
                    }
                    else
                    {
                        v245 = false;
                    }

                    const bool v246 = (v245 == true);
                    double v247;
                    if (v246)
                    {
                        v247 = v234;
                    }
                    else
                    {
                        v247 = v235;
                    }

                    v248 = v247;
                }

                v249 = v248;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v236[v237] = v249;
        }

        const Vector v250 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v252 = Vector::IfLess(v236, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v236, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v253 = Vector::IfLess(v236, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v236, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v255 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v252, v253, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v256 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v255);
        const Vector v257 = (v250 * v256);
        const Vector v258 = (-v257);
        const Vector v259 = v258.Floor();
        const Vector v260 = (-v259);
        const Vector v261 = (v260 - v257);
        const std::uint64_t v262 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v263 = Vector::Splat(static_cast<Number>(v262));
        const std::uint64_t v264 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v265 = Vector::Splat(static_cast<Number>(v264));
        const std::uint64_t v266 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v267 = Vector::Splat(static_cast<Number>(v266));
        const std::uint64_t v268 = (static_cast<std::uint64_t>(4493ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v269 = Vector::Splat(static_cast<Number>(v268));
        static_assert(Size == 4);
        const Vector v270 = Vector::FromVector(typename Vector::Vector{v263[0], v265[1], v267[2], v269[3]});
        const Vector v271 = (v270 + v260);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v272 = v271.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v273 = state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v272, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v274 = (v273[2] - v273[0]);
        const Vector v276 = (v273[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v277 = Vector::FusedMultiplyAdd(v273[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v276);
        const Vector v278 = Vector::FusedMultiplyAdd(v273[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v277);
        const Vector v279 = (v278 - v273[3]);
        const Vector v280 = (v273[1] - v273[2]);
        const Vector v281 = (v273[3] - v273[0]);
        const Vector v282 = Vector::FusedMultiplyAdd(v280, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v281);
        const Vector v283 = (v261 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v284 = Vector::FusedMultiplyAdd(v261, v282, v279);
        const Vector v285 = Vector::FusedMultiplyAdd(v261, v284, v274);
        const Vector v286 = Vector::FusedMultiplyAdd(v283, v285, v273[1]);
        const Vector v288 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v230, v286);
        const Vector v289 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v288, v230);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v289);
        [[maybe_unused]] const auto v290 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v291 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v292 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v293 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v294{};
        for (std::size_t v295 = 0; v295 < 4; ++v295)
        {
            const bool v296 = (v295 == 0);
            bool v297;
            if (v296)
            {
                v297 = true;
            }
            else
            {
                v297 = false;
            }

            const bool v298 = (v297 == true);
            double v307;
            if (v298)
            {
                v307 = v290;
            }
            else
            {
                const bool v299 = (v295 == 1);
                bool v300;
                if (v299)
                {
                    v300 = true;
                }
                else
                {
                    v300 = false;
                }

                const bool v301 = (v300 == true);
                double v306;
                if (v301)
                {
                    v306 = v291;
                }
                else
                {
                    const bool v302 = (v295 == 2);
                    bool v303;
                    if (v302)
                    {
                        v303 = true;
                    }
                    else
                    {
                        v303 = false;
                    }

                    const bool v304 = (v303 == true);
                    double v305;
                    if (v304)
                    {
                        v305 = v292;
                    }
                    else
                    {
                        v305 = v293;
                    }

                    v306 = v305;
                }

                v307 = v306;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v294[v295] = v307;
        }

        const Vector v308 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v310 = Vector::IfLess(v294, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v294, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v311 = Vector::IfLess(v294, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v294, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v313 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v310, v311, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v314 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v313);
        const Vector v315 = (v308 * v314);
        const Vector v316 = (-v315);
        const Vector v317 = v316.Floor();
        const Vector v318 = (-v317);
        const Vector v319 = (v318 - v315);
        const std::uint64_t v320 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v321 = Vector::Splat(static_cast<Number>(v320));
        const std::uint64_t v322 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v323 = Vector::Splat(static_cast<Number>(v322));
        const std::uint64_t v324 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v325 = Vector::Splat(static_cast<Number>(v324));
        const std::uint64_t v326 = (static_cast<std::uint64_t>(6899ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v327 = Vector::Splat(static_cast<Number>(v326));
        static_assert(Size == 4);
        const Vector v328 = Vector::FromVector(typename Vector::Vector{v321[0], v323[1], v325[2], v327[3]});
        const Vector v329 = (v328 + v318);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v330 = v329.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v331 = state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v330, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v332 = (v331[2] - v331[0]);
        const Vector v334 = (v331[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v335 = Vector::FusedMultiplyAdd(v331[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v334);
        const Vector v336 = Vector::FusedMultiplyAdd(v331[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v335);
        const Vector v337 = (v336 - v331[3]);
        const Vector v338 = (v331[1] - v331[2]);
        const Vector v339 = (v331[3] - v331[0]);
        const Vector v340 = Vector::FusedMultiplyAdd(v338, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v339);
        const Vector v341 = (v319 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v342 = Vector::FusedMultiplyAdd(v319, v340, v337);
        const Vector v343 = Vector::FusedMultiplyAdd(v319, v342, v332);
        const Vector v344 = Vector::FusedMultiplyAdd(v341, v343, v331[1]);
        const Vector v346 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v288, v344);
        const Vector v347 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v346, v288);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v347);
        [[maybe_unused]] const auto v348 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v349 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v350 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v351 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v352{};
        for (std::size_t v353 = 0; v353 < 4; ++v353)
        {
            const bool v354 = (v353 == 0);
            bool v355;
            if (v354)
            {
                v355 = true;
            }
            else
            {
                v355 = false;
            }

            const bool v356 = (v355 == true);
            double v365;
            if (v356)
            {
                v365 = v348;
            }
            else
            {
                const bool v357 = (v353 == 1);
                bool v358;
                if (v357)
                {
                    v358 = true;
                }
                else
                {
                    v358 = false;
                }

                const bool v359 = (v358 == true);
                double v364;
                if (v359)
                {
                    v364 = v349;
                }
                else
                {
                    const bool v360 = (v353 == 2);
                    bool v361;
                    if (v360)
                    {
                        v361 = true;
                    }
                    else
                    {
                        v361 = false;
                    }

                    const bool v362 = (v361 == true);
                    double v363;
                    if (v362)
                    {
                        v363 = v350;
                    }
                    else
                    {
                        v363 = v351;
                    }

                    v364 = v363;
                }

                v365 = v364;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v352[v353] = v365;
        }

        const Vector v366 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v368 = Vector::IfLess(v352, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v352, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v369 = Vector::IfLess(v352, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v352, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v371 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v368, v369, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v372 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v371);
        const Vector v373 = (v366 * v372);
        const Vector v374 = (-v373);
        const Vector v375 = v374.Floor();
        const Vector v376 = (-v375);
        const Vector v377 = (v376 - v373);
        const std::uint64_t v378 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v379 = Vector::Splat(static_cast<Number>(v378));
        const std::uint64_t v380 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v381 = Vector::Splat(static_cast<Number>(v380));
        const std::uint64_t v382 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v383 = Vector::Splat(static_cast<Number>(v382));
        const std::uint64_t v384 = (static_cast<std::uint64_t>(9811ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v385 = Vector::Splat(static_cast<Number>(v384));
        static_assert(Size == 4);
        const Vector v386 = Vector::FromVector(typename Vector::Vector{v379[0], v381[1], v383[2], v385[3]});
        const Vector v387 = (v386 + v376);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v388 = v387.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v389 = state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v388, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v390 = (v389[2] - v389[0]);
        const Vector v392 = (v389[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v393 = Vector::FusedMultiplyAdd(v389[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v392);
        const Vector v394 = Vector::FusedMultiplyAdd(v389[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v393);
        const Vector v395 = (v394 - v389[3]);
        const Vector v396 = (v389[1] - v389[2]);
        const Vector v397 = (v389[3] - v389[0]);
        const Vector v398 = Vector::FusedMultiplyAdd(v396, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v397);
        const Vector v399 = (v377 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v400 = Vector::FusedMultiplyAdd(v377, v398, v395);
        const Vector v401 = Vector::FusedMultiplyAdd(v377, v400, v390);
        const Vector v402 = Vector::FusedMultiplyAdd(v399, v401, v389[1]);
        const Vector v404 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v346, v402);
        const Vector v405 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v404, v346);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v405);
        [[maybe_unused]] const auto v406 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane0);
        [[maybe_unused]] const auto v407 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane1);
        [[maybe_unused]] const auto v408 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane2);
        [[maybe_unused]] const auto v409 = WanderingRandomLFOFramed64::Process(state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v410{};
        for (std::size_t v411 = 0; v411 < 4; ++v411)
        {
            const bool v412 = (v411 == 0);
            bool v413;
            if (v412)
            {
                v413 = true;
            }
            else
            {
                v413 = false;
            }

            const bool v414 = (v413 == true);
            double v423;
            if (v414)
            {
                v423 = v406;
            }
            else
            {
                const bool v415 = (v411 == 1);
                bool v416;
                if (v415)
                {
                    v416 = true;
                }
                else
                {
                    v416 = false;
                }

                const bool v417 = (v416 == true);
                double v422;
                if (v417)
                {
                    v422 = v407;
                }
                else
                {
                    const bool v418 = (v411 == 2);
                    bool v419;
                    if (v418)
                    {
                        v419 = true;
                    }
                    else
                    {
                        v419 = false;
                    }

                    const bool v420 = (v419 == true);
                    double v421;
                    if (v420)
                    {
                        v421 = v408;
                    }
                    else
                    {
                        v421 = v409;
                    }

                    v422 = v421;
                }

                v423 = v422;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v410[v411] = v423;
        }

        const Vector v424 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v426 = Vector::IfLess(v410, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v410, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v427 = Vector::IfLess(v410, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v410, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v429 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v426, v427, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v430 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v429);
        const Vector v431 = (v424 * v430);
        const Vector v432 = (-v431);
        const Vector v433 = v432.Floor();
        const Vector v434 = (-v433);
        const Vector v435 = (v434 - v431);
        const std::uint64_t v436 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v437 = Vector::Splat(static_cast<Number>(v436));
        const std::uint64_t v438 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v439 = Vector::Splat(static_cast<Number>(v438));
        const std::uint64_t v440 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v441 = Vector::Splat(static_cast<Number>(v440));
        const std::uint64_t v442 = (static_cast<std::uint64_t>(14033ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v443 = Vector::Splat(static_cast<Number>(v442));
        static_assert(Size == 4);
        const Vector v444 = Vector::FromVector(typename Vector::Vector{v437[0], v439[1], v441[2], v443[3]});
        const Vector v445 = (v444 + v434);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v446 = v445.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v447 = state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.ReadAgeOffsets(v446, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v448 = (v447[2] - v447[0]);
        const Vector v450 = (v447[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v451 = Vector::FusedMultiplyAdd(v447[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v450);
        const Vector v452 = Vector::FusedMultiplyAdd(v447[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v451);
        const Vector v453 = (v452 - v447[3]);
        const Vector v454 = (v447[1] - v447[2]);
        const Vector v455 = (v447[3] - v447[0]);
        const Vector v456 = Vector::FusedMultiplyAdd(v454, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v455);
        const Vector v457 = (v435 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v458 = Vector::FusedMultiplyAdd(v435, v456, v453);
        const Vector v459 = Vector::FusedMultiplyAdd(v435, v458, v448);
        const Vector v460 = Vector::FusedMultiplyAdd(v457, v459, v447[1]);
        const Vector v462 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v404, v460);
        const Vector v463 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v462, v404);
        state.m_diffusion.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_snd.m_fst.m_history.Push(v463);
        const Vector v464 = state.m_wet;
        const Vector v465 = state.m_settings.m_feedback;
        const Vector v466 = (v464 * v465);
        const Vector v467 = (v462 + v466);
        state.m_delay.Push(v467);
        const Vector v468 = state.m_settings.m_delaySamples;
        const Vector v469 = (-v468);
        const Vector v470 = v469.Floor();
        const Vector v471 = (-v470);
        const Vector v472 = (v471 - v468);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v473 = v471.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v474 = state.m_delay.ReadAgeOffsets(v473, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v475 = (v474[2] - v474[0]);
        const Vector v477 = (v474[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v478 = Vector::FusedMultiplyAdd(v474[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v477);
        const Vector v479 = Vector::FusedMultiplyAdd(v474[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v478);
        const Vector v480 = (v479 - v474[3]);
        const Vector v481 = (v474[1] - v474[2]);
        const Vector v482 = (v474[3] - v474[0]);
        const Vector v483 = Vector::FusedMultiplyAdd(v481, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v482);
        const Vector v484 = (v472 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v485 = Vector::FusedMultiplyAdd(v472, v483, v480);
        const Vector v486 = Vector::FusedMultiplyAdd(v472, v485, v475);
        const Vector v487 = Vector::FusedMultiplyAdd(v484, v486, v474[1]);
        static_assert(Size == 4);
        const Vector v489 = Vector::Splat(v487[0]);
        const Vector v490 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb9611ap-24f : 0x172c234f72c235p-53)) * v489);
        static_assert(Size == 4);
        const Vector v492 = Vector::Splat(v487[1]);
        const Vector v493 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb08d3ep-24f : 0x1611a7b9611a7cp-53)) * v492);
        const Vector v494 = (v490 - v493);
        static_assert(Size == 4);
        const Vector v496 = Vector::Splat(v487[0]);
        const Vector v497 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb08d3ep-24f : 0x1611a7b9611a7cp-53)) * v496);
        static_assert(Size == 4);
        const Vector v499 = Vector::Splat(v487[1]);
        const Vector v500 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xb9611ap-24f : 0x172c234f72c235p-53)) * v499);
        const Vector v501 = (v497 + v500);
        static_assert(Size == 4);
        const Vector v503 = Vector::Splat(v487[2]);
        const Vector v504 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd95bc6p-24f : 0x1b2b78c13521d0p-53)) * v503);
        static_assert(Size == 4);
        const Vector v506 = Vector::Splat(v487[3]);
        const Vector v507 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x873ecbp-24f : 0x10e7d95bc609a9p-53)) * v506);
        const Vector v508 = (v504 - v507);
        static_assert(Size == 4);
        const Vector v510 = Vector::Splat(v487[2]);
        const Vector v511 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x873ecbp-24f : 0x10e7d95bc609a9p-53)) * v510);
        static_assert(Size == 4);
        const Vector v513 = Vector::Splat(v487[3]);
        const Vector v514 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xd95bc6p-24f : 0x1b2b78c13521d0p-53)) * v513);
        const Vector v515 = (v511 + v514);
        const Vector v517 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc0e070p-24f : 0x181c0e070381c1p-53)) * v494);
        const Vector v520 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa8542ap-24f : -0x150a8542a150a8p-53)) * v508);
        const Vector v521 = (v517 - v520);
        const Vector v524 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa8542ap-24f : -0x150a8542a150a8p-53)) * v494);
        const Vector v526 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc0e070p-24f : 0x181c0e070381c1p-53)) * v508);
        const Vector v527 = (v524 + v526);
        const Vector v529 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xab8be0p-24f : 0x15717c0a8e83f5p-53)) * v501);
        const Vector v531 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbe0547p-24f : 0x17c0a8e83f5718p-53)) * v515);
        const Vector v532 = (v529 - v531);
        const Vector v534 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xbe0547p-24f : 0x17c0a8e83f5718p-53)) * v501);
        const Vector v536 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xab8be0p-24f : 0x15717c0a8e83f5p-53)) * v515);
        const Vector v537 = (v534 + v536);
        static_assert(Size == 4);
        const Vector v538 = Vector::FromVector(typename Vector::Vector{v521[0], v532[1], v527[2], v537[3]});
        [[maybe_unused]] const auto v539 = WanderingRandomLFOFramed64::Process(state.m_first.m_clock.m_lane0);
        [[maybe_unused]] const auto v540 = WanderingRandomLFOFramed64::Process(state.m_first.m_clock.m_lane1);
        [[maybe_unused]] const auto v541 = WanderingRandomLFOFramed64::Process(state.m_first.m_clock.m_lane2);
        [[maybe_unused]] const auto v542 = WanderingRandomLFOFramed64::Process(state.m_first.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v543{};
        for (std::size_t v544 = 0; v544 < 4; ++v544)
        {
            const bool v545 = (v544 == 0);
            bool v546;
            if (v545)
            {
                v546 = true;
            }
            else
            {
                v546 = false;
            }

            const bool v547 = (v546 == true);
            double v556;
            if (v547)
            {
                v556 = v539;
            }
            else
            {
                const bool v548 = (v544 == 1);
                bool v549;
                if (v548)
                {
                    v549 = true;
                }
                else
                {
                    v549 = false;
                }

                const bool v550 = (v549 == true);
                double v555;
                if (v550)
                {
                    v555 = v540;
                }
                else
                {
                    const bool v551 = (v544 == 2);
                    bool v552;
                    if (v551)
                    {
                        v552 = true;
                    }
                    else
                    {
                        v552 = false;
                    }

                    const bool v553 = (v552 == true);
                    double v554;
                    if (v553)
                    {
                        v554 = v541;
                    }
                    else
                    {
                        v554 = v542;
                    }

                    v555 = v554;
                }

                v556 = v555;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v543[v544] = v556;
        }

        const Vector v557 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v559 = Vector::IfLess(v543, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v543, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v560 = Vector::IfLess(v543, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v543, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v562 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v559, v560, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v563 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v562);
        const Vector v564 = (v557 * v563);
        const Vector v565 = (-v564);
        const Vector v566 = v565.Floor();
        const Vector v567 = (-v566);
        const Vector v568 = (v567 - v564);
        const std::uint64_t v569 = (static_cast<std::uint64_t>(2039ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v570 = Vector::Splat(static_cast<Number>(v569));
        const std::uint64_t v571 = (static_cast<std::uint64_t>(3719ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v572 = Vector::Splat(static_cast<Number>(v571));
        const std::uint64_t v573 = (static_cast<std::uint64_t>(6359ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v574 = Vector::Splat(static_cast<Number>(v573));
        const std::uint64_t v575 = (static_cast<std::uint64_t>(2753ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v576 = Vector::Splat(static_cast<Number>(v575));
        static_assert(Size == 4);
        const Vector v577 = Vector::FromVector(typename Vector::Vector{v570[0], v572[1], v574[2], v576[3]});
        const Vector v578 = (v577 + v567);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v579 = v578.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v580 = state.m_first.m_history.ReadAgeOffsets(v579, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v581 = (v580[2] - v580[0]);
        const Vector v583 = (v580[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v584 = Vector::FusedMultiplyAdd(v580[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v583);
        const Vector v585 = Vector::FusedMultiplyAdd(v580[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v584);
        const Vector v586 = (v585 - v580[3]);
        const Vector v587 = (v580[1] - v580[2]);
        const Vector v588 = (v580[3] - v580[0]);
        const Vector v589 = Vector::FusedMultiplyAdd(v587, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v588);
        const Vector v590 = (v568 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v591 = Vector::FusedMultiplyAdd(v568, v589, v586);
        const Vector v592 = Vector::FusedMultiplyAdd(v568, v591, v581);
        const Vector v593 = Vector::FusedMultiplyAdd(v590, v592, v580[1]);
        const Vector v595 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v538, v593);
        const Vector v596 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v595, v538);
        state.m_first.m_history.Push(v596);
        const Vector v597 = state.m_settings.m_saturatorGain;
        const Vector v598 = (v595 * v597);
        const Vector v599 = (v598 * v598);
        const Vector v600 = (v598 * (v599 + Vector::Splat(27)));
        const Vector v601 = Vector::FusedMultiplyAdd(v598 * Vector::Splat(9), v598, Vector::Splat(27));
        const Vector v602 = (v600 / v601);
        const Vector v603 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v602));
        const Vector v604 = (v603 - state.m_damping.m_filter.m_highPass.m_lowPass.m_s);
        const Vector v605 = Vector::FusedMultiplyAdd(v604, state.m_damping.m_filter.m_highPass.m_lowPass.m_G, state.m_damping.m_filter.m_highPass.m_lowPass.m_s);
        const Vector v606 = Vector::FusedMultiplyAdd(v604, state.m_damping.m_filter.m_highPass.m_lowPass.m_G, v605);
        const Vector v607 = (v595 * v597);
        const Vector v608 = (v607 * v607);
        const Vector v609 = (v607 * (v608 + Vector::Splat(27)));
        const Vector v610 = Vector::FusedMultiplyAdd(v607 * Vector::Splat(9), v607, Vector::Splat(27));
        const Vector v611 = (v609 / v610);
        const Vector v612 = Vector::Min(Vector::Splat(1), Vector::Max(Vector::Splat(-1), v611));
        const Vector v613 = (v612 - v605);
        const Vector v614 = (v613 - state.m_damping.m_filter.m_lowPass.m_s);
        const Vector v615 = Vector::FusedMultiplyAdd(v614, state.m_damping.m_filter.m_lowPass.m_G, state.m_damping.m_filter.m_lowPass.m_s);
        const Vector v616 = Vector::FusedMultiplyAdd(v614, state.m_damping.m_filter.m_lowPass.m_G, v615);
        state.m_damping.m_filter.m_highPass.m_lowPass.m_s = v606;
        state.m_damping.m_filter.m_lowPass.m_s = v616;
        [[maybe_unused]] const auto v617 = WanderingRandomLFOFramed64::Process(state.m_second.m_clock.m_lane0);
        [[maybe_unused]] const auto v618 = WanderingRandomLFOFramed64::Process(state.m_second.m_clock.m_lane1);
        [[maybe_unused]] const auto v619 = WanderingRandomLFOFramed64::Process(state.m_second.m_clock.m_lane2);
        [[maybe_unused]] const auto v620 = WanderingRandomLFOFramed64::Process(state.m_second.m_clock.m_lane3);
        static_assert(Size == 4);
        Vector v621{};
        for (std::size_t v622 = 0; v622 < 4; ++v622)
        {
            const bool v623 = (v622 == 0);
            bool v624;
            if (v623)
            {
                v624 = true;
            }
            else
            {
                v624 = false;
            }

            const bool v625 = (v624 == true);
            double v634;
            if (v625)
            {
                v634 = v617;
            }
            else
            {
                const bool v626 = (v622 == 1);
                bool v627;
                if (v626)
                {
                    v627 = true;
                }
                else
                {
                    v627 = false;
                }

                const bool v628 = (v627 == true);
                double v633;
                if (v628)
                {
                    v633 = v618;
                }
                else
                {
                    const bool v629 = (v622 == 2);
                    bool v630;
                    if (v629)
                    {
                        v630 = true;
                    }
                    else
                    {
                        v630 = false;
                    }

                    const bool v631 = (v630 == true);
                    double v632;
                    if (v631)
                    {
                        v632 = v619;
                    }
                    else
                    {
                        v632 = v620;
                    }

                    v633 = v632;
                }

                v634 = v633;
            }

            static_assert(std::is_same_v<Number, double>, "packed lanes must match the scalar precision");
            v621[v622] = v634;
        }

        const Vector v635 = Vector::Splat(static_cast<Number>(static_cast<std::uint64_t>(128ULL)));
        const Vector v637 = Vector::IfLess(v621, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v621, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v638 = Vector::IfLess(v621, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)), v621, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)));
        const Vector v640 = Vector::IfLess(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)), v637, v638, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x800000p-23f : -0x10000000000000p-52)));
        const Vector v641 = (Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 1.0f : 1.0)) + v640);
        const Vector v642 = (v635 * v641);
        const Vector v643 = (-v642);
        const Vector v644 = v643.Floor();
        const Vector v645 = (-v644);
        const Vector v646 = (v645 - v642);
        const std::uint64_t v647 = (static_cast<std::uint64_t>(11923ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v648 = Vector::Splat(static_cast<Number>(v647));
        const std::uint64_t v649 = (static_cast<std::uint64_t>(16879ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v650 = Vector::Splat(static_cast<Number>(v649));
        const std::uint64_t v651 = (static_cast<std::uint64_t>(9041ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v652 = Vector::Splat(static_cast<Number>(v651));
        const std::uint64_t v653 = (static_cast<std::uint64_t>(23447ULL) - static_cast<std::uint64_t>(128ULL));
        const Vector v654 = Vector::Splat(static_cast<Number>(v653));
        static_assert(Size == 4);
        const Vector v655 = Vector::FromVector(typename Vector::Vector{v648[0], v650[1], v652[2], v654[3]});
        const Vector v656 = (v655 + v645);
        static_assert(Size == 4);
        const MultiChannelNumber<std::uint32_t, 4> v657 = v656.template Convert<std::uint32_t>();
        [[maybe_unused]] const auto v658 = state.m_second.m_history.ReadAgeOffsets(v657, std::array<std::uint64_t, 4>{{static_cast<std::uint64_t>(0ULL), static_cast<std::uint64_t>(1ULL), static_cast<std::uint64_t>(2ULL), static_cast<std::uint64_t>(3ULL)}});
        const Vector v659 = (v658[2] - v658[0]);
        const Vector v661 = (v658[2] * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-21f : 0x10000000000000p-50)));
        const Vector v662 = Vector::FusedMultiplyAdd(v658[1], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0xa00000p-21f : -0x14000000000000p-50)), v661);
        const Vector v663 = Vector::FusedMultiplyAdd(v658[0], Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-22f : 0x10000000000000p-51)), v662);
        const Vector v664 = (v663 - v658[3]);
        const Vector v665 = (v658[1] - v658[2]);
        const Vector v666 = (v658[3] - v658[0]);
        const Vector v667 = Vector::FusedMultiplyAdd(v665, Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0xc00000p-22f : 0x18000000000000p-51)), v666);
        const Vector v668 = (v646 * Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x800000p-24f : 0x10000000000000p-53)));
        const Vector v669 = Vector::FusedMultiplyAdd(v646, v667, v664);
        const Vector v670 = Vector::FusedMultiplyAdd(v646, v669, v659);
        const Vector v671 = Vector::FusedMultiplyAdd(v668, v670, v658[1]);
        const Vector v673 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? -0x99999ap-24f : -0x13333333333333p-53)), v615, v671);
        const Vector v674 = Vector::FusedMultiplyAdd(Vector::Splat(static_cast<Number>(std::is_same_v<Number, float> ? 0x99999ap-24f : 0x13333333333333p-53)), v673, v615);
        state.m_second.m_history.Push(v674);
        state.m_wet = v673;
        return v673;
    }

};
