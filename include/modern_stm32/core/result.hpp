#pragma once

#include <cstdint>
#include <type_traits>
#include <utility>

#include "modern_stm32/core/error.hpp"

namespace modern_stm32 {

struct OkTag {};
struct ErrTag {};

template<typename T>
class Result
{
public:
    constexpr Result(OkTag, T value) noexcept
        : m_value(std::move(value))
        , m_error()
        , m_hasValue(true)
    {
    }

    constexpr Result(ErrTag, ErrorInfo error) noexcept
        : m_value{}
        , m_error(error)
        , m_hasValue(false)
    {
    }

    constexpr bool isOk() const noexcept { return m_hasValue; }
    constexpr bool isError() const noexcept { return !m_hasValue; }
    constexpr explicit operator bool() const noexcept { return m_hasValue; }

    constexpr Error error() const noexcept { return m_error.code; }
    constexpr const ErrorInfo& errorInfo() const noexcept { return m_error; }
    constexpr std::int32_t nativeError() const noexcept { return m_error.native; }

    constexpr const T& value() const noexcept { return m_value; }
    constexpr T& value() noexcept { return m_value; }

private:
    T m_value;
    ErrorInfo m_error;
    bool m_hasValue;
};

template<>
class Result<void>
{
public:
    constexpr Result(OkTag) noexcept : m_error() {}
    constexpr Result(ErrTag, ErrorInfo error) noexcept : m_error(error) {}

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
constexpr Result<std::decay_t<T>> ok(T&& value) noexcept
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
