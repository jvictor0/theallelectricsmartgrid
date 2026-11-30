#pragma once

#include <JuceHeader.h>
#include "SmartGridInclude.hpp"
#include "MidiHandlers.hpp"
#include "ThreadId.hpp"
#include "MidiSysexQueue.hpp"

struct MidiSenderDiagnostics
{
    std::atomic<bool> m_workerRunning{false};
    std::atomic<size_t> m_iterations{0};
    std::atomic<size_t> m_basicFull{0};
    std::atomic<size_t> m_basicLate{0};
    std::atomic<size_t> m_basicInvalid{0};
    std::atomic<size_t> m_sysexEnqueued{0};
    std::atomic<size_t> m_sysexSubmitted{0};
    std::atomic<size_t> m_sysexFull{0};
    std::atomic<size_t> m_sysexInvalid{0};

    void Log(size_t basicQueued, size_t sysexQueued) const
    {
        const double tickUs = 1000000.0 / static_cast<double>(juce::Time::getHighResolutionTicksPerSecond());
        const auto minimum = SmartGrid::MidiOutputSchedule::s_minLeadTicks.load();
        INFO("MIDI native scheduled=%llu immediate=%llu errors=%llu late=%llu disconnected=%llu missing=%llu min_lead_us=%.1f max_lead_us=%.1f",
            static_cast<unsigned long long>(SmartGrid::MidiOutputSchedule::s_scheduled.load()),
            static_cast<unsigned long long>(SmartGrid::MidiOutputSchedule::s_immediate.load()),
            static_cast<unsigned long long>(SmartGrid::MidiOutputSchedule::s_errors.load()),
            static_cast<unsigned long long>(SmartGrid::MidiOutputSchedule::s_late.load()),
            static_cast<unsigned long long>(SmartGrid::MidiOutputSchedule::s_disconnected.load()),
            static_cast<unsigned long long>(SmartGrid::MidiOutputSchedule::s_missingOutput.load()),
            minimum == UINT64_MAX ? -1.0 : minimum * tickUs,
            SmartGrid::MidiOutputSchedule::s_maxLeadTicks.load() * tickUs);
        INFO("MIDI worker running=%d iterations=%zu basic_queued=%zu basic_full=%zu basic_late=%zu basic_invalid=%zu sysex_queued=%zu sysex_enqueued=%zu sysex_submitted=%zu sysex_full=%zu sysex_invalid=%zu",
            static_cast<int>(m_workerRunning.load(std::memory_order_relaxed)),
            m_iterations.load(), basicQueued, m_basicFull.load(), m_basicLate.load(), m_basicInvalid.load(),
            sysexQueued, m_sysexEnqueued.load(), m_sysexSubmitted.load(),
            m_sysexFull.load(), m_sysexInvalid.load());
    }
};

struct MidiSender : public juce::Thread
{
    static constexpr size_t x_maxRoutes = 16;
    static constexpr size_t x_maxSysexMessageBytes = 2048;
    static constexpr size_t x_sysexQueueSize = 64;
    CircularQueue<SmartGrid::BasicMidi, 16384> m_queue;
    SmartGrid::MidiSysexQueue<x_maxSysexMessageBytes, x_sysexQueueSize> m_sysexQueue;
    MidiOutputHandler* m_outputHandlers[x_maxRoutes];
    int m_clockRouteId;
    static constexpr size_t x_basicBatchSize = 256;
    std::atomic<bool> m_shutdown;
    MidiSenderDiagnostics m_diagnostics;
    using InputTrimWriter = bool (*)(uint64_t, uint8_t);
    static constexpr int x_inputTrimMaxAttempts = 3;
    std::atomic<InputTrimWriter> m_inputTrimWriter{nullptr};
    std::atomic<uint64_t> m_inputTrimTarget{0};
    std::atomic<uint64_t> m_inputTrimRouteRevision{0};
    std::atomic<uint64_t> m_inputTrimRequest{0};
    uint64_t m_workerTrimRouteRevision = 0;
    uint64_t m_workerTrimRequest = 0;
    int m_workerTrimAttempts = 0;
    std::chrono::steady_clock::time_point m_nextTrimAttempt;

    void SetInputTrimTarget(uint64_t target)
    {
        m_inputTrimTarget.store(target, std::memory_order_release);
        m_inputTrimRouteRevision.fetch_add(1, std::memory_order_release);
    }

