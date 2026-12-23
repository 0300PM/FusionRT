#pragma once

#include <cstddef>
#include <utility>

#include "modern_stm32/core/result.hpp"

namespace modern_stm32 {

template<typename T, std::size_t Capacity>
class EventQueue
{
    static_assert(Capacity > 0U, "EventQueue capacity must be greater than zero");

public:
    template<typename... Args>
    Result<void> emplace(Args&&... args) noexcept
    {
        if (m_count == Capacity)
        {
            return err<void>(Error::Full);
        }
        m_buffer[m_head] = T(std::forward<Args>(args)...);
        m_head = next(m_head);
        ++m_count;
        return ok();
    }

    Result<T> pop() noexcept
    {
        if (m_count == 0U)
        {
            return err<T>(Error::Empty);
        }
        T item = std::move(m_buffer[m_tail]);
        m_tail = next(m_tail);
        --m_count;
        return ok(std::move(item));
    }

    template<typename Handler>
    std::size_t process(Handler&& handler) noexcept
    {
        std::size_t processed = 0U;
        while (m_count > 0U)
        {
            T item = std::move(m_buffer[m_tail]);
            m_tail = next(m_tail);
            --m_count;
            handler(item);
            ++processed;
        }
        return processed;
    }

    constexpr std::size_t size() const noexcept { return m_count; }
    constexpr bool empty() const noexcept { return m_count == 0U; }
    constexpr bool full() const noexcept { return m_count == Capacity; }
    constexpr std::size_t capacity() const noexcept { return Capacity; }

private:
    constexpr std::size_t next(std::size_t index) const noexcept
    {
        return (index + 1U) % Capacity;
    }

    T m_buffer[Capacity]{};
    std::size_t m_head{0};
    std::size_t m_tail{0};
    std::size_t m_count{0};
};

}
