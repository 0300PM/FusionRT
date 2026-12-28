#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"

namespace modern_stm32 {

class Scheduler
{
public:
    using Callback = void (*)(void*);

    struct TaskHandle
    {
        std::uint8_t index;
        std::uint16_t generation;
        bool valid;
    };

    explicit Scheduler(Tick (*clock)() noexcept) noexcept
        : m_clock(clock)
    {
        for (Task& task : m_tasks)
        {
            task.generation = 0U;
        }
    }

    Result<TaskHandle> addTask(Callback callback, void* context, Duration intervalMs) noexcept
    {
        if (callback == nullptr || intervalMs == 0U || m_clock == nullptr)
        {
            return err<TaskHandle>(Error::InvalidArgument);
        }
        for (std::uint8_t i = 0U; i < kMaxTasks; ++i)
        {
            Task& task = m_tasks[i];
            if (!task.active)
            {
                task.callback = callback;
                task.context = context;
                task.intervalMs = intervalMs;
                task.lastRun = m_clock();
                task.active = true;
                return ok(TaskHandle{i, task.generation, true});
            }
        }
        return err<TaskHandle>(Error::Full);
    }

    Result<void> removeTask(TaskHandle handle) noexcept
    {
        if (!handle.valid || handle.index >= kMaxTasks)
        {
            return err<void>(Error::InvalidArgument);
        }
        Task& task = m_tasks[handle.index];
        if (!task.active || task.generation != handle.generation)
        {
            return err<void>(Error::InvalidArgument);
        }
        task.active = false;
        ++task.generation;
        return ok();
    }

    std::size_t run(Tick now) noexcept
    {
        std::size_t executed = 0U;
        for (std::uint8_t i = 0U; i < kMaxTasks; ++i)
        {
            Task& task = m_tasks[i];
            if (!task.active)
            {
                continue;
            }
            if (tickDifference(now, task.lastRun) >= task.intervalMs)
            {
                task.lastRun = now;
                task.callback(task.context);
                ++executed;
            }
        }
        return executed;
    }

    std::size_t run() noexcept
    {
        return run(m_clock());
    }

    std::size_t taskCount() const noexcept
    {
        std::size_t count = 0U;
        for (const Task& task : m_tasks)
        {
            if (task.active)
            {
                ++count;
            }
        }
        return count;
    }

    static constexpr std::uint8_t maxTasks() noexcept { return kMaxTasks; }

private:
    struct Task
    {
        Callback callback;
        void* context;
        Duration intervalMs;
        Tick lastRun;
        std::uint16_t generation;
        bool active;
    };

    static constexpr std::uint8_t kMaxTasks = 16U;

    Task m_tasks[kMaxTasks]{};
    Tick (*m_clock)() noexcept;
};

}
