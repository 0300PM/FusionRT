#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"

namespace modern_stm32 {

class UartAsync
{
public:
    using Byte = std::uint8_t;
    using Handle = void*;

    using StartTxFn = ErrorInfo (*)(Handle handle, const Byte* data, std::size_t length) noexcept;
    using StartRxFn = ErrorInfo (*)(Handle handle, Byte* data, std::size_t length) noexcept;
    using AbortFn = ErrorInfo (*)(Handle handle) noexcept;

    using CompletionFn = void (*)(void* context) noexcept;

    UartAsync(Handle handle, StartTxFn startTx, StartRxFn startRx, AbortFn abort) noexcept
        : m_handle(handle)
        , m_startTx(startTx)
        , m_startRx(startRx)
        , m_abort(abort)
    {
    }

    Result<void> transmit(const Byte* data, std::size_t length) noexcept
    {
        if (m_startTx == nullptr)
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
        if (m_txBusy)
        {
            return err<void>(Error::Busy);
        }
        const ErrorInfo status = m_startTx(m_handle, data, length);
        if (status.isError())
        {
            return err<void>(status);
        }
        m_txBusy = true;
        m_txLength = length;
        return ok();
    }

    Result<void> receive(Byte* buffer, std::size_t length) noexcept
    {
        if (m_startRx == nullptr)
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
        if (m_rxBusy)
        {
            return err<void>(Error::Busy);
        }
        const ErrorInfo status = m_startRx(m_handle, buffer, length);
        if (status.isError())
        {
            return err<void>(status);
        }
        m_rxBusy = true;
        m_rxLength = length;
        return ok();
    }

    Result<void> abort() noexcept
    {
        if (m_abort == nullptr)
        {
            return err<void>(Error::Unsupported);
        }
        const ErrorInfo status = m_abort(m_handle);
        if (status.isError())
        {
            return err<void>(status);
        }
        m_txBusy = false;
        m_rxBusy = false;
        return ok();
    }

    void onTransmitComplete(CompletionFn callback, void* context) noexcept
    {
        m_txCallback = callback;
        m_txContext = context;
    }

    void onReceiveComplete(CompletionFn callback, void* context) noexcept
    {
        m_rxCallback = callback;
        m_rxContext = context;
    }

    void handleTransmitComplete() noexcept
    {
        if (!m_txBusy)
        {
            return;
        }
        m_txBusy = false;
        if (m_txCallback != nullptr)
        {
            m_txCallback(m_txContext);
        }
    }

    void handleReceiveComplete() noexcept
    {
        if (!m_rxBusy)
        {
            return;
        }
        m_rxBusy = false;
        if (m_rxCallback != nullptr)
        {
            m_rxCallback(m_rxContext);
        }
    }

    bool transmitting() const noexcept { return m_txBusy; }
    bool receiving() const noexcept { return m_rxBusy; }
    std::size_t transmitLength() const noexcept { return m_txLength; }
    std::size_t receiveLength() const noexcept { return m_rxLength; }
    Handle handle() const noexcept { return m_handle; }

private:
    Handle m_handle;
    StartTxFn m_startTx;
    StartRxFn m_startRx;
    AbortFn m_abort;
    CompletionFn m_txCallback{nullptr};
    CompletionFn m_rxCallback{nullptr};
    void* m_txContext{nullptr};
    void* m_rxContext{nullptr};
    std::size_t m_txLength{0};
    std::size_t m_rxLength{0};
    bool m_txBusy{false};
    bool m_rxBusy{false};
};

}