    void QueueInputTrim(uint8_t value, bool resend)
    {
        const uint64_t request = m_inputTrimRequest.load(std::memory_order_relaxed);
        if (request == 0 || resend || static_cast<uint8_t>(request) != value)
        {
            // Store the value and its revision as one audio-thread publication.
            //
            m_inputTrimRequest.store(((request & ~uint64_t{0xff}) + 0x100) | value,
                std::memory_order_release);
        }
    }

    void HandleInputTrim()
    {
        const uint64_t revision = m_inputTrimRouteRevision.load(std::memory_order_acquire);
        const uint64_t target = m_inputTrimTarget.load(std::memory_order_acquire);
        const uint64_t request = m_inputTrimRequest.load(std::memory_order_acquire);
        const auto writer = m_inputTrimWriter.load(std::memory_order_acquire);
        if (!writer || target == 0 || request == 0)
        {
            return;
        }

        if (request != m_workerTrimRequest || revision != m_workerTrimRouteRevision)
        {
            m_workerTrimRequest = request;
            m_workerTrimRouteRevision = revision;
            m_workerTrimAttempts = 0;
        }

        if (m_workerTrimAttempts >= x_inputTrimMaxAttempts
            || (m_workerTrimAttempts > 0 && std::chrono::steady_clock::now() < m_nextTrimAttempt)
            || target != m_inputTrimTarget.load(std::memory_order_acquire)
            || revision != m_inputTrimRouteRevision.load(std::memory_order_acquire))
        {
            return;
        }

        const auto value = static_cast<uint8_t>(request);
        if (writer(target, value))
        {
            m_workerTrimAttempts = x_inputTrimMaxAttempts;
        }
        else if (++m_workerTrimAttempts == x_inputTrimMaxAttempts)
        {
            INFO("Hardware input trim write failed: value=%d", static_cast<int>(value));
        }
        else
        {
            m_nextTrimAttempt = std::chrono::steady_clock::now() + std::chrono::milliseconds(50);
        }
    }

    MidiSender()
        : juce::Thread("MidiSender")
        , m_shutdown(false)
    {
        for (size_t i = 0; i < x_maxRoutes; i++)
        {
            m_outputHandlers[i] = nullptr;
        }

        m_clockRouteId = -1;

        const bool started = startThread();
        INFO("MidiSenderThread started=%d real_time=0", static_cast<int>(started));
    }

    ~MidiSender()
    {
        Shutdown();
    }

    void run() override
    {
        m_diagnostics.m_workerRunning.store(true, std::memory_order_relaxed);
        SetCurrentThreadId(ThreadId::MidiSender);

        while (!threadShouldExit())
        {
            m_diagnostics.m_iterations.fetch_add(1, std::memory_order_relaxed);
            for (size_t i = 0; i < x_basicBatchSize && !m_shutdown.load(); ++i)
            {
                if (!HandleScheduledMessage())
                {
                    break;
                }
            }

            for (size_t i = 0; i < x_sysexQueueSize && m_sysexQueue.Peek() != nullptr && !m_shutdown.load(); ++i)
            {
                HandleSysex();
            }

            if (!m_shutdown.load())
            {
                HandleInputTrim();
            }

            std::this_thread::sleep_for(std::chrono::milliseconds(2));
        }

        m_diagnostics.m_workerRunning.store(false, std::memory_order_relaxed);
        
        INFO("MidiSenderThread stopped");
    }

    size_t AllocateRoute(MidiOutputHandler* outputHandler)
    {
        for (size_t i = 0; i < x_maxRoutes; i++)
        {
            if (m_outputHandlers[i] == nullptr)
            {
                m_outputHandlers[i] = outputHandler;
                outputHandler->m_routeId = i;
                return i;
            }
        }

        return x_maxRoutes;
    }

    void SendMessage(SmartGrid::BasicMidi msg, int routeId)
    {
        msg.m_routeId = routeId;
        if (!m_queue.Push(msg))
        {
            m_diagnostics.m_basicFull.fetch_add(1, std::memory_order_relaxed);
        }
    }

