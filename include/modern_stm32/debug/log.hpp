#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/result.hpp"
#include "modern_stm32/uart/uart.hpp"

#ifndef MODERN_STM32_LOG_LEVEL
#define MODERN_STM32_LOG_LEVEL 3
#endif

namespace modern_stm32 {

enum class LogLevel : std::uint8_t
{
    Error = 0,
    Warn = 1,
    Info = 2,
    Debug = 3,
    Off = 4
};

class Logger
{
public:
    explicit Logger(Uart& uart, LogLevel minimumLevel = LogLevel::Info) noexcept
        : m_uart(uart)
        , m_minimumLevel(minimumLevel)
    {
    }

    template<LogLevel Level, std::size_t N>
    Result<void> write(const char (&text)[N]) noexcept
    {
        if (!enabled(Level))
        {
            return ok();
        }
        return writeRaw(Level, text, N > 0U ? N - 1U : 0U);
    }

    template<std::size_t N>
    Result<void> error(const char (&text)[N]) noexcept
    {
        return write<LogLevel::Error>(text);
    }

    template<std::size_t N>
    Result<void> warn(const char (&text)[N]) noexcept
    {
        return write<LogLevel::Warn>(text);
    }

    template<std::size_t N>
    Result<void> info(const char (&text)[N]) noexcept
    {
        return write<LogLevel::Info>(text);
    }

    template<std::size_t N>
    Result<void> debug(const char (&text)[N]) noexcept
    {
        return write<LogLevel::Debug>(text);
    }

    LogLevel minimumLevel() const noexcept { return m_minimumLevel; }
    void setMinimumLevel(LogLevel level) noexcept { m_minimumLevel = level; }

    static constexpr bool enabled(LogLevel level) noexcept
    {
        return static_cast<std::uint8_t>(level) <= MODERN_STM32_LOG_LEVEL;
    }

private:
    Result<void> writeRaw(LogLevel level, const char* text, std::size_t length) noexcept;

    Uart& m_uart;
    LogLevel m_minimumLevel;
};

}
