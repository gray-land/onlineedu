#pragma once

#include <queue>
#include <vector>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <memory>
#include <atomic>

#include "task_base.h"

class ThreadPool {
public:
    static ThreadPool& instance();

    ~ThreadPool();

    void addTask(TaskPtr task);

    size_t getTaskCount() const;

    size_t getThreadCount() const;

private:
    ThreadPool(size_t threadCount = 4);

    void threadWork();

    std::queue<TaskPtr> taskQueue_;
    std::vector<std::thread> threads_;
    mutable std::mutex mutex_;
    std::condition_variable cv_;
    std::atomic<bool> isRunning_;

    ThreadPool(const ThreadPool&) = delete;
    ThreadPool& operator=(const ThreadPool&) = delete;
    ThreadPool(ThreadPool&&) = delete;
    ThreadPool& operator=(ThreadPool&&) = delete;
};