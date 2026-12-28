#pragma once

#include <cstdint>

namespace modern_stm32 {

using Tick = std::uint32_t;
using Hertz = std::uint32_t;
using Duration = std::uint32_t;
using PinMask = std::uint16_t;

constexpr Duration fromMilliseconds(std::uint32_t ms) noexcept
{
    return ms;
}

constexpr Duration fromSeconds(std::uint32_t s) noexcept
{
    return s * 1000U;
}

constexpr Duration fromMinutes(std::uint32_t m) noexcept
{
    return m * 60000U;
}

constexpr Tick tickDifference(Tick now, Tick then) noexcept
{
    return static_cast<Tick>(now - then);
}

constexpr bool tickReached(Tick now, Tick deadline) noexcept
{
    return static_cast<std::int32_t>(now - deadline) >= 0;
}

constexpr std::uint32_t microsFromMilliseconds(std::uint32_t ms) noexcept
{
    return ms * 1000U;
}

constexpr std::uint32_t millisecondsFromMicros(std::uint32_t us) noexcept
{
    return us / 1000U;
}

}
