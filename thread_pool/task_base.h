#pragma once

#include <memory>

class TaskBase {
public:
    TaskBase() = default;
    virtual ~TaskBase() = default;

    virtual void run() = 0;

    TaskBase(const TaskBase&) = delete;
    TaskBase& operator=(const TaskBase&) = delete;
    TaskBase(TaskBase&&) = default;
    TaskBase& operator=(TaskBase&&) = default;
};

using TaskPtr = std::unique_ptr<TaskBase>;