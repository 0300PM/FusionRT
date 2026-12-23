#pragma once

#include <cstddef>
#include <cstdint>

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
    auto* spi = static_cast<SPI_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_SPI_TransmitReceive(
        spi, const_cast<std::uint8_t*>(tx), rx, static_cast<std::uint16_t>(length), timeoutMs);
    return mapHalStatus(status);
}

inline Spi makeSpi(SPI_HandleTypeDef* handle, Gpio* chipSelect = nullptr,
                   bool csActiveLow = true) noexcept
{
    return Spi(handle, &spiTransfer, chipSelect, csActiveLow);
}

}
