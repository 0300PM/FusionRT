#pragma once

#include <cstddef>
#include <cstdint>

#include "modern_stm32/core/hal_status.hpp"
#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"
#include "modern_stm32/i2c/i2c.hpp"

#include "stm32f4xx_hal.h"

namespace modern_stm32 {

inline ErrorInfo i2cWrite(void* handle, I2c::Address address, const I2c::Byte* data,
                          std::size_t length, Duration timeoutMs) noexcept
{
    auto* i2c = static_cast<I2C_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(
        i2c, static_cast<std::uint16_t>(address << 1U), const_cast<std::uint8_t*>(data),
        static_cast<std::uint16_t>(length), timeoutMs);
    return mapHalStatus(status);
}

inline ErrorInfo i2cRead(void* handle, I2c::Address address, I2c::Byte* data,
                         std::size_t length, Duration timeoutMs) noexcept
{
    auto* i2c = static_cast<I2C_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_I2C_Master_Receive(
        i2c, static_cast<std::uint16_t>(address << 1U), data,
        static_cast<std::uint16_t>(length), timeoutMs);
    return mapHalStatus(status);
}

inline ErrorInfo i2cWriteRead(void* handle, I2c::Address address, const I2c::Byte* tx,
                              std::size_t txLength, I2c::Byte* rx, std::size_t rxLength,
                              Duration timeoutMs) noexcept
{
    auto* i2c = static_cast<I2C_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        i2c, static_cast<std::uint16_t>(address << 1U), static_cast<std::uint16_t>(tx[0]),
        I2C_MEMADD_SIZE_8BIT, rx, static_cast<std::uint16_t>(rxLength), timeoutMs);
    (void)txLength;
    return mapHalStatus(status);
}

inline I2c makeI2c(I2C_HandleTypeDef* handle) noexcept
{
    return I2c(handle, &i2cWrite, &i2cRead, &i2cWriteRead);
}

}
