#pragma once
#include <mutex>
#include <deque>
#include <condition_variable>
template <typename T>
class SafeQueue
{
private:
    std::deque<T> m_buffer;
    std::mutex m_mutex;
    std::condition_variable m_cond;
    int m_limit;

public:
    SafeQueue(int limit = 10) : m_limit(limit) {}

    int getQueueLen()
    {
        return m_buffer.size();
    }

    void push(T item)
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_buffer.size() >= m_limit)
        {
            m_buffer.pop_front();
        }
        m_buffer.push_back(item);
        lock.unlock();
        m_cond.notify_one();
    }

    T pop()
    {
        std::unique_lock<std::mutex> lock(m_mutex);
        m_cond.wait(lock, [this]
                    { return !m_buffer.empty(); });
        T item = m_buffer.front();
        m_buffer.pop_front();
        return item;
    }
};