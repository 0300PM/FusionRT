#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/span.hpp"
#include "modern_stm32/core/types.hpp"

namespace modern_stm32 {

class Uart
{
public:
    using Byte = std::uint8_t;
    using Handle = void*;
    using Buffer = Span<const Byte>;
    using MutableBuffer = Span<Byte>;

    using TransmitFn = ErrorInfo (*)(Handle handle, const Byte* data, std::size_t length,
                                     Duration timeoutMs) noexcept;
    using ReceiveFn = ErrorInfo (*)(Handle handle, Byte* data, std::size_t length,
                                    Duration timeoutMs) noexcept;
    using ClockFn = Tick (*)() noexcept;

    Uart(Handle handle, TransmitFn transmit, ReceiveFn receive, ClockFn clock = nullptr) noexcept
        : m_handle(handle)
        , m_transmit(transmit)
        , m_receive(receive)
        , m_clock(clock)
    {
    }

    Result<void> write(Buffer buffer, Duration timeoutMs = kDefaultTimeout) noexcept
    {
        return send(buffer.data(), buffer.size(), timeoutMs);
    }

    Result<void> read(MutableBuffer buffer, Duration timeoutMs = kDefaultTimeout) noexcept
    {
        return receive(buffer.data(), buffer.size(), timeoutMs);
    }

    Result<void> send(const Byte* data, std::size_t length, Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (m_transmit == nullptr)
        {
            return err<void>(Error::NotInitialized);
        }
        if (data == nullptr && length > 0U)
        {
            return err<void>(Error::InvalidArgument);
        }
        if (length == 0U)
        {
            return ok();
        }
        const ErrorInfo status = m_transmit(m_handle, data, length, timeoutMs);
        return status.isError() ? err<void>(status) : ok();
    }

    Result<void> receive(Byte* buffer, std::size_t length, Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (m_receive == nullptr)
        {
            return err<void>(Error::NotInitialized);
        }
        if (buffer == nullptr && length > 0U)
        {
            return err<void>(Error::InvalidArgument);
        }
        if (length == 0U)
        {
            return ok();
        }
        const ErrorInfo status = m_receive(m_handle, buffer, length, timeoutMs);
        return status.isError() ? err<void>(status) : ok();
    }

    Result<void> sendText(const char* text, std::size_t length,
                          Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (text == nullptr && length > 0U)
        {
            return err<void>(Error::InvalidArgument);
        }
        return send(reinterpret_cast<const Byte*>(text), length, timeoutMs);
    }

    template<std::size_t N>
    Result<void> sendText(const char (&text)[N], Duration timeoutMs = kDefaultTimeout) noexcept
    {
        return sendText(text, N > 0U ? N - 1U : 0U, timeoutMs);
    }

    Result<std::size_t> readLine(char* buffer, std::size_t capacity,
                                 Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (buffer == nullptr || capacity == 0U)
        {
            return err<std::size_t>(Error::InvalidArgument);
        }
        if (m_receive == nullptr)
        {
            return err<std::size_t>(Error::NotInitialized);
        }
        const Tick start = now();
        std::size_t count = 0U;
        while (count + 1U < capacity)
        {
            const Duration remainingTimeout = remaining(start, timeoutMs);
            if (timeoutMs != kNoTimeout && remainingTimeout == 0U)
            {
                break;
            }
            Byte byte = 0U;
            const ErrorInfo status = m_receive(m_handle, &byte, 1U, remainingTimeout);
            if (status.isError())
            {
                if (count > 0U)
                {
                    break;
                }
                return err<std::size_t>(status);
            }
            if (byte == '\n')
            {
                break;
            }
            if (byte != '\r')
            {
                buffer[count++] = static_cast<char>(byte);
            }
        }
        buffer[count] = '\0';
        return ok(count);
    }

    Handle handle() const noexcept { return m_handle; }

    static constexpr Duration kDefaultTimeout = 100U;
    static constexpr Duration kNoTimeout = 0xFFFFFFFFU;

private:
    Tick now() const noexcept
    {
        return m_clock != nullptr ? m_clock() : 0U;
    }

    Duration remaining(Tick start, Duration timeoutMs) const noexcept
    {
        if (timeoutMs == kNoTimeout || m_clock == nullptr)
        {
            return timeoutMs;
        }
        const Tick spent = tickDifference(now(), start);
        return spent >= timeoutMs ? 0U : static_cast<Duration>(timeoutMs - spent);
    }

    Handle m_handle;
    TransmitFn m_transmit;
    ReceiveFn m_receive;
    ClockFn m_clock;
};

}
