#include "thread_pool.h"

ThreadPool::ThreadPool(size_t threadCount) : isRunning_(true) {
    if (threadCount == 0) {
        threadCount = std::thread::hardware_concurrency();
        if (threadCount == 0) {
            threadCount = 4;
        }
    }

    threads_.reserve(threadCount);
    for (size_t i = 0; i < threadCount; ++i) {
        threads_.emplace_back(&ThreadPool::threadWork, this);
    }
}

ThreadPool::~ThreadPool() {
    isRunning_ = false;
    cv_.notify_all();

    for (auto& thread : threads_) {
        if (thread.joinable()) {
            thread.join();
        }
    }
}

ThreadPool& ThreadPool::instance() {
    static ThreadPool pool;
    return pool;
}

void ThreadPool::addTask(TaskPtr task) {
    if (!task || !isRunning_) {
        return;
    }

    {
        std::lock_guard<std::mutex> lock(mutex_);
        taskQueue_.push(std::move(task));
    }

    cv_.notify_one();
}

void ThreadPool::threadWork() {
    while (isRunning_) {
        TaskPtr task;

        {
            std::unique_lock<std::mutex> lock(mutex_);
            cv_.wait(lock, [this] { return !isRunning_ || !taskQueue_.empty(); });

            if (!isRunning_ && taskQueue_.empty()) {
                return;
            }

            if (!taskQueue_.empty()) {
                task = std::move(taskQueue_.front());
                taskQueue_.pop();
            }
        }

        if (task) {
            task->run();
        }
    }
}

size_t ThreadPool::getTaskCount() const {
    std::lock_guard<std::mutex> lock(mutex_);
    return taskQueue_.size();
}

size_t ThreadPool::getThreadCount() const {
    return threads_.size();
}