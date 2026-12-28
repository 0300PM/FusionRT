#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

#include "modern_stm32/core/hal_status.hpp"
#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/time.hpp"
#include "modern_stm32/core/types.hpp"
#include "modern_stm32/uart/uart.hpp"
#include "modern_stm32/uart/uart_async.hpp"

#include "stm32f4xx_hal.h"

namespace modern_stm32 {

inline ErrorInfo uartTransmit(void* handle, const Uart::Byte* data, std::size_t length,
                              Duration timeoutMs) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_UART_Transmit(
        uart, const_cast<std::uint8_t*>(data), static_cast<std::uint16_t>(length), timeoutMs);
    return mapHalStatus(status);
}

inline ErrorInfo uartReceive(void* handle, Uart::Byte* data, std::size_t length,
                             Duration timeoutMs) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_UART_Receive(
        uart, data, static_cast<std::uint16_t>(length), timeoutMs);
    return mapHalStatus(status);
}

inline Uart makeUart(UART_HandleTypeDef* handle) noexcept
{
    return Uart(handle, &uartTransmit, &uartReceive, &HAL_GetTick);
}

inline ErrorInfo uartStartTransmit(void* handle, const UartAsync::Byte* data,
                                   std::size_t length) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_UART_Transmit_IT(
        uart, const_cast<std::uint8_t*>(data), static_cast<std::uint16_t>(length));
    return mapHalStatus(status);
}

inline ErrorInfo uartStartReceive(void* handle, UartAsync::Byte* data,
                                  std::size_t length) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_UART_Receive_IT(
        uart, data, static_cast<std::uint16_t>(length));
    return mapHalStatus(status);
}

inline ErrorInfo uartAbort(void* handle) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    return mapHalStatus(HAL_UART_Abort(uart));
}

inline ErrorInfo uartDmaTransmit(void* handle, const UartAsync::Byte* data,
                                 std::size_t length) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_UART_Transmit_DMA(
        uart, const_cast<std::uint8_t*>(data), static_cast<std::uint16_t>(length));
    return mapHalStatus(status);
}

inline ErrorInfo uartDmaReceive(void* handle, UartAsync::Byte* data,
                                std::size_t length) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* uart = static_cast<UART_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_UART_Receive_DMA(
        uart, data, static_cast<std::uint16_t>(length));
    return mapHalStatus(status);
}

inline UartAsync makeUartAsync(UART_HandleTypeDef* handle) noexcept
{
    return UartAsync(handle, &uartStartTransmit, &uartStartReceive, &uartAbort);
}

inline UartAsync makeUartDma(UART_HandleTypeDef* handle) noexcept
{
    return UartAsync(handle, &uartDmaTransmit, &uartDmaReceive, &uartAbort);
}

}
