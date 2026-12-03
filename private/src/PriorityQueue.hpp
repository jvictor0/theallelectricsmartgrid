#pragma once

#include <algorithm>
#include <cassert>
#include <cstddef>

template <typename T, size_t N>
struct PriorityQueue
{
    T m_data[N];
    size_t m_size;

    PriorityQueue()
        : m_size(0)
    {
    }

    void Push(const T& value)
    {
        m_data[m_size] = value;
        ++m_size;
        std::push_heap(m_data, m_data + m_size);
    }

    T Pop()
    {
        std::pop_heap(m_data, m_data + m_size);
        --m_size;
        return m_data[m_size];
    }

    T Peek() const
    {
        return m_data[0];
    }

    bool IsEmpty() const
    {
        return m_size == 0;
    }

    size_t Size() const
    {
        return m_size;
    }
};

template<typename Priority, typename Payload>
struct PriorityQueueItem
{
    Priority m_priority;
    Payload m_payload;

    bool operator<(const PriorityQueueItem& other) const
    {
        return m_priority < other.m_priority;
    }
};

template<typename Priority, typename Payload, size_t Capacity>
struct PriorityQueueStorage : PriorityQueue<PriorityQueueItem<Priority, Payload>, Capacity>
{
    using Item = PriorityQueueItem<Priority, Payload>;

    struct PopResult
    {
        bool m_present;
        Item m_value;
    };

    template<typename Value>
    void Push(Priority priority, Value payload)
    {
        assert(this->Size() < Capacity);
        PriorityQueue<Item, Capacity>::Push({priority, static_cast<Payload>(payload)});
    }

    PopResult TryPop()
    {
        if (this->IsEmpty())
        {
            return {false, {}};
        }

        return {true, this->Pop()};
    }
};
