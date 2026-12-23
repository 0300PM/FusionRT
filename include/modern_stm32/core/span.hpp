#pragma once

#include <cstddef>

namespace modern_stm32 {

template<typename T>
class Span
{
public:
    using value_type = T;
    using pointer = T*;
    using const_pointer = const T*;

    constexpr Span() noexcept
        : m_data(nullptr)
        , m_size(0)
    {
    }

    constexpr Span(pointer data, std::size_t size) noexcept
        : m_data(data)
        , m_size(size)
    {
    }

    template<std::size_t N>
    constexpr Span(T (&array)[N]) noexcept
        : m_data(array)
        , m_size(N)
    {
    }

    constexpr pointer data() const noexcept { return m_data; }
    constexpr std::size_t size() const noexcept { return m_size; }
    constexpr bool empty() const noexcept { return m_size == 0U; }

    constexpr pointer begin() const noexcept { return m_data; }
    constexpr pointer end() const noexcept { return m_data + m_size; }

    constexpr T& operator[](std::size_t index) const noexcept { return m_data[index]; }

private:
    pointer m_data;
    std::size_t m_size;
};

}
