#pragma once

#include <cstdint>

#include "modern_stm32/core/types.hpp"

namespace modern_stm32 {

class Time
{
public:
    using MillisFn = std::uint32_t (*)() noexcept;
    using MicrosFn = std::uint32_t (*)() noexcept;
    using DelayFn = void (*)(std::uint32_t) noexcept;

    constexpr Time(MillisFn millis, MicrosFn micros, DelayFn delay) noexcept
        : m_millis(millis)
        , m_micros(micros)
        , m_delay(delay)
    {
    }

    Tick millis() const noexcept
    {
        return m_millis != nullptr ? m_millis() : 0U;
    }

    std::uint32_t micros() const noexcept
    {
        return m_micros != nullptr ? m_micros() : 0U;
    }

    void delay(Duration ms) const noexcept
    {
        if (m_delay != nullptr)
        {
            m_delay(ms);
        }
    }

    void delayMicros(std::uint32_t us) const noexcept
    {
        if (us == 0U)
        {
            return;
        }
        if (m_micros != nullptr && m_delay != nullptr)
        {
            const std::uint32_t start = m_micros();
            const std::uint32_t deadline = start + us;
            while (static_cast<std::int32_t>(m_micros() - deadline) < 0)
            {
            }
            return;
        }
        delay(us / 1000U);
    }

    Tick elapsed(Tick start) const noexcept
    {
        return tickDifference(millis(), start);
    }

    bool expired(Tick start, Duration timeout) const noexcept
    {
        return tickDifference(millis(), start) >= timeout;
    }

private:
    MillisFn m_millis;
    MicrosFn m_micros;
    DelayFn m_delay;
};

class Stopwatch
{
public:
    explicit Stopwatch(const Time& time) noexcept
        : m_time(time)
        , m_start(time.millis())
    {
    }

    void reset() noexcept
    {
        m_start = m_time.millis();
    }

    Tick elapsed() const noexcept
    {
        return m_time.elapsed(m_start);
    }

private:
    const Time& m_time;
    Tick m_start;
};

Time systemTime() noexcept;

}
