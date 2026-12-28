#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"

namespace modern_stm32 {

class I2c
{
public:
    using Byte = std::uint8_t;
    using Handle = void*;
    using Address = std::uint16_t;

    using WriteFn = ErrorInfo (*)(Handle handle, Address address, const Byte* data,
                                  std::size_t length, Duration timeoutMs) noexcept;
    using ReadFn = ErrorInfo (*)(Handle handle, Address address, Byte* data,
                                 std::size_t length, Duration timeoutMs) noexcept;
    using WriteReadFn = ErrorInfo (*)(Handle handle, Address address, const Byte* tx,
                                      std::size_t txLength, Byte* rx, std::size_t rxLength,
                                      Duration timeoutMs) noexcept;

    I2c(Handle handle, WriteFn write, ReadFn read, WriteReadFn writeRead = nullptr) noexcept
        : m_handle(handle)
        , m_write(write)
        , m_read(read)
        , m_writeRead(writeRead)
    {
    }

    Result<void> write(Address address, const Byte* data, std::size_t length,
                       Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (m_write == nullptr)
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
        const ErrorInfo status = m_write(m_handle, address, data, length, timeoutMs);
        return status.isError() ? err<void>(status) : ok();
    }

    Result<void> read(Address address, Byte* data, std::size_t length,
                      Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (m_read == nullptr)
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
        const ErrorInfo status = m_read(m_handle, address, data, length, timeoutMs);
        return status.isError() ? err<void>(status) : ok();
    }

    Result<void> writeRead(Address address, const Byte* tx, std::size_t txLength,
                           Byte* rx, std::size_t rxLength,
                           Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (m_writeRead == nullptr)
        {
            return err<void>(Error::Unsupported);
        }
        if ((tx == nullptr && txLength > 0U) || (rx == nullptr && rxLength > 0U))
        {
            return err<void>(Error::InvalidArgument);
        }
        const ErrorInfo status = m_writeRead(m_handle, address, tx, txLength, rx, rxLength, timeoutMs);
        return status.isError() ? err<void>(status) : ok();
    }

    Handle handle() const noexcept { return m_handle; }

    static constexpr Duration kDefaultTimeout = 100U;

private:
    Handle m_handle;
    WriteFn m_write;
    ReadFn m_read;
    WriteReadFn m_writeRead;
};

}
