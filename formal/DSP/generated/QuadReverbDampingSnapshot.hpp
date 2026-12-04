#pragma once

// Generated from DSP.SquiggleBoyQuadReverb.Runtime.snapshotFramed. Do not edit.
// This backend is validated by tests; it is not a verified compiler.
//
// Compile with strict floating-point arithmetic and implicit contraction disabled.
//

#include <limits>
#include <array>
#include <cmath>

#include "CodegenInteger.hpp"
#include <tuple>
#include "CircularBuffer.hpp"
#include "MultiChannelNumber.hpp"
#include <type_traits>

template<typename Number, size_t Size>
struct QuadReverbDampingSnapshot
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
                                Vector m_a;
                                Vector m_b;
                                Vector m_c;
                                Vector m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        Vector m_left;
                        Vector m_right;
                        Vector m_slope;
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
                                Vector m_a;
                                Vector m_b;
                                Vector m_c;
                                Vector m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        Vector m_left;
                        Vector m_right;
                        Vector m_slope;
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
                                Vector m_a;
                                Vector m_b;
                                Vector m_c;
                                Vector m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        Vector m_left;
                        Vector m_right;
                        Vector m_slope;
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
                                Vector m_a;
                                Vector m_b;
                                Vector m_c;
                                Vector m_d;
                            } m_cubic;

                            double m_phase;
                            double m_phaseIncrement;
                            double m_lambdaSamples;
                            size_t m_frameRemaining;
                            std::uint64_t m_seed;
                            std::uint64_t m_speedSeed;
                        } m_endpoint;

                        Vector m_left;
                        Vector m_right;
                        Vector m_slope;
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
                                    Vector m_a;
                                    Vector m_b;
                                    Vector m_c;
                                    Vector m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            Vector m_left;
                            Vector m_right;
                            Vector m_slope;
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
                                    Vector m_a;
                                    Vector m_b;
                                    Vector m_c;
                                    Vector m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            Vector m_left;
                            Vector m_right;
                            Vector m_slope;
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
                                    Vector m_a;
                                    Vector m_b;
                                    Vector m_c;
                                    Vector m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            Vector m_left;
                            Vector m_right;
                            Vector m_slope;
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
                                    Vector m_a;
                                    Vector m_b;
                                    Vector m_c;
                                    Vector m_d;
                                } m_cubic;

                                double m_phase;
                                double m_phaseIncrement;
                                double m_lambdaSamples;
                                size_t m_frameRemaining;
                                std::uint64_t m_seed;
                                std::uint64_t m_speedSeed;
                            } m_endpoint;

                            Vector m_left;
                            Vector m_right;
                            Vector m_slope;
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
                                        Vector m_a;
                                        Vector m_b;
                                        Vector m_c;
                                        Vector m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                Vector m_left;
                                Vector m_right;
                                Vector m_slope;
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
                                        Vector m_a;
                                        Vector m_b;
                                        Vector m_c;
                                        Vector m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                Vector m_left;
                                Vector m_right;
                                Vector m_slope;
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
                                        Vector m_a;
                                        Vector m_b;
                                        Vector m_c;
                                        Vector m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                Vector m_left;
                                Vector m_right;
                                Vector m_slope;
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
                                        Vector m_a;
                                        Vector m_b;
                                        Vector m_c;
                                        Vector m_d;
                                    } m_cubic;

                                    double m_phase;
                                    double m_phaseIncrement;
                                    double m_lambdaSamples;
                                    size_t m_frameRemaining;
                                    std::uint64_t m_seed;
                                    std::uint64_t m_speedSeed;
                                } m_endpoint;

                                Vector m_left;
                                Vector m_right;
                                Vector m_slope;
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
                                            Vector m_a;
                                            Vector m_b;
                                            Vector m_c;
                                            Vector m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    Vector m_left;
                                    Vector m_right;
                                    Vector m_slope;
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
                                            Vector m_a;
                                            Vector m_b;
                                            Vector m_c;
                                            Vector m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    Vector m_left;
                                    Vector m_right;
                                    Vector m_slope;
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
                                            Vector m_a;
                                            Vector m_b;
                                            Vector m_c;
                                            Vector m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    Vector m_left;
                                    Vector m_right;
                                    Vector m_slope;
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
                                            Vector m_a;
                                            Vector m_b;
                                            Vector m_c;
                                            Vector m_d;
                                        } m_cubic;

                                        double m_phase;
                                        double m_phaseIncrement;
                                        double m_lambdaSamples;
                                        size_t m_frameRemaining;
                                        std::uint64_t m_seed;
                                        std::uint64_t m_speedSeed;
                                    } m_endpoint;

                                    Vector m_left;
                                    Vector m_right;
                                    Vector m_slope;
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
                                                Vector m_a;
                                                Vector m_b;
                                                Vector m_c;
                                                Vector m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        Vector m_left;
                                        Vector m_right;
                                        Vector m_slope;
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
                                                Vector m_a;
                                                Vector m_b;
                                                Vector m_c;
                                                Vector m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        Vector m_left;
                                        Vector m_right;
                                        Vector m_slope;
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
                                                Vector m_a;
                                                Vector m_b;
                                                Vector m_c;
                                                Vector m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        Vector m_left;
                                        Vector m_right;
                                        Vector m_slope;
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
                                                Vector m_a;
                                                Vector m_b;
                                                Vector m_c;
                                                Vector m_d;
                                            } m_cubic;

                                            double m_phase;
                                            double m_phaseIncrement;
                                            double m_lambdaSamples;
                                            size_t m_frameRemaining;
                                            std::uint64_t m_seed;
                                            std::uint64_t m_speedSeed;
                                        } m_endpoint;

                                        Vector m_left;
                                        Vector m_right;
                                        Vector m_slope;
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
                                                    Vector m_a;
                                                    Vector m_b;
                                                    Vector m_c;
                                                    Vector m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            Vector m_left;
                                            Vector m_right;
                                            Vector m_slope;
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
                                                    Vector m_a;
                                                    Vector m_b;
                                                    Vector m_c;
                                                    Vector m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            Vector m_left;
                                            Vector m_right;
                                            Vector m_slope;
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
                                                    Vector m_a;
                                                    Vector m_b;
                                                    Vector m_c;
                                                    Vector m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            Vector m_left;
                                            Vector m_right;
                                            Vector m_slope;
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
                                                    Vector m_a;
                                                    Vector m_b;
                                                    Vector m_c;
                                                    Vector m_d;
                                                } m_cubic;

                                                double m_phase;
                                                double m_phaseIncrement;
                                                double m_lambdaSamples;
                                                size_t m_frameRemaining;
                                                std::uint64_t m_seed;
                                                std::uint64_t m_speedSeed;
                                            } m_endpoint;

                                            Vector m_left;
                                            Vector m_right;
                                            Vector m_slope;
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
                                                        Vector m_a;
                                                        Vector m_b;
                                                        Vector m_c;
                                                        Vector m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                Vector m_left;
                                                Vector m_right;
                                                Vector m_slope;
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
                                                        Vector m_a;
                                                        Vector m_b;
                                                        Vector m_c;
                                                        Vector m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                Vector m_left;
                                                Vector m_right;
                                                Vector m_slope;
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
                                                        Vector m_a;
                                                        Vector m_b;
                                                        Vector m_c;
                                                        Vector m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                Vector m_left;
                                                Vector m_right;
                                                Vector m_slope;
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
                                                        Vector m_a;
                                                        Vector m_b;
                                                        Vector m_c;
                                                        Vector m_d;
                                                    } m_cubic;

                                                    double m_phase;
                                                    double m_phaseIncrement;
                                                    double m_lambdaSamples;
                                                    size_t m_frameRemaining;
                                                    std::uint64_t m_seed;
                                                    std::uint64_t m_speedSeed;
                                                } m_endpoint;

                                                Vector m_left;
                                                Vector m_right;
                                                Vector m_slope;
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
                                                            Vector m_a;
                                                            Vector m_b;
                                                            Vector m_c;
                                                            Vector m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    Vector m_left;
                                                    Vector m_right;
                                                    Vector m_slope;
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
                                                            Vector m_a;
                                                            Vector m_b;
                                                            Vector m_c;
                                                            Vector m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    Vector m_left;
                                                    Vector m_right;
                                                    Vector m_slope;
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
                                                            Vector m_a;
                                                            Vector m_b;
                                                            Vector m_c;
                                                            Vector m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    Vector m_left;
                                                    Vector m_right;
                                                    Vector m_slope;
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
                                                            Vector m_a;
                                                            Vector m_b;
                                                            Vector m_c;
                                                            Vector m_d;
                                                        } m_cubic;

                                                        double m_phase;
                                                        double m_phaseIncrement;
                                                        double m_lambdaSamples;
                                                        size_t m_frameRemaining;
                                                        std::uint64_t m_seed;
                                                        std::uint64_t m_speedSeed;
                                                    } m_endpoint;

                                                    Vector m_left;
                                                    Vector m_right;
                                                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                    Vector m_G;
                    Vector m_s;
                } m_lowPass;

            } m_highPass;

            struct
            {
                Vector m_G;
                Vector m_s;
            } m_lowPass;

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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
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
                            Vector m_a;
                            Vector m_b;
                            Vector m_c;
                            Vector m_d;
                        } m_cubic;

                        double m_phase;
                        double m_phaseIncrement;
                        double m_lambdaSamples;
                        size_t m_frameRemaining;
                        std::uint64_t m_seed;
                        std::uint64_t m_speedSeed;
                    } m_endpoint;

                    Vector m_left;
                    Vector m_right;
                    Vector m_slope;
                    size_t m_position;
                } m_lane3;

            } m_clock;

        } m_second;

        Vector m_wet;
    };

    struct Output
    {
        struct
        {
            Vector m_G;
        } m_highPass;

        struct
        {
            Vector m_G;
        } m_lowPass;

    };

    template<typename State>
    static Output Process(State& state)
    {
        const Vector v0 = state.m_damping.m_highPass.m_lowPass.m_G;
        const Vector v2 = state.m_damping.m_lowPass.m_G;
        Output output;
        output.m_highPass.m_G = v0;
        output.m_lowPass.m_G = v2;
        return output;
    }

};
