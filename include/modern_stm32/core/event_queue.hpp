#pragma once

#include <cstddef>
#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

#include "modern_stm32/core/result.hpp"

namespace modern_stm32 {

template<typename T, std::size_t Capacity>
class EventQueue
{
    static_assert(Capacity > 0U, "EventQueue capacity must be greater than zero");

public:
    using value_type = T;
    static constexpr std::size_t kCapacity = Capacity;

    EventQueue() noexcept
        : m_head(0U)
        , m_tail(0U)
        , m_count(0U)
    {
    }

    EventQueue(const EventQueue&) = delete;
    EventQueue& operator=(const EventQueue&) = delete;

    ~EventQueue() noexcept
    {
        clear();
    }

    template<typename... Args>
    Result<void> emplace(Args&&... args) noexcept(std::is_nothrow_constructible<T, Args&&...>::value)
    {
        if (m_count == Capacity)
        {
            return err<void>(Error::Full);
        }
        new (&slot(m_head)) T(std::forward<Args>(args)...);
        m_head = next(m_head);
        ++m_count;
        return ok();
    }

    Result<void> push(const T& item) noexcept(std::is_nothrow_copy_constructible<T>::value)
    {
        if (m_count == Capacity)
        {
            return err<void>(Error::Full);
        }
        new (&slot(m_head)) T(item);
        m_head = next(m_head);
        ++m_count;
        return ok();
    }

    Result<void> push(T&& item) noexcept(std::is_nothrow_move_constructible<T>::value)
    {
        if (m_count == Capacity)
        {
            return err<void>(Error::Full);
        }
        new (&slot(m_head)) T(std::move(item));
        m_head = next(m_head);
        ++m_count;
        return ok();
    }

    Result<T> pop() noexcept(std::is_nothrow_move_constructible<T>::value)
    {
        if (m_count == 0U)
        {
            return err<T>(Error::Empty);
        }
        T& item = slot(m_tail);
        T out(std::move(item));
        item.~T();
        m_tail = next(m_tail);
        --m_count;
        return ok(std::move(out));
    }

    bool pop(T& out) noexcept(std::is_nothrow_move_assignable<T>::value)
    {
        if (m_count == 0U)
        {
            return false;
        }
        T& item = slot(m_tail);
        out = std::move(item);
        item.~T();
        m_tail = next(m_tail);
        --m_count;
        return true;
    }

    template<typename Handler>
    std::size_t process(Handler&& handler) noexcept
    {
        std::size_t processed = 0U;
        while (m_count > 0U)
        {
            T& item = slot(m_tail);
            handler(item);
            item.~T();
            m_tail = next(m_tail);
            --m_count;
            ++processed;
        }
        return processed;
    }

    void clear() noexcept
    {
        while (m_count > 0U)
        {
            slot(m_tail).~T();
            m_tail = next(m_tail);
            --m_count;
        }
        m_head = 0U;
        m_tail = 0U;
    }

    constexpr std::size_t size() const noexcept { return m_count; }
    constexpr bool empty() const noexcept { return m_count == 0U; }
    constexpr bool full() const noexcept { return m_count == Capacity; }
    constexpr std::size_t capacity() const noexcept { return Capacity; }

private:
    static constexpr std::size_t next(std::size_t index) noexcept
    {
        return (index + 1U) == Capacity ? 0U : index + 1U;
    }

    T& slot(std::size_t index) noexcept { return *std::launder(reinterpret_cast<T*>(&m_buffer[index])); }
    const T& slot(std::size_t index) const noexcept
    {
        return *std::launder(reinterpret_cast<const T*>(&m_buffer[index]));
    }

    alignas(T) std::uint8_t m_buffer[Capacity][sizeof(T)];
    std::size_t m_head;
    std::size_t m_tail;
    std::size_t m_count;
};

}
