#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"
#include "modern_stm32/gpio/gpio.hpp"

namespace modern_stm32 {

class Spi
{
public:
    using Byte = std::uint8_t;
    using Handle = void*;

    using TransferFn = ErrorInfo (*)(Handle handle, const Byte* tx, Byte* rx,
                                     std::size_t length, Duration timeoutMs) noexcept;

    Spi(Handle handle, TransferFn transfer, Gpio* chipSelect = nullptr,
        bool csActiveLow = true) noexcept
        : m_handle(handle)
        , m_transfer(transfer)
        , m_chipSelect(chipSelect)
        , m_csActiveLow(csActiveLow)
    {
    }

    Result<void> transmit(const Byte* data, std::size_t length,
                          Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (data == nullptr && length > 0U)
        {
            return err<void>(Error::InvalidArgument);
        }
        return transfer(data, nullptr, length, timeoutMs);
    }

    Result<void> receive(Byte* buffer, std::size_t length,
                         Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if (buffer == nullptr && length > 0U)
        {
            return err<void>(Error::InvalidArgument);
        }
        return transfer(nullptr, buffer, length, timeoutMs);
    }

    Result<void> transferFullDuplex(const Byte* tx, Byte* rx, std::size_t length,
                                    Duration timeoutMs = kDefaultTimeout) noexcept
    {
        if ((tx == nullptr || rx == nullptr) && length > 0U)
        {
            return err<void>(Error::InvalidArgument);
        }
        return transfer(tx, rx, length, timeoutMs);
    }

    Handle handle() const noexcept { return m_handle; }
    Gpio* chipSelect() const noexcept { return m_chipSelect; }

    static constexpr Duration kDefaultTimeout = 100U;

private:
    Result<void> transfer(const Byte* tx, Byte* rx, std::size_t length, Duration timeoutMs) noexcept
    {
        if (m_transfer == nullptr)
        {
            return err<void>(Error::NotInitialized);
        }
        if (length == 0U)
        {
            return ok();
        }
        selectChip();
        const ErrorInfo status = m_transfer(m_handle, tx, rx, length, timeoutMs);
        releaseChip();
        return status.isError() ? err<void>(status) : ok();
    }

    void selectChip() noexcept
    {
        if (m_chipSelect != nullptr)
        {
            m_chipSelect->write(m_csActiveLow ? PinState::Low : PinState::High);
        }
    }

    void releaseChip() noexcept
    {
        if (m_chipSelect != nullptr)
        {
            m_chipSelect->write(m_csActiveLow ? PinState::High : PinState::Low);
        }
    }

    Handle m_handle;
    TransferFn m_transfer;
    Gpio* m_chipSelect;
    bool m_csActiveLow;
};

}
