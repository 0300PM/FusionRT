#include "modern_stm32/debug/log.hpp"

namespace modern_stm32 {

namespace {

struct Prefix
{
    const char* text;
    std::size_t length;
};

constexpr Prefix prefixFor(LogLevel level) noexcept
{
    switch (level)
    {
        case LogLevel::Error:
            return {"[ERROR] ", 8U};
        case LogLevel::Warn:
            return {"[WARN] ", 7U};
        case LogLevel::Info:
            return {"[INFO] ", 7U};
        case LogLevel::Debug:
            return {"[DEBUG] ", 8U};
        case LogLevel::Off:
            break;
    }
    return {"", 0U};
}

}

Result<void> Logger::writeRaw(LogLevel level, const char* text, std::size_t length) noexcept
{
    if (level == LogLevel::Off ||
        static_cast<std::uint8_t>(level) > static_cast<std::uint8_t>(m_minimumLevel) ||
        static_cast<std::uint8_t>(level) > MODERN_STM32_LOG_LEVEL)
    {
        return ok();
    }
    if (text == nullptr && length > 0U)
    {
        return err<void>(Error::InvalidArgument);
    }
    const Prefix prefix = prefixFor(level);
    const Result<void> head = m_uart.sendText(prefix.text, prefix.length);
    if (head.isError())
    {
        return head;
    }
    const Result<void> body = m_uart.sendText(text, length);
    if (body.isError())
    {
        return body;
    }
    return m_uart.sendText("\r\n", 2U);
}

}
