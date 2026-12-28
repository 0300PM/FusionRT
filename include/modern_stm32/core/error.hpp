#pragma once

#include <cstdint>

namespace modern_stm32 {

enum class Error : std::uint8_t
{
    None = 0,
    InvalidArgument,
    NotInitialized,
    Busy,
    Timeout,
    Full,
    Empty,
    HardwareFault,
    Unsupported,
    Overflow
};

struct ErrorInfo
{
    Error code;
    std::int32_t native;

    constexpr ErrorInfo() noexcept
        : code(Error::None)
        , native(0)
    {
    }

    constexpr ErrorInfo(Error errorCode, std::int32_t nativeCode = 0) noexcept
        : code(errorCode)
        , native(nativeCode)
    {
    }

    constexpr bool isOk() const noexcept { return code == Error::None; }
    constexpr bool isError() const noexcept { return code != Error::None; }
};

constexpr bool operator==(const ErrorInfo& lhs, Error rhs) noexcept
{
    return lhs.code == rhs;
}

constexpr bool operator!=(const ErrorInfo& lhs, Error rhs) noexcept
{
    return lhs.code != rhs;
}

constexpr bool operator==(const ErrorInfo& lhs, const ErrorInfo& rhs) noexcept
{
    return lhs.code == rhs.code && lhs.native == rhs.native;
}

constexpr bool operator!=(const ErrorInfo& lhs, const ErrorInfo& rhs) noexcept
{
    return !(lhs == rhs);
}

}
