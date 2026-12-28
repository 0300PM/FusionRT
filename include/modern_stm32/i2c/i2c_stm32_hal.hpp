#pragma once

#include <cstddef>
#include <cstdint>
#include <limits>

#include "modern_stm32/core/hal_status.hpp"
#include "modern_stm32/core/result.hpp"
#include "modern_stm32/core/types.hpp"
#include "modern_stm32/i2c/i2c.hpp"

#include "stm32f4xx_hal.h"

namespace modern_stm32 {

inline ErrorInfo i2cWrite(void* handle, I2c::Address address, const I2c::Byte* data,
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
    auto* i2c = static_cast<I2C_HandleTypeDef*>(handle);
    const HAL_StatusTypeDef status = HAL_I2C_Master_Transmit(
        i2c, static_cast<std::uint16_t>(address << 1U), const_cast<std::uint8_t*>(data),
        static_cast<std::uint16_t>(length), timeoutMs);
    return mapHalStatus(status);
}

inline ErrorInfo i2cRead(void* handle, I2c::Address address, I2c::Byte* data,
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
    if (handle == nullptr)
    {
        return ErrorInfo{Error::NotInitialized};
    }
    if (tx == nullptr || txLength == 0U || txLength > 2U || rx == nullptr ||
        rxLength > std::numeric_limits<std::uint16_t>::max())
    {
        return ErrorInfo{Error::InvalidArgument};
    }
    auto* i2c = static_cast<I2C_HandleTypeDef*>(handle);
    const std::uint16_t devAddress = static_cast<std::uint16_t>(address << 1U);
    const std::uint16_t memAddress = txLength == 2U
                                         ? static_cast<std::uint16_t>((tx[0] << 8U) | tx[1])
                                         : static_cast<std::uint16_t>(tx[0]);
    const std::uint16_t memSize = txLength == 2U ? I2C_MEMADD_SIZE_16BIT : I2C_MEMADD_SIZE_8BIT;
    const HAL_StatusTypeDef status = HAL_I2C_Mem_Read(
        i2c, devAddress, memAddress, memSize, rx, static_cast<std::uint16_t>(rxLength), timeoutMs);
    return mapHalStatus(status);
}

inline I2c makeI2c(I2C_HandleTypeDef* handle) noexcept
{
    return I2c(handle, &i2cWrite, &i2cRead, &i2cWriteRead);
}

}
