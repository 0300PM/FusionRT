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
        bool valid;
    };

    explicit Scheduler(Tick (*clock)() noexcept) noexcept
        : m_clock(clock)
    {
    }

    Result<TaskHandle> addTask(Callback callback, void* context, Duration intervalMs) noexcept
    {
        if (callback == nullptr || intervalMs == 0U)
        {
            return err<TaskHandle>(Error::InvalidArgument);
        }
        for (std::uint8_t i = 0U; i < kMaxTasks; ++i)
        {
            if (!m_tasks[i].active)
            {
                m_tasks[i] = Task{callback, context, intervalMs, m_clock(), true};
                return ok(TaskHandle{i, true});
            }
        }
        return err<TaskHandle>(Error::Full);
    }

    Result<void> removeTask(TaskHandle handle) noexcept
    {
        if (!handle.valid || handle.index >= kMaxTasks || !m_tasks[handle.index].active)
        {
            return err<void>(Error::InvalidArgument);
        }
        m_tasks[handle.index].active = false;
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

private:
    struct Task
    {
        Callback callback;
        void* context;
        Duration intervalMs;
        Tick lastRun;
        bool active;
    };

    static constexpr std::uint8_t kMaxTasks = 16U;

    Task m_tasks[kMaxTasks]{};
    Tick (*m_clock)() noexcept;
};

}