    // The audio producer copies SysEx into a bounded queue; the worker owns CoreMIDI submission.
    //
    bool SendSysex(const uint8_t* data, size_t size, int routeId)
    {
        if (data == nullptr || size == 0 || size > x_maxSysexMessageBytes
            || routeId < 0 || static_cast<size_t>(routeId) >= x_maxRoutes
            || m_outputHandlers[routeId] == nullptr)
        {
            m_diagnostics.m_sysexInvalid.fetch_add(1, std::memory_order_relaxed);
            jassertfalse;
            return false;
        }

        if (!m_sysexQueue.TryPush(data, size, routeId))
        {
            m_diagnostics.m_sysexFull.fetch_add(1, std::memory_order_relaxed);
            return false;
        }

        m_diagnostics.m_sysexEnqueued.fetch_add(1, std::memory_order_relaxed);
        return true;
    }

    void LogDiagnostics() const
    {
        m_diagnostics.Log(m_queue.Size(), m_sysexQueue.Size());
    }

    // Terminal shutdown on the owner/control thread after audio producers stop.
    // Join before final LED clearing or route destruction; never force-kill while
    // the worker holds a packet or the output handler lock.
    //
    void Shutdown()
    {
        jassert(juce::Thread::getCurrentThread() != this);
        m_shutdown.store(true);
        signalThreadShouldExit();
        waitForThreadToExit(-1);
    }

    void HandleSysex()
    {
        auto* packet = m_sysexQueue.Peek();
        if (packet == nullptr)
        {
            return;
        }

        if (m_shutdown.load())
        {
            m_sysexQueue.Pop();
            return;
        }

        const int routeId = packet->m_routeId;
        if (routeId < 0 || static_cast<size_t>(routeId) >= x_maxRoutes
            || m_outputHandlers[routeId] == nullptr)
        {
            m_diagnostics.m_sysexInvalid.fetch_add(1, std::memory_order_relaxed);
            jassertfalse;
            m_sysexQueue.Pop();
            return;
        }

        juce::MidiMessage message(packet->m_data, static_cast<int>(packet->m_size));
        m_outputHandlers[routeId]->SendImmediateMessage(message);
        m_diagnostics.m_sysexSubmitted.fetch_add(1, std::memory_order_relaxed);
        m_sysexQueue.Pop();
    }

    bool HandleScheduledMessage()
    {
        SmartGrid::BasicMidi msg;
        if (!m_queue.Pop(msg))
        {
            return false;
        }

        if (msg.m_routeId < 0 || static_cast<size_t>(msg.m_routeId) >= x_maxRoutes
            || m_outputHandlers[msg.m_routeId] == nullptr)
        {
            m_diagnostics.m_basicInvalid.fetch_add(1, std::memory_order_relaxed);
            return true;
        }

        const auto plan = SmartGrid::MidiOutputSchedule::Plan(msg.m_timestamp,
            juce::Time::getMillisecondCounterHiRes() * 1000.0,
            static_cast<double>(juce::Time::getHighResolutionTicksPerSecond()));
        if (plan.m_drop)
        {
            m_diagnostics.m_basicLate.fetch_add(1, std::memory_order_relaxed);
            return true;
        }

        juce::MidiMessage message(msg.m_msg, msg.Size());
        if (plan.m_hostTicks == 0)
        {
            m_outputHandlers[msg.m_routeId]->SendImmediateMessage(message);
        }
        else
        {
            m_outputHandlers[msg.m_routeId]->SendScheduledMessage(message, plan.m_hostTicks);
        }
        return true;
    }

    void ProcessMessagesOut(SmartGrid::MessageOutBuffer& buffer, size_t timestamp)
    {
        for (auto itr = buffer.begin(); itr != buffer.end(); ++itr)
        {
            switch (itr->m_mode)
            {
                case SmartGrid::MessageOut::Mode::Clock:
                {
                    SendMessage(SmartGrid::BasicMidi::Clock(timestamp), m_clockRouteId);
                    break;
                }
                case SmartGrid::MessageOut::Mode::Start:
                {
                    SendMessage(SmartGrid::BasicMidi::TransportStart(timestamp), m_clockRouteId);
                    break;
                }
                case SmartGrid::MessageOut::Mode::Stop:
                {
                    SendMessage(SmartGrid::BasicMidi::TransportStop(timestamp), m_clockRouteId);
                    break;
                }
                default:
                {
                    break;
                }
            }
        }

        buffer.Clear();
    }
};
