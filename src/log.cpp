#include "modern_stm32/debug/log.hpp"

namespace modern_stm32 {

namespace {

const char* prefixFor(LogLevel level) noexcept
{
    switch (level)
    {
        case LogLevel::Error:
            return "[ERROR] ";
        case LogLevel::Warn:
            return "[WARN] ";
        case LogLevel::Info:
            return "[INFO] ";
        case LogLevel::Debug:
            return "[DEBUG] ";
        case LogLevel::Off:
            break;
    }
    return "";
}

}

Result<void> Logger::writeRaw(LogLevel level, const char* text, std::size_t length) noexcept
{
    if (static_cast<std::uint8_t>(level) > static_cast<std::uint8_t>(m_minimumLevel))
    {
        return ok();
    }
    const Result<void> prefix = m_uart.sendText(prefixFor(level));
    if (prefix.isError())
    {
        return prefix;
    }
    const Result<void> body = m_uart.sendText(text, length);
    if (body.isError())
    {
        return body;
    }
    return m_uart.sendText("\r\n", 2U);
}

}
