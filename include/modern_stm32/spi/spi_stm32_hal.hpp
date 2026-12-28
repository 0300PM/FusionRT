#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

#include "modern_stm32/core/hal_status.hpp"
#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"
#include "modern_stm32/gpio/gpio.hpp"
#include "modern_stm32/spi/spi.hpp"

#include "stm32f4xx_hal.h"

namespace modern_stm32 {

inline ErrorInfo spiTransfer(void* handle, const Spi::Byte* tx, Spi::Byte* rx,
                             std::size_t length, Duration timeoutMs) noexcept
{
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (length > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* spi = static_cast<SPI_HandleTypeDef*>(handle);
    HAL_StatusTypeDef status = HAL_OK;
    if (tx != nullptr && rx != nullptr)
    {
        status = HAL_SPI_TransmitReceive(
            spi, const_cast<std::uint8_t*>(tx), rx, static_cast<std::uint16_t>(length), timeoutMs);
    }
    else if (tx != nullptr)
    {
        status = HAL_SPI_Transmit(
            spi, const_cast<std::uint8_t*>(tx), static_cast<std::uint16_t>(length), timeoutMs);
    }
    else if (rx != nullptr)
    {
        status = HAL_SPI_Receive(spi, rx, static_cast<std::uint16_t>(length), timeoutMs);
    }
    return mapHalStatus(status);
}

inline Spi makeSpi(SPI_HandleTypeDef* handle, Gpio* chipSelect = nullptr,
                   bool csActiveLow = true) noexcept
{
    return Spi(handle, &spiTransfer, chipSelect, csActiveLow);
}

}
