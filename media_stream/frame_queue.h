#ifndef FRAME_QUEUE_H
#define FRAME_QUEUE_H

#include <queue>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <chrono>

template<typename T>
class FrameQueue {
public:
    FrameQueue(size_t maxSize = 30) : m_maxSize(maxSize) {}

    bool push(const T& frame) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_queue.size() >= m_maxSize) {
            return false;
        }
        m_queue.push(frame);
        m_cv.notify_one();
        return true;
    }

    bool pop(T& frame, int timeoutMs = 100) {
        std::unique_lock<std::mutex> lock(m_mutex);
        if (m_cv.wait_for(lock, std::chrono::milliseconds(timeoutMs),
                          [this] { return !m_queue.empty(); })) {
            frame = m_queue.front();
            m_queue.pop();
            return true;
        }
        return false;
    }

    bool tryPop(T& frame) {
        std::lock_guard<std::mutex> lock(m_mutex);
        if (m_queue.empty()) {
            return false;
        }
        frame = m_queue.front();
        m_queue.pop();
        return true;
    }

    size_t size() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.size();
    }

    bool empty() const {
        std::lock_guard<std::mutex> lock(m_mutex);
        return m_queue.empty();
    }

    void clear() {
        std::lock_guard<std::mutex> lock(m_mutex);
        while (!m_queue.empty()) {
            m_queue.pop();
        }
    }

    size_t maxSize() const { return m_maxSize; }

private:
    std::queue<T> m_queue;
    mutable std::mutex m_mutex;
    std::condition_variable m_cv;
    size_t m_maxSize;
};

#endif