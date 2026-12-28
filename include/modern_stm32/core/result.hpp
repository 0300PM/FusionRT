#pragma once

#include <cstdint>
#include <new>
#include <type_traits>
#include <utility>

#include "modern_stm32/core/error.hpp"

namespace modern_stm32 {

struct OkTag {};
struct ErrTag {};

template<typename T>
class Result
{
    static_assert(!std::is_reference<T>::value, "Result does not hold references");
    static_assert(!std::is_void<T>::value, "use Result<void> for empty results");

public:
    using ValueType = T;

    constexpr Result(OkTag, const T& value) noexcept(std::is_nothrow_copy_constructible<T>::value)
        : m_storage()
        , m_error()
        , m_hasValue(true)
    {
        new (&m_storage) T(value);
    }

    constexpr Result(OkTag, T&& value) noexcept(std::is_nothrow_move_constructible<T>::value)
        : m_storage()
        , m_error()
        , m_hasValue(true)
    {
        new (&m_storage) T(std::move(value));
    }

    constexpr Result(ErrTag, ErrorInfo error) noexcept
        : m_storage()
        , m_error(error)
        , m_hasValue(false)
    {
    }

    constexpr Result(const Result& other) noexcept(std::is_nothrow_copy_constructible<T>::value)
        : m_storage()
        , m_error(other.m_error)
        , m_hasValue(other.m_hasValue)
    {
        if (m_hasValue)
        {
            new (&m_storage) T(other.value());
        }
    }

    constexpr Result(Result&& other) noexcept(std::is_nothrow_move_constructible<T>::value)
        : m_storage()
        , m_error(other.m_error)
        , m_hasValue(other.m_hasValue)
    {
        if (m_hasValue)
        {
            new (&m_storage) T(std::move(other.value()));
        }
    }

    constexpr Result& operator=(const Result& other) noexcept(
        std::is_nothrow_copy_constructible<T>::value && std::is_nothrow_copy_assignable<T>::value)
    {
        if (this != &other)
        {
            assign(other);
        }
        return *this;
    }

    constexpr Result& operator=(Result&& other) noexcept(
        std::is_nothrow_move_constructible<T>::value && std::is_nothrow_move_assignable<T>::value)
    {
        if (this != &other)
        {
            assign(std::move(other));
        }
        return *this;
    }

    ~Result()
    {
        if (m_hasValue)
        {
            std::launder(reinterpret_cast<T*>(&m_storage))->~T();
        }
    }

    constexpr bool isOk() const noexcept { return m_hasValue; }
    constexpr bool isError() const noexcept { return !m_hasValue; }
    constexpr explicit operator bool() const noexcept { return m_hasValue; }

    constexpr Error error() const noexcept { return m_error.code; }
    constexpr const ErrorInfo& errorInfo() const noexcept { return m_error; }
    constexpr std::int32_t nativeError() const noexcept { return m_error.native; }

    constexpr const T& value() const noexcept
    {
        return *std::launder(reinterpret_cast<const T*>(&m_storage));
    }

    constexpr T& value() noexcept
    {
        return *std::launder(reinterpret_cast<T*>(&m_storage));
    }

    constexpr const T& operator*() const noexcept { return value(); }
    constexpr T& operator*() noexcept { return value(); }
    constexpr const T* operator->() const noexcept { return &value(); }
    constexpr T* operator->() noexcept { return &value(); }

    template<typename U>
    constexpr T valueOr(U&& fallback) const noexcept(std::is_nothrow_copy_constructible<T>::value)
    {
        return m_hasValue ? value() : static_cast<T>(std::forward<U>(fallback));
    }

private:
    template<typename Source>
    void assign(Source&& source) noexcept(
        std::is_nothrow_constructible<T, Source&&>::value &&
        std::is_nothrow_move_assignable<T>::value)
    {
        if (m_hasValue && source.m_hasValue)
        {
            value() = static_cast<Source&&>(source).value();
            return;
        }
        if (m_hasValue)
        {
            std::launder(reinterpret_cast<T*>(&m_storage))->~T();
        }
        m_error = source.m_error;
        m_hasValue = source.m_hasValue;
        if (m_hasValue)
        {
            new (&m_storage) T(static_cast<Source&&>(source).value());
        }
    }

    alignas(T) std::uint8_t m_storage[sizeof(T)];
    ErrorInfo m_error;
    bool m_hasValue;
};

template<>
class Result<void>
{
public:
    constexpr Result(OkTag) noexcept
        : m_error()
    {
    }

    constexpr Result(ErrTag, ErrorInfo error) noexcept
        : m_error(error)
    {
    }

    constexpr Result(const Result&) = default;
    constexpr Result(Result&&) = default;
    constexpr Result& operator=(const Result&) = default;
    constexpr Result& operator=(Result&&) = default;
    ~Result() = default;

    constexpr bool isOk() const noexcept { return m_error.isOk(); }
    constexpr bool isError() const noexcept { return !isOk(); }
    constexpr explicit operator bool() const noexcept { return isOk(); }

    constexpr Error error() const noexcept { return m_error.code; }
    constexpr const ErrorInfo& errorInfo() const noexcept { return m_error; }
    constexpr std::int32_t nativeError() const noexcept { return m_error.native; }

private:
    ErrorInfo m_error;
};

template<typename T>
constexpr Result<std::decay_t<T>> ok(T&& value) noexcept(std::is_nothrow_constructible<std::decay_t<T>, T&&>::value)
{
    return Result<std::decay_t<T>>(OkTag{}, std::forward<T>(value));
}

constexpr Result<void> ok() noexcept
{
    return Result<void>(OkTag{});
}

template<typename T = void>
constexpr Result<T> err(Error error, std::int32_t native = 0) noexcept
{
    return Result<T>(ErrTag{}, ErrorInfo{error, native});
}

template<typename T = void>
constexpr Result<T> err(ErrorInfo error) noexcept
{
    return Result<T>(ErrTag{}, error);
}

}
