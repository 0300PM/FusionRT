#pragma once

#include <cstddef>
#include <type_traits>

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

    template<typename U, typename = std::enable_if_t<std::is_convertible<U (*)[], T (*)[]>::value>>
    constexpr Span(const Span<U>& other) noexcept
        : m_data(other.data())
        , m_size(other.size())
    {
    }

    constexpr pointer data() const noexcept { return m_data; }
    constexpr std::size_t size() const noexcept { return m_size; }
    constexpr bool empty() const noexcept { return m_size == 0U; }

    constexpr pointer begin() const noexcept { return m_data; }
    constexpr pointer end() const noexcept { return m_data + m_size; }

    constexpr T& operator[](std::size_t index) const noexcept { return m_data[index]; }

    constexpr Span first(std::size_t count) const noexcept
    {
        return Span(m_data, count < m_size ? count : m_size);
    }

    constexpr Span last(std::size_t count) const noexcept
    {
        return count < m_size ? Span(m_data + (m_size - count), count) : Span(m_data, m_size);
    }

    constexpr Span subspan(std::size_t offset) const noexcept
    {
        return offset < m_size ? Span(m_data + offset, m_size - offset) : Span();
    }

private:
    pointer m_data;
    std::size_t m_size;
};

}
